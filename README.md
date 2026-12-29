<p align="center">
  <img src="GoL.png" alt="GoLL-Paper icon" width="140">
</p>

<h1 align="center">GoLL-Paper</h1>

<p align="center">
  <em>A living wallpaper of cellular automata: Game of Life, Life-like rules and Lenia.</em>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/language-C-00599C?logo=c&logoColor=white" alt="C">
  <img src="https://img.shields.io/badge/SDL-3-1d4ed8" alt="SDL3">
  <img src="https://img.shields.io/badge/platform-macOS%20%7C%20Linux-555555" alt="macOS | Linux">
  <img src="https://img.shields.io/badge/style-42%20Norm-000000" alt="42 Norm">
</p>

<p align="center">
  <a href="#compile">Compile</a> ·
  <a href="#run">Run</a> ·
  <a href="#controls">Controls</a> ·
  <a href="#rules">Rules</a> ·
  <a href="#lenia">Lenia</a> ·
  <a href="#how-it-works">How it works</a>
</p>

---

A living wallpaper of cellular automata, written in C with SDL3: Conway's
Game of Life and other Life-like rules, on a grid that wraps around at the
edges. It also has a **Lenia** mode, a continuous cousin of Life where cells
hold smooth values instead of dead/alive, giving soft, organic shapes.

The name mixes **GoL** (Game of Life), **L** (Lenia) and wall**paper**.

<a id="features"></a>

## ✨ Features

