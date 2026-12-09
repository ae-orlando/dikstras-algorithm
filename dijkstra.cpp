#include "dijkstra.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>

namespace {

// Turns an array index back into its vertex letter.
std::string indexToVertex(int index)
{
    return std::string(1, static_cast<char>('A' + index));
}

} // namespace

ShortestPathResult dijkstra(const Graph &graph, char source, bool verbose)
{
    return runDijkstra(graph, source, verbose).result;
}

HeapDijkstraRun runDijkstra(const Graph &graph, char source, bool verbose)
{
    graph.validateGraph(); // Every run needs at least 12 edges.

    const int numVertices = graph.getNumNodes();
    const int sourceIndex = vertexIndex(source, numVertices);

    HeapDijkstraRun run;

    // Requirement 4: source is zero, every other vertex starts at infinity.
    run.result.distances.assign(static_cast<std::size_t>(numVertices), INF);
    run.result.predecessors.assign(static_cast<std::size_t>(numVertices), '\0');
    run.result.distances[static_cast<std::size_t>(sourceIndex)] = 0;

    // Requirement 3: adjacency list from the graph + min-priority queue.
    MinHeap queue;
    queue.insertNode({0, source});
    run.insertions++;

    // A vertex is final once its smallest tentative distance was extracted.
    std::vector<bool> finalized(static_cast<std::size_t>(numVertices), false);

    while (!queue.isEmpty()) {
        // Requirement 5: extract the vertex with the smallest tentative distance.
        Node current = queue.extractMin();
        run.extractions++;

        const int u = current.vertex - 'A';

        // Lazy deletion: skip duplicate entries created by a later improvement.
        if (finalized[static_cast<std::size_t>(u)] ||
            current.distance != run.result.distances[static_cast<std::size_t>(u)]) {
            run.staleExtractions++;
            continue;
        }
        finalized[static_cast<std::size_t>(u)] = true;

        if (verbose)
            std::cout << "  extract min: " << current.vertex << " (" << current.distance << ")\n";

        // Requirement 6: look at every vertex adjacent to the current one.
        for (const Edge &edge : graph.getNeighbours(current.vertex)) {
            const int v = edge.destination - 'A';

            if (finalized[static_cast<std::size_t>(v)])
                continue;

            const int candidate = run.result.distances[static_cast<std::size_t>(u)] + edge.getDist();
            run.relaxationChecks++;

            // Requirement 7: only update when the new route is shorter.
            if (candidate < run.result.distances[static_cast<std::size_t>(v)]) {
                run.result.distances[static_cast<std::size_t>(v)] = candidate;
                run.result.predecessors[static_cast<std::size_t>(v)] = current.vertex;
                run.relaxations++;

                queue.insertNode({candidate, edge.destination});
                run.insertions++;

                // Requirement 8: show the distance array after each relaxation.
                if (verbose) {
                    std::cout << "    relax " << current.vertex << " -> " << edge.destination << " : "
                              << run.result.distances[static_cast<std::size_t>(u)] << " + "
                              << edge.getDist() << " = " << candidate << "\n";
                    printDistances(graph, run.result, "    distances");
                }
            }
        }
    }

    run.comparisons = queue.comparisons;
    run.swaps = queue.swaps;

    return run;
}

std::vector<char> reconstructPath(const ShortestPathResult &result, char target)
{
    const int targetIndex = vertexIndex(target, static_cast<int>(result.distances.size()));

    std::vector<char> path;

    // Requirement 11: no path exists for vertices that stayed at infinity.
    if (result.distances[static_cast<std::size_t>(targetIndex)] == INF)
        return path;

    // Walk the predecessor array backwards until the source is reached.
    char current = target;
    for (std::size_t step = 0; step <= result.distances.size(); step++) {
        path.push_back(current);

        char previous = result.predecessors[static_cast<std::size_t>(current - 'A')];
        if (previous == '\0') {
            std::reverse(path.begin(), path.end());
            return path;
        }

        current = previous; // Defensive: stops a corrupted array from looping forever.
    }

    throw std::logic_error("Predecessor cycle detected while reconstructing the path.");
}

void printDistances(const Graph &graph, const ShortestPathResult &result, const std::string &label)
{
    std::cout << label << ":";

    for (int i = 0; i < graph.getNumNodes(); i++) {
        std::cout << (i == 0 ? " " : ", ") << indexToVertex(i) << "=";

        if (result.distances[static_cast<std::size_t>(i)] == INF)
            std::cout << "inf";
        else
            std::cout << result.distances[static_cast<std::size_t>(i)];
    }

    std::cout << "\n";
}

void printAllPaths(const Graph &graph, const ShortestPathResult &result, char source)
{
    std::cout << "\nShortest paths from " << source << ":\n";

    for (int i = 0; i < graph.getNumNodes(); i++) {
        const char vertex = static_cast<char>('A' + i);

        if (result.distances[static_cast<std::size_t>(i)] == INF) {
            std::cout << "  " << vertex << " : unreachable\n";
            continue;
        }

        std::cout << "  " << vertex << " : " << std::setw(3)
                  << result.distances[static_cast<std::size_t>(i)] << "   ";

        std::vector<char> path = reconstructPath(result, vertex);
        for (std::size_t j = 0; j < path.size(); j++) {
            if (j > 0)
                std::cout << " -> ";

            std::cout << path[j];
        }

        std::cout << "\n";
    }
}
