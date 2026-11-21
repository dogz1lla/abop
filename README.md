# Description
implementing some of the stuff from "Algorithmic Beauty of Plants" by Prusinkiewicz/Lindemayer.

## 00_koch_snowflake
Draws a Koch-style snowflake with [raylib](https://www.raylib.com/). Each side of a triangle is
recursively split, and a stem in its middle is replaced by a branch shaped like a regular polygon.
Branch count, polygon size and recursion depth are set by macros in `segment.h` and `main.c`.

### Run (macOS)
Needs a C compiler, raylib, and `pkg-config` (used by `run.sh` to find raylib's flags):

```sh
brew install raylib pkg-config
cd 00_koch_snowflake
./run.sh
```
