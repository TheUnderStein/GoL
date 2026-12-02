# GoL

Conway's Game of Life in a window, written in C with SDL3.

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
./gol <size> <density>
```

- `size`: side, in cells, of the random square placed in the middle of the
  grid at the start. If it's bigger than the grid, it's reduced to fit.
- `density`: percentage of the cells in that square that start alive
  (0 to 100).

For example, a 60×60 square with about 30% of its cells alive:

```sh
./gol 60 30
```

Without exactly 2 arguments, the program exits without doing anything.

## Controls

| Key            | Action                                                   |
|----------------|----------------------------------------------------------|
| `Space`        | play / pause (the game starts **paused**)                |
| `C`            | next colour: white, red, orange, yellow, green, cyan, blue, purple, pink |
| `Esc`          | quit (closing the window works too)                      |

## How it works

- **The grid** is as big as your screen: one cell is 10×10 pixels, so on a
  1710×1107 screen the grid is 171×110 cells. It never changes size.
- **The window** opens at 80% of the screen and can be resized or put in
  fullscreen. It always shows the centre of the grid: a smaller window
  crops the edges, but the cells off screen keep living, and they come
  back into view when you make the window bigger.
- **The rules** are Conway's: a live cell with 2 or 3 live neighbours
  survives, and a dead cell with exactly 3 becomes alive. Cells outside the
  grid count as dead (the edges don't wrap around).
- **Trails**: a cell that dies doesn't vanish at once. It fades out over the
  next 9 generations, drawn dimmer and dimmer. Fading cells count as dead
  for the rules.
- **Speed**: one generation every 100 ms (10 per second) while playing.

## Project layout

| Path            | Contents                                              |
|-----------------|-------------------------------------------------------|
| `main.c`        | argument parsing and the main loop                    |
| `src/life/`     | the grid (`grid.c`) and the rules (`rules.c`)         |
| `src/render/`   | SDL window setup and drawing                          |
| `src/input/`    | keyboard and window events                            |
| `src/gc/`       | arena allocator: every allocation is freed at once on exit |
| `include/`      | headers                                               |
