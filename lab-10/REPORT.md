# Lab 10 — Level-Order Traversal of a Binary Search Tree

**Scenario:** a university database administrator needs to inspect the structure of a BST by displaying its nodes one level at a time.

**Language / standard:** C++17
**Build:** `make` (produces `./lab10`)

---

## 1. Problem statement and objectives

Build a binary search tree from at least 15 distinct integers and display it one level at a time (breadth-first), so that the root is Level 1, its children are Level 2, and so on. Each level must be printed on its own line, with the number of nodes per level, the total node count and the tree height. The traversal must work on balanced and skewed trees, must not fail on an empty tree, and must visit every node exactly once.

Objectives:

- Implement a BST with dynamically allocated nodes (`new` / `delete`).
- Insert at least 15 distinct integers, rejecting duplicates.
- Implement level-order traversal with a queue.
- Print each level on a separate line, root first.
- Count the nodes per level.
- Report the total number of nodes and the height of the tree.
- Test balanced, skewed, single-node and empty trees.
- Verify that every node is visited exactly once.
- Challenge: compute the **width** of the tree and compare balanced vs skewed trees.

---

## 2. Source code

| File | Responsibility |
|---|---|
| `bst.hpp` / `bst.cpp` | `Node` and `BST`: insertion, lookup, size, height (levels and edges), in-order values, move support, and a destructor that releases every node. |
| `level_order.hpp` / `level_order.cpp` | `std::queue`-based level-order traversal, per-level printing, summary, and the visited-exactly-once check. |
| `main.cpp` | Demo on four trees plus the `--test` edge-case suite. |
| `Makefile` | Builds `./lab10` and provides `make test` / `make clean`. |

Design notes:

- **Ownership:** the tree owns its nodes, so copying is disabled and move operations are provided. The destructor recursively deletes the whole tree; an AddressSanitizer/UndefinedBehaviorSanitizer build of the test suite reports no leaks or memory errors.
- **Duplicates:** `insert()` returns `false` and leaves the tree unchanged when the value already exists, which is what keeps the 15 values distinct.
- **Queue:** the traversal uses `std::queue<Node *>` — the exercise is the traversal, not the queue. Each pass drains exactly one whole level (`levelSize = queue.size()`), so no `nullptr` separators are needed.
- **Height:** both conventions are printed because the lab sheets use different ones — `heightLevels()` (empty = 0, single node = 1, matching the level numbering) and `heightEdges()` (empty = −1, single node = 0, as Lab 11 defines it).
- **Width:** computed during the same traversal as the maximum level count, so no extra pass is needed.

### Build and run

```bash
make            # build ./lab10
./lab10         # level-order demo
./lab10 --test  # edge-case checks
```

---

## 3. Sample input and actual output

Four trees are demonstrated:

- **Sheet example:** insert `50, 30, 70, 20, 40, 60, 80`.
- **Balanced:** insert `1..15` median-first `8, 4, 12, 2, 6, 10, 14, 1, 3, 5, 7, 9, 11, 13, 15`.
- **Skewed:** insert `1, 2, …, 15` in ascending order.
- **Empty:** no nodes.

Actual output (`./lab10`):

```text
Lab 10 - Level-Order Traversal of a Binary Search Tree

== Sheet example ==
Level 1: 50
Level 2: 30 70
Level 3: 20 40 60 80

Nodes per level: 1, 2, 4
Total nodes: 7
Height: 3 levels (2 edges)
Width: 4 nodes
Verification: 7 of 7 nodes visited, each exactly once

== Balanced tree (values 1-15, inserted median-first) ==
Level 1: 8
Level 2: 4 12
Level 3: 2 6 10 14
Level 4: 1 3 5 7 9 11 13 15

Nodes per level: 1, 2, 4, 8
Total nodes: 15
Height: 4 levels (3 edges)
Width: 8 nodes
Verification: 15 of 15 nodes visited, each exactly once

== Skewed tree (values 1-15, inserted ascending) ==
Level 1: 1
Level 2: 2
Level 3: 3
Level 4: 4
Level 5: 5
Level 6: 6
Level 7: 7
Level 8: 8
Level 9: 9
Level 10: 10
Level 11: 11
Level 12: 12
Level 13: 13
Level 14: 14
Level 15: 15

Nodes per level: 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
Total nodes: 15
Height: 15 levels (14 edges)
Width: 1 node
Verification: 15 of 15 nodes visited, each exactly once

== Empty tree ==
  (tree is empty)

Levels: none
Total nodes: 0
Height: 0 levels (-1 edges)
Width: 0 nodes
Verification: empty tree, no nodes to visit

Run with --test to execute the edge-case checks.
```

