#pragma once

#include "dijkstra.hpp"

/*
 * @brief Same shortest-path result plus the counters used by the challenge task.
 */
struct ArrayDijkstraRun {
    ShortestPathResult result;
    long long scans = 0;            ///< Vertex comparisons during the linear minimum scan.
    long long relaxations = 0;      ///< Successful distance improvements.
    long long relaxationChecks = 0; ///< Edges whose tentative distance was tested.
};

/*
 * @brief Dijkstra's algorithm using a linear scan instead of a priority queue.
 *
 * Every iteration walks the whole vertex array to find the smallest
 * unfinalized tentative distance. This is the O(V^2) baseline the challenge
 * task asks us to compare against the heap implementation.
 *
 * @return The distances, predecessors and operation counters.
 */
ArrayDijkstraRun dijkstraArray(const Graph &graph, char source, bool verbose = false);
