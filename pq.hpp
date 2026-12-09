#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

/// Value used to represent an unreachable vertex (practical infinity).
inline constexpr int INF = 1'000'000'000;

/*
 * @brief A single entry stored in the priority queue.
 *
 * @field distance -> Tentative shortest distance from the source.
 * @field vertex   -> Vertex associated with that distance ('A', 'B', ...).
 */
struct Node {
    int distance;
    char vertex;
};

/*
 * @brief A binary min-heap priority queue for Dijkstra's algorithm.
 *
 * Keeps the entry with the smallest tentative distance at the root.
 * Duplicate entries are allowed (lazy deletion): when a shorter path is
 * found a new entry is pushed, and outdated entries are skipped when the
 * algorithm extracts them. The counters below are only used by the
 * challenge benchmark, they do not affect the algorithm.
 */
struct MinHeap {
    std::vector<Node> heap;
    long long comparisons = 0;
    long long swaps = 0;

    bool isEmpty() const { return heap.empty(); }
    std::size_t size() const { return heap.size(); }

    // Empties the heap and resets the benchmark counters.
    void clear()
    {
        heap.clear();
        comparisons = 0;
        swaps = 0;
    }

    // Switches positions of nodes a and b in the heap.
    void swapNodes(Node &a, Node &b)
    {
        Node tmp = a;

        a = b;
        b = tmp;
        swaps++;
    }

    // Compares the new node with its parent, moving it up while smaller.
    void shiftUp()
    {
        std::size_t i = heap.size() - 1;

        while (i > 0) {
            std::size_t parent = (i - 1) / 2;

            comparisons++;
            if (heap[parent].distance <= heap[i].distance)
                break;

            swapNodes(heap[parent], heap[i]);
            i = parent;
        }
    }

    // Compares the root with its children and moves it down while larger.
    void shiftDown()
    {
        std::size_t i = 0;

        while (true) {
            std::size_t left = (2 * i) + 1;
            std::size_t right = (2 * i) + 2;
            std::size_t smallest = i; // Assume the parent is the smallest.

            if (left < heap.size()) {
                comparisons++;
                if (heap[left].distance < heap[smallest].distance)
                    smallest = left;
            }

            if (right < heap.size()) {
                comparisons++;
                if (heap[right].distance < heap[smallest].distance)
                    smallest = right;
            }

            if (smallest == i)
                break;

            swapNodes(heap[i], heap[smallest]);
            i = smallest;
        }
    }

    // Inserts a new entry and restores the heap invariant.
    void insertNode(Node newNode)
    {
        heap.push_back(newNode);
        shiftUp();
    }

    // Removes and returns the entry with the smallest distance.
    Node extractMin()
    {
        if (heap.empty())
            throw std::out_of_range("Cannot extract from an empty heap.");

        Node min = heap[0];

        heap[0] = heap.back();
        heap.pop_back();

        shiftDown();

        return min;
    }

    // Prints the internal heap array, mainly for debugging.
    void printHeap() const
    {
        std::cout << "{";
        for (std::size_t i = 0; i < heap.size(); i++) {
            if (i > 0)
                std::cout << ", ";

            std::cout << "{" << heap[i].distance << ", " << heap[i].vertex << "}";
        }
        std::cout << "} (size " << heap.size() << ")" << std::endl;
    }
};
