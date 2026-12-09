#include "dijkstra_array.hpp"

#include <iostream>
#include <vector>

ArrayDijkstraRun dijkstraArray(const Graph &graph, char source, bool verbose)
{
    graph.validateGraph();

    const int numVertices = graph.getNumNodes();
    const int sourceIndex = vertexIndex(source, numVertices);

    ArrayDijkstraRun run;
    run.result.distances.assign(static_cast<std::size_t>(numVertices), INF);
    run.result.predecessors.assign(static_cast<std::size_t>(numVertices), '\0');
    run.result.distances[static_cast<std::size_t>(sourceIndex)] = 0;

    std::vector<bool> finalized(static_cast<std::size_t>(numVertices), false);

    // Each pass finalizes one vertex, so at most V passes are needed.
    for (int step = 0; step < numVertices; step++) {
        // Linear scan: find the unfinalized vertex with the smallest distance.
        int best = -1;
        for (int v = 0; v < numVertices; v++) {
            if (finalized[static_cast<std::size_t>(v)])
                continue;

            run.scans++;
            if (best == -1 || run.result.distances[static_cast<std::size_t>(v)] <
                                  run.result.distances[static_cast<std::size_t>(best)]) {
                best = v;
            }
        }

        // Every remaining vertex is unreachable, so stop early.
        if (best == -1 || run.result.distances[static_cast<std::size_t>(best)] == INF)
            break;

        finalized[static_cast<std::size_t>(best)] = true;

        if (verbose) {
            std::cout << "  select min: " << static_cast<char>('A' + best) << " ("
                      << run.result.distances[static_cast<std::size_t>(best)] << ")\n";
        }

        for (const Edge &edge : graph.getNeighbours(static_cast<char>('A' + best))) {
            const int v = edge.destination - 'A';

            if (finalized[static_cast<std::size_t>(v)])
                continue;

            const int candidate =
                run.result.distances[static_cast<std::size_t>(best)] + edge.getDist();
            run.relaxationChecks++;

            if (candidate < run.result.distances[static_cast<std::size_t>(v)]) {
                run.result.distances[static_cast<std::size_t>(v)] = candidate;
                run.result.predecessors[static_cast<std::size_t>(v)] =
                    static_cast<char>('A' + best);
                run.relaxations++;

                if (verbose)
                    printDistances(graph, run.result, "    distances");
            }
        }
    }

    return run;
}
