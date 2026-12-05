# SIMPLE Interpreter

A lightweight C, Flex, and Bison implementation of the **SIMPLE** language interpreter (`docs/simple_language.pdf`), being incrementally extended with fixed-size integer arrays (`docs/final_project_simple.pdf`).

## Current Status — Milestone 2 (M2)

Baseline SIMPLE interpreter extended with **array grammar, AST structures, and zero-initialized array storage**:
- All baseline SIMPLE statements and expressions (`SET`, `IF`, `IFELSE`, `REPEATN`, `REPEATIF`, `PRINT`, `PRINTNL`, `{ ... }` blocks)
- Optional CLI input file argument (`./simple <file>`, defaulting to `program.txt`)
- Array lexer tokens (`ARRAY`, `[`, `]`) and conflict-free Bison grammar rules for array declarations (`ARRAY name[size];`), element assignments (`SET name[expr] expr;`), element access (`name[expr]`), and unary minus (`-expr`)
- Expression & statement AST nodes (`STMT_ARRAY_DECL`, `STMT_ARRAY_SET`, `EXPR_ARRAY_ACCESS`, `EXPR_NEG`)
- Parallel zero-initialized integer array symbol table (`src/table.h`, `src/table.c`)

*Runtime execution of array statements/expressions and full bounds error detection are scheduled for Milestone 3 (M3).*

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
