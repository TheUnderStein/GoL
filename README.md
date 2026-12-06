# GoLL-Paper

A living wallpaper of cellular automata, written in C with SDL3: Conway's
Game of Life and other Life-like rules, on a grid that wraps around at the
edges. You can pan, zoom, draw cells with the mouse, copy and paste patterns,
pick the rule, and save and load patterns as RLE files.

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

### Copy and paste

| Input                    | Action                                                |
|--------------------------|-------------------------------------------------------|
| `Shift` + left drag      | select a rectangle of cells (yellow outline)          |
| Left click               | hide the selection (without drawing a cell)           |
| `Cmd`+`C` (`Ctrl`+`C`)   | copy the selection and hide it                        |
| `Cmd`+`V` (`Ctrl`+`V`)   | paste, with the top-left corner on the cell under the mouse |

The outline snaps to the cell borders, so it shows exactly the cells that
get copied. A selection can cross the grid's edge, and pasted patterns wrap
around it too. Pasting replaces the cells underneath, dead ones included.
Copy and paste work while playing too.

The selection is kept as a position on the screen: if you pan or zoom while
it's showing, it stays in place and the grid moves under it, and `Cmd`+`C`
copies whatever is under it at that moment.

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
keyboard they are `Z` `Q` `S` `D`. They don't move the view while `Ctrl` or
`Cmd` is held.

### Files

| Input                             | Action                                |
|-----------------------------------|---------------------------------------|
| `Cmd`+`S` (`Ctrl`+`S`)            | save the live cells to a new RLE file |
| Drop an `.rle` file on the window | load it (see below)                   |

## Saving and loading

Patterns are saved in the RLE format, the standard text format for Life
patterns, so files from GoLL-Paper open in other Life programs (like Golly)
and the other way round. Pattern collections such as the
[LifeWiki](https://conwaylife.com/wiki/) offer thousands of `.rle` files.

**Saving**: `Cmd`+`S` (`Ctrl`+`S` on Linux and Windows) writes the smallest
rectangle that holds every live cell, along with the current rule, to a new
file named after the date and time, like `2026-12-05_14-30-12.rle`. Files go
into the save folder:

| System  | Save folder                                                |
|---------|------------------------------------------------------------|
| macOS   | `~/Library/Application Support/TheUnderStein/GoLL-Paper/`  |
| Linux   | `~/.local/share/TheUnderStein/GoLL-Paper/`                 |
| Windows | `%APPDATA%\TheUnderStein\GoLL-Paper\`                      |

The terminal shows where the file went. An empty grid isn't saved.

**Loading**: drag an `.rle` file onto the window. The grid is cleared, the
pattern is placed in the middle and the game pauses, so press `Space` to
play. If the file has a rule (`rule = B36/S23` in its header), the game
switches to it; otherwise the current rule is kept. A file that isn't valid
RLE, or is bigger than the grid, is ignored and the grid stays as it was.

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
| `src/pattern/`  | patterns, and saving and loading them as RLE          |
| `src/render/`   | SDL window setup and drawing                          |
| `src/input/`    | keyboard and mouse events, shortcuts, copy and paste  |
| `src/gc/`       | the arena allocator                                   |
| `include/`      | headers                                               |
| `GoL.png`       | the program's icon                                    |
