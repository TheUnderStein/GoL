# GoL

Conway's Game of Life, drawn in the terminal.

## Requirements

- `cc`, `make` and `git` (on macOS: `xcode-select --install`)
- `cmake`, to build SDL3 (on macOS: `brew install cmake`)

## Compile

```sh
make
```

The first `make` downloads SDL3 into `dependencies/` and builds it there,
which takes a few minutes. Later builds only recompile the game.

Other rules:

| Rule             | What it does                                     |
|------------------|--------------------------------------------------|
| `make clean`     | removes the object files (`obj/`)                |
| `make fclean`    | `clean` + removes the `gol` binary               |
| `make re`        | `fclean` + `make`                                |
| `make distclean` | `fclean` + removes the SDL3 build (slow rebuild) |

## Run

```sh
./gol <width> <height>
```

For example:

```sh
./gol 40 20
```

- The grid starts with about 30% of the cells alive, chosen at random.
- It advances 10 generations per second, forever. Press `Ctrl+C` to quit.
- Live cells are blue, dead cells are white.
- The grid is centred in the terminal. Each cell is 2 characters wide, so
  a grid wider than half your terminal's width, or taller than its height,
  won't fit.
- Without exactly 2 arguments, the program exits without doing anything.
  If the width or height isn't a positive number, it exits with status 1.