- 🧬 **Any Life-like rule**: Conway's Life by default, or any `B/S` rule
  such as HighLife, Seeds or Day & Night ([31 listed](#rules)), given on the
  command line or typed in the [settings menu](#menu)
- ⚙️ **Settings menu**: change the mode, rule, speed, world and colour while
  the app runs
- 🌊 **Lenia mode**: smooth, continuous creatures and textures
- 🌍 **Endless world**: the grid wraps around at the edges, and so does the view
- 🔍 **Camera**: pan with the keys or the mouse, zoom with the wheel
- ✏️ **Drawing**: draw and erase cells with the mouse
- 📋 **Copy and paste**: select a rectangle with `Shift` + drag, then `Cmd`+`C` / `Cmd`+`V`
- 💾 **Save and load**: standard RLE files, compatible with other Life programs
- 🎨 **Colours**: any colour from a hue and saturation slider, or a flowing
  rainbow, with fading trails for dying cells

---

<a id="quick-start"></a>

## 🚀 Quick start

```sh
make
./gollpaper 60 30          # Conway's Life
./gollpaper B36/S23 60 30  # HighLife
./gollpaper lenia 60 50    # Lenia
```

Press <kbd>Space</kbd> to play.

---

<a id="requirements"></a>

## 📦 Requirements

- 🛠️ `cc`, `make` and `git` (on macOS: `xcode-select --install`)
- 🧱 `cmake`, to build SDL3 (on macOS: `brew install cmake`)

---

<a id="compile"></a>

## 🔨 Compile

```sh
make
```

> [!NOTE]
> The first `make` downloads SDL3 into `dependencies/` and builds it there,
> which takes a few minutes. Later builds only recompile the game.

On macOS, `make` also gives the `gollpaper` file the `GoL.png` icon in Finder.

Other rules:

| Rule             | What it does                                     |
|------------------|--------------------------------------------------|
| `make app`       | macOS: builds `GoLL-Paper.app` (see below)       |
| `make clean`     | removes the object files (`obj/`)                |
| `make fclean`    | `clean` + removes the `gollpaper` binary and the app |
| `make re`        | `fclean` + `make`                                |
| `make distclean` | `fclean` + removes the SDL3 build (slow rebuild) |

### 🍎 macOS app

Double-clicking the bare `gollpaper` file opens it inside Terminal, because
that's how Finder runs command-line programs. `make app` wraps it into
`GoLL-Paper.app`, which opens directly, with its icon in the Dock and the
settings menu ready. The app carries its own copy of SDL3, so it can be moved
to `/Applications` or copied to another Mac. It isn't notarized by Apple, so on
another Mac the first launch needs right-click → **Open**.

---

<a id="run"></a>

## ▶️ Run

```sh
./gollpaper [rule | lenia] [size density]
```

Every argument is optional. With none, `./gollpaper` (or a double-click on it)
opens with the [settings menu](#menu) over a Conway's Life world, and
<kbd>Enter</kbd> starts it.

- `rule`: the rule to play, written `B<digits>/S<digits>` (see
  [Rules](#rules)). Without it, the game plays Conway's Life, `B3/S23`.
  Write `lenia` instead of a rule to start in Lenia mode.
- `size`: side, in cells, of the random square placed in the middle of the
  grid at the start (default 200). If it's bigger than the grid, it's reduced
  to fit.
- `density`: percentage of the cells in that square that start alive
  (0 to 100, default 30).

For example, a 60×60 square with about 30% of its cells alive, first with
Conway's rules, then with HighLife:

```sh
./gollpaper 60 30
./gollpaper B36/S23 60 30
```

And a Lenia soup, 60×60 Lenia cells with about half of them seeded:

```sh
./gollpaper lenia 60 50
```

With too many arguments or an invalid rule, the program prints the usage line
and exits without opening a window.

> [!TIP]
> The game starts **paused**, so you can draw first. Press `Space` to play.

> [!NOTE]
> Keep `GoL.png` in the same folder as `gollpaper`: the window and Dock icon
> are loaded from there.

---

<a id="controls"></a>

## 🎮 Controls

### ⏯️ Simulation

| Key     | Action                                                        |
|---------|---------------------------------------------------------------|
| <kbd>Space</kbd> | play / pause                                                  |
| <kbd>N</kbd>     | while paused: advance one generation                          |
| <kbd>R</kbd>     | restart with a new random square (same size and density)      |
| <kbd>E</kbd>     | clear the whole world (Life grid or Lenia)                    |
| <kbd>+</kbd> / <kbd>-</kbd> | faster / slower, 10 % per press (100 % with <kbd>Shift</kbd>), from 10 % to 1000 % |
| <kbd>M</kbd> / <kbd>Tab</kbd> | open / close the [settings menu](#menu)          |
| <kbd>Esc</kbd>   | quit (closing the window works too); closes the menu if it's open |

<a id="menu"></a>

### ⚙️ Settings menu

<kbd>M</kbd> or <kbd>Tab</kbd> opens a panel over the world, which pauses while
it's open. <kbd>↑</kbd> <kbd>↓</kbd> pick a row, <kbd>←</kbd> <kbd>→</kbd>
change it by 1 step, 10 with <kbd>Shift</kbd>, 100 with <kbd>Cmd</kbd>
(or <kbd>Ctrl</kbd>), or straight to the minimum / maximum with
<kbd>Shift</kbd> + <kbd>Cmd</kbd>. <kbd>Enter</kbd>
applies the settings shown and starts the world.

- **Both modes:** Mode (Life or Lenia), Speed, Size, Density, and the colour:
  Hue (0 to 359°, with a swatch of the result), Saturation (0 % is white,
  100 % the pure hue) and Rainbow (on / off, also <kbd>C</kbd>).
- **Life:** Rule, Birth and Survive.
  - **Rule** picks one of 8 presets (Conway's Life, HighLife, Day & Night,
    Seeds, Replicator, Life without death, Morley, Diamoeba) and fills Birth
    and Survive with it.
  - **Birth** and **Survive** show the rule's numbers (`B36`, `S23`). On
    either row, type a digit from 0 to 8 to switch that number on or off, and
    <kbd>Backspace</kbd> to clear the row. The Rule row then shows the
    preset's name if your numbers match one, or **Custom**.
- **Lenia:** Radius, Mu, Sigma, dt and the height of up to 3 rings
  (see [Lenia](#lenia)); a ring at 0 is off.

Speed and the colour rows act at once, without <kbd>Enter</kbd>. The world
is only rebuilt when you change a setting that needs a new one (mode, size,
density, rule or the Lenia values); otherwise <kbd>Enter</kbd> just closes
the menu and the world keeps running.

### ✏️ Drawing

| Input                   | Action                                           |
|-------------------------|--------------------------------------------------|
| 🖱️ Left click / drag    | draw: every cell under the cursor becomes alive  |
| <kbd>T</kbd>                     | switch between draw mode and erase mode (erase kills the cells under the cursor) |

The game starts in draw mode. Moving the mouse very fast can skip cells.

In Life, drawing only works while paused. In Lenia it also works while
playing, and paints with a round brush (6 Lenia cells across the radius):
draw mode sprays random values, a small soup that new shapes can grow
from, and erase mode empties the disc.

### 📋 Copy and paste

| Input                    | Action                                                |
|--------------------------|-------------------------------------------------------|
| <kbd>Shift</kbd> + 🖱️ left drag | select a rectangle of cells (yellow outline)          |
| 🖱️ Left click            | hide the selection (without drawing a cell)           |
| <kbd>Cmd</kbd>+<kbd>C</kbd> (<kbd>Ctrl</kbd>+<kbd>C</kbd>)   | copy the selection and hide it                        |
| <kbd>Cmd</kbd>+<kbd>V</kbd> (<kbd>Ctrl</kbd>+<kbd>V</kbd>)   | paste, with the top-left corner on the cell under the mouse |

The outline snaps to the cell borders, so it shows exactly the cells that
get copied. A selection can cross the grid's edge, and pasted patterns wrap
around it too. Pasting replaces the cells underneath, dead ones included.
Copy and paste work while playing too, and in Lenia mode as well (values are
copied with 256 levels of precision, which can't be seen).

The selection is kept as a position on the screen: if you pan or zoom while
it's showing, it stays in place and the grid moves under it, and <kbd>Cmd</kbd>+<kbd>C</kbd>
copies whatever is under it at that moment.

### 🔍 View

| Input                         | Action                                     |
|-------------------------------|--------------------------------------------|
| <kbd>W</kbd> <kbd>A</kbd> <kbd>S</kbd> <kbd>D</kbd> or arrow keys | pan the view                               |
| 🖱️ Right click + drag         | drag the grid around                       |
| 🖱️ Mouse wheel                | zoom in / out (cells from 2 to 50 pixels)  |
| <kbd>F</kbd>                           | toggle fullscreen                          |
| <kbd>G</kbd>                           | grid lines: black / dark grey              |
| <kbd>C</kbd>                           | rainbow mode on / off (other colours: see the [settings menu](#menu)) |

<kbd>W</kbd> <kbd>A</kbd> <kbd>S</kbd> <kbd>D</kbd> are read by position on the keyboard, so on an AZERTY
keyboard they are <kbd>Z</kbd> <kbd>Q</kbd> <kbd>S</kbd> <kbd>D</kbd>. They don't move the view while <kbd>Ctrl</kbd> or
<kbd>Cmd</kbd> is held.

### 💾 Files

| Input                             | Action                                |
|-----------------------------------|---------------------------------------|
| <kbd>Cmd</kbd>+<kbd>S</kbd> (<kbd>Ctrl</kbd>+<kbd>S</kbd>)            | save the live cells to a new RLE file |
| 📂 Drop an `.rle` file on the window | load it (see below)                   |

> [!NOTE]
> Saving and loading only work in Life mode for now.

---

<a id="saving-and-loading"></a>

## 💾 Saving and loading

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

---

<a id="rules"></a>

## 📜 Rules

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

### 🌱 Some to start with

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

### 📚 More rules

<details>
<summary>Show all 31 rules</summary>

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

</details>

> [!WARNING]
> **Rules with `B0`**, like AntiLife, bring every empty cell to life: after
> one generation the whole grid is lit. AntiLife then plays Conway's Life in
> negative, with dark patterns on a lit background. A `B0` rule without `S8`
> would go further and make the whole screen **flash** on and off every
> generation, so avoid writing one if flashing lights bother you.

---

<a id="lenia"></a>

## 🌊 Lenia

[Lenia](https://en.wikipedia.org/wiki/Lenia), created by Bert Chan, is a
continuous version of Life:

- **Each cell holds a value** from 0 (empty) to 1 (full), shown as
  brightness.
- **Neighbours are weighted by a ring.** Instead of counting its 8
  neighbours, each cell takes a weighted average of the cells around it, up
  to a radius R. The weights form a soft ring: cells at mid-distance count
  most.
- **Growth:** that average goes through a bell-shaped function. Close to the
  ideal value μ, the cell grows; far from it, it shrinks. σ sets how
  tolerant it is. It plays the part of Life's "2 or 3 neighbours" rule.
- **Each step,** every value changes by a small amount (dt) in that
  direction and stays between 0 and 1.

Start it with `./gollpaper lenia <size> <density>`. The soup is `size` Lenia
cells wide, and each cell has a `density`% chance of starting with a random
value. Press `Space` to play and `R` for a new soup.

What's different from Life:

- **Cells are bigger:** one Lenia cell covers 4×4 pixels when zoomed out,
  and is drawn with smooth scaling, so zooming in shows soft gradients
  rather than blocks. There are no grid lines.
- **Colours:** the menu's colour sets the tint, and rainbow mode colours
  cells by value, from blue (low) to red (high), like a heat map.
- **Speed:** up to one step per frame.

### ⚙️ Settings

The settings are in `include/lenia.h` (recompile with `make` after changing
them):

| Setting       | Now       | Meaning                                              |
|---------------|-----------|------------------------------------------------------|
| `LENIA_SCALE` | `4`       | pixels per Lenia cell; smaller = bigger world        |
| `LENIA_R`     | `13`      | kernel radius in cells; creatures scale with it      |
| `LENIA_MU`    | `0.15f`   | ideal neighbourhood value (μ)                        |
| `LENIA_SIGMA` | `0.015f`  | growth tolerance (σ)                                 |
| `LENIA_DT`    | `0.1f`    | change per step; smaller = smoother and slower       |
| `LENIA_BETA`  | `{1.0f}`  | ring strengths, from the centre out; `{1.0f}` is one ring |
| `LENIA_MS`    | `16`      | minimum time between steps, in ms                    |
| `LENIA_BRUSH` | `6`       | brush radius, in Lenia cells                         |

> [!NOTE]
> The current values are those of **Orbium**, Lenia's best-known creature, a
> glider-like shape. These settings let it live, but random soups almost
> never form one: they usually either die out or grow into a moving striped
> texture. Placing Orbium itself will need loading Lenia patterns, which
> isn't there yet.

Things to try:

- **σ:** below about 0.013 soups die; above it they spread. Small changes
  matter.
- **More rings:** `{1.0f, 0.5f}` gives a field of dots and short dashes,
  `{0.5f, 1.0f, 0.25f}` rippling waves. Rings need a bigger R (16 to 20).
- **Bigger, slower shapes:** raise μ and σ together, keeping σ at about
  μ / 10.

### ⚡ Performance

<details>
<summary>How Lenia stays fast</summary>

Each step, every cell sums about 530 weighted neighbours (with R = 13). To
keep this fast, the world is first copied into a buffer with a border of R
cells taken from the opposite edges, so reading neighbours never needs
wrapping. Then the sums are computed one whole row at a time, which lets the
compiler process several cells per instruction. A step takes about 3 ms at
427×276 cells and about 12 ms at full Life resolution (`LENIA_SCALE` 2), on
one core.

</details>

---

<a id="how-it-works"></a>

## 🧠 How it works

```mermaid
flowchart LR
    A[Events<br/>keys, mouse, files] --> B[Update<br/>Life generation or Lenia step]
    B --> C[Draw<br/>texture through the camera]
    C --> A
```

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
- **Memory**: everything goes through an arena allocator
  ([`src/arena/`](src/arena/README.md)), grouped by lifetime: the worlds live
  until exit, each copy replaces the previous one, and the patterns used to
  save and load a file are freed as soon as it's done.

---

<a id="project-layout"></a>

## 🗂️ Project layout

| Path            | Contents                                              |
|-----------------|-------------------------------------------------------|
| `main.c`        | setup and the main loop                               |
| `src/parser/`   | command-line arguments and rule parsing               |
| `src/life/`     | the grid (`grid.c`) and the rules (`rules.c`)         |
| `src/lenia/`    | Lenia: kernel, world, step, brush, copy and drawing   |
| `src/pattern/`  | patterns, and saving and loading them as RLE          |
| `src/world/`    | rebuilding the world with new settings                |
| `src/menu/`     | the settings menu: rows, drawing, rules, applying     |
| `src/render/`   | SDL window setup and drawing                          |
| `src/input/`    | keyboard and mouse events, shortcuts, copy and paste  |
| `src/arena/`    | the arena allocator (see its own README)              |
| `include/`      | headers                                               |
| `GoL.png`       | the program's icon                                    |

---

<a id="credits"></a>

## 🙏 Credits

- **Game of Life** by John Horton Conway (1970).
- **Lenia** by Bert Wang-Chak Chan ([paper](https://arxiv.org/abs/1812.05433)).
- Built with [SDL3](https://libsdl.org).

---

<p align="center">
  Made by <a href="https://github.com/TheUnderStein">TheUnderStein</a>
</p>
