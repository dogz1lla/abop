# Description
implementing some of the stuff from "Algorithmic Beauty of Plants" by Prusinkiewicz/Lindemayer.

## 00_koch_snowflake
Draws a Koch-style snowflake with [raylib](https://www.raylib.com/). Each side of a triangle is
recursively split, and a stem in its middle is replaced by a branch shaped like a regular polygon.
Branch count, polygon size and recursion depth are set by macros in `segment.h` and `main.c`.

## 01_turtle_representation
Draws fractal curves from the turtle interpretation of L-systems (chapter 1 of the book) with
raylib. An initiator string (e.g. `F-F-F-F`) is rewritten `FRACTAL_ORDER` times: every symbol except
`+` and `-` is replaced by the right-hand side of its production rule. Then a turtle walks the
result: `F` (and any other letter, such as `G`) draws a line forward, `f` moves without drawing, and
`+` / `-` turn by `DELTA` degrees. The step length `D` is estimated from the order, so the figure
roughly fits the window.

The curve is picked with the macros at the top of `main.c`: the commented-out presets include the
quadratic Koch islands and the curves from figures 1.8 to 1.11 of the book. Uncomment one (and
comment out the active one) to switch.

### Production rules
Rules are given in `GENERATOR_STRING` as `key:value;` entries, one per symbol, for example
`F:F+G+;G:-F-G;` (the dragon-style curve of fig. 1.10 (a)). Keys are always a single character, every
entry must end with `;`, and a value may be empty (`f:;`). The string is parsed into a hash map by
`parse_generator_map`, and the rewriting looks up each symbol of the current string in it. A symbol
without a rule is an error.

### Source files
- `main.c`: presets, string rewriting and the turtle drawing.

Shared code lives in `common/` (also used by later chapters):
- `hash_map.c` / `hash_map.h`: a string-keyed hash map (separate chaining). It stores its own copies
  of keys and values; `free_hash_map` releases everything.
- `generator_parser.c` / `generator_parser.h`: `parse_generator_map`, which turns a generator string
  into a hash map of rules.
- `data_structures.h`: the shared types (`String`, `HashMap`, `TurtleState`).

### Tests
In `common/`, `test_hash_map.c` and `test_generator_parser.c` are assert-based unit tests. `run_tests.sh` builds
them with `-Wall -Wextra` and AddressSanitizer / UBSan, runs them, and exits non-zero on any failure:

```sh
cd common
./run_tests.sh
```

### Run (macOS)
Needs a C compiler, raylib, and `pkg-config` (used by `run.sh` to find raylib's flags):

```sh
brew install raylib pkg-config
cd 00_koch_snowflake   # or 01_turtle_representation
./run.sh
```
