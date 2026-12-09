# Lab 21 Cheat Sheet — Dijkstra's Shortest-Path Algorithm

**In one sentence:** store a weighted undirected graph as an adjacency list, use a hand-written binary min-heap as the priority queue, and compute the shortest distance + actual route from depot `A` to every location, marking unreachable ones.

## Structures

```cpp
struct Edge  { int weight; char destination; };          // weight >= 0 enforced
struct Graph { std::vector<std::vector<Edge>> adj; };    // adjacency list
struct Node  { int distance; char vertex; };             // heap entry
struct MinHeap { std::vector<Node> heap; ... };          // binary min-heap
```

Undirected roads are inserted into **both** adjacency lists, so each road prints twice. Heap index `i`: parent `(i-1)/2`, children `2i+1`, `2i+2`.

## Algorithm (7 steps)

1. Validate graph (>= 12 edges) and source letter.
2. `dist[] = INF`, `dist[source] = 0`; `pred[] = '\0'`; `finalized[] = false`.
3. Push `{0, source}`.
4. `extractMin()` → closest unfinalised vertex `u`.
5. Skip it if finalised or its stored distance no longer matches `dist[u]` (stale entry).
6. For each neighbour `v`: if `dist[u] + w < dist[v]`, update `dist[v]`, `pred[v] = u`, push `{dist[v], v}`, print distance array.
7. Stop when the heap is empty. Rebuild paths by walking `pred[]` backwards and reversing.

## Where things are

| File:line | Thing |
|---|---|
| `graph.hpp:56` | `insertEdge` (adds both directions) |
| `graph.hpp:79` | `validateGraph` (>= 12 edges) |
| `pq.hpp:58` | `shiftUp` |
| `pq.hpp:75` | `shiftDown` |
| `pq.hpp:105/112` | `insertNode` / `extractMin` |
| `dijkstra.cpp:33-39` | initial distances, heap |
| `dijkstra.cpp:47` | extract min |
| `dijkstra.cpp:53-57` | skip stale/finalised |
| `dijkstra.cpp:70-89` | relax + update + print |
| `dijkstra.cpp:99` | `reconstructPath` |
| `dijkstra_array.cpp:6` | array-scan variant |

## Graph and final answer

| Edge | W | Edge | W |
|---|---|---|---|
| A–B | 4 | D–F | 7 |
| A–C | 8 | D–E | 8 |
| B–C | 1 | E–F | 1 |
| B–D | 5 | E–G | 2 |
| C–D | 3 | G–H | 9 |
| C–E | 6 | H–F | 5 |

| Vertex | A | B | C | D | E | F | G | H | I |
|---|---|---|---|---|---|---|---|---|---|
| Distance | 0 | 4 | 5 | 8 | 11 | 12 | 13 | 17 | ∞ |
| Path | A | A-B | A-B-C | A-B-C-D | A-B-C-E | A-B-C-E-F | A-B-C-E-G | A-B-C-E-F-H | unreachable |

## The 3 improvements (and lazy deletion)

- `C`: 8 (direct) → **5** via `A-B-C`
- `D`: 9 via `B` → **8** via `C`
- `F`: 15 via `D` → **12** via `E`

Each improvement pushes a second heap entry; the old one is skipped when extracted. This run: **3 stale extractions**. No `decreaseKey` needed.

## Complexity

| Version | Time | Notes |
|---|---|---|
| Heap Dijkstra | `O((V+E) log V)` | good for large sparse graphs |
| Array scan | `O(V²)` | always `V(V+1)/2` scans, independent of `E` |

Space `O(V+E)`. At `V=26`, heap won sparse (158 vs 351 comparisons); scan won dense by a hair because it is a tight loop. Asymptotically heap wins for `E << V²`.

## Five questions, short answers

1. **Why no negative weights?** A finalised vertex is never revisited, so a later negative edge could shorten a path that was already declared final.
2. **Why a min-heap?** It returns the closest tentative vertex in `O(log V)` instead of re-scanning all vertices.
3. **Why duplicate vertices in the heap?** Each improvement pushes a new entry; the old one is stale and skipped.
4. **Why is `I` unreachable?** No edge touches it, so its distance stays `INF`; it prints `unreachable`.
5. **How is a path printed?** Follow `pred[]` from the destination back to the source, then reverse.

## Demo

```bash
cd lab-21
make
./lab21          # adjacency list, trace, paths
./lab21 --test   # 17 passed, 0 failed
./lab21 --bench  # challenge comparison
```
