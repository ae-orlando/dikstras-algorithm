#pragma once // ensures this header file is included only once.

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

struct Edge {
  private:
    int weight;

  public:
    char destination;

    Edge(int dist, char dest) : destination(dest) { setDist(dist); }

    void setDist(int dist)
    {
        if (dist < 0) {
            throw std::invalid_argument("Edge weight must be non-negative.");
        }
        weight = dist;
    }

    int getDist() const { return weight; }
};

struct Graph {
  private:
    std::size_t edgeCount;
    int numNodes;
    std::vector<std::vector<Edge>> adj;

    static constexpr int kMinNodes = 8;
    static constexpr int kMaxNodes = 26;

  public:
    /// Initializes an undirected graph with the minimum 8 vertices ('A'-'H').
    Graph() : edgeCount(0), numNodes(kMinNodes), adj(static_cast<std::size_t>(kMinNodes)) {}

    /// Initializes an undirected graph; throws unless 8 <= numVertices <= 26.
    Graph(int numVertices) : edgeCount(0)
    {
        if (numVertices < kMinNodes || numVertices > kMaxNodes) {
            throw std::invalid_argument("Graph must have between " + std::to_string(kMinNodes) +
                                        " and " + std::to_string(kMaxNodes) + " vertices, got " +
                                        std::to_string(numVertices));
        }
        numNodes = numVertices;
        adj.resize(static_cast<std::size_t>(numNodes));
    }

    /// Inserts an undirected weighted edge between uppercase vertex letters (e.g., 'A' to 'H').
    /// Duplicate edges are allowed and counted individually.
    void insertEdge(char from, char to, int weight)
    {
        int src = from - 'A';
        int dest = to - 'A';

        if (src < 0 || dest < 0 || src >= numNodes || dest >= numNodes) {
            char lastNode = numNodes + 'A' - 1;
            throw std::out_of_range("Invalid edge in '" + std::string(1, from) + "' -> '" +
                                    std::string(1, to) + "'. Use letters A through " +
                                    std::string(1, lastNode));
        } else if (src == dest) {
            throw std::logic_error("Invalid edge in '" + std::string(1, from) + "' -> '" +
                                   std::string(1, to) +
                                   "'. You can't create an edge from a vertex to itself.");
        }

        adj[src].push_back({weight, to});
        adj[dest].push_back({weight, from});
        edgeCount++;
    }

    /// Throws std::logic_error if the graph has fewer than 12 edges.
    /// Call this before running Dijkstra's algorithm.
    void validateGraph() const
    {
        if (edgeCount < 12) {
            throw std::logic_error("Graph must contain at least 12 edges. Has: " +
                                   std::to_string(edgeCount));
        }
    }

    int getNumNodes() const { return numNodes; }

    /// Number of undirected edges inserted so far.
    int getEdgeCount() const { return static_cast<int>(edgeCount); }

    const std::vector<Edge> &getNeighbours(char vertex) const
    {
        int index = (vertex - 'A');

        if (index < 0 || static_cast<std::size_t>(index) >= adj.size()) {
            throw std::out_of_range("The vertex " + std::string(1, vertex) + " does not exist.");
        }

        return adj[index];
    }

    /// Prints the adjacency list, one vertex per line, e.g. "A: B(5), C(3)".
    void printEdges() const
    {
        for (std::size_t i = 0; i < adj.size(); i++) {
            std::cout << static_cast<char>('A' + i) << ": "; // converts to char.

            if (adj[i].empty())
                std::cout << "<no edges>";

            for (std::size_t j = 0; j < adj[i].size(); j++) {
                if (j > 0) {
                    std::cout << ", ";
                }

                std::cout << adj[i][j].destination << "(" << adj[i][j].getDist() << ")";
            }
            std::cout << std::endl;
        }
    }
};
