#include "graph.hpp"

int main()
{
    Graph graph;
    graph.insertEdge('A', 'B', 5);
    graph.insertEdge('A', 'C', 3);
    graph.insertEdge('B', 'D', 2);

    graph.printEdges();

    try {
        graph.getNeighbours('Z');
    } catch (const std::out_of_range &e) {
        std::cerr << "Caught: " << e.what() << std::endl;
    }

    return 0;
}
