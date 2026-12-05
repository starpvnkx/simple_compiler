# SIMPLE Interpreter — Integer Arrays Extension Roadmap (Dec 1 – Dec 7)

## Project Overview

Extend the **SIMPLE** language interpreter (built in **C**, **Flex**, and **Bison** per `docs/simple_language.pdf`) to support **fixed-size integer arrays** as specified in `docs/final_project_simple.pdf`.

The goal is the **simplest, cleanest, and most reliable implementation** that meets 100% of the grading rubric—organized by **Milestones** for a team of **3 final-year Software Engineering students** over Dec 1 – Dec 7.

### Target Feature Summary
- **Array declaration & zero-initialization:** `ARRAY numbers[5];`
- **Element assignment:** `SET numbers[0] 10;` and `SET numbers[i + 1] val;`
- **Element access in expressions & output:** `PRINT numbers[0];`, `PRINT numbers[1] + numbers[2];`
- **Expression-based indices:** constants (`numbers[0]`), variables (`numbers[i]`), arithmetic expressions (`numbers[j + 1]`), and negative literals (`-1`)
- **Array traversal:** iterating over arrays using `REPEATN`, `REPEATIF`, `IF`, and `IFELSE`
- **Runtime error detection:** undeclared arrays, negative indices (`index < 0`), and out-of-bounds indices (`index >= size`)

---

## Team Roles (3 Students)

| Role | Primary Ownership | Files |
| :--- | :--- | :--- |
| **Student 1 — Lexer & Parser** | Flex lexer, Bison grammar/parser, build & run commands | `src/lexer.l`, `src/parser.y` |
| **Student 2 — AST & Execution** | Expression & statement AST nodes, evaluator, statement executor | `src/expr.h`, `src/expr.c`, `src/stmt.h`, `src/stmt.c` |
| **Student 3 — Storage, Errors, QA & Docs** | Array symbol table, bounds/error checks, test programs, documentation | `src/table.h`, `src/table.c`, `tests/*`, `README.md`, `CHANGELOG.md`, `docs/modifications.md` |

---

## Project Structure

```text
.
├── docs/
│   ├── simple_language.pdf
│   ├── final_project_simple.pdf
│   └── modifications.md           # Deliverable 2: component-by-component explanation
├── src/
│   ├── lexer.l
│   ├── parser.y
│   ├── expr.h
│   ├── expr.c
│   ├── stmt.h
│   ├── stmt.c
│   ├── table.h
│   └── table.c
├── tests/
│   ├── test1_decl_init.simple     # Declaration, zero-init, basic SET & PRINT
│   ├── test2_arithmetic.simple    # Array elements in arithmetic & relational expressions
│   ├── test3_expr_indices.simple  # Variable & arithmetic expression indices
│   ├── test4_traversal_sum.simple # Array traversal with REPEATN (fill, print, sum)
│   ├── test5_traversal_max.simple # Traversal with REPEATIF + IF/IFELSE (max & count)
│   ├── test_errors.simple         # Combined invalid array access demonstration
│   ├── err_undeclared.simple      # Error case: accessing an undeclared array
│   ├── err_negative.simple        # Error case: negative array index
│   └── err_oob.simple             # Error case: index >= array size
├── .gitignore
├── CHANGELOG.md                   # Conventional changelog (Keep a Changelog format)
├── LICENSE
├── README.md
└── roadmap.md
```

---

## Milestones (Dec 1 – Dec 7)

### Milestone 1 (M1) — Baseline SIMPLE Interpreter & Project Setup
**Target window:** Dec 1

**Objective:** Establish the repository layout and a working baseline SIMPLE interpreter matching `docs/simple_language.pdf`.

- **Student 1:** Set up `src/`, transcribe baseline `lexer.l` and `parser.y`, add optional CLI input file argument (`./simple <file>` with fallback to `program.txt`), and verify direct build commands (`bison -d`, `flex`, `gcc`).
- **Student 2:** Transcribe baseline `expr.h`, `expr.c`, `stmt.h`, and `stmt.c`.
- **Student 3:** Transcribe baseline `table.h` and `table.c`; verify the 4 original example programs from `docs/simple_language.pdf` (positive/negative check, divisors of 24, star triangle, factorial); initialize `.gitignore`, `README.md`, and `CHANGELOG.md` (`0.1.0`).

**Exit Criteria:** Baseline SIMPLE interpreter compiles with zero warnings and passes all 4 original language examples.

---

### Milestone 2 (M2) — Array Grammar, AST Structures & Zero-Initialized Storage
**Target window:** Dec 2 – Dec 3

**Objective:** Extend the frontend grammar, AST structures, and symbol table to represent and store fixed-size integer arrays.

