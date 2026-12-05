# Component-by-Component Modifications — Integer Arrays in SIMPLE

This document tracks every modification made to the baseline **SIMPLE** interpreter (`docs/simple_language.pdf`) to support fixed-size integer arrays (`docs/final_project_simple.pdf`). It is updated incrementally as each milestone is completed.

---

## 1. Lexer (`src/lexer.l`) — *Added in M2*

To tokenize array declarations, indexing, and assignments, the following changes were made:

- **New keyword and delimiter tokens:**
  - `ARRAY` returns the `ARRAY` token (placed before the identifier rule so it is matched as a reserved keyword).
  - `[` returns `LBRACKET` and `]` returns `RBRACKET`.
- **Safe lexeme copying (established in M1, relied on in M2):**
  - `VNAME` and `STRING` copy `yytext` via `strdup(yytext)` instead of storing the raw `yytext` pointer. Because Bison looks one token ahead (e.g., seeing `[` immediately after an identifier in `numbers[0]`), copying prevents Flex from overwriting the identifier before the parser reduces the rule.

---

## 2. Parser (`src/parser.y`) — *Added in M2*

- **New tokens and operator precedence:**
  - Added `ARRAY`, `LBRACKET`, and `RBRACKET` to `%token`.
  - Added `UMINUS` to `%right NOT UMINUS` so unary minus (`-expr`) binds tightly and supports negative literals and negative index expressions (e.g., `numbers[-1]`).
- **New grammar rules (0 shift/reduce and 0 reduce/reduce conflicts):**
  - **Array declaration:**
    ```yacc
    S: ARRAY VARNAME LBRACKET NUMBER RBRACKET SEMI
        { $$ = stmt_create(STMT_ARRAY_DECL, $2, expr_create_int_value($4), 0, 0, 0, 0); }
    ```
    Enforces a fixed integer literal size at parse time.
  - **Array element assignment:**
    ```yacc
    S: SET VARNAME LBRACKET EXPR RBRACKET EXPR SEMI
        { $$ = stmt_create_array_set($2, $4, $6); }
    ```
    Accepts any expression for both the index and the assigned value.
  - **Array element access & unary minus:**
    ```yacc
    EXPR: MINUS EXPR %prec UMINUS        { $$ = expr_create(EXPR_NEG, $2, 0); }
        | VNAME LBRACKET EXPR RBRACKET   { $$ = expr_create_array_access($1, $3); }
    ```
    Matching `VNAME` directly before `LBRACKET` avoids any shift/reduce conflict with `VARNAME` in `EXPR`.
- **Cleanup on exit:**
  - Updated `main()` to call `free_arrays()` before returning so heap-allocated array storage is released cleanly.

---

## 3. Abstract Syntax Tree (`src/expr.h/.c`, `src/stmt.h/.c`) — *Added in M2*

- **Expression AST (`src/expr.h`, `src/expr.c`):**
  - Added `EXPR_NEG` and `EXPR_ARRAY_ACCESS` to `expr_t`.
  - Added `expr_create_array_access(char *name, struct expr *index)`, which stores the array name in `vname` and the index expression subtree in `left` (with `right = NULL`).
  - Added placeholder `case EXPR_NEG:` and `case EXPR_ARRAY_ACCESS:` branches in `expr_evaluate` to keep `-Wall -Wextra` warning-free until runtime evaluation is wired in M3.
- **Statement AST (`src/stmt.h`, `src/stmt.c`):**
  - Added `STMT_ARRAY_DECL` and `STMT_ARRAY_SET` to `stmt_t`.
  - Added `struct expr *index;` to `struct stmt` (initialized to `NULL` in `stmt_create`).
  - Added `stmt_create_array_set(struct expr *var, struct expr *index, struct expr *val)` to construct array assignment nodes cleanly without changing existing `stmt_create` callers.

---

## 4. Array Symbol Table (`src/table.h`, `src/table.c`) — *Added in M2*

To keep scalar variable handling intact and decoupled, a parallel fixed-capacity array table was added:

- **Data structure:**
  ```c
  #define MAX_ARR 30

  struct array_symbol {
      char *name;
      int size;
      int *values;
  };
  ```
- **Storage operations:**
  - `find_array(aname)` — Linearly searches `arrays[0..num_arr-1]` by name and returns its slot index or `-1`.
  - `declare_array(aname, size)` — Allocates `size` integers with `calloc((size_t)size, sizeof(int))`, automatically zero-initializing every element to `0`.
  - `get_array_element(aname, index)` / `set_array_element(aname, index, value)` — Reads and writes array elements by name and index.
  - `free_arrays()` — Releases each array's name and backing buffer and resets `num_arr = 0`.

---

## 5. Expression Evaluation (`src/expr.c`) — *Added in M3*

