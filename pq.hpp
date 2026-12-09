#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

const int INF = 1e9; // The infinity value.

/*
 * @brief Represents the nodes stored in our priority queu.
 *
 * @param ::distacne:: -> The edge weingt.
 *        ::vetex:: -> Destination vetex.
 */
struct Node {
    int distance;
    char vertex;
};

/*
 * @brief A binary mim-heap priority queue for Dijkstra's algorithm.
 *
 * Keeps the node with shortest tentative distance at root.
 * Has function that extracts the node at root when needed.
 */
struct MinHeap {
    std::vector<Node> heap;

    bool isEmpty() const { return heap.empty(); }

    // Swtiches positions of nodes a and b in the heap.
    void swapNodes(Node &a, Node &b)
    {
        Node tmp = a;

        a = b;
        b = tmp;
    }

    // Compares parent with each child, moving the child up acordingly
    void shiftUp()
    {
        size_t i = (heap.size() - 1);

        while (i > 0 && heap[((i - 1) / 2)].distance > heap[i].distance) {
            swapNodes(heap[((i - 1) / 2)], heap[i]);

            i = ((i - 1) / 2);
        }
    }

    // compares parent with child and moves parent down acordingly.
    void shiftDown()
    {
        size_t i = 0;

        while (true) {
            size_t left = ((2 * i) + 1);
            size_t right = ((2 * i) + 2);
            size_t smallest = i; // We initally assume that the parent is the smallest distance.

            if (left < heap.size() && heap[left].distance < heap[smallest].distance)
                smallest = left;
            if (right < heap.size() && heap[right].distance < heap[smallest].distance)
                smallest = right;
            if (smallest == i)
                break;

            swapNodes(heap[i], heap[smallest]);
            i = smallest;
        }
    }

    // inserts a new vetex into the heap and maintains the
    void insertNode(Node newNode)
    {
        heap.push_back(newNode);
        shiftUp();
    }

    // Removes the node at the root and returns it.
    Node extractMin()
    {
        if (heap.empty()) {
            throw std::out_of_range("Cannot extract from empty heap");
        }
        Node min;
        min = heap[0];
        heap[0] = heap.back();
        heap.pop_back();

        shiftDown();

        return min;
    }

    // Displays all nodes that are in the heap.
    void printHeap() const
    {
        std::cout << "{";
        for (size_t i = 0; i < heap.size(); i++) {
            std::cout << (i == 0 ? "" : ", ");

            std::cout << "{" << heap[i].distance << ", " << heap[i].vertex << "}";
        }
        std::cout << "}" << heap.size() << std::endl << std::endl;
    }
};
