#include "level_order.hpp"

#include <algorithm>
#include <iostream>
#include <queue>

LevelOrderReport levelOrder(const BST &tree)
{
    LevelOrderReport report;

    if (tree.root() == nullptr)
        return report;

    std::queue<Node *> pending;
    pending.push(tree.root());

    int levelNumber = 1;

    while (!pending.empty()) {
        Level level;
        level.number = levelNumber;

        // The queue currently holds exactly one whole level, so its size is
        // the number of nodes on this level.
        const std::size_t levelSize = pending.size();

        for (std::size_t i = 0; i < levelSize; i++) {
            Node *node = pending.front();
            pending.pop();

            level.values.push_back(node->value);

            if (node->left != nullptr)
                pending.push(node->left);
            if (node->right != nullptr)
                pending.push(node->right);
        }

        report.visitedNodes += level.values.size();
        report.width = std::max(report.width, static_cast<int>(level.values.size()));
        report.levels.push_back(level);

        levelNumber++;
    }

    return report;
}

void printLevelOrder(const LevelOrderReport &report)
{
    if (report.levels.empty()) {
        std::cout << "  (tree is empty)\n";
        return;
    }

    for (const Level &level : report.levels) {
        std::cout << "Level " << level.number << ":";

        for (int value : level.values)
            std::cout << " " << value;

        std::cout << "\n";
    }
}

void printLevelSummary(const BST &tree, const LevelOrderReport &report)
{
    if (report.levels.empty()) {
        std::cout << "Levels: none\n";
        std::cout << "Total nodes: 0\n";
        std::cout << "Height: 0 levels (-1 edges)\n";
        std::cout << "Width: 0 nodes\n";
        std::cout << "Verification: empty tree, no nodes to visit\n";
        return;
    }

    std::cout << "Nodes per level: ";
    for (std::size_t i = 0; i < report.levels.size(); i++) {
        if (i > 0)
            std::cout << ", ";

        std::cout << report.levels[i].values.size();
    }
    std::cout << "\n";

    std::cout << "Total nodes: " << tree.size() << "\n";
    std::cout << "Height: " << tree.heightLevels() << " levels (" << tree.heightEdges() << " edges)\n";
    std::cout << "Width: " << report.width << " node" << (report.width == 1 ? "" : "s") << "\n";
    std::cout << "Verification: " << report.visitedNodes << " of " << tree.size() << " nodes visited";

    if (everyNodeVisitedOnce(tree, report))
        std::cout << ", each exactly once\n";
    else
        std::cout << ", MISSING OR DUPLICATED NODES\n";
}

bool everyNodeVisitedOnce(const BST &tree, const LevelOrderReport &report)
{
    if (report.visitedNodes != tree.size())
        return false;

    std::vector<int> visited;
    visited.reserve(report.visitedNodes);

    for (const Level &level : report.levels)
        visited.insert(visited.end(), level.values.begin(), level.values.end());

    std::sort(visited.begin(), visited.end());

    return std::adjacent_find(visited.begin(), visited.end()) == visited.end();
}
