#include "bst.hpp"

#include <algorithm>
#include <utility>

BST::~BST()
{
    destroy(root_);
}

BST::BST(BST &&other) noexcept : root_(other.root_), nodeCount_(other.nodeCount_)
{
    other.root_ = nullptr;
    other.nodeCount_ = 0;
}

BST &BST::operator=(BST &&other) noexcept
{
    if (this != &other) {
        destroy(root_);

        root_ = std::exchange(other.root_, nullptr);
        nodeCount_ = std::exchange(other.nodeCount_, 0);
    }

    return *this;
}

bool BST::insert(int value)
{
    if (insert(root_, value)) {
        nodeCount_++;
        return true;
    }

    return false;
}

bool BST::insert(Node *&node, int value)
{
    if (node == nullptr) {
        node = new Node(value);
        return true;
    }

    if (value == node->value)
        return false;

    if (value < node->value)
        return insert(node->left, value);

    return insert(node->right, value);
}

bool BST::contains(int value) const
{
    const Node *current = root_;

    while (current != nullptr) {
        if (value == current->value)
            return true;

        current = value < current->value ? current->left : current->right;
    }

    return false;
}

int BST::heightLevels() const
{
    return heightEdges(root_) + 1; // Empty tree (-1 edges) becomes 0 levels.
}

int BST::heightEdges() const
{
    return heightEdges(root_);
}

int BST::heightEdges(const Node *node)
{
    if (node == nullptr)
        return -1;

    return 1 + std::max(heightEdges(node->left), heightEdges(node->right));
}

std::vector<int> BST::inOrder() const
{
    std::vector<int> values;
    values.reserve(nodeCount_);

    inOrder(root_, values);
    return values;
}

void BST::inOrder(const Node *node, std::vector<int> &values)
{
    if (node == nullptr)
        return;

    inOrder(node->left, values);
    values.push_back(node->value);
    inOrder(node->right, values);
}

void BST::destroy(Node *node)
{
    if (node == nullptr)
        return;

    destroy(node->left);
    destroy(node->right);
    delete node;
}
