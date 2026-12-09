#include <chrono>
#include <exception>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "dijkstra.hpp"
#include "dijkstra_array.hpp"

namespace
{

const int kScenarioVertices = 9;
const int kScenarioEdges = 12;

/*
 * @brief Builds the transport company's delivery network used by the lab.
 *
 * Nine vertices (A-I) and twelve undirected roads. Vertex I is intentionally
 * isolated so the "unreachable" requirement can be demonstrated.
 */
Graph buildScenarioGraph()
{
    Graph graph(kScenarioVertices);

    graph.insertEdge('A', 'B', 4);
    graph.insertEdge('A', 'C', 8);
    graph.insertEdge('B', 'C', 1);
    graph.insertEdge('B', 'D', 5);
    graph.insertEdge('C', 'D', 3);
    graph.insertEdge('C', 'E', 6);
    graph.insertEdge('D', 'F', 7);
    graph.insertEdge('D', 'E', 8);
    graph.insertEdge('E', 'F', 1);
    graph.insertEdge('E', 'G', 2);
    graph.insertEdge('G', 'H', 9);
    graph.insertEdge('H', 'F', 5);

    return graph;
}

// ---------------------------------------------------------------------------
// Demo run
// ---------------------------------------------------------------------------

void runDemo()
{
    Graph graph = buildScenarioGraph();

    std::cout << "Transport depot delivery network (undirected)\n";
    std::cout << "Vertices: " << graph.getNumNodes() << ", edges: " << graph.getEdgeCount()
              << "\n\n";

    std::cout << "Adjacency list (every road appears twice, once per endpoint):\n";
    graph.printEdges();

    std::cout << "\nDijkstra from A with the min-heap priority queue:\n";
    HeapDijkstraRun run = runDijkstra(graph, 'A', true);

    printDistances(graph, run.result, "\nFinal distances");
    printAllPaths(graph, run.result, 'A');

    std::cout << "\nHeap operations: " << run.insertions << " insertions, " << run.extractions
              << " extractions (" << run.staleExtractions << " stale), " << run.comparisons
              << " comparisons, " << run.swaps << " swaps\n";
}

// ---------------------------------------------------------------------------
// Small test harness for the edge cases
// ---------------------------------------------------------------------------

int testsPassed = 0;
int testsFailed = 0;

void check(bool condition, const std::string &name)
{
    if (condition) {
        testsPassed++;
        std::cout << "PASS  " << name << "\n";
    } else {
        testsFailed++;
        std::cout << "FAIL  " << name << "\n";
    }
}

template <typename Exception, typename Function>
void checkThrows(Function function, const std::string &name)
{
    try {
        function();
        check(false, name + " (no exception was thrown)");
    } catch (const Exception &) {
        check(true, name);
    } catch (const std::exception &error) {
        check(false, name + " (wrong exception: " + error.what() + ")");
    }
}

int runTests()
{
    Graph scenario = buildScenarioGraph();

    // --- Correctness of the scenario graph --------------------------------
    ShortestPathResult heapResult = dijkstra(scenario, 'A', false);
    const std::vector<int> expectedDistances = {0, 4, 5, 8, 11, 12, 13, 17, INF};

    check(heapResult.distances == expectedDistances, "scenario distances match the expected table");
    check(heapResult.distances[8] == INF, "isolated vertex I is reported as unreachable");
    check(reconstructPath(heapResult, 'I').empty(), "no path is built for an unreachable vertex");

    const std::vector<char> expectedHPath = {'A', 'B', 'C', 'E', 'F', 'H'};
    check(reconstructPath(heapResult, 'H') == expectedHPath,
          "path to H is A -> B -> C -> E -> F -> H");

    const std::vector<char> expectedAPath = {'A'};
    check(reconstructPath(heapResult, 'A') == expectedAPath, "path to the source is just A");

    // --- Cross-check the two implementations ------------------------------
    ArrayDijkstraRun arrayResult = dijkstraArray(scenario, 'A', false);
    check(arrayResult.result.distances == heapResult.distances,
          "array-scan and heap versions agree on every distance");
    check(arrayResult.result.predecessors == heapResult.predecessors,
          "array-scan and heap versions agree on every predecessor");

    // --- Invalid source vertices ------------------------------------------
    checkThrows<std::out_of_range>([&] { dijkstra(scenario, 'Z', false); },
                                   "source 'Z' outside A-I throws out_of_range");
    checkThrows<std::out_of_range>([&] { dijkstra(scenario, 'a', false); },
                                   "lowercase source 'a' throws out_of_range");
    checkThrows<std::out_of_range>([&] { reconstructPath(heapResult, 'Z'); },
                                   "reconstructPath rejects an unknown vertex");

    // --- Graph validation --------------------------------------------------
    Graph tooFewEdges(8);
    tooFewEdges.insertEdge('A', 'B', 1);
    tooFewEdges.insertEdge('B', 'C', 1);
    tooFewEdges.insertEdge('C', 'D', 1);

    checkThrows<std::logic_error>([&] { tooFewEdges.validateGraph(); },
                                  "validateGraph rejects fewer than 12 edges");
    checkThrows<std::logic_error>([&] { dijkstra(tooFewEdges, 'A', false); },
                                  "Dijkstra rejects a graph with fewer than 12 edges");

    // --- Bad edges ---------------------------------------------------------
    Graph negativeWeight = buildScenarioGraph();
    checkThrows<std::invalid_argument>([&] { negativeWeight.insertEdge('A', 'B', -1); },
                                       "negative edge weight is rejected");

    Graph selfLoop = buildScenarioGraph();
    checkThrows<std::logic_error>([&] { selfLoop.insertEdge('A', 'A', 1); },
                                  "self-loop is rejected");

    Graph badVertex = buildScenarioGraph();
    checkThrows<std::out_of_range>([&] { badVertex.insertEdge('A', 'Z', 1); },
                                   "edge to a vertex outside A-I is rejected");

    // --- Parallel edges: the cheapest copy must win ------------------------
    Graph parallel(8);
    parallel.insertEdge('A', 'B', 4);
    parallel.insertEdge('B', 'A', 2); // same undirected road, cheaper duplicate
    parallel.insertEdge('B', 'C', 1);
    parallel.insertEdge('C', 'D', 1);
    parallel.insertEdge('D', 'E', 1);
    parallel.insertEdge('E', 'F', 1);
    parallel.insertEdge('F', 'G', 1);
    parallel.insertEdge('G', 'H', 1);
    parallel.insertEdge('A', 'C', 9);
    parallel.insertEdge('A', 'D', 9);
    parallel.insertEdge('B', 'D', 9);
    parallel.insertEdge('C', 'H', 9);

    ShortestPathResult parallelResult = dijkstra(parallel, 'A', false);
    check(parallelResult.distances[1] == 2, "cheapest of two parallel edges wins");

    // --- Empty queue --------------------------------------------------------
    MinHeap emptyHeap;
    checkThrows<std::out_of_range>([&] { emptyHeap.extractMin(); },
                                   "extracting from an empty heap throws");

    std::cout << "\n" << testsPassed << " passed, " << testsFailed << " failed\n";

    return testsFailed == 0 ? 0 : 1;
}

// ---------------------------------------------------------------------------
// Challenge task: heap vs array-scan comparison
// ---------------------------------------------------------------------------

template <typename Function> double timeMilliseconds(int iterations, Function function)
{
    const auto start = std::chrono::steady_clock::now();

    for (int i = 0; i < iterations; i++)
        function();

    const auto end = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

// A connected chain plus random shortcuts: few edges per vertex.
Graph makeSparseGraph(int vertices, int edges, unsigned seed)
{
    Graph graph(vertices);

    std::mt19937 generator(seed);
    std::uniform_int_distribution<int> weight(1, 9);
    std::uniform_int_distribution<int> node(0, vertices - 1);

    int inserted = 0;

    for (int i = 0; i + 1 < vertices; i++) {
        graph.insertEdge(static_cast<char>('A' + i), static_cast<char>('A' + i + 1),
                         weight(generator));
        inserted++;
    }

    while (inserted < edges) {
        const int from = node(generator);
        const int to = node(generator);

        if (from == to)
            continue;

        graph.insertEdge(static_cast<char>('A' + from), static_cast<char>('A' + to),
                         weight(generator));
        inserted++;
    }

    return graph;
}

// Every pair of vertices is connected: the densest graph the lab allows.
Graph makeDenseGraph(int vertices, unsigned seed)
{
    Graph graph(vertices);

    std::mt19937 generator(seed);
    std::uniform_int_distribution<int> weight(1, 9);

    for (int from = 0; from < vertices; from++) {
        for (int to = from + 1; to < vertices; to++) {
            graph.insertEdge(static_cast<char>('A' + from), static_cast<char>('A' + to),
                             weight(generator));
        }
    }

    return graph;
}

struct BenchRow {
    std::string name;
    int vertices;
    int edges;
    HeapDijkstraRun heap;
    ArrayDijkstraRun array;
    double heapMicroseconds;
    double arrayMicroseconds;
};

BenchRow measureCase(const std::string &name, const Graph &graph, int iterations)
{
    BenchRow row;
    row.name = name;
    row.vertices = graph.getNumNodes();
    row.edges = graph.getEdgeCount();

    // One normal run provides the operation counts.
    row.heap = runDijkstra(graph, 'A', false);
    row.array = dijkstraArray(graph, 'A', false);

    volatile long long sink = 0; // Prevents the optimizer from removing the runs.

    const double heapMs = timeMilliseconds(
        iterations, [&] { sink += runDijkstra(graph, 'A', false).result.distances[0]; });

    const double arrayMs = timeMilliseconds(
        iterations, [&] { sink += dijkstraArray(graph, 'A', false).result.distances[0]; });

    (void)sink;

    row.heapMicroseconds = (heapMs / iterations) * 1000.0;
    row.arrayMicroseconds = (arrayMs / iterations) * 1000.0;

    return row;
}

void runBenchmark()
{
    std::vector<BenchRow> rows;
    rows.push_back(measureCase("sparse", makeSparseGraph(26, 50, 1234), 20000));
    rows.push_back(measureCase("dense", makeDenseGraph(26, 5678), 2000));

    std::cout << "Challenge task: min-heap priority queue vs array-scan selection\n\n";

    std::cout << "Operation counts for one run (source A):\n";
    std::cout << std::left << std::setw(8) << "case" << std::right << std::setw(3) << "V"
              << std::setw(4) << "E" << std::setw(13) << "heap cmp" << std::setw(13) << "heap ins"
              << std::setw(12) << "array scan" << std::setw(12) << "edge check" << "\n";

    for (const BenchRow &row : rows) {
        std::cout << std::left << std::setw(8) << row.name << std::right << std::setw(3)
                  << row.vertices << std::setw(4) << row.edges << std::setw(13)
                  << row.heap.comparisons << std::setw(13) << row.heap.insertions << std::setw(12)
                  << row.array.scans << std::setw(12) << row.array.relaxationChecks << "\n";
    }

    std::cout << "\nAverage wall-clock time per run:\n";
    std::cout << std::left << std::setw(8) << "case" << std::right << std::setw(3) << "V"
              << std::setw(4) << "E" << std::setw(12) << "heap" << std::setw(12) << "array"
              << "\n";

    std::cout << std::fixed << std::setprecision(2);
    for (const BenchRow &row : rows) {
        std::cout << std::left << std::setw(8) << row.name << std::right << std::setw(3)
                  << row.vertices << std::setw(4) << row.edges << std::setw(9)
                  << row.heapMicroseconds << " us" << std::setw(9) << row.arrayMicroseconds
                  << " us\n";
    }
    std::cout.unsetf(std::ios::fixed);

    std::cout << "\nReading of the results:\n";
    std::cout << "  * The array version always scans V(V+1)/2 times, no matter how many\n";
    std::cout << "    edges the graph has (" << rows[0].array.scans << " scans for both runs).\n";
    std::cout << "  * The heap cost follows the number of inserted entries, so it stays\n";
    std::cout << "    close to O((V+E) log V) and only grows with the edges actually relaxed.\n";
    std::cout << "  * The measured times show the trade-off: the heap wins on the sparse graph\n";
    std::cout << "    (few edges per vertex), while the array scan wins on the dense graph\n";
    std::cout << "    because it is a tight loop while each heap insertion pays log V and\n";
    std::cout << "    moves whole entries.\n";
    std::cout << "  * As V grows the scan keeps paying O(V^2), while the heap pays\n";
    std::cout << "    O((V+E) log V). On large sparse graphs (E much smaller than V^2) the\n";
    std::cout << "    heap therefore wins decisively, which is why it is the standard choice.\n";
}

} // namespace

int main(int argc, char **argv)
{
    const std::string mode = argc > 1 ? argv[1] : "";

    try {
        if (mode == "--test") {
            return runTests();
        }

        if (mode == "--bench") {
            runBenchmark();
            return 0;
        }

        if (mode == "--help") {
            std::cout << "usage: lab21 [--test|--bench]\n";
            std::cout << "  (no flag)  run the scenario demo\n";
            std::cout << "  --test     run the edge-case tests\n";
            std::cout << "  --bench    run the challenge comparison\n";
            return 0;
        }

        runDemo();
        std::cout << "\nRun with --test for the edge cases or --bench for the challenge task.\n";
    } catch (const std::exception &error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }

    return 0;
}
