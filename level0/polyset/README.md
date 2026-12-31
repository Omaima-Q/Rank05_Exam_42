<div align="center">

# 🎒 polyset: bags and sets

**Teach two bags how to search, then build a set that refuses duplicates.**

`42 Exam Rank 05` · `Level 0` · `C++` · `Inheritance and polymorphism`

<img src="assets/set.svg" alt="A set wraps a bag and refuses the second 3" width="760">

</div>

## 📖 Contents

- [The idea](#-the-idea)
- [Part 1: the searchable bags](#-part-1-the-searchable-bags)
- [Why virtual inheritance?](#-why-virtual-inheritance)
- [Part 2: the set](#-part-2-the-set)
- [Try it](#-try-it)
- [Exam checklist](#-exam-checklist)

## 💡 The idea

| Word | Meaning | After inserting `5 3 8 3 1` |
|------|---------|------------------------------|
| **bag** | a collection that may hold duplicates | `5 3 8 3 1` |
| **set** | a collection with no duplicates | `5 3 8 1` |

The subject gives you `bag`, `array_bag`, `tree_bag` and `searchable_bag`. You write three classes:

1. `searchable_array_bag`
2. `searchable_tree_bag`
3. `set`

## 🔍 Part 1: the searchable bags

Each new class has **two parents**: one that stores the data, and one that promises a `has()` function. Arrows go from child to parent.

<img src="assets/inheritance.svg" alt="The inheritance diagram of the bags" width="760">

The storage already works, so the only new logic is `has()`:

<img src="assets/search.svg" alt="Searching for 1 in an array and in a tree" width="760">

**Array:** look at every element.

```cpp
for(int i = 0; i < this->size; i++)
{
    if(this->data[i] == value)
        return (true);
}
return(false);
```

**Tree:** smaller values are on the left and bigger ones on the right, so each step skips one side.

```cpp
if(node == NULL)
    return(false);
if(node->value == value)
    return(true);
else if(value < node->value)
    return(search(node->l, value));
else
    return(search(node->r, value));
```

The copy constructor and `operator=` only call the parent, which already makes a deep copy:

```cpp
searchable_array_bag::searchable_array_bag(const searchable_array_bag& source) : array_bag(source)
```

## 💎 Why virtual inheritance?

`array_bag` and `searchable_bag` both come from `bag`. Without `virtual`, a `searchable_array_bag` would contain **two** `bag` parts, and `insert()` from `array_bag` would not complete the one inside `searchable_bag`. The class would stay abstract.

```cpp
class array_bag      : virtual public bag
class searchable_bag : virtual public bag
```

With `virtual`, both share **one** `bag`. This is known as the diamond problem.

## 🧺 Part 2: the set

The set does not store numbers itself. It keeps a **reference** to a `searchable_bag` and checks before each insert:

```cpp
void set::insert (int value)
{
    if(!(this->has(value)))
        bag.insert(value);
}
```

```mermaid
flowchart LR
    A["set.insert(3)"] --> B{"bag.has(3)?"}
    B -- "no" --> C["bag.insert(3)"]
    B -- "yes" --> D["Do nothing"]
```

Because it uses the `searchable_bag` type, the same `set` works with an array **and** with a tree. That is polymorphism.

> [!NOTE]
> A reference must be bound when the object is created and cannot be changed later. That is why the default constructor, copy constructor and `operator=` of `set` are private and have no body.

> [!IMPORTANT]
> The set uses the original bag, not a copy. `set.clear()` also empties that bag.

## 🚀 Try it

```sh
clang++ -Wall -Wextra -Werror *.cpp -o polyset && ./polyset 5 3 8 3 1
```

On macOS, `c++` is already `clang++`. `g++` refuses the `(int[]){ 1, 2, 3, 4, }` line in the given `main`.

The start of the output:

```
create node: 5
create node: 3
create node: 8
create node: 3
duplicate value: delete node
create node: 1
1 3 5 8 
5 3 8 3 1 
```

The tree prints in sorted order and drops the second `3` by itself. The array keeps the insertion order and both `3`s.

## ✅ Exam checklist

- [ ] Both searchable classes inherit from their storage class **and** `searchable_bag`
- [ ] `has()` is `const`
- [ ] Copy constructor and `operator=` call the parent version
- [ ] `set::insert(int *, int)` also filters duplicates
- [ ] `get_bag()` returns a `const` reference
- [ ] The given `main.cpp` compiles without changes

📄 Full assignment: [subject.txt](subject.txt)
