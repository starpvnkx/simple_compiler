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

## 5. Expression Evaluation, Statement Execution & Error Handling — *Scheduled for M3*

*To be documented in Milestone 3 when `EXPR_ARRAY_ACCESS`, `EXPR_NEG`, `STMT_ARRAY_DECL`, `STMT_ARRAY_SET`, and centralized runtime bounds/declaration error checks are wired into `expr_evaluate`, `execute_stmt`, and `table.c`.*
