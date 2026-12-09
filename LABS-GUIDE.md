# Presenter Kit — Lab 10 and Lab 21

This guide is for every member of the group, not just whoever wrote the code. Work through it in this order:

1. **Read** the section for a lab.
2. **Build and run** that lab (commands are in each section).
3. **Trace it on paper** using the tables — this is what you will do at the board.
4. **Answer the self-check quiz** at the end without looking.
5. **Present** using the suggested split and the 3-minute script.

Line numbers below match the current files. If the code shifts by a few lines, use the function names instead — they are the important part.

---

## 0. The two labs in one paragraph each

**Lab 10 — Level-order traversal of a BST.** Insert at least 15 distinct integers into a binary search tree built with `new`. Then walk the tree breadth-first with a queue: print the root as Level 1, its children as Level 2, and so on, one line per level. Report nodes per level, total nodes, height, width, and prove every node was visited exactly once. Handles balanced, skewed, single-node and empty trees.

**Lab 21 — Dijkstra's shortest-path algorithm.** Represent a weighted undirected graph (9 locations, 12 roads) as an adjacency list. Use a hand-written binary min-heap as the priority queue, repeatedly extract the closest unfinalised vertex, and relax its edges until every reachable location has its shortest distance and predecessor. Print the distance array after each improvement, then print the actual route to every location and mark unreachable ones. The challenge task compares the heap against an array-scan version.

---

## 1. Shared C++ refresher

These are the only language ideas the two labs need. If a teammate is shaky on one, explain it with the pictures below.

### Pointers and dynamic memory

```text
Node* p;              // p stores an address, not a node
p = new Node(8);      // allocate one node on the heap

p -> [ value: 8 | left: nullptr | right: nullptr ]
```

- `new` asks the operating system for memory and returns its address.
- `delete p` gives that memory back. Every `new` must have exactly one matching `delete`.
- `nullptr` means "points at nothing". Always check before following a pointer.
- A tree is just nodes pointing at other nodes. If you lose the root pointer without deleting, the memory leaks.

