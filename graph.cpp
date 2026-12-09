#include <stdexcept>
#include <string>
#include <vector>

// Represents an Edge in the graph
struct Edge {
  private:
    int weight;

  public:
    char destination;

    /* @brief Constructor runs automatically on adition of new edge
     *
     * Ensures that the edge wheigt is non-negative before updating the
     * wheight variable.
     */
    Edge(int dist, char dest) : destination(dest) { setDist(dist); }

    //:: Seter: enforces weight positivity rule.
    void setDist(int dist)
    {
        if (dist < 0) {
            throw std::invalid_argument("Edge weight must be non-negative. ");
        }
        weight = dist;
    }

    //:: Getter: Safely reads and returns the weight of current node.
    int getDist() const { return weight; }
};

struct Graph {
  private:
    int edgeCount;
    int numNodes;
    std::vector<std::vector<Edge>> adj;

  public:
    /* @brief Constructor resizes the graph to the size of 8 vetices
     * if number ov vetices is not specified. */
    Graph()
    {
        edgeCount = 0;
        numNodes = 8;
        adj.resize(numNodes);
    }

    // Validates that the created graph has atlest 8 node.
    Graph(int i)
    {
        edgeCount = 0;

        if (i < 8) {
            throw std::invalid_argument("Graph must have atleast 8 vertices currently has " +
                                        std::to_string(i) + "nodes");
        }
        numNodes = i;
        adj.resize(numNodes);
    }

    /* @brief Insetst a new vetext to the graph.
     *
     * @param 'from' adjuscent node.
     * @param `to` the destination vertex.
     *
     * Reads naturally like from--(weight)--to
     */
    void insertEdge(char from, int weihgt, char to)
    {
        // Convert the entered char to usable index for indexing the ajacency list.
        int src = from - 'A';
        int dest = to - 'A';

        // Dont try to read this mess. It just throws a custom error message
        // whenever eneterd node is not valid.
        if (src < 0 || dest < 0 || src >= numNodes || dest >= numNodes) {
            char lastNode = (numNodes + 'A' - 1);
            throw std::out_of_range("Invalid edge in '" + std::string(1, from) + "' -> '" +
                                    std::string(1, to) + "'." + "Use letters A through" +
                                    std::string(1, lastNode));
        }

        adj[src].push_back({weihgt, to});
        adj[dest].push_back({weihgt, from});

        edgeCount++;
    }

    void validateGraph() const
    {
        if (edgeCount < 12) {
            throw std::logic_error("Graph must contain atleast 12 edges. Has: " +
                                   std::to_string(edgeCount));
        }
    }

    // Returns number of nodes
    int getNumNodes() const { return numNodes; }
};
