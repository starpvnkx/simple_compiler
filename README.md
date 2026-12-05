# SIMPLE Interpreter

A lightweight C, Flex, and Bison implementation of the **SIMPLE** language interpreter (`docs/simple_language.pdf`), being incrementally extended with fixed-size integer arrays (`docs/final_project_simple.pdf`).

## Current Status — Milestone 3 (M3)

Full **SIMPLE** interpreter with working **fixed-size integer arrays** and runtime error detection:
- All baseline SIMPLE statements and expressions (`SET`, `IF`, `IFELSE`, `REPEATN`, `REPEATIF`, `PRINT`, `PRINTNL`, `{ ... }` blocks)
- Optional CLI input file argument (`./simple <file>`, defaulting to `program.txt`)
- Array declarations with automatic zero-initialization (`ARRAY numbers[5];`)
- Array element assignment and access with constant, variable, arithmetic, negative, and nested expression indices (`SET numbers[i + 1] val;`, `PRINTNL numbers[idx[1]];`)
- Array traversal using `REPEATN`, `REPEATIF`, `IF`, and `IFELSE`
- Centralized runtime error detection (exit code `1` with descriptive `stderr` messages) for undeclared arrays, negative indices, out-of-bounds indices (`index >= size`), non-positive declaration sizes, duplicate declarations, and array table overflow

*Full test suite (`tests/`) and final rubric audit are scheduled for Milestones 4 and 5.*

## Project Structure

```text
.
├── docs/
│   ├── simple_language.pdf        # Base SIMPLE language specification
│   ├── final_project_simple.pdf   # Final project requirements & rubric
│   └── modifications.md           # Component-by-component modification report (updated per milestone)
├── src/
│   ├── lexer.l                    # Flex lexical analyzer
│   ├── parser.y                   # Bison grammar & entry point
│   ├── expr.h / expr.c            # Expression AST & evaluator
│   ├── stmt.h / stmt.c            # Statement AST & executor
│   └── table.h / table.c          # Scalar & integer array symbol tables
├── .gitignore
├── CHANGELOG.md
├── LICENSE
├── README.md
└── roadmap.md
```

## Build Instructions

Compile directly from the repository root:

```bash
bison -d -o src/parser.tab.c src/parser.y
flex -o src/lex.yy.c src/lexer.l
gcc -Wall -Wextra -Isrc src/parser.tab.c src/lex.yy.c src/expr.c src/stmt.c src/table.c -o simple
```

## Running a Program

```bash
./simple program.txt
```

## Documentation

- [docs/modifications.md](docs/modifications.md) — Component-by-component modification report (updated incrementally per milestone).
- [roadmap.md](roadmap.md) — Milestone-based development plan (M1–M5, Dec 1 – Dec 7).
- [CHANGELOG.md](CHANGELOG.md) — Versioned history of project changes.
