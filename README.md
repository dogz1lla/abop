# Description
implementing some of the stuff from "Algorithmic Beauty of Plants" by Prusinkiewicz/Lindemayer.

## 00_koch_snowflake
Draws a Koch-style snowflake with [raylib](https://www.raylib.com/). Each side of a triangle is
recursively split, and a stem in its middle is replaced by a branch shaped like a regular polygon.
Branch count, polygon size and recursion depth are set by macros in `segment.h` and `main.c`.

## 01_turtle_representation
Draws fractal curves from the turtle interpretation of L-systems (chapter 1 of the book) with
raylib. An initiator string (e.g. `F-F-F-F`) is rewritten `FRACTAL_ORDER` times by replacing every
`F` with a generator string, then a turtle walks the result: `F` draws a line forward, `f` moves
without drawing, and `+` / `-` turn by `DELTA` degrees. The step length `D` is estimated from the
order, so the figure roughly fits the window.

The curve is picked with the macros at the top of `main.c`: the commented-out presets include the
quadratic Koch islands and the figure 1.9 curves from the book. Uncomment one (and comment out the
active one) to switch.

### Run (macOS)
Needs a C compiler, raylib, and `pkg-config` (used by `run.sh` to find raylib's flags):

```sh
brew install raylib pkg-config
cd 00_koch_snowflake   # or 01_turtle_representation
./run.sh
```
