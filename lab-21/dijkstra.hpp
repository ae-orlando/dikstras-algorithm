#pragma once

#include <stdexcept>
#include <string>
#include <vector>

#include "graph.hpp"
#include "pq.hpp"

/*
 * @brief The output of Dijkstra's algorithm.
 *
 * @field distances   -> Shortest distance from the source for every vertex.
 *                       Unreachable vertices keep the value INF.
 * @field predecessors -> Vertex that comes before each vertex on its shortest
 *                       path. The source (and every unreachable vertex) uses
 *                       '\0', meaning "no predecessor".
 */
struct ShortestPathResult {
    std::vector<int> distances;
    std::vector<char> predecessors;
};

/*
 * @brief Same result plus the operation counters used by the challenge task.
 */
struct HeapDijkstraRun {
    ShortestPathResult result;
    long long comparisons = 0; ///< Comparisons performed inside the heap.
    long long swaps = 0;
    long long insertions = 0;
    long long extractions = 0;
    long long staleExtractions = 0;
    long long relaxations = 0;
    long long relaxationChecks = 0; ///< Edges whose tentative distance was tested.
};

/*
 * @brief Converts a vertex letter to its array index, validating the range.
 * @throws std::out_of_range if the vertex is not between 'A' and the last node.
 */
inline int vertexIndex(char vertex, int numVertices)
{
    int index = vertex - 'A';

    if (index < 0 || index >= numVertices) {
        char last = static_cast<char>('A' + numVertices - 1);

        throw std::out_of_range("Invalid vertex '" + std::string(1, vertex) + "'. Use letters A through " +
                                std::string(1, last) + ".");
    }

    return index;
}

/*
 * @brief Runs Dijkstra's algorithm with the binary min-heap priority queue.
 *
 * Validates the graph (at least 12 edges) and the source vertex, then relaxes
 * every edge reachable from the source. When @p verbose is true it prints the
 * distance array after every successful relaxation (lab requirement 8).
 *
 * @return The distances, predecessors and benchmark counters.
 */
HeapDijkstraRun runDijkstra(const Graph &graph, char source, bool verbose);

/// Convenience wrapper that returns only the shortest-path result.
ShortestPathResult dijkstra(const Graph &graph, char source, bool verbose = true);

/*
 * @brief Rebuilds the shortest path from the source to @p target.
 * @return Vertices in order, or an empty vector if the target is unreachable.
 */
std::vector<char> reconstructPath(const ShortestPathResult &result, char target);

/// Prints one line with the distance array, used after each relaxation.
void printDistances(const Graph &graph, const ShortestPathResult &result, const std::string &label);

/// Prints the distance and full path (or "unreachable") for every vertex.
void printAllPaths(const Graph &graph, const ShortestPathResult &result, char source);
