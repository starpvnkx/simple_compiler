# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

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
