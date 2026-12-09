# Lab 10 Cheat Sheet — Level-Order Traversal of a BST

**In one sentence:** build a BST of 15+ distinct integers with `new`, then print it breadth-first (root = Level 1) using a queue, with per-level counts, total nodes, height, width, and a proof that every node was visited once.

## Structures

```cpp
struct Node { int value; Node* left; Node* right; };

            50
           /  \
         30    70
        /  \   / \
      20  40 60  80
```

BST rule: left subtree smaller, right subtree larger. Nodes owned by `BST`; destructor deletes all; copying disabled.

## The algorithm (6 steps)

1. If `root == nullptr` → empty report, stop.
2. `std::queue<Node*> q; q.push(root);`
3. While the queue is not empty:
4. `levelSize = q.size();` ← freeze the level **before** the inner loop.
5. Repeat `levelSize` times: pop front, record value, push non-null left/right children.
6. Update `visited`, `width = max(width, levelSize)`, store level; next level.

**Why `levelSize`:** children pushed during this pass belong to the next level; the snapshot stops the loop from consuming them.

## Where things are

| File:line | Thing |
|---|---|
| `bst.hpp:11` | `Node` |
| `bst.cpp:26/36` | public insert / recursive insert (`Node*&`) |
| `bst.cpp:43` | duplicate rejection |
| `bst.cpp:52` | iterative `contains` |
| `bst.cpp:66` | `heightLevels` (= edges + 1) |
| `bst.cpp:71` | `heightEdges` (empty = -1) |
| `bst.cpp:100` | post-order `destroy` |
| `level_order.cpp:7` | BFS `levelOrder` |
| `level_order.cpp:25` | `levelSize` snapshot |
| `level_order.cpp:97` | visited-exactly-once check |

## Trace (sheet example)

| Level | Pop | Push | Queue after |
|---|---|---|---|
| 1 | 50 | 30, 70 | `[30, 70]` |
| 2 | 30, 70 | 20, 40, 60, 80 | `[20, 40, 60, 80]` |
| 3 | 20, 40, 60, 80 | — | `[]` |

```text
Level 1: 50
Level 2: 30 70
Level 3: 20 40 60 80
```

## Key numbers

| Tree | Nodes | Levels | Width | Counts |
|---|---|---|---|---|
| Sheet example | 7 | 3 | 4 | 1, 2, 4 |
| Balanced 1–15 | 15 | 4 | 8 | 1, 2, 4, 8 |
| Skewed 1–15 | 15 | 15 | 1 | all 1 |
| Empty | 0 | 0 | 0 | — |

Height is printed two ways: levels (empty 0) and edges (empty -1).

## Complexity

- Insert one value: `O(h)` → `O(log n)` balanced, `O(n)` skewed.
- Traversal: `O(n)` time, `O(w)` queue space (`w` = width).
- Height: `O(n)`.

## Five questions, short answers

1. **Why a queue?** FIFO gives level order; a stack would give depth-first.
2. **Why snapshot `levelSize`?** So newly pushed children are counted in the next level, not this one.
3. **How do you know you visited every node once?** `visited == size()` **and** no duplicate values.
4. **Why does insertion order matter?** Median-first fills levels; ascending creates a 15-level path with width 1.
5. **What happens on an empty tree?** Early return; prints `(tree is empty)`; 0 nodes, 0 levels, -1 edges, width 0.

## Demo

```bash
cd lab-10
make
./lab10
./lab10 --test   # 32 passed, 0 failed
```
