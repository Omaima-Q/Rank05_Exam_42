<div align="center">

# 🎓 42 Exam Rank 05

**All five exercises explained with drawings, diagrams and examples.**

<img src="level1/BSQ/assets/solution.svg" alt="BSQ: the biggest square on the example map" width="560">
<img src="level1/Life/assets/glider.svg" alt="Life: an animated glider" width="230">

**Level 0:** [🧭 vect2](level0/vect2/README.md) · [🔢 bigint](level0/bigint/README.md) · [🎒 polyset](level0/polyset/README.md)

**Level 1:** [🟩 BSQ](level1/BSQ/README.md) · [🧬 Life](level1/Life/README.md)

</div>

## 🧭 The exam

```mermaid
flowchart LR
    E["Exam Rank 05"] --> L0["Level 0: C++"]
    E --> L1["Level 1: C"]
    L0 --> A["bigint"]
    L0 --> B["vect2"]
    L0 --> C["polyset"]
    L1 --> D["BSQ"]
    L1 --> F["Life"]
```

You get one exercise from each level. This page gives the main idea of each one, and every exercise has its own full guide.

---

## 📝 My exam experience

| Try | Level 0 question | Result |
|:---:|------------------|:------:|
| 1st | `vect2` | ❌ Not passed |
| 2nd | `vect2` | ✅ Passed |

I got `vect2` in Level 0 **both times**, and I passed it on my **second try**.

If you don't pass the first time, don't give up. Review the question well, because you may get the same one again. My [vect2 guide](level0/vect2/README.md) explains it step by step.

---

# Level 0: C++

## 🧭 vect2: a 2D vector

A class with two `int`s that supports `+`, `-`, `*`, `++`, `[]`, `==` and printing as `{x, y}`.

<img src="level0/vect2/assets/addition.svg" alt="Adding two vectors" width="740">

➡️ [Operators, reference or copy, and exam checklist](level0/vect2/README.md)

---

## 🔢 bigint: a number with no limit

The number is stored as text, so it can have any length. Addition works like on paper, with a carry.

<img src="level0/bigint/assets/addition.svg" alt="999 + 27 = 1026 with the carry shown" width="740">

➡️ [Addition, digit shift, comparison and exam checklist](level0/bigint/README.md)

---

## 🎒 polyset: bags and sets

Add a `has()` function to two bags, then wrap a bag in a `set` that refuses duplicates.

<img src="level0/polyset/assets/set.svg" alt="A set wraps a bag and refuses duplicates" width="760">

➡️ [Inheritance, searching, the set and exam checklist](level0/polyset/README.md)

---

# Level 1: C

## 🟩 BSQ: Biggest Square

**The question:** you get a map with empty cells and obstacles. Find the biggest square with no obstacle inside and fill it in. If there is a tie, choose the one closest to the top, then to the left.

**The idea:** for each cell, store the size of the biggest square that **ends** there (its bottom-right corner).

<img src="level1/BSQ/assets/rule.svg" alt="A cell is the minimum of its three neighbours plus one" width="700">

An obstacle is `0`, and an empty cell in the first row or column is `1`. The biggest number is the size of the answer:

<img src="level1/BSQ/assets/matrix.svg" alt="Map, size matrix and result" width="760">

**Example**

```console
$ cd level1/BSQ
$ cc -Wall -Wextra -Werror *.c -o bsq
$ printf '4.ox\n...o\n....\n....\no...\n' | ./bsq
xxxo
xxx.
xxx.
o...
```

➡️ [Map rules, flowchart, functions and exam checklist](level1/BSQ/README.md)

---

## 🧬 Life: Conway's Game of Life

**The question:** draw a board with pen commands, then let the cells live, die and be born for a number of iterations.

**1. Draw.** `w` `a` `s` `d` move the pen, and `x` puts it down or lifts it up.

<img src="level1/Life/assets/pen.svg" alt="The pen path for sdxddssaaww" width="740">

**2. Apply the rules.** Each cell counts its 8 neighbours.

<img src="level1/Life/assets/rules.svg" alt="Loneliness, survival, overcrowding and birth" width="800">

**3. Repeat.** All cells change at the same time, so each step is written into a new map.

<img src="level1/Life/assets/blinker.svg" alt="The blinker over two iterations" width="700">

**Example**

```console
$ cd level1/Life
$ cc -Wall -Wextra -Werror *.c -o life
$ echo 'dxss' | ./life 3 3 1 | cat -e
   $
OOO$
   $
```

➡️ [Neighbour counting, flowchart, functions and exam checklist](level1/Life/README.md)

---

## 📁 Repository

| Level | Exercise | Language | Files |
|:-----:|----------|:--------:|-------|
| 0 | bigint | C++ | [guide](level0/bigint/README.md) · [subject](level0/bigint/subject.txt) |
| 0 | vect2 | C++ | [guide](level0/vect2/README.md) · [subject](level0/vect2/subject.txt) |
| 0 | polyset | C++ | [guide](level0/polyset/README.md) · [subject](level0/polyset/subject.txt) |
| 1 | BSQ | C | [guide](level1/BSQ/README.md) · [subject](level1/BSQ/subject.txt) |
| 1 | Life | C | [guide](level1/Life/README.md) · [subject](level1/Life/subject.txt) |
