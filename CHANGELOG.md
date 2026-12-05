# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

## [0.4.0] - 2026-12-06

### Added
- **Milestone 4 (M4) — Test Suite & Verification:**
  - **Valid Array Tests (`tests/`):** Added `test1_decl_init.simple`, `test2_arithmetic.simple`, `test3_expr_indices.simple`, `test4_traversal_sum.simple`, and `test5_traversal_max.simple` covering declaration/zero-initialization, arithmetic/relational/logical expressions, expression & nested indices, `REPEATN` traversal, and `REPEATIF`/`IF`/`IFELSE` traversal.
  - **Error Detection Tests (`tests/`):** Added `test_errors.simple`, `err_undeclared.simple`, `err_negative.simple`, and `err_oob.simple` verifying undeclared array access, negative indices, and out-of-bounds (`index >= size`) detection.
  - **Documentation (`docs/modifications.md`, `README.md`):** Documented all 9 test programs and added test execution commands.

## [0.3.0] - 2026-12-05

### Added
- **Milestone 3 (M3) — Runtime Execution, Expression Indices & Error Detection:**
  - **Expression Evaluation (`src/expr.c`):** Wired `EXPR_ARRAY_ACCESS` (calling `get_array_element`) and `EXPR_NEG` (unary negation) into `expr_evaluate`, enabling constant, variable, arithmetic, negative, and nested array indices in `PRINT`/`PRINTNL`, assignments, comparisons, and loop conditions.
  - **Statement Execution (`src/stmt.c`):** Wired `STMT_ARRAY_DECL` (`declare_array`) and `STMT_ARRAY_SET` (`set_array_element`) into `execute_stmt`.
  - **Centralized Runtime Error Handling (`src/table.c`):** Added `validate_array_access` and declaration checks printing descriptive errors to `stderr` and exiting with code `1` for undeclared arrays, negative indices, out-of-bounds indices (`index >= size`), non-positive array sizes, duplicate declarations, and array table overflow.
  - **Documentation (`docs/modifications.md`, `README.md`):** Documented M3 expression evaluation, statement execution, and runtime error checks.

## [0.2.0] - 2026-12-03

### Added
- **Milestone 2 (M2) — Array Grammar, AST Structures & Zero-Initialized Storage:**
  - **Lexer (`src/lexer.l`):** Added `ARRAY`, `LBRACKET` (`[`), and `RBRACKET` (`]`) tokens.
  - **Parser (`src/parser.y`):** Added conflict-free grammar rules for array declarations (`ARRAY name[size];`), array element assignments (`SET name[expr] expr;`), array element access (`name[expr]`), and unary minus (`-expr`), plus `free_arrays()` cleanup on exit.
  - **AST (`src/expr.h`, `src/expr.c`, `src/stmt.h`, `src/stmt.c`):** Added `EXPR_ARRAY_ACCESS`, `EXPR_NEG`, `expr_create_array_access`, `STMT_ARRAY_DECL`, `STMT_ARRAY_SET`, `struct stmt.index`, and `stmt_create_array_set`.
  - **Storage (`src/table.h`, `src/table.c`):** Added parallel `struct array_symbol arrays[MAX_ARR]` table with `find_array`, zero-initialized `declare_array` (via `calloc`), `get_array_element`, `set_array_element`, and `free_arrays`.
  - **Documentation (`docs/modifications.md`):** Started incremental component-by-component modification report covering the M2 lexer, parser, AST, and array storage changes.

## [0.1.0] - 2026-12-01

### Added
- **Milestone 1 (M1) — Baseline SIMPLE Interpreter:**
  - Modular C, Flex, and Bison implementation inside `src/` (`lexer.l`, `parser.y`, `expr.h/.c`, `stmt.h/.c`, `table.h/.c`) following `docs/simple_language.pdf`.
  - Support for scalar variables (`SET`), output (`PRINT`, `PRINTNL`), conditionals (`IF`, `IFELSE`), loops (`REPEATN`, `REPEATIF`), `{ ... }` blocks, and arithmetic/relational/logical expressions.
  - Optional CLI input file argument (`./simple <file>`, defaulting to `program.txt`).
  - Project documentation (`README.md`, `roadmap.md`, `CHANGELOG.md`) and `.gitignore`.