- **Student 1:**
  - Add `ARRAY`, `LBRACKET` (`[`), and `RBRACKET` (`]`) tokens to `src/lexer.l` and copy lexemes safely with `strdup(yytext)`.
  - Add grammar rules to `src/parser.y` for array declaration (`ARRAY name[size];`), array assignment (`SET name[expr] expr;`), array access (`name[expr]`), and unary minus (`-expr`).
  - Confirm `bison -d` produces 0 shift/reduce and 0 reduce/reduce conflicts.
- **Student 2:**
  - Add `STMT_ARRAY_DECL`, `STMT_ARRAY_SET`, `struct stmt.index`, and `stmt_create_array_set` in `src/stmt.h` / `src/stmt.c`.
  - Add `EXPR_ARRAY_ACCESS`, `EXPR_NEG`, and `expr_create_array_access` in `src/expr.h` / `src/expr.c`.
- **Student 3:**
  - Add parallel array symbol table (`struct array_symbol arrays[MAX_ARR]`) in `src/table.h` / `src/table.c`.
  - Implement `find_array`, `declare_array` (automatic zero-initialization via `calloc`), `get_array_element`, `set_array_element`, and `free_arrays`.

**Exit Criteria:** Array syntax parses cleanly with zero Bison conflicts and all AST + symbol table structures compile together.

---

### Milestone 3 (M3) — Runtime Execution, Expression Indices & Error Detection
**Target window:** Dec 4 – Dec 5

**Objective:** Execute array statements and expressions end-to-end and enforce all runtime bounds and declaration checks.

- **Student 2:**
  - Wire `EXPR_ARRAY_ACCESS` and `EXPR_NEG` into `expr_evaluate` (`src/expr.c`).
  - Wire `STMT_ARRAY_DECL` and `STMT_ARRAY_SET` into `execute_stmt` (`src/stmt.c`).
  - Verify `PRINT`/`PRINTNL`, constant/variable/arithmetic/nested indices, and array traversal with `REPEATN`, `REPEATIF`, `IF`, and `IFELSE`.
- **Student 3:**
  - Centralize runtime validation in `src/table.c` with clear `stderr` error messages and exit code `1`:
    - Accessing or assigning an undeclared array
    - Using a negative index (`index < 0`)
    - Using an out-of-bounds index (`index >= size`)
    - Invalid declaration size (`size <= 0`), duplicate array declaration, and array table overflow
- **Student 1:** Verify syntax errors return clear `yyerror` output and non-zero exit code.

**Exit Criteria:** Valid array programs execute end-to-end and all invalid array accesses terminate cleanly with descriptive errors.

---

### Milestone 4 (M4) — Test Suite & Verification
**Target window:** Dec 6

**Objective:** Deliver and run the complete set of normal and error test programs (Deliverables 3 & 4).

- **Student 3:** Create the test suite in `tests/`:
  - `test1_decl_init.simple` — Array declarations, zero-initialization, basic `SET` & `PRINT`.
  - `test2_arithmetic.simple` — Array elements in arithmetic, relational, and logical expressions.
  - `test3_expr_indices.simple` — Constant, variable, arithmetic, and nested expression indices.
  - `test4_traversal_sum.simple` — Array traversal with `REPEATN` (populate, print, sum, average).
  - `test5_traversal_max.simple` — Array traversal with `REPEATIF` and `IF`/`IFELSE` (max, min, even/odd count).
  - `test_errors.simple`, `err_undeclared.simple`, `err_negative.simple`, `err_oob.simple` — Invalid array access demonstrations.
- **Student 1 & Student 2:** Run every test file directly with `./simple`, confirm expected outputs and exit codes, and eliminate any remaining `-Wall -Wextra` compiler warnings.

**Exit Criteria:** All 5 normal tests pass (exit `0`) and all error tests trigger the expected runtime error messages (exit `1`).

---

### Milestone 5 (M5) — Documentation, Changelog & Final Rubric Audit
**Target window:** Dec 7

**Objective:** Complete all English documentation (Deliverable 2) and verify 100% alignment with the grading rubric.

- **Student 3 (with input from Students 1 & 2):** Finalize English documentation:
  - `docs/modifications.md` — Component-by-component explanation (Lexer, Parser, AST, Symbol Table, Expression Evaluation, Statement Execution, Error Handling).
  - `README.md` — Build commands, usage, and test run instructions.
  - `CHANGELOG.md` — Release `1.0.0` entry following Keep a Changelog conventions.
- **All:** Audit against the 100-point rubric and run a clean rebuild from scratch (`bison -d`, `flex`, `gcc`):
  - [ ] Array Declaration and Initialization (15 pts)
  - [ ] Array Element Assignment (10 pts)
  - [ ] Array Element Access (10 pts)
  - [ ] Expression-Based Indices (15 pts)
  - [ ] Array Traversal (10 pts)
  - [ ] Index Bounds and Error Detection (15 pts)
  - [ ] Testing and Demonstration — 5+ valid tests + invalid access tests (20 pts)
  - [ ] Code Quality and Documentation (5 pts)

**Exit Criteria:** Clean build from scratch passes all tests and all 4 deliverables are ready for submission.
