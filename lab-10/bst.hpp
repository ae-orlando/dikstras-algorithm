#pragma once

#include <cstddef>
#include <vector>

/*
 * @brief A single node of the binary search tree.
 *
 * Nodes are created with `new` and released by the tree's destructor.
 */
struct Node {
    int value;
    Node *left;
    Node *right;

    explicit Node(int newValue) : value(newValue), left(nullptr), right(nullptr) {}
};

/*
 * @brief A binary search tree of distinct integers using dynamically allocated nodes.
 *
 * Duplicates are rejected by insert(), so every stored value is unique.
 * The tree owns its nodes: copying is disabled and the destructor releases
 * every node exactly once.
 */
class BST {
  public:
    BST() = default;
    ~BST();

    BST(const BST &) = delete;
    BST &operator=(const BST &) = delete;

    BST(BST &&other) noexcept;
    BST &operator=(BST &&other) noexcept;

    /// Inserts a new value. Returns false (and changes nothing) for a duplicate.
    bool insert(int value);

    /// Returns true when the value is present in the tree.
    bool contains(int value) const;

    bool empty() const { return root_ == nullptr; }
    std::size_t size() const { return nodeCount_; }

    /// Number of levels: empty tree = 0, single node = 1.
    int heightLevels() const;

    /// Number of edges on the longest root-to-leaf path: empty = -1, single node = 0.
    int heightEdges() const;

    Node *root() const { return root_; }

    /// Values in ascending order, used to prove the BST ordering property.
    std::vector<int> inOrder() const;

  private:
    Node *root_ = nullptr;
    std::size_t nodeCount_ = 0;

    static bool insert(Node *&node, int value);
    static void destroy(Node *node);
    static int heightEdges(const Node *node);
    static void inOrder(const Node *node, std::vector<int> &values);
};
