# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

## [0.1.0] - 2026-12-01

### Added
- **Milestone 1 (M1) — Baseline SIMPLE Interpreter:**
  - Modular C, Flex, and Bison implementation inside `src/` (`lexer.l`, `parser.y`, `expr.h/.c`, `stmt.h/.c`, `table.h/.c`) following `docs/simple_language.pdf`.
  - Support for scalar variables (`SET`), output (`PRINT`, `PRINTNL`), conditionals (`IF`, `IFELSE`), loops (`REPEATN`, `REPEATIF`), `{ ... }` blocks, and arithmetic/relational/logical expressions.
  - Optional CLI input file argument (`./simple <file>`, defaulting to `program.txt`).
  - Project documentation (`README.md`, `roadmap.md`, `CHANGELOG.md`) and `.gitignore`.
