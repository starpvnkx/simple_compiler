# Changelog

All notable changes to this repository are recorded here.
The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).
Newest entries go at the top. Each entry lists what changed and where.

## [Unreleased]

### 2026-11-29: M2 Runtime core and M3 Indices & errors completed

M3 builds on the array storage from M2, so both milestones are done together.

#### Added
- `src/table.h`, `src/table.c`: `struct symbol` gets `is_array`, `size` and
  `values`. New `declare_array` (storage from `calloc`, so every element starts
  at `0`), `get_array_element` and `set_array_element`. `MAX_ARRAY_SIZE` is 10000.
- `src/table.c`: `check_array_access`, one helper shared by reads and writes,
  for E1 (undeclared, or a scalar used with an index), E2 (negative index) and
  E3 (index >= size), so both report identical messages.
- `src/table.c`: E4 (redeclaration, including a declaration inside a loop on
  its second pass), E5 (`ARRAY x[...]` when `x` is a scalar; `SET x ...` or
  `x` in an expression when `x` is an array), E6 (size outside 1 to 10000).
  E7 (table full) now goes through the new `add_symbol` helper, which also
  starts the new array fields at zero.
- `src/table.c`: `runtime_error(fmt, ...)`, the single function every runtime
  error goes through (ROADMAP §4.7). It flushes stdout first, so output printed
  before an error always comes before the message, even when stdout is a pipe.
- `tests/valid/t01` to `t04` with `.expected` (moved from `tests/drafts/`).
  t04's last check now stores `a[i] * a[0]` (66) instead of `a[i] + a[j]` (55,
  which equalled the old value and so proved nothing).
- `tests/errors/e01_undeclared` (read), `e01b_undeclared_write`,
  `e02_negative_index` (read, variable index), `e02b_negative_index_write`
  (arithmetic index), `e03_out_of_range` (write, index == size),
  `e03b_out_of_range_read`, each with `.expected` and `.expected_err`.
- `examples/m0` to `m3`: one `program.txt` per finished milestone; run
  `../../simple` inside the folder.

#### Changed
- `src/expr.c`: `EXPR_ARRAY_ACCESS` calls `get_array_element` (replaces the M1
  stub). `EXPR_VNAME` rejects arrays. Division and modulo errors use
  `runtime_error`.
- `src/stmt.c`: `STMT_ARRAY_DECL` calls `declare_array`; `STMT_ARRAY_SET`
  evaluates the index, then the value, then calls `set_array_element`
  (replaces the M1 stub).
- `src/table.c`: `set_symbol` rejects arrays (E5) and uses `add_symbol`.
  `print_table` also prints arrays.
- `tests/valid/.gitkeep`, `tests/errors/.gitkeep`: removed, the folders now have tests.
- `README.md`: status, array error table, `examples/`, test folder contents.
- `ROADMAP.md`: ticked the M2 and M3 tasks.

#### Verified
- `make` from clean: no warnings, 0 grammar conflicts.
- `make test`: 14/14 pass (4 baseline, 4 valid, 6 errors).
- `make parse-check`: the 5 remaining drafts (t05 to t09) parse; run by hand
  they print the expected results (squares, sum 72 / max 27 / min 1, sorted
  `3 7 7 15 19 42 88`, etc.).
- By hand: E4 (also inside `REPEATN 2`), all three E5 forms, E6 for `0` and
  `10001`, E7 with 31 arrays, a size-1 array, `a[9999]` in a size-10000 array,
  a relational index `a[3 > 1]`, and a nested write `SET a[a[0] - 1] a[a[0]];`.
  Tests for E4 to E7 are planned for M4 (e05 to e07).

#### Known issues
- `src/lexer.l`: `NUMBER` uses `atoi`, so a size such as `ARRAY a[99999999999];`
  overflows before the size check sees it. Planned for M6 (very large sizes).

### 2026-11-29: M1 Front end completed

#### Added
- `src/lexer.l`: tokens `ARRAY`, `LBRACKET` (`[`) and `RBRACKET` (`]`). The
  `ARRAY` rule sits above the `VNAME` rule so it is lexed as a keyword.
  `ARRAY` is uppercase only, like the other statement keywords, so `array` is
  still a valid variable name.
- `src/expr.h`, `src/expr.c`: expression kind `EXPR_ARRAY_ACCESS`
  (`vname` = array name, `left` = index) and constructor
  `expr_create_array_access(name, index)`.
- `src/stmt.h`: statement kinds `STMT_ARRAY_DECL` (`var` = name node,
  `val` = size node) and `STMT_ARRAY_SET` (`var` = access node, `val` = value).
