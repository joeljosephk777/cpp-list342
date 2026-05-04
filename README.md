# Program 3 — List342

A generic template class implementing a sorted singly-linked list that rejects duplicates, with support for merging, searching, and full operator overloading.

## Features

- Template class — works with any type that implements comparison operators and `<<`/`>>`
- Always maintains sorted order on insert
- Rejects duplicate entries
- Merge two lists (combines and de-duplicates)
- Build list from a file
- Tested with a `Child` class (first name, last name, age)

## Files

| File | Description |
|---|---|
| `list342.h` | Template `List342<T>` class (header-only implementation) |
| `child.h` | `Child` class declaration |
| `child.cpp` | `Child` class implementation |
| `program3_description.cpp` | Main driver — demonstrates all operations |
| `program3_output.txt` | Expected output |

## Compile & Run

```bash
g++ -std=c++17 -Wall -o program3 program3_description.cpp child.cpp
./program3
```

## Key Operations

| Method | Description |
|---|---|
| `Insert(T*)` | Inserts in sorted order, rejects duplicates |
| `Remove(T, T&)` | Removes element and returns it by reference |
| `Peek(T, T&)` | Finds element without removing |
| `Merge(List342&)` | Merges another list in, empties the source |
| `BuildList(filename)` | Loads data from file |
| `operator+` / `+=` | Concatenates/merges two lists |
| `operator==` / `!=` | Compares two lists |
| `operator<<` | Prints list contents |

## Concepts Covered

- Generic templates
- Linked list implementation
- Operator overloading
- Dynamic memory management
- File I/O
