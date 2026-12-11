# Treap – item price database with range sums

A C++ implementation of a **treap** (randomized binary search tree) that stores items by ID and answers range-sum queries on their prices.

Created as a university project at Gdańsk University of Technology.

## Operations

| Command | Description |
|---|---|
| `A id price` | Add an item. If the ID already exists, its price is replaced. |
| `D id` | Delete the item with the given ID (if it exists). |
| `S a b` | Print the sum of prices of all items with IDs in `[a, b]`. |
| `C` | Print the number of items currently stored. |

All operations run in **O(log n)** expected time.

## How it works

- Nodes are ordered by ID (binary search tree) and by a random priority (heap), which keeps the tree balanced on average.
- Everything is built on two operations: **split** (cut the tree by an ID) and **merge** (join two trees).
- Each node keeps the size and the price sum of its subtree, so a range sum is just: split out the range, read the sum at its root, merge back.
- Nodes are stored in arrays and referenced by index; index `0` is the empty node.
- Priorities come from `std::mt19937`.

## Build and run

```bash
g++ -std=c++17 -O2 treap.cpp -o treap
./treap < input.txt
```

## Example

Input (first line is the number of operations):
```
7
A 5 100
A 2 50
A 9 30
S 1 6
D 2
S 1 6
C
```

Output:
```
150
100
2
```