`Node*&` (used in Lab 10's insert) is a **reference to a pointer**. It lets the function change the caller's pointer:

```cpp
void attach(Node*& slot) { slot = new Node(5); }  // writes into parent->left directly
```

### Recursion

A recursive function solves a smaller version of the same problem and trusts the call to work. In a BST, "insert into the left subtree" is the same problem as "insert into the tree", just smaller. The base case (`node == nullptr`) stops the recursion.

### `std::vector` vs `std::queue`

| Container | Order | Used for |
|---|---|---|
| `std::vector` | index access, grows at the end | adjacency lists, distance arrays, level values |
| `std::queue` | FIFO — first in, first out | breadth-first traversal |

FIFO is exactly why level order works: nodes discovered first (closer to the root) leave first.

### Big-O in plain language

| Notation | Meaning | Example in these labs |
|---|---|---|
| `O(1)` | constant, independent of size | array indexing, heap root access |
| `O(log n)` | halving the problem each step | balanced tree height, heap insert/extract |
| `O(n)` | touch each item once | level-order traversal, printing |
| `O(n log n)` | `n` items each costing `log n` | heap-based Dijkstra |
| `O(n²)` | every item compared with every other | array-scan Dijkstra (all-vertices min scan) |

When asked "what is the complexity", always say what `n`, `V` and `E` mean before giving the formula.

---

## 2. Lab 10 — Level-order traversal of a BST

### 2.1 What the program proves

The lab sheet expects exactly:

```text
Level 1: 50
Level 2: 30 70
Level 3: 20 40 60 80
```

for the tree built from `50, 30, 70, 20, 40, 60, 80`. Our `./lab10` prints that block, then the counts, totals and verification.

### 2.2 The data structure

```cpp
struct Node {
    int value;
    Node* left;
    Node* right;
};
```

```text
            50
           /  \
         30    70
        /  \   / \
      20  40 60  80
```

A BST invariant holds at every node: everything in the left subtree is smaller, everything in the right subtree is larger. That is why search can skip half the tree at each step.

### 2.3 Code map — what to point at

| Location | Function | Say this |
|---|---|---|
| `bst.hpp:11` | `struct Node` | One value and two child pointers. Created with `new`. |
| `bst.hpp:26` | `class BST` | Owns the root and the node count; copying is disabled so two trees cannot own the same nodes. |
| `bst.cpp:26` | `BST::insert(int)` | Public entry point; increments the count only when the recursive insert succeeds. |
| `bst.cpp:36` | `BST::insert(Node*&, int)` | The recursive insert. `Node*&` writes the new node directly into the parent's pointer. |
| `bst.cpp:43` | duplicate check | `value == node->value` returns `false`; this is what keeps the 15 values distinct. |
| `bst.cpp:52` | `BST::contains` | Iterative lookup; go left if smaller, right if larger. |
| `bst.cpp:66` | `heightLevels` | `heightEdges() + 1`, so empty = 0 and single node = 1. |
| `bst.cpp:71-78` | `heightEdges` | Recursive max of left/right depth; empty = -1. |
| `bst.cpp:81-98` | `inOrder` | Ascending dump used to prove the BST ordering property in tests. |
| `bst.cpp:100` | `destroy` | Post-order `delete`: children first, then the node. Called by the destructor. |
| `level_order.cpp:7` | `levelOrder` | The lab's algorithm: BFS with a queue. |
| `level_order.cpp:11` | empty check | Returns an empty report before touching the queue. |
| `level_order.cpp:14` | queue declaration | `std::queue<Node*>` — pointers, not copies of nodes. |
| `level_order.cpp:25` | `levelSize` | Snapshot of the current level's size. **The key line.** |
| `level_order.cpp:27-37` | drain one level | Pop `levelSize` nodes, record values, push their children for the next level. |
| `level_order.cpp:39-41` | counters | `visitedNodes`, `width = max(...)`, store the level. |
| `level_order.cpp:49` | `printLevelOrder` | Prints `Level N: ...`, or `(tree is empty)`. |
| `level_order.cpp:66` | `printLevelSummary` | Nodes per level, total, height, width, verification line. |
| `level_order.cpp:97` | `everyNodeVisitedOnce` | Count matches `size()` and no duplicate values. |

### 2.4 The trace you must be able to reproduce

Tree: `50` root, `30`/`70` children, `20`/`40`/`60`/`80` leaves.

| Level | `levelSize` | Pop | Push | Queue afterwards |
|---|---|---|---|---|
| 1 | 1 | 50 | 30, 70 | `[30, 70]` |
| 2 | 2 | 30 | 20, 40 | `[70, 20, 40]` |
| 2 | 2 | 70 | 60, 80 | `[20, 40, 60, 80]` |
| 3 | 4 | 20 | — | `[40, 60, 80]` |
| 3 | 4 | 40 | — | `[60, 80]` |
| 3 | 4 | 60 | — | `[80]` |
| 3 | 4 | 80 | — | `[]` → loop ends |

Output: `50`, then `30 70`, then `20 40 60 80`.

**Why `levelSize` matters:** it is captured *before* the inner loop. Children pushed while processing Level 2 must be counted for Level 3, not for the current loop. Without the snapshot, the loop would keep consuming newly pushed children and never separate the levels.

### 2.5 Edge cases and what happens

| Case | Behaviour |
|---|---|
| Empty tree | `levelOrder` returns early; printer says `(tree is empty)`; summary 0 nodes, height 0 levels / -1 edges, width 0. No `front()` on an empty queue. |
| Single node | One level, height 1 level / 0 edges, width 1. |
| Duplicate value | `insert` returns `false`, count unchanged; keeps "distinct integers". |
| Skewed tree | Ascending insertion always goes right: 15 levels, width 1, height 15 levels / 14 edges. |
| Balanced tree | Median-first insertion fills levels: 15 nodes, 4 levels, width 8. |

### 2.6 Complexity

| Operation | Time | Space |
|---|---|---|
| Insert one value | `O(h)`; `O(log n)` balanced, `O(n)` skewed | `O(1)` |
| Build the tree | `O(n·h)` | `O(n)` |
| Level-order traversal | `O(n)` | `O(w)` queue, `w` = widest level |
| Height | `O(n)` | `O(h)` recursion stack |
| Whole program | `O(n)` | `O(n)` |

### 2.7 3-minute script (word for word)

> "Lab 10 is level-order traversal of a binary search tree. The tree is built from at least 15 distinct integers using dynamically allocated nodes — each `Node` holds a value and two child pointers, and the destructor deletes every node.
>
> Insertion is recursive. I pass the child pointer by reference, `Node*&`, so when we reach a null slot the new node is written straight into the parent. If the value already exists we return false, which is how the values stay distinct.
>
> The real topic is `levelOrder`. I use a `std::queue` of node pointers. At the start of each pass I record `levelSize = queue.size()`. That is the number of nodes on the current level. I then pop exactly that many nodes, print their values, and push their children. The children are queued for the next level, so the queue never mixes two levels.
>
> For this tree it prints 50, then 30 70, then 20 40 60 80. The same pass counts nodes per level and updates width, which is the largest level. Then I print the total, the height in both conventions — levels and edges — and a verification line.
>
> Verification is computed: the traversal counts every popped node, and the check requires that count to equal the tree size and the collected values to contain no duplicates. Both hold, so every node was visited exactly once.
>
> On the balanced tree the counts are 1, 2, 4, 8 with width 8. Inserting the same values in ascending order makes a skewed tree: 15 levels, width 1. Same nodes, completely different shape."

### 2.8 Likely questions

| Question | Answer |
|---|---|
| Why a queue and not a stack? | A queue is FIFO, so nodes leave in discovery order — by level. A stack is LIFO and gives depth-first order. |
| What would happen without `levelSize`? | Children would be consumed in the same inner loop and levels would merge into one continuous output. |
| Why is `std::queue` acceptable? | The lab asks to implement the traversal; the queue is the required FIFO container. The tree, insertion and traversal are all hand-written. |
| Why two height functions? | The sheets differ: levels (empty 0, single 1) matches level numbering; edges (empty -1, single 0) matches Lab 11's definition. Printing both removes ambiguity. |
| How is width computed? | `width = max(width, nodes on this level)` during the same BFS — no second pass. |
| Why is copy disabled? | Two trees would own the same nodes and both would `delete` them → double free. Move transfers ownership instead. |
| What happens with an empty tree? | `levelOrder` returns before the queue is used; the printer and summary check `levels.empty()`. |
| What is the worst case? | A skewed tree: insertion/lookup `O(n)`, height `n`. Traversal stays `O(n)`. |

### 2.9 Build, run, demo

```bash
cd lab-10
make
./lab10          # demo: sheet example, balanced, skewed, empty
./lab10 --test   # 32 checks
```

---

## 3. Lab 21 — Dijkstra's shortest-path algorithm

### 3.1 The scenario and graph

A transport company needs minimum-distance routes from depot `A` to every delivery location. Nine vertices `A`–`I`, twelve **undirected** roads with non-negative weights. `I` has no roads, so it is the unreachable case.

The clearest way to read the graph is its adjacency list (each road appears at both endpoints):

```text
A: B(4), C(8)
B: A(4), C(1), D(5)
C: A(8), B(1), D(3), E(6)
D: B(5), C(3), F(7), E(8)
E: C(6), D(8), F(1), G(2)
F: D(7), E(1), H(5)
G: E(2), H(9)
H: G(9), F(5)
I: (no edges)
```

The exact edges (same in `main.cpp:28-39`):

| Edge | W | Edge | W |
|---|---|---|---|
| A–B | 4 | D–F | 7 |
| A–C | 8 | D–E | 8 |
| B–C | 1 | E–F | 1 |
| B–D | 5 | E–G | 2 |
| C–D | 3 | G–H | 9 |
| C–E | 6 | H–F | 5 |

### 3.2 Data structures

**Graph — adjacency list** (`graph.hpp:9-122`):

```cpp
struct Edge { int weight; char destination; };          // validated non-negative
struct Graph { std::vector<std::vector<Edge>> adj; };   // adj['A'-'A'] = A's roads
```

`insertEdge` pushes the edge into **both** lists because the roads are bidirectional, and increments the edge count once. That is why the adjacency list prints each road twice, e.g. `A: B(4), C(8)` and `B: A(4), C(1), D(5)`.

**Priority queue — binary min-heap** (`pq.hpp:31-139`):

```cpp
struct Node { int distance; char vertex; };
struct MinHeap { std::vector<Node> heap; ... };
```

- The heap is stored in a vector. For index `i`: parent `(i-1)/2`, left `2i+1`, right `2i+2`.
- `insertNode` appends and `shiftUp` bubbles it toward the root while it is smaller.
- `extractMin` returns the root, moves the last element to index 0, and `shiftDown` restores the invariant.
- The root is always the smallest tentative distance.

**Dijkstra state** (`dijkstra.cpp:32-43`):

- `distances[]` = `INF` (`1'000'000'000`) for everyone, `0` for the source.
- `predecessors[]` = `'\0'`; filled when a shorter route is found.
- `finalized[]` = false; set when a vertex is extracted with its final distance.
- `MinHeap queue` holds `{distance, vertex}` entries.

### 3.3 The algorithm in the code — say these seven steps

| Step | Requirement | Code |
|---|---|---|
| 1 | Validate the graph and source | `dijkstra.cpp:25-28` (`validateGraph`, `vertexIndex`) |
| 2 | Source 0, everyone else infinity | `dijkstra.cpp:33-35` |
| 3 | Push the source | `dijkstra.cpp:38-39` |
| 4 | Extract the smallest tentative distance | `dijkstra.cpp:47` |
| 5 | Skip stale/finalised entries | `dijkstra.cpp:53-57` |
| 6 | Relax each neighbour: `dist[u] + w < dist[v]` | `dijkstra.cpp:64-74` |
| 7 | On improvement: update distance + predecessor, push, print | `dijkstra.cpp:75-89` |

After the loop, `reconstructPath` (`dijkstra.cpp:99`) walks the predecessor array backwards and reverses it.

### 3.4 The trace from `A`

| Extract | Dist | Successful relaxations | Resulting distances |
|---|---|---|---|
| A | 0 | B=4, C=8 | B 4, C 8 |
| B | 4 | C=5 (**improve**), D=9 | C 5, D 9 |
| C | 5 | D=8 (**improve**), E=11 | D 8, E 11 |
| D | 8 | F=15 | F 15 |
| E | 11 | F=12 (**improve**), G=13 | F 12, G 13 |
| F | 12 | H=17 | H 17 |
| G | 13 | none | — |
| H | 17 | none | — |

Final: `A=0, B=4, C=5, D=8, E=11, F=12, G=13, H=17, I=inf`.

Predecessors: `B<-A, C<-B, D<-C, E<-C, F<-E, G<-E, H<-F`. For `H` the path is built backwards `H -> F -> E -> C -> B -> A`, then reversed: `A -> B -> C -> E -> F -> H`.

The three improvements (`C 8->5`, `D 9->8`, `F 15->12`) each push a second heap entry. The old entry is still inside the heap. When it is later extracted, the distance no longer matches `distances[vertex]` (or the vertex is already finalised), so it is skipped. The demo reports **3 stale extractions**. This technique is called **lazy deletion** and avoids implementing `decreaseKey`.

### 3.5 Edge cases the tests cover

| Case | Behaviour |
|---|---|
| Unreachable `I` | Distance stays `INF`; prints `unreachable`; `reconstructPath` returns empty. |
| Invalid source `Z` / `a` | `std::out_of_range` with the valid range in the message. |
| Fewer than 12 edges | `std::logic_error` from `validateGraph`. |
| Negative weight | `std::invalid_argument` from `Edge::setDist`. |
| Self-loop `A–A` | `std::logic_error`. |
| Edge to unknown vertex `Z` | `std::out_of_range`. |
| Parallel edges (`A–B` 4 and 2) | The cheaper copy wins (`2`). |
| Empty heap extraction | `std::out_of_range`. |

### 3.6 Heap vs array-scan (challenge task)

`dijkstra_array.cpp` replaces the heap with a linear scan: each round it checks every unfinalised vertex to find the minimum.

| | Heap | Array scan |
|---|---|---|
| Selection cost | `O((V+E) log V)` total | `O(V²)` total, independent of `E` |
| Extra memory | heap entries, up to `O(E)` | `O(V)` arrays |
| Sparse graph (`V=26, E=50`) | 158 heap comparisons | 351 scans |
| Dense graph (`V=26, E=325`) | 447 heap comparisons | 351 scans |

Measured at `V=26`, the heap was faster on the sparse graph and the scan was slightly faster on the dense one, because the scan is a tight loop while each heap operation moves whole entries and pays `log V`. The general rule: the heap wins when `E` is much smaller than `V²`; the scan is acceptable only for small or very dense graphs. (Exact times vary by machine; the operation counts do not.)

### 3.7 Complexity

| Step | Time |
|---|---|
| Build adjacency list | `O(V + E)` |
| Each vertex extracted once | `O(V log V)` |
| Each edge can cause one heap insertion | `O(E log V)` |
| **Total, binary heap** | **`O((V + E) log V)`** |
| Array-scan variant | `O(V²)` |
| Memory | `O(V + E)` |

### 3.8 3-minute script (word for word)

> "Lab 21 is Dijkstra's shortest-path algorithm on a weighted, undirected graph. The graph is an adjacency list: each vertex owns a vector of edges, and inserting an edge adds it to both endpoints because the roads are bidirectional. Every weight is validated to be non-negative, because Dijkstra cannot handle negative edges.
>
> The priority queue is a binary min-heap I wrote myself. It is stored in a vector; the root is the smallest tentative distance. Insert bubbles up, and extractMin takes the root, moves the last element into its place and bubbles down. The heap guarantees the next closest vertex is always at the root.
>
> Dijkstra starts with the source at distance 0 and every other vertex at infinity. Each round extracts the closest unfinalised vertex. For every neighbour I compute `dist[current] + weight` and, if it is smaller, I update the distance, remember the current vertex as the predecessor, and push the new distance.
>
> Improvements can happen after a vertex was already given a tentative distance — for example C is first 8 directly from A, then 5 through B. Each improvement pushes a second entry, so the heap holds stale copies. When a stale entry is extracted, its stored distance no longer matches the current distance, so it is skipped. That is lazy deletion, and it avoids a decreaseKey operation. This run has three stale entries.
>
> At the end I have the distance for every vertex and a predecessor for every vertex. Following predecessors backwards from a destination and reversing gives the actual route, for example A -> B -> C -> E -> F -> H for H. Vertex I has no roads, so its distance stays infinity and it is printed as unreachable.
>
> The complexity is O((V+E) log V) time and O(V+E) space. For the challenge I also wrote an array-scan version that takes O(V²). At 26 vertices they are close, but the scan always does V² work while the heap grows with the edges, so the heap is the right choice for large sparse maps."

### 3.9 Likely questions

| Question | Answer |
|---|---|
| Why must weights be non-negative? | A negative edge could make an already-finalised vertex shorter, which Dijkstra never revisits, so the result would be wrong. |
| Why a min-heap instead of sorting? | We only need the current minimum repeatedly; a heap gives it in `O(log n)` instead of re-sorting. |
| Why are there duplicate vertices in the heap? | Each improvement pushes a new entry (lazy deletion). Stale entries are skipped on extraction. |
| What is the `finalized` array for? | Once a vertex is extracted with its minimum distance, it never improves again, so we ignore later duplicates. |
| Why does the adjacency list print every road twice? | The graph is undirected, so each edge is stored at both endpoints. |
| Which path is printed — how do you get it? | Predecessor array walked backwards from the destination, then reversed. |
| Why is `I` never reached? | It has degree zero: no edge ever points to it, so its distance stays at infinity. |
| Heap vs array-scan? | Heap: `O((V+E) log V)`, better for large sparse graphs. Scan: `O(V²)`, simpler and fine for tiny/dense graphs. |

### 3.10 Build, run, demo

```bash
cd lab-21
make
./lab21          # demo: adjacency list, trace, paths
./lab21 --test   # 17 checks
./lab21 --bench  # challenge comparison
```

---

## 4. Presentation plan

Suggested split for two presenters. Adjust names to your group.

| Time | Who | Content |
|---|---|---|
| 0:00–0:20 | A | One-sentence intro of both labs and the two data structures (tree, graph). |
| 0:20–1:40 | A | Lab 10: `Node`/`BST`, recursive insert, then the BFS trace at the board. |
| 1:40–2:20 | A | Lab 10 results: balanced vs skewed height/width, empty tree, verification. |
| 2:20–2:30 | B | Transition: "The second lab is a graph problem — shortest routes instead of tree levels." |
| 2:30–4:00 | B | Lab 21: adjacency list, min-heap, Dijkstra trace from `A`, lazy deletion. |
| 4:00–4:40 | B | Path reconstruction, unreachable `I`, complexity, heap vs array result. |
| 4:40–5:30 | Both | Live demo (`./lab10`, `./lab21 --test`) and questions. |

Rules that make a demo go smoothly:

- `cd` into the correct lab folder first — `./lab10` does not exist from the repo root.
- Run `make` before the presentation, then run the binaries from the folder.
- If a demo fails, fall back to the tables in this guide; do not debug live for more than a few seconds.
- Each presenter should still be able to answer the *other* lab's five most likely questions.

---

## 5. Self-check quiz

Answer out loud before opening the answer. If you miss more than two, reread that lab's section.

### Lab 10

**Q1. What does FIFO mean, and why does level-order traversal need it?**

<details><summary>Answer</summary>

First In, First Out. Nodes are removed in the order they were inserted, so all nodes discovered earlier (closer to the root) are processed before their children. That produces one level at a time.
</details>

**Q2. Why is `levelSize` captured before the inner loop?**

<details><summary>Answer</summary>

Because children pushed while processing the current level belong to the next level. The snapshot fixes how many nodes this pass may pop, so levels stay separate.
</details>

**Q3. The balanced tree and the skewed tree both hold 1–15. Why is one 4 levels wide-8 and the other 15 levels wide-1?**

<details><summary>Answer</summary>

Insertion order determines shape. Median-first insertion fills both subtrees evenly, giving 1, 2, 4, 8 nodes per level. Ascending insertion always goes right, producing a path where every level has one node.
</details>

**Q4. What two facts prove every node was visited exactly once?**

<details><summary>Answer</summary>

(1) The traversal's visited count equals `tree.size()`, so none are missing. (2) The collected values have no duplicates, so none are repeated. Together: exactly once.
</details>

**Q5. Why is copying a `BST` disabled?**

<details><summary>Answer</summary>

A default copy would duplicate the root pointer, so both trees would own the same nodes and both destructors would `delete` them — a double free. Move operations transfer ownership instead.
</details>

**Q6. What does `insert(Node*& node, int)` do when `node` is null?**

<details><summary>Answer</summary>

It allocates `node = new Node(value)`. Because the parameter is a reference to the parent's pointer, the new node is attached directly with no separate parent update.
</details>

### Lab 21

**Q7. Why can Dijkstra not use negative edge weights?**

<details><summary>Answer</summary>

Dijkstra finalises a vertex when it is extracted and never revisits it. A negative edge discovered later could make a path to an already-finalised vertex shorter, so the answer would be wrong.
</details>

**Q8. `C` is extracted at 8, but the final distance is 5. Explain what happened.**

<details><summary>Answer</summary>

`C` first got tentative distance 8 directly from `A`. Later `B` was finalised at 4 and the edge `B–C` (1) gave `4+1=5`, which is smaller, so the distance and predecessor were updated and a new heap entry was pushed. The old entry is stale and is skipped when extracted.
</details>

**Q9. What is the `finalized` array for?**

<details><summary>Answer</summary>

It marks vertices whose shortest distance is already known. Stale heap entries for those vertices are ignored, so each vertex is processed exactly once.
</details>

**Q10. Why is `I` printed as unreachable, and what does the program do for it?**

<details><summary>Answer</summary>

`I` has no incident edges, so no relaxation ever changes its distance from `INF`. The program prints `I : unreachable` and `reconstructPath` returns an empty vector.
</details>

**Q11. At `V=26`, the heap won on the sparse graph but lost on the dense one. Why is that not a contradiction?**

<details><summary>Answer</summary>

At tiny `V` the constants dominate: each heap operation moves whole entries and costs `log V`, while the scan is a tight array loop. Asymptotically the scan is always `O(V²)` while the heap is `O((V+E) log V)`, so for large sparse graphs the heap wins decisively.
</details>

**Q12. What does the predecessor array store, and how is a path rebuilt?**

<details><summary>Answer</summary>

For each vertex it stores the vertex that precedes it on the current shortest route (`'\0'` for the source and unreachable vertices). To rebuild, start at the destination and follow predecessors back to the source, then reverse the list.
</details>

---

## 6. Troubleshooting

| Symptom | Cause / fix |
|---|---|
| `./lab10: No such file or directory` | Wrong folder. `cd lab-10` (or `lab-21`). |
| `make: nothing to be done` | Already built. Run `./lab10` / `./lab21`. |
| `No rule to make target` after editing | File name typo in `SRC` or `HEADERS` in the Makefile. |
| `missing separator` | Makefile commands must start with a **tab**, not spaces. |
| Test says `foo: command not found` | You are in the repo root; the binaries live inside each lab folder. |
| Output looks different from the guide | Rebuild with `make clean && make`; the guide was generated from these exact sources. |

---

## 7. Demo checklist

```bash
# Lab 10
cd lab-10
make
./lab10
./lab10 --test        # expect: 32 passed, 0 failed

# Lab 21
cd ../lab-21
make
./lab21
./lab21 --test        # expect: 17 passed, 0 failed
./lab21 --bench       # optional: challenge comparison
```