- **`EXPR_NEG`:** Evaluates the operand subtree in `e->left` and returns `-l`, enabling negative integer literals and negative index expressions (e.g., `-5`, `numbers[-1]`).
- **`EXPR_ARRAY_ACCESS`:** Because `expr_evaluate` evaluates `e->left` (the index expression) before switching on `e->kind`, constant, variable, arithmetic, and nested array index expressions (e.g., `numbers[0]`, `numbers[i]`, `numbers[j + 1]`, `numbers[idx[1]]`) all reduce to an integer index `l`, which is passed to `get_array_element(e->vname, l)`.
- **Output (`print_expr`):** Both `EXPR_ARRAY_ACCESS` and `EXPR_NEG` fall into the general expression branch, so `PRINT` and `PRINTNL` automatically evaluate and display array elements and compound expressions containing them.

---

## 6. Statement Execution (`src/stmt.c`) — *Added in M3*

Extended `execute_stmt` with two array statement handlers:

- **`STMT_ARRAY_DECL`:** Evaluates the size expression `s->val` and calls `declare_array(s->var->vname, size)`, allocating zero-initialized storage in the array table.
- **`STMT_ARRAY_SET`:** Evaluates the index expression `s->index` and the right-hand value expression `s->val`, then calls `set_array_element(s->var->vname, idx, value)`.

Because array access and assignment are standard expressions and statements in the AST, array traversal works natively inside `REPEATN`, `REPEATIF`, `IF`, `IFELSE`, and `{ ... }` blocks.

---

## 7. Runtime Bounds & Error Detection (`src/table.c`, `src/parser.y`) — *Added in M3*

All runtime array errors are centralized in `src/table.c`, printing a descriptive message to `stderr` and terminating cleanly with exit code `1`:

- **Declaration validation (`declare_array`):**
  - Non-positive array size (`size <= 0`): `Error: Array '<name>' size must be positive (got <size>)`
  - Duplicate array declaration: `Error: Array '<name>' is already declared`
  - Array table overflow (`num_arr >= MAX_ARR`): `Error: Array limit (30) exceeded`
- **Access & assignment validation (`validate_array_access`, shared by `get_array_element` and `set_array_element`):**
  - Undeclared array: `Error: Undeclared array '<name>'`
  - Negative index (`index < 0`): `Error: Negative index <idx> for array '<name>'`
  - Out-of-bounds index (`index >= size`): `Error: Index <idx> out of bounds for array '<name>' (size <size>)`
- **Syntax errors (`src/parser.y`):**
  - `yyerror` reports syntax errors to `stderr` and `main()` exits with code `1` whenever `yyparse()` returns non-zero.

---

## 8. Test Suite & Verification (`tests/`) — *Added in M4*

To satisfy Deliverables 3 & 4 of `docs/final_project_simple.pdf`, 9 test programs were added under `tests/` and verified against a clean zero-warning build:

### Valid Array Test Programs (all exit `0`)
| File | Coverage |
| :--- | :--- |
| `tests/test1_decl_init.simple` | Multiple array declarations, automatic zero-initialization, basic `SET` (including negative values) & `PRINT`/`PRINTNL` |
| `tests/test2_arithmetic.simple` | Array elements in arithmetic (`+`, `-`, `*`, `/`, `%`), relational (`>`, `<`, `=`), and logical (`AND`) expressions + `IF`/`IFELSE` |
| `tests/test3_expr_indices.simple` | Constant (`numbers[0]`), variable (`numbers[i]`), arithmetic (`numbers[j * 2 + 1]`), and nested array indices (`numbers[idx[1]]`, `numbers[idx[0] + 1]`) |
| `tests/test4_traversal_sum.simple` | Array traversal with `REPEATN` to populate, print, sum (`210`), and compute integer average (`35`) |
| `tests/test5_traversal_max.simple` | Array traversal with `REPEATIF` and `IF`/`IFELSE` to find max (`42`), min (`-3`), even count (`4`), and odd count (`3`) |

### Invalid Access Error Test Programs (all exit `1` with descriptive `stderr` messages)
| File | Error Condition Tested |
| :--- | :--- |
| `tests/test_errors.simple` | Combined invalid access demo triggering computed out-of-bounds index `numbers[i + 3]` |
| `tests/err_undeclared.simple` | Reading an undeclared array (`ghost[0]`) |
| `tests/err_negative.simple` | Reading with a negative index (`numbers[-1]`) |
| `tests/err_oob.simple` | Accessing valid upper bound `numbers[4]` followed by out-of-bounds `numbers[5]` |

---

## 9. Final Rubric Audit & Release — *Scheduled for M5*

*Final documentation polish, `1.0.0` changelog release, and 100-point rubric verification are scheduled for Milestone 5.*
