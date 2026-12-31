<div align="center">

# 🧭 vect2: a 2D vector

**A small class with two `int`s and a lot of operators.**

`42 Exam Rank 05` · `Level 0` · `C++` · `Operator overloading`

<img src="assets/addition.svg" alt="Adding the vectors (1, 2) and (3, 1)" width="740">

</div>

## 📖 Contents

- [The idea](#-the-idea)
- [The operators](#-the-operators)
- [Reference or copy?](#-reference-or-copy)
- [Three details that matter](#-three-details-that-matter)
- [Try it](#-try-it)
- [Exam checklist](#-exam-checklist)

## 💡 The idea

A `vect2` holds two numbers, `x` and `y`. The goal is to use it like a normal number:

```cpp
vect2 a(1, 2);
vect2 b(3, 1);

std::cout << a + b << std::endl;   // {4, 3}
```

## 🧮 The operators

| Operator | Example with `v = {1, 2}` | Result |
|----------|---------------------------|--------|
| `+` `-` | `v + vect2(3, 1)` | `{4, 3}` |
| `*` by a number | `v * 2` or `2 * v` | `{2, 4}` |
| unary `-` | `-v` | `{-1, -2}` |
| `+=` `-=` `*=` | `v *= 3` | `v` becomes `{3, 6}` |
| `++` `--` | `++v` | `v` becomes `{2, 3}` |
| `[]` | `v[0]`, `v[1]` | `1`, `2` |
| `==` `!=` | `v == vect2(1, 2)` | `true` |
| `<<` | `std::cout << v` | prints `{1, 2}` |

<img src="assets/scale.svg" alt="A vector multiplied by 2 and negated" width="740">

## 🔁 Reference or copy?

```mermaid
flowchart TD
    A["Does the operator change this object?"] -- "yes" --> B{"Is it postfix v++ or v--?"}
    A -- "no: + - * unary -" --> C["Return a new vect2, mark it const"]
    B -- "no: += -= *= ++v --v" --> D["Change it, return *this as vect2&"]
    B -- "yes" --> E["Return the old copy as vect2"]
```

<img src="assets/increment.svg" alt="Prefix returns the new value, postfix returns the old one" width="740">

```cpp
vect2& vect2::operator++()      // ++v
{
    this->x++;
    this->y++;
    return(*this);
}

vect2 vect2::operator++(int)    // v++
{
    vect2 temp = *this;         // keep the old value
    this->x++;
    this->y++;
    return(temp);
}
```

The `int` parameter is never used. It only tells the compiler which version is the postfix one.

## 🔍 Three details that matter

**1. Two versions of `[]`**

```cpp
int  operator[](int index) const;   // read from a const vect2
int& operator[](int index);         // allows v[1] = 12
```

**2. `2 * v` cannot be a member function**

The left side is an `int`, not a `vect2`, so this operator lives outside the class and reuses the member version:

```cpp
vect2 operator*(int num, const vect2& obj)
{
    return(obj * num);
}
```

**3. Assignments run from right to left**

```cpp
v2 += v2 += v3;     // first v2 += v3, then v2 += v2
```

With `v2 = {9, 18}` and `v3 = {1, 2}`: first `{10, 20}`, then `{20, 40}`.

## 🚀 Try it

```sh
c++ -Wall -Wextra -Werror *.cpp -o vect2 && ./vect2
```

Part of the output:

```
v2: {20, 40}
-v2: {-20, -40}
v1[1]: -168
v1[1]: 12
v1 == v3: 0
v1 != v3: 1
```

## ✅ Exam checklist

- [ ] Default constructor gives `{0, 0}`
- [ ] Orthodox Canonical Form is complete
- [ ] Functions that do not change the object are `const`
- [ ] Both `[]` versions exist
- [ ] Both `v * 2` and `2 * v` work
- [ ] Postfix returns a **copy**, never a reference
- [ ] Output is exactly `{x, y}`, with a space after the comma

📄 Full assignment: [subject.txt](subject.txt)
