# SIMPLE Interpreter

An interpreter for **SIMPLE**, a small imperative teaching language, built with
**Flex** (lexer), **Bison** (parser) and **C** (AST and runtime).

SIMPLE has integer variables, `PRINT`/`PRINTNL`, `IF`/`IFELSE` conditionals and
`REPEATN`/`REPEATIF` loops. The final project for this repository adds
**fixed-size integer arrays** (`ARRAY a[5];`, `SET a[i] 10;`, `PRINT a[i + 1];`).
The plan for that work is in [`ROADMAP.md`](ROADMAP.md).

> **Status:** milestones M0 to M3 are done. Arrays can be declared, assigned
> and read with any expression as the index, and invalid accesses (undeclared
> array, negative index, index past the end) stop the program with an error.
> The full test suite (M4) and the documentation (M5) are still in progress.

## Requirements

- `flex`
- `bison` 3.6 or newer
- `gcc`
- `make`

On Debian/Ubuntu: `sudo apt install flex bison gcc make`

## Build

```sh
make
```

This creates the `./simple` binary. Generated files go to `build/`.

## Run a program

```sh
./simple path/to/program.simple
# or
make run FILE=path/to/program.simple
```

With no argument, `./simple` reads `program.txt` from the current folder.
`examples/` has one `program.txt` per finished milestone:

```sh
cd examples/m3 && ../../simple     # or: ./simple examples/m3/program.txt
```

| Example | Shows |
|---------|-------|
| `examples/m0/` | Base language: variables, `IFELSE`, `REPEATIF` |
| `examples/m1/` | Array syntax: declaration, element assignment, element access |
| `examples/m2/` | Arrays start at `0`, assigned elements used in arithmetic |
| `examples/m3/` | Expression and nested indices, then an out-of-bounds error (exit code 1) |

Example: save this as `factorial.simple`

```
SET n 1;
SET factorial 1;
REPEATIF n < 6 {
  SET factorial factorial * n;
  SET n n + 1;
}
PRINT "5!= ";
PRINTNL factorial;
```

```sh
$ ./simple factorial.simple
5!= 120
```

Program output goes to stdout. Errors go to stderr as `Runtime error: ...`
(or `error: syntax error`), after any output printed before them, and the
interpreter exits with code `1`. Array errors:

| Error | Example | Message |
|-------|---------|---------|
| Undeclared array | `PRINT ghost[0];` | `array 'ghost' has not been declared` |
| Negative index | `SET k 0 - 1; PRINT a[k];` | `negative index -1 for array 'a'` |
| Index too large | `ARRAY a[5]; SET a[5] 1;` | `index 5 out of bounds for array 'a' of size 5` |
| Redeclaration | `ARRAY a[3]; ARRAY a[4];` | `array 'a' is already declared` |
| Name clash | `SET a 1; ARRAY a[3];` | `'a' is already a variable` |
| Array without index | `ARRAY a[3]; SET a 5;` | `'a' is an array, use a[index]` |
| Bad size | `ARRAY a[0];` | `invalid size 0 for array 'a'` (sizes 1 to 10000) |

## Test

```sh
make test
```

This runs every program in `tests/` and checks its output and exit code:

| Folder | Contains |
|--------|----------|
| `tests/baseline/` | The four example programs from the course PDF (regression tests) |
| `tests/valid/` | Array feature tests: t01 to t04 so far |
| `tests/errors/` | Invalid-access tests that must fail with exit code 1: e01 to e03, each on read and write |

Each test is a `name.simple` program with a `name.expected` file holding its
exact expected output. Error tests may also have a `name.expected_err` file.

`tests/drafts/` holds the remaining array programs (t05 to t09) before they have expected
output. `make test` does not run them; check that they parse with:

```sh
make parse-check
```

## Language at a glance

| Statement | Example |
|-----------|---------|
| Assignment | `SET x 10;` |
| Print | `PRINT x + 1;` &nbsp; `PRINTNL "text";` (adds a newline) |
| Conditional | `IF x > 0 THEN PRINT "pos";` |
| If / else | `IFELSE x = 0 THEN PRINT x; PRINT 0 - x;` |
| Repeat N times | `REPEATN 3 PRINT "*";` |
| Repeat while | `REPEATIF x < 10 SET x x + 1;` |
| Block | `{ PRINT 1; PRINT 2; }` |
| Array declaration (all elements `0`) | `ARRAY a[5];` |
| Element assignment | `SET a[i + 1] 10;` |

Operators: `+ - * / %`, `< > =`, `AND OR NOT`. There is no unary minus, so
write `0 - 1` for `-1`. Array elements (`a[i]`) can be used anywhere an
expression is allowed.

Things the language does **not** have: parentheses (the lexer silently drops
`(` and `)`), comments, and digits or `_` in names (names are letters only).

## Repository layout

```
src/        Interpreter source: lexer.l, parser.y, expr.[ch], stmt.[ch], table.[ch]
tests/      Test programs and expected output
examples/   One program.txt per finished milestone
scripts/    run_tests.sh (used by `make test`), parse_check.sh (used by `make parse-check`)
docs/       Course PDFs and MODIFICATIONS.md (changes to the base code)
ROADMAP.md  Specification and schedule for the array extension
CHANGELOG.md  Record of every change to the repository
```

## Clean

```sh
make clean
```

## License

See [`LICENSE`](LICENSE).
