# Lab 21 — Implementing Dijkstra's Shortest-Path Algorithm

**Scenario:** a transport company needs the minimum-distance routes from its main depot to every delivery location.

**Language / standard:** C++17
**Build:** `make` (produces `./lab21`)

---

## 1. Problem statement and objectives

Given a weighted, undirected graph of delivery locations and the distances between them, find the shortest route from a single source (depot `A`) to every other location. Locations that cannot be reached from the depot must be reported as unreachable.

Objectives:

- Represent a weighted graph with at least 8 vertices and 12 edges using an adjacency list.
- Support only non-negative edge weights, and reject invalid input (bad vertex letters, self-loops, negative weights, too few edges).
- Implement Dijkstra's algorithm with a min-priority queue.
- Initialise the source distance to `0` and all other distances to infinity.
- Repeatedly extract the vertex with the smallest tentative distance, relax every adjacent edge, and update the distance and predecessor whenever a shorter route is found.
- Print the distance array after every successful relaxation.
- Reconstruct and print the actual route for every reachable vertex, and report unreachable vertices.

---

## 2. Source code

The program is split into small modules so that no algorithm lives in `main()`:

| File | Responsibility |
|---|---|
| `graph.hpp` | Undirected weighted graph (adjacency list), vertex/weight validation, adjacency-list printing. |
| `pq.hpp` | Binary min-heap priority queue (`insertNode`, `extractMin`) with lazy-deletion support. |
| `dijkstra.hpp` / `dijkstra.cpp` | Heap-based Dijkstra, distance-array printing, predecessor array and path reconstruction. |
| `dijkstra_array.hpp` / `dijkstra_array.cpp` | Array-scan (O(V²)) Dijkstra used by the challenge comparison. |
| `main.cpp` | Builds the scenario graph, runs the demo, the edge-case tests and the benchmark. |
| `Makefile` | Builds the program and provides `test` / `bench` targets. |

Key data structures:

- **Adjacency list** — `std::vector<std::vector<Edge>>`; every undirected road is stored twice, once at each endpoint.
- **Min-heap** — `std::vector<Node>` kept as a binary heap; the root always holds the smallest tentative distance.
- **Arrays** — `std::vector<int> distances` and `std::vector<char> predecessors`; the source and unreachable vertices use `'\0'` as "no predecessor".

Earlier drafts of the project contained duplicate copies of the graph and heap in `.cpp` files. Those duplicates were removed, leaving the single header-only definitions above.

### How to build and run

```bash
make            # build ./lab21
./lab21         # demo on the scenario graph
./lab21 --test  # edge-case test suite
./lab21 --bench # challenge task comparison
```

---

## 3. Sample input and actual output

### Input graph

Nine vertices `A`–`I`, twelve **undirected** roads. Vertex `I` has no roads at all.

| Edge | Weight | Edge | Weight |
|---|---|---|---|
| A–B | 4 | D–F | 7 |
| A–C | 8 | D–E | 8 |
| B–C | 1 | E–F | 1 |
| B–D | 5 | E–G | 2 |
| C–D | 3 | G–H | 9 |
| C–E | 6 | H–F | 5 |

**Source:** `A`

### Actual output (`./lab21`)

```text
Transport depot delivery network (undirected)
Vertices: 9, edges: 12

Adjacency list (every road appears twice, once per endpoint):
A: B(4), C(8)
B: A(4), C(1), D(5)
C: A(8), B(1), D(3), E(6)
D: B(5), C(3), F(7), E(8)
E: C(6), D(8), F(1), G(2)
F: D(7), E(1), H(5)
G: E(2), H(9)
H: G(9), F(5)
I: <no edges>

Dijkstra from A with the min-heap priority queue:
  extract min: A (0)
    relax A -> B : 0 + 4 = 4
    distances: A=0, B=4, C=inf, D=inf, E=inf, F=inf, G=inf, H=inf, I=inf
    relax A -> C : 0 + 8 = 8
    distances: A=0, B=4, C=8, D=inf, E=inf, F=inf, G=inf, H=inf, I=inf
  extract min: B (4)
    relax B -> C : 4 + 1 = 5
    distances: A=0, B=4, C=5, D=inf, E=inf, F=inf, G=inf, H=inf, I=inf
    relax B -> D : 4 + 5 = 9
    distances: A=0, B=4, C=5, D=9, E=inf, F=inf, G=inf, H=inf, I=inf
  extract min: C (5)
    relax C -> D : 5 + 3 = 8
    distances: A=0, B=4, C=5, D=8, E=inf, F=inf, G=inf, H=inf, I=inf
    relax C -> E : 5 + 6 = 11
    distances: A=0, B=4, C=5, D=8, E=11, F=inf, G=inf, H=inf, I=inf
  extract min: D (8)
    relax D -> F : 8 + 7 = 15
    distances: A=0, B=4, C=5, D=8, E=11, F=15, G=inf, H=inf, I=inf
  extract min: E (11)
    relax E -> F : 11 + 1 = 12
    distances: A=0, B=4, C=5, D=8, E=11, F=12, G=inf, H=inf, I=inf
    relax E -> G : 11 + 2 = 13
    distances: A=0, B=4, C=5, D=8, E=11, F=12, G=13, H=inf, I=inf
  extract min: F (12)
    relax F -> H : 12 + 5 = 17
    distances: A=0, B=4, C=5, D=8, E=11, F=12, G=13, H=17, I=inf
  extract min: G (13)
  extract min: H (17)

Final distances: A=0, B=4, C=5, D=8, E=11, F=12, G=13, H=17, I=inf

Shortest paths from A:
  A :   0   A
  B :   4   A -> B
  C :   5   A -> B -> C
  D :   8   A -> B -> C -> D
  E :  11   A -> B -> C -> E
  F :  12   A -> B -> C -> E -> F
  G :  13   A -> B -> C -> E -> G
  H :  17   A -> B -> C -> E -> F -> H
  I : unreachable
```

