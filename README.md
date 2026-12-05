# SIMPLE Interpreter

A lightweight C, Flex, and Bison implementation of the **SIMPLE** language interpreter (`docs/simple_language.pdf`), being incrementally extended with fixed-size integer arrays (`docs/final_project_simple.pdf`).

## Current Status — Milestone 1 (M1)

Baseline SIMPLE interpreter supporting:
- Scalar integer variables (`SET`)
- Output statements (`PRINT`, `PRINTNL`)
- Conditionals (`IF`, `IFELSE`) and loops (`REPEATN`, `REPEATIF`)
- Statement blocks (`{ ... }`)
- Arithmetic (`+`, `-`, `*`, `/`, `%`), relational (`<`, `>`, `=`), and logical (`AND`, `OR`, `NOT`) expressions
- Optional CLI input file argument (`./simple <file>`, defaulting to `program.txt`)

## Project Structure

```text
.
├── docs/
│   ├── simple_language.pdf        # Base SIMPLE language specification
│   └── final_project_simple.pdf   # Final project requirements & rubric
├── src/
│   ├── lexer.l                    # Flex lexical analyzer
│   ├── parser.y                   # Bison grammar & entry point
│   ├── expr.h / expr.c            # Expression AST & evaluator
│   ├── stmt.h / stmt.c            # Statement AST & executor
│   └── table.h / table.c          # Scalar symbol table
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

- [roadmap.md](roadmap.md) — Milestone-based development plan (M1–M5, Dec 1 – Dec 7).
- [CHANGELOG.md](CHANGELOG.md) — Versioned history of project changes.
