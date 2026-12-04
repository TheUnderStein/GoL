# GoL

Conway's Game of Life in a window, written in C with SDL3. The grid wraps
around at the edges, and you can pan, zoom and draw cells with the mouse.

## Requirements

- `cc`, `make` and `git` (on macOS: `xcode-select --install`)
- `cmake`, to build SDL3 (on macOS: `brew install cmake`)

## Compile

```sh
make
```

The first `make` downloads SDL3 into `dependencies/` and builds it there,
which takes a few minutes. Later builds only recompile the game.

On macOS, `make` also gives the `gol` file the `GoL.png` icon in Finder.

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

The game starts **paused**: press `Space` to play.

Keep `GoL.png` in the same folder as `gol`: the window and Dock icon are
loaded from there.

## Controls

### Simulation

| Key     | Action                                                        |
|---------|---------------------------------------------------------------|
| `Space` | play / pause                                                  |
| `N`     | while paused: advance one generation                          |
| `R`     | restart with a new random square (same size and density)      |
| `E`     | clear the whole grid                                          |
| `Esc`   | quit (closing the window works too)                           |

### Drawing (only while paused)

| Input                   | Action                                           |
|-------------------------|--------------------------------------------------|
| Left click / left drag  | draw: every cell under the cursor becomes alive  |
| `T`                     | switch between draw mode and erase mode (erase kills the cells under the cursor) |

The game starts in draw mode. Moving the mouse very fast can skip cells.

### View

| Input                         | Action                                     |
|-------------------------------|--------------------------------------------|
| `W` `A` `S` `D` or arrow keys | pan the view                               |
| Right click + drag            | drag the grid around                       |
| Mouse wheel                   | zoom in / out (cells from 2 to 50 pixels)  |
| `F`                           | toggle fullscreen                          |
| `G`                           | grid lines: dark grey / black              |
| `C`                           | next colour: white, red, orange, yellow, green, cyan, blue, purple, pink, rainbow |

`W` `A` `S` `D` are read by position on the keyboard, so on an AZERTY
keyboard they are `Z` `Q` `S` `D`.

## How it works

- **The grid** has one cell for every 2×2 pixels of your screen (for
  example 855×553 cells on a 1710×1107 screen) and never changes size. The
  window is a camera onto it: zooming and panning move the view, not the
  cells.
- **Wrapping**: the grid has no edges. A glider leaving on the right comes
  back on the left, and cells on opposite edges count as neighbours. The
  view wraps the same way, so you can pan forever in any direction.
- **The rules** are Conway's (B3/S23): a live cell with 2 or 3 live
  neighbours survives, and a dead cell with exactly 3 becomes alive.
- **Trails**: a cell that dies doesn't vanish at once. It starts at 40% of
  its brightness and fades out over 1.5 seconds. Fading cells count as dead
  for the rules. Cells you erase fade the same way.
- **Grid lines**: from a zoom of 5 pixels per cell, thin lines separate
  the cells. They start dark grey; `G` switches them to black and back.
- **Rainbow**: the colour flows across the grid over time. The gradient
  fits the grid exactly, so there's no visible seam where it wraps.
- **Speed**: while playing, at most one generation per frame (the window
  is synced to your screen's refresh rate).
- **Memory**: everything is allocated through an arena allocator and freed
  at once when the program exits.

## Project layout

| Path            | Contents                                              |
|-----------------|-------------------------------------------------------|
| `main.c`        | argument parsing and the main loop                    |
| `src/life/`     | the grid (`grid.c`) and the rules (`rules.c`)         |
| `src/render/`   | SDL window setup and drawing                          |
| `src/input/`    | keyboard and mouse events                             |
| `src/gc/`       | the arena allocator                                   |
| `include/`      | headers                                               |
| `GoL.png`       | the program's icon                                    |