---

## 4. Testing and edge cases

`./lab21 --test` runs seventeen checks: the expected distance table, path reconstruction, cross-checking the two algorithm variants, and the error paths. All pass:

```text
PASS  scenario distances match the expected table
PASS  isolated vertex I is reported as unreachable
PASS  no path is built for an unreachable vertex
PASS  path to H is A -> B -> C -> E -> F -> H
PASS  path to the source is just A
PASS  array-scan and heap versions agree on every distance
PASS  array-scan and heap versions agree on every predecessor
PASS  source 'Z' outside A-I throws out_of_range
PASS  lowercase source 'a' throws out_of_range
PASS  reconstructPath rejects an unknown vertex
PASS  validateGraph rejects fewer than 12 edges
PASS  Dijkstra rejects a graph with fewer than 12 edges
PASS  negative edge weight is rejected
PASS  self-loop is rejected
PASS  edge to a vertex outside A-I is rejected
PASS  cheapest of two parallel edges wins
PASS  extracting from an empty heap throws

17 passed, 0 failed
```

| Edge case | Expected behaviour | Observed |
|---|---|---|
| Isolated vertex `I` | Distance stays `inf`, no path printed | ✅ |
| Invalid source (`Z`, lowercase `a`) | `std::out_of_range` with a clear message | ✅ |
| Fewer than 12 edges | `std::logic_error` from `validateGraph()` | ✅ |
| Negative weight | `std::invalid_argument` | ✅ |
| Self-loop (`A–A`) | `std::logic_error` | ✅ |
| Edge to unknown vertex (`Z`) | `std::out_of_range` | ✅ |
| Parallel edges (`A–B` weight 4 and 2) | The cheaper copy wins (`2`) | ✅ |
| Extracting from an empty heap | `std::out_of_range` | ✅ |
| Source vertex | Path is just the source, distance `0` | ✅ |

The project compiles with `-Wall -Wextra -Wpedantic` without warnings.

---

## 5. Explanation of the results

The distance table matches the theory: every vertex in the connected component `A`–`H` receives a finite distance, while `I` remains at infinity because no road reaches it.

The trace shows the part that is easy to get wrong — a tentative distance being **improved later**:

- `C` is first set to `8` directly from `A`, then improved to `5` via `A → B → C`.
- `D` is first set to `9` via `B`, then improved to `8` via `C`.
- `F` is first set to `15` via `D`, then improved to `12` via `E`.

Each improvement pushes a new heap entry, so the heap briefly contains outdated entries for the same vertex. When such an entry is extracted it is detected (the vertex is already finalised, or the stored distance no longer matches) and skipped — the trace reports 3 such stale extractions. This "lazy deletion" keeps the heap simple: no `decreaseKey` operation is needed, and the total number of insertions is still bounded by the number of edges.

Because the graph is undirected, every road appears in two adjacency lists, which is why the adjacency list prints each edge twice. That is expected, not a duplication bug.

---

## 6. Time and space complexity

Let `V` be the number of vertices and `E` the number of undirected edges.

| Operation | Cost |
|---|---|
| Building the adjacency list | `O(V + E)` |
| Each vertex is extracted once | `O(V log V)` |
| Each edge can cause at most one heap insertion | `O(E log V)` |
| **Total (binary heap)** | **`O((V + E) log V)`** |
| Array-scan variant (challenge) | `O(V²)` |
| Memory: adjacency list + arrays | `O(V + E)` |

For the lab graph (`V = 9`, `E = 12`) both versions are instant. The heap is the better general choice because its cost grows with the edges actually present, while the array scan always pays `V²`, which is wasteful when the graph is sparse.

---

## 7. Challenge task response

The array-based version is implemented in `dijkstra_array.cpp`: instead of a priority queue it scans every unfinalized vertex each round to find the smallest tentative distance. `./lab21 --bench` compares both versions on a sparse graph (26 vertices, 50 edges) and a dense graph (26 vertices, 325 edges), counting operations and timing repeated runs:

```text
Operation counts for one run (source A):
case      V   E     heap cmp     heap ins  array scan  edge check
sparse   26  50          158           31         351          50
dense    26 325          447           55         351         325

Average wall-clock time per run:
case      V   E        heap       array
sparse   26  50     0.93 us     1.15 us
dense    26 325     2.20 us     1.88 us
```

Why the priority queue can be faster:

- The array scan always performs `V(V+1)/2` vertex comparisons to select the next minimum — here **351 scans regardless of whether the graph has 50 or 325 edges**. The heap instead sizes its work from the entries it actually inserts (`31` on the sparse graph, `55` on the dense one), so it does **fewer selection comparisons on both graphs** and never rescans vertices that are already final.
- On the sparse graph this makes the heap faster in wall-clock time (`0.93 µs` vs `1.15 µs`). On the dense graph the scan wins slightly (`1.88 µs` vs `2.20 µs`) because it is a tight array loop, while every heap operation moves whole entries and pays `log V` overhead. At `V = 26` both costs are tiny, so the crossover is visible but small.
- Asymptotically the difference is decisive: the scan is `O(V²)` no matter how few edges exist, while the heap is `O((V + E) log V)`. For a large sparse graph (for example, a road network where `E` is close to `V` rather than `V²`), the heap does roughly `V log V` work instead of `V²`, which is the reason priority queues are the standard choice for Dijkstra on real-world maps.