The `Level 1 / Level 2 / Level 3` block for the sheet example matches the expected output in the lab sheet exactly.

---

## 4. Testing and edge cases

`./lab10 --test` runs 32 checks; all pass.

| Area | Checks |
|---|---|
| Sheet example | Exact level lines, width 4, height 3 levels / 2 edges, root is Level 1 |
| Balanced tree | 15 nodes, counts `1, 2, 4, 8`, width 8, height 4 levels / 3 edges, all nodes visited once, counts sum to 15 |
| Skewed tree | 15 nodes, 15 levels, width 1, height 15 levels / 14 edges, all nodes visited once |
| Empty tree | No levels, width 0, 0 nodes visited, height 0 levels / −1 edges, visit check passes without error |
| Single node | Size 1, one level `{7}`, height 1 level / 0 edges |
| Duplicates | First insert succeeds, second is rejected, node count unchanged |
| Lookup | Finds smallest/largest, rejects values not stored |
| BST property | In-order traversal is ascending and contains exactly `1..15`; both insertion orders store the same values |

Result:

```text
32 passed, 0 failed
```

The code is also compiled with `-Wall -Wextra -Wpedantic` without warnings, and a build with AddressSanitizer + UndefinedBehaviorSanitizer (including leak detection) exits cleanly.

---

## 5. Explanation of the results

The sheet example reproduces the expected structure exactly: `50` is the root, `30` and `70` are its children (Level 2), and `20, 40, 60, 80` fill Level 3.

The balanced tree shows the effect of insertion order. Inserting the median of each range before its halves fills every level completely: counts are `1, 2, 4, 8` for 15 nodes, so the tree has the minimum possible height of 4 levels (3 edges).

The skewed tree shows the opposite extreme. Inserting `1..15` in ascending order always attaches the next value to the right of the previous one, producing a path. Every level therefore holds exactly one node, and the height grows to 15 levels (14 edges) — the same data, but `O(n)` search cost instead of `O(log n)`.

The empty tree is handled before any queue is used: `levelOrder()` returns an empty report, the printer prints `(tree is empty)`, and the summary reports 0 nodes, 0 levels and −1 edges without touching null pointers.

The verification line is computed, not hard-coded. `levelOrder()` counts every node it pops, and `everyNodeVisitedOnce()` checks that this count equals `size()` and that the collected values contain no duplicates. For every demo tree the numbers agree, which proves the traversal visited each node exactly once.

---

## 6. Time and space complexity

Let `n` be the number of nodes, `h` the height, and `w` the width (largest level).

| Operation | Time | Space |
|---|---|---|
| `insert` (one value) | `O(h)` — `O(log n)` balanced, `O(n)` skewed | `O(1)` |
| Build the 15-node tree | `O(n · h)` | `O(n)` |
| Level-order traversal | `O(n)` — every node enters and leaves the queue once | `O(w)` queue, plus `O(n)` for the stored levels |
| Height / width | `O(n)` | `O(1)` extra (recursion uses `O(h)` stack for height) |
| Whole demo | `O(n)` | `O(n)` |

The queue never holds more than one level at a time in the worst case, so its peak size is the width `w` — which is exactly why the traversal cost does not depend on the height.

---

## 7. Challenge task response

The width is the maximum number of nodes on any level, computed during the same traversal. Measured widths:

| Tree | Nodes | Height (levels) | Width |
|---|---|---|---|
| Sheet example | 7 | 3 | 4 |
| Balanced `1..15` | 15 | 4 | **8** |
| Skewed `1..15` | 15 | 15 | **1** |

The balanced tree is **8 times wider** than the skewed tree built from the same 15 values. In a perfectly balanced tree the last level can hold `2^(h−1)` nodes, so width grows exponentially with height; here Level 4 holds 8 nodes. In the skewed tree every level holds a single node, so its width is 1 while its height is 15 — the price of `O(n)` insertion and search.

Width also explains the memory behaviour of level-order traversal: the queue holds at most one level, so its peak memory is `O(w)`. A wide balanced tree needs more queue memory than a tall skewed one, even though both contain the same number of nodes.
