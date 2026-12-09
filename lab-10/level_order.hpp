#pragma once

#include <cstddef>
#include <vector>

#include "bst.hpp"

/*
 * @brief One level of the tree as produced by the level-order traversal.
 */
struct Level {
    int number = 0;           ///< 1 for the root level, 2 for its children, ...
    std::vector<int> values;  ///< Left-to-right values on this level.
};

/*
 * @brief The complete level-order traversal of a tree.
 */
struct LevelOrderReport {
    std::vector<Level> levels;
    int width = 0;                ///< Largest number of nodes on any single level.
    std::size_t visitedNodes = 0; ///< Nodes the traversal actually touched.
};

/*
 * @brief Visits the tree level by level (BFS) using a queue.
 *
 * The queue holds node pointers; each pass drains exactly one level, so the
 * root is Level 1 and every following level is printed on its own line.
 */
LevelOrderReport levelOrder(const BST &tree);

/// Prints "Level N: value value ..." for every level, or a notice if empty.
void printLevelOrder(const LevelOrderReport &report);

/// Prints per-level counts, total nodes, height, width and the visit check.
void printLevelSummary(const BST &tree, const LevelOrderReport &report);

/*
 * @brief Requirement 9: checks that the traversal touched every node once.
 *
 * True when the number of visited nodes equals size() and no value appears
 * twice in the traversal.
 */
bool everyNodeVisitedOnce(const BST &tree, const LevelOrderReport &report);
