<div align="center">

# 🔢 bigint: a number with no limit

**Store an unsigned integer of any size, and calculate with it.**

`42 Exam Rank 05` · `Level 0` · `C++` · `Strings and operators`

<img src="assets/addition.svg" alt="999 + 27 = 1026 with the carry shown" width="740">

</div>

## 📖 Contents

- [The idea](#-the-idea)
- [Addition](#-addition)
- [Digit shift](#%EF%B8%8F-digit-shift)
- [Comparison](#%EF%B8%8F-comparison)
- [The code, function by function](#-the-code-function-by-function)
- [Try it](#-try-it)
- [Exam checklist](#-exam-checklist)

## 💡 The idea

An `unsigned int` has a maximum value. A **string** does not, so the number is stored as text, one character per digit:

```cpp
std::string _value;     // 1337 is stored as "1337"
```

A character becomes a digit with `'7' - '0'`, and a digit becomes a character with `7 + '0'`.

## ➕ Addition

It works like addition on paper: start from the last digit and carry the extra to the left.

```mermaid
flowchart TD
    A["Start at the last digit of both numbers"] --> B{"Digits or carry left?"}
    B -- "yes" --> C["sum = digit a + digit b + carry"]
    C --> D["Put sum % 10 at the front of the result"]
    D --> E["carry = sum / 10, move left"]
    E --> B
    B -- "no" --> F["Return the result"]
```

```cpp
while(i >= 0 || j >= 0 || carry)
{
    int sum = carry;
    if(i >= 0)
        sum += _value[i--] - '0';
    if(j >= 0)
        sum += other._value[j--] - '0';
    result._value.insert(result._value.begin(), (sum % 10) + '0');
    carry = sum/10;
}
```

> [!TIP]
> Keep `carry` in the loop condition. Without it, `999 + 27` would give `026` instead of `1026`.

## ↔️ Digit shift

Like a bit shift, but in base 10.

<img src="assets/shift.svg" alt="42 shifted left by 3 and 1337 shifted right by 2" width="740">

Two special cases:

- `0 << 5` must stay `0`, not `000000`.
- Shifting right by all the digits or more gives `0`, not an empty string.

## ⚖️ Comparison

Comparing the text alone is wrong: as strings, `"9"` is bigger than `"42"`. So compare the **length** first.

<img src="assets/compare.svg" alt="Compare the length first, then digit by digit" width="740">

```cpp
if(_value.size() != other._value.size())
    return _value.size() > other._value.size();
return _value > other._value;
```

This works because the numbers never have leading zeros.

## 🔧 The code, function by function

| Function | Job |
|----------|-----|
| `bigint(unsigned int)` | Turns the number into text with a `stringstream` |
| `operator+` | Adds digit by digit with a carry |
| `operator+=`, `++` | Reuse `operator+` |
| `operator<<`, `>>` | Add zeros to the end, or remove digits |
| `operator<<=`, `>>=` | Reuse the shifts and change the object |
| `to_unsigned` | Turns the text back into a number, for shifts by a `bigint` |
| `==` `!=` `<` `<=` `>` `>=` | Compare by length, then by digits |
| `operator<<` with `std::ostream` | Prints the number |

> [!NOTE]
> `<<` has two meanings here. `b << 10` shifts the digits, and `std::cout << b` prints. The compiler chooses by looking at the left side.

## 🚀 Try it

```sh
c++ -Wall -Wextra -Werror *.cpp -o bigint && ./bigint
```

Part of the output:

```
a + b = 63
(b << 10) + 42 = 230000000042
(d <<= 4) = 13370000, d: 13370000
(d >>= 2) = 133700, d: 133700
(d < a) = 0
(d != a) = 1
```

`230000000042` is already bigger than the maximum of a 32-bit `unsigned int` (`4294967295`).

## ✅ Exam checklist

- [ ] The default value is `0`
- [ ] The last carry is not lost
- [ ] No leading zeros in the output
- [ ] `0 << n` is `0`, and a big `>>` gives `0`
- [ ] Shifts accept a `bigint` too: `d >>= (const bigint)2`
- [ ] `+`, shifts and comparisons are `const`
- [ ] Postfix `++` returns the old value

📄 Full assignment: [subject.txt](subject.txt)
