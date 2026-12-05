# GoLL-Paper

A living wallpaper of cellular automata, written in C with SDL3: Conway's
Game of Life and other Life-like rules, on a grid that wraps around at the
edges. You can pan, zoom, draw cells with the mouse and pick the rule.

The name mixes GoL (Game of Life), L (Lenia, planned) and wallpaper.

## Requirements

- `cc`, `make` and `git` (on macOS: `xcode-select --install`)
- `cmake`, to build SDL3 (on macOS: `brew install cmake`)

## Compile

```sh
make
```

The first `make` downloads SDL3 into `dependencies/` and builds it there,
which takes a few minutes. Later builds only recompile the game.

On macOS, `make` also gives the `gollpaper` file the `GoL.png` icon in Finder.

Other rules:

| Rule             | What it does                                     |
|------------------|--------------------------------------------------|
| `make clean`     | removes the object files (`obj/`)                |
| `make fclean`    | `clean` + removes the `gollpaper` binary         |
| `make re`        | `fclean` + `make`                                |
| `make distclean` | `fclean` + removes the SDL3 build (slow rebuild) |

## Run

```sh
./gollpaper [rule] <size> <density>
```

- `rule` (optional): the rule to play, written `B<digits>/S<digits>` (see
  [Rules](#rules)). Without it, the game plays Conway's Life, `B3/S23`.
- `size`: side, in cells, of the random square placed in the middle of the
  grid at the start. If it's bigger than the grid, it's reduced to fit.
- `density`: percentage of the cells in that square that start alive
  (0 to 100).

For example, a 60×60 square with about 30% of its cells alive, first with
Conway's rules, then with HighLife:

```sh
./gollpaper 60 30
./gollpaper B36/S23 60 30
```

With the wrong number of arguments, the program exits without opening a
window. With an invalid rule, it prints how to write one and exits.

The game starts **paused**: press `Space` to play.

Keep `GoL.png` in the same folder as `gollpaper`: the window and Dock icon are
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
| `G`                           | grid lines: black / dark grey              |
| `C`                           | next colour: white, red, orange, yellow, green, cyan, blue, purple, pink, rainbow |

`W` `A` `S` `D` are read by position on the keyboard, so on an AZERTY
keyboard they are `Z` `Q` `S` `D`.

## Rules

A rule says, for each number of live neighbours (0 to 8), whether a dead
cell is **b**orn and whether a live cell **s**urvives:

- `B` followed by the neighbour counts that bring a dead cell to life
- `/`
- `S` followed by the neighbour counts that keep a live cell alive

Every other cell is dead in the next generation. Conway's Life, `B3/S23`,
reads: a dead cell with 3 neighbours is born, a live cell with 2 or 3
survives. A list can be empty (`B2/S`: nothing survives), and `b`/`s` can be
lowercase.

```sh
./gollpaper B3678/S34678 300 50
```

### Some to start with

| Name               | Rule            | What to expect                                   |
|--------------------|-----------------|--------------------------------------------------|
| Conway's Life      | `B3/S23`        | the default                                      |
| HighLife           | `B36/S23`       | like Life, plus a small pattern that copies itself |
| Seeds              | `B2/S`          | every cell dies at once: constant explosions     |
| Day & Night        | `B3678/S34678`  | big blobs; alive and dead behave the same way    |
| Life Without Death | `B3/S012345678` | cells never die, so patterns grow like ink       |
| Replicator         | `B1357/S1357`   | every pattern turns into copies of itself        |
| Maze               | `B3/S12345`     | grows into a maze                                |

Use a large, dense square (for example `300 50`) for rules that need many
cells to get going, and a small one (`10 50`) for explosive ones like Seeds.

### More rules

| Name               | Rule                 |
|--------------------|----------------------|
| HighLife           | `B36/S23`            |
| Day & Night        | `B3678/S34678`       |
| Diamoeba           | `B35678/S5678`       |
| Seeds              | `B2/S`               |
| Replicator         | `B1357/S1357`        |
| Fredkin            | `B1357/S02468`       |
| 2x2                | `B36/S125`           |
| Morley (Move)      | `B368/S245`          |
| Maze               | `B3/S12345`          |
| Mazectric          | `B3/S1234`           |
| DryLife            | `B37/S23`            |
| DotLife            | `B3/S023`            |
| Flock              | `B3/S12`             |
| Amoeba             | `B357/S1358`         |
| HoneyLife          | `B38/S238`           |
| Pedestrian Life    | `B38/S23`            |
| LowDeath           | `B368/S238`          |
| LongLife           | `B345/S5`            |
| Stains             | `B3678/S235678`      |
| Coagulations       | `B378/S235678`       |
| Land Rush          | `B35/S234578`        |
| Cheerios           | `B35678/S34567`      |
| Geology            | `B3578/S24678`       |
| AntiLife           | `B0123478/S01234678` |
| Live Free or Die   | `B2/S0`              |
| Life Without Death | `B3/S012345678`      |
| Serviettes         | `B234/S`             |
| 34 Life            | `B34/S34`            |
| Walled Cities      | `B45678/S2345`       |
| Vote               | `B5678/S45678`       |
| Vote 4/5           | `B4678/S35678`       |

**Rules with `B0`**, like AntiLife, bring every empty cell to life: after one
generation the whole grid is lit. AntiLife then plays Conway's Life in
negative, with dark patterns on a lit background. A `B0` rule without `S8`
would go further and make the whole screen flash on and off every
generation, so avoid writing one if flashing lights bother you.

## How it works

- **The grid** has one cell for every 2×2 pixels of your screen (for
  example 855×553 cells on a 1710×1107 screen) and never changes size. The
  window is a camera onto it: zooming and panning move the view, not the
  cells.
- **Wrapping**: the grid has no edges. A glider leaving on the right comes
  back on the left, and cells on opposite edges count as neighbours. The
  view wraps the same way, so you can pan forever in any direction.
- **The rules** are Conway's (B3/S23) unless you pass another one: a live
  cell with 2 or 3 live neighbours survives, and a dead cell with exactly 3
  becomes alive. See [Rules](#rules).
- **Trails**: a cell that dies doesn't vanish at once. It starts at 40% of
  its brightness and fades out over 1.5 seconds. Fading cells count as dead
  for the rules. Cells you erase fade the same way.
- **Grid lines**: from a zoom of 5 pixels per cell, thin lines separate
  the cells. They start black; `G` switches them to dark grey and back.
- **Rainbow**: the colour flows across the grid over time. The gradient
  fits the grid exactly, so there's no visible seam where it wraps.
- **Speed**: while playing, at most one generation per frame (the window
  is synced to your screen's refresh rate).
- **Memory**: everything is allocated through an arena allocator and freed
  at once when the program exits.

## Project layout

| Path            | Contents                                              |
|-----------------|-------------------------------------------------------|
| `main.c`        | setup and the main loop                               |
| `src/parser/`   | command-line arguments and rule parsing               |
| `src/life/`     | the grid (`grid.c`) and the rules (`rules.c`)         |
| `src/render/`   | SDL window setup and drawing                          |
| `src/input/`    | keyboard and mouse events                             |
| `src/gc/`       | the arena allocator                                   |
| `include/`      | headers                                               |
| `GoL.png`       | the program's icon                                    |
