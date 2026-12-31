<div align="center">

# 🟩 BSQ: Biggest Square

**Find the biggest empty square on a map, without touching any obstacle.**

`42 Exam Rank 05` · `Level 1` · `C` · `Dynamic programming`

<img src="assets/solution.svg" alt="The solved example map with a 7 by 7 square" width="720">

</div>

## 📖 Contents

- [The idea](#-the-idea)
- [The map file](#-the-map-file)
- [The algorithm](#-the-algorithm)
- [How the program runs](#-how-the-program-runs)
- [The code, function by function](#-the-code-function-by-function)
- [Try it](#-try-it)
- [Exam checklist](#-exam-checklist)

## 💡 The idea

You get a map made of **empty** cells and **obstacles**. Find the biggest square made only of empty cells and fill it in.

If several squares have the same size, choose the one closest to the **top**, then the one closest to the **left**.

## 🗺 The map file

The first line explains how to read the rest:

```
9 . o B
│ │ │ └── "full" character, used to draw the answer
│ │ └──── "obstacle" character
│ └────── "empty" character
└──────── number of lines in the map
```

A map is valid when:

| Rule | Invalid example |
|------|-----------------|
| The three characters are all present, printable and different | `3 . . x` |
| There is at least one line with at least one cell | `0 . o x` |
| Every line has the same length | `...` then `..` |
| Only the empty and obstacle characters appear | `..a.` |
| Every line ends with a line break | last line has no `\n` |

## 🧠 The algorithm

Testing every possible square is slow. Instead, ask one small question for each cell:

> **How big is the biggest square whose bottom-right corner is this cell?**

| Cell | Value |
|------|-------|
| Obstacle | `0` |
| Empty, in the first row or first column | `1` |
| Any other empty cell | `min(left, top-left, top) + 1` |

### Why the minimum?

<img src="assets/rule.svg" alt="A cell is the minimum of its three neighbours plus one" width="700">

### Full example

<img src="assets/matrix.svg" alt="Map, size matrix and result" width="760">

The biggest value is `3`, first found at row 2, column 2 (counting from 0). That is the **bottom-right** corner, so the top-left corner is:

```
y = 2 - 3 + 1 = 0
x = 2 - 3 + 1 = 0
```

There is another `3` in the last cell. It is ignored because the code compares with `>` and not `>=`, so the first square found (top, then left) is kept.

**Cost:** each cell is visited once, so the time is `O(height × width)`.

## 🔄 How the program runs

```mermaid
flowchart TD
    A["Start"] --> B{"Any arguments?"}
    B -- "no" --> C["Read from stdin"]
    B -- "yes" --> D["Open each file in turn"]
    C --> E["load_header"]
    D --> E
    E --> F{"Header valid?"}
    F -- "yes" --> G["load_map"]
    F -- "no" --> X["Print the error on stderr"]
    G --> H{"Map valid?"}
    H -- "no" --> X
    H -- "yes" --> I["find_bsq: fill the matrix"]
    I --> J["print_bsq: draw and print"]
    J --> K["Next map, or end"]
    X --> K
```

An invalid map does not stop the program. It moves on to the next file.

## 🔧 The code, function by function

| Function | Job |
|----------|-----|
| `load_header` | Reads the number of lines and the three characters, then checks them |
| `load_map` | Reads each line with `getline` and checks its length and characters |
| `min3` | Returns the smallest of three numbers |
| `find_bsq` | Fills the matrix and remembers the biggest square |
| `print_bsq` | Fills the square with the full character and prints the map |
| `free_map` | Frees every line, then the array |
| `bsq` | Runs all the steps for one map and prints the error if one fails |

The heart of the program:

```c
if (b->map[y][x] == b->o)
    m[y][x] = 0;
else if (y == 0 || x == 0)
    m[y][x] = 1;
else
    m[y][x] = min3(m[y][x - 1], m[y - 1][x - 1], m[y - 1][x]) + 1;
```

> [!TIP]
> The map array is created with `calloc`, so unread lines are `NULL`. If a line is invalid, `free_map` stops at the first `NULL` and never frees a garbage pointer.

## 🚀 Try it

```sh
cc -Wall -Wextra -Werror *.c -o bsq
./bsq map.txt
```

```
.....BBBBBBB...............
....oBBBBBBB...............
.....BBBBBBBo..............
.....BBBBBBB...............
....oBBBBBBB...............
.....BBBBBBB...o...........
.....BBBBBBB...............
......o..............o.....
..o.......o................
```

Other ways to run it:

```sh
./bsq < map.txt              # read from stdin
./bsq map.txt map.txt        # several maps
printf '4.ox\n...o\n....\n....\no...\n' | ./bsq
```

The last command prints the small example from above:

```
xxxo
xxx.
xxx.
o...
```

## ✅ Exam checklist

- [ ] Works with no argument, one file and several files
- [ ] Error goes to **stderr**, and the next map still runs
- [ ] Error text matches **your** subject: versions differ (`map error` or `Error: invalid map`)
- [ ] Rejects a missing final line break, uneven lines and duplicate characters
- [ ] Uses `>` so the top-left square wins a tie
- [ ] No memory leaks, even when the map is invalid

📄 Full assignment: [subject.txt](subject.txt)
