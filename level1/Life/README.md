<div align="center">

# 🧬 Life: Conway's Game of Life

**Draw a board with a pen, then watch the cells live, die and be born.**

`42 Exam Rank 05` · `Level 1` · `C` · `Simulation`

<img src="assets/glider.svg" alt="An animated glider crossing the board" width="300">

</div>

## 📖 Contents

- [The idea](#-the-idea)
- [Step 1: draw with the pen](#%EF%B8%8F-step-1-draw-with-the-pen)
- [Step 2: apply the rules](#-step-2-apply-the-rules)
- [How the program runs](#-how-the-program-runs)
- [The code, function by function](#-the-code-function-by-function)
- [Try it](#-try-it)
- [Exam checklist](#-exam-checklist)

## 💡 The idea

```sh
./life width height iterations
```

The program does three things:

1. Reads commands from stdin to **draw** the starting board.
2. Runs the Game of Life for the given number of **iterations**.
3. **Prints** the board: `O` is a living cell, a space is a dead cell.

## ✏️ Step 1: draw with the pen

The pen starts at the **top-left** corner and is **up**, so it does not draw yet.

| Key | Action |
|:---:|--------|
| `w` | move up |
| `a` | move left |
| `s` | move down |
| `d` | move right |
| `x` | put the pen down, or lift it up |

<img src="assets/pen.svg" alt="The pen path for sdxddssaaww" width="740">

- While the pen is down, every cell it touches becomes alive, including the cell where you press `x`.
- The pen cannot leave the board. A move past the edge is ignored.

## 🌱 Step 2: apply the rules

Each cell looks at its **8 neighbours** and counts the living ones.

<img src="assets/rules.svg" alt="Loneliness, survival, overcrowding and birth" width="800">

All four rules fit in one condition:

```c
if (alives == 3 || (alives == 2 && game->map[y][x] == 'O'))
    new_map[y][x] = 'O';
else
    new_map[y][x] = ' ';
```

### Counting the neighbours

<img src="assets/neighbours.svg" alt="The offsets of the eight neighbours" width="700">

### Example: the blinker

<img src="assets/blinker.svg" alt="The blinker over two iterations" width="700">

From iteration 0 to iteration 1:

- The **middle** cell has 2 living neighbours, so it survives.
- The **top** and **bottom** cells have only 1, so they die.
- The **left** and **right** cells have exactly 3, so they are born.

> [!IMPORTANT]
> All cells change **at the same time**. That is why `play_game` writes into a **new** map. Changing the old map directly would give wrong counts to the cells that come next.

## 🔄 How the program runs

```mermaid
flowchart TD
    A["Start"] --> B{"Exactly 3 arguments?"}
    B -- "no" --> Z["Return 1"]
    B -- "yes" --> C["init_game: create an empty board"]
    C --> D["file_map: read the commands and draw"]
    D --> E{"Iterations left?"}
    E -- "yes" --> F["play_game: build the next board"]
    F --> E
    E -- "no" --> G["print_map"]
    G --> H["free_map"]
```

## 🔧 The code, function by function

| Function | Job |
|----------|-----|
| `init_game` | Reads the arguments and creates a board full of spaces |
| `file_map` | Reads one character at a time, moves the pen and draws |
| `count_neighbors` | Counts the living cells around one cell |
| `play_game` | Builds the next board, frees the old one and replaces it |
| `print_map` | Prints the board with `putchar` |
| `free_map` | Frees every row, then the array |

## 🚀 Try it

```sh
cc -Wall -Wextra -Werror *.c -o life
```

`cat -e` shows a `$` at the end of each line, so you can see the spaces.

**A ring**

```console
$ echo 'sdxddssaaww' | ./life 5 5 0 | cat -e
     $
 OOO $
 O O $
 OOO $
     $
```

**The number 42**

```console
$ echo 'sdxssdswdxddddsxaadwxwdxwaa' | ./life 10 6 0 | cat -e
          $
 O   OOO  $
 O     O  $
 OOO  O   $
  O  OOO  $
          $
```

**The blinker after one iteration**

```console
$ echo 'dxss' | ./life 3 3 1 | cat -e
   $
OOO$
   $
```

**The glider from the top of this page**, after 4 iterations it has the same shape, one cell further down and right:

```console
$ echo 'dxxdsxxaasxdd' | ./life 8 8 4 | cat -e
        $
  O     $
   O    $
 OOO    $
        $
        $
        $
        $
```

## ✅ Exam checklist

- [ ] The cell is drawn as soon as `x` puts the pen down
- [ ] The pen never leaves the board
- [ ] Cells outside the board count as dead
- [ ] The next board is a separate map
- [ ] `iterations = 0` prints the drawing unchanged
- [ ] Only the allowed functions are used
- [ ] No memory leaks

📄 Full assignment: [subject.txt](subject.txt)