- `src/parser.y`: tokens `ARRAY LBRACKET RBRACKET` and three rules:
  `ARRAY VNAME [ NUMBER ] ;`, `SET VNAME [ EXPR ] EXPR ;` and
  `EXPR: VNAME [ EXPR ]`.
- `tests/drafts/t01` to `t09`: draft array programs (the ROADMAP §8.1 plan),
  without expected output yet. Not run by `make test`.
- `scripts/parse_check.sh` and `make parse-check`: check that programs parse
  (no `error: ...` from the parser); runtime behavior is ignored.

#### Changed
- `src/expr.c`: temporary stub, `EXPR_ARRAY_ACCESS` evaluates to `0`.
- `src/stmt.c`: temporary stub, `STMT_ARRAY_DECL` and `STMT_ARRAY_SET` do nothing.
  Both stubs are replaced in M2.
- `Makefile`: Bison runs with `-Werror=conflicts-sr -Werror=conflicts-rr`, so
  any grammar conflict now fails the build (ROADMAP §3.2 acceptance criterion).
- `README.md`: M1 status, array syntax in the language table, `make parse-check`,
  and a note on what SIMPLE lacks (parentheses, comments, digits in names).
- `ROADMAP.md`: ticked the M1 tasks.

#### Verified
- `make` from clean: no warnings, Bison reports 0 shift/reduce and 0
  reduce/reduce conflicts.
- `make parse-check`: 9/9 drafts parse. A malformed program (`SET a 1 2;`
  after `ARRAY a[3];`) still gives `error: syntax error` and exit code 1.
- `make test`: 4/4 baseline tests still pass.
- M0: re-checked its Definition of Done (all tasks were already ticked):
  clean build with no warnings and 4/4 baseline tests.

#### Known issues
- SIMPLE has no comment syntax, but ROADMAP §5 and §8.2 plan an `e00` program
  with comments that list the bad accesses. Either add comments to the lexer
  or put that explanation in `docs/` instead (decide in M4).

### 2026-11-25: README

#### Added
- `README.md`: what the repository is, requirements, build/run/test commands,
  a runnable example, a SIMPLE language quick reference, and the folder layout.

#### Known issues
- `src/lexer.l`: the `STRING` rule `["][[:print:]]*["]` is greedy, so two
  strings on the same line (e.g. `PRINT "a"; PRINT "b";`) lex as one string
  `a"; PRINT "b`. Not fixed yet.

### 2026-11-25: M0 Baseline completed

#### Added
- `Makefile` with `all`, `test`, `run FILE=...` and `clean` targets. Generated
  files (`parser.tab.[ch]`, `lex.yy.c`, `*.o`) go to `build/`; the binary is `./simple`.
- `scripts/run_tests.sh`: runs every `tests/<suite>/*.simple`, compares stdout
  with `.expected`, stderr with `.expected_err` (when present), and checks the
  exit code (`0` for `baseline/` and `valid/`, `1` for `errors/`). Prints
  PASS/FAIL per test with a diff on failure, plus a summary; exits non-zero if any test fails.
- `tests/baseline/b01_ifelse`, `b02_divisors`, `b03_triangle`, `b04_factorial`:
  the four PDF example programs with expected output (regression tests).
- Empty `tests/valid/` and `tests/errors/` folders (kept with `.gitkeep`).
- `docs/MODIFICATIONS.md` with the "Pre-existing fixes" section (P1 to P17).
- `CHANGELOG.md` (this file).

#### Changed
- `src/expr.c`, `src/table.c`: runtime error messages now go to stderr, end
  with a newline, and use the `Runtime error: ...` format
  (`division by zero`, `unknown variable 'NAME'`, `too many variables (max 30)`).
- `src/parser.y`: `yyerror` writes to stderr; `main` closes the input file and
  exits with code 1 on a syntax error.
- `src/parser.y`: `%empty` for the empty `LS` rule and `%precedence NOT`
  (removes the Bison warnings, same grammar behavior).
- `src/lexer.l`: `%option nounput noinput` (removes the gcc unused-function warnings).
- `.gitignore`: ignores `build/`, the `simple` binary and Flex/Bison output.
- `ROADMAP.md`: ticked the M0 tasks.

#### Verified
- `make` from clean builds with no warnings (gcc `-std=c11 -Wall -Wextra`, `bison -Wall`).
- `make test`: 4/4 baseline tests pass.

### 2026-11-24: Base interpreter imported (commit `fbe35c7`)
- Added the base SIMPLE interpreter from the course PDF in `src/`, with the
  fixes P1 to P10 and P12 from `docs/MODIFICATIONS.md` already applied.
