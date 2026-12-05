# SIMPLE Interpreter

A lightweight C, Flex, and Bison implementation of the **SIMPLE** language interpreter (`docs/simple_language.pdf`), being incrementally extended with fixed-size integer arrays (`docs/final_project_simple.pdf`).

## Current Status — Milestone 4 (M4)

Complete **SIMPLE** interpreter with fixed-size integer arrays, runtime error detection, and full normal + error test suite:
- All baseline SIMPLE statements and expressions (`SET`, `IF`, `IFELSE`, `REPEATN`, `REPEATIF`, `PRINT`, `PRINTNL`, `{ ... }` blocks)
- Optional CLI input file argument (`./simple <file>`, defaulting to `program.txt`)
- Array declarations with automatic zero-initialization (`ARRAY numbers[5];`)
- Array element assignment and access with constant, variable, arithmetic, negative, and nested expression indices (`SET numbers[i + 1] val;`, `PRINTNL numbers[idx[1]];`)
- Array traversal using `REPEATN`, `REPEATIF`, `IF`, and `IFELSE`
- Centralized runtime error detection (exit code `1` with descriptive `stderr` messages) for undeclared arrays, negative indices, out-of-bounds indices (`index >= size`), non-positive declaration sizes, duplicate declarations, and array table overflow
- Verified test suite in `tests/` (5 valid programs + 4 error programs)

*Final rubric audit and `1.0.0` release polish are scheduled for Milestone 5 (M5).*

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
├── tests/
│   ├── test1_decl_init.simple     # Declaration, zero-init, basic SET & PRINT
│   ├── test2_arithmetic.simple    # Arithmetic, relational & logical expressions
│   ├── test3_expr_indices.simple  # Constant, variable, arithmetic & nested indices
│   ├── test4_traversal_sum.simple # REPEATN traversal (populate, print, sum, avg)
│   ├── test5_traversal_max.simple # REPEATIF + IF/IFELSE traversal (max, min, counts)
│   ├── test_errors.simple         # Combined invalid array access demo
│   ├── err_undeclared.simple      # Undeclared array error
│   ├── err_negative.simple        # Negative index error
│   └── err_oob.simple             # Out-of-bounds index error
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
./simple tests/test1_decl_init.simple
```

Run all valid and error tests directly:

```bash
# Valid tests (expected exit code 0)
for f in tests/test1_decl_init.simple tests/test2_arithmetic.simple tests/test3_expr_indices.simple tests/test4_traversal_sum.simple tests/test5_traversal_max.simple; do
    ./simple "$f"
done

# Error tests (expected exit code 1 with descriptive stderr error)
for f in tests/test_errors.simple tests/err_undeclared.simple tests/err_negative.simple tests/err_oob.simple; do
    ./simple "$f"
done
```

## Documentation

- [docs/modifications.md](docs/modifications.md) — Component-by-component modification report (updated incrementally per milestone).
- [roadmap.md](roadmap.md) — Milestone-based development plan (M1–M5, Dec 1 – Dec 7).
- [CHANGELOG.md](CHANGELOG.md) — Versioned history of project changes.
