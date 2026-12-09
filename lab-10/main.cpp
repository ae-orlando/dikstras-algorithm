#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

#include "bst.hpp"
#include "level_order.hpp"

namespace {

// The example from the lab sheet: 50 / 30 70 / 20 40 60 80.
const std::vector<int> kSheetExample = {50, 30, 70, 20, 40, 60, 80};

// 1..15 inserted median-first builds a balanced tree with 4 full levels.
const std::vector<int> kBalancedOrder = {8, 4, 12, 2, 6, 10, 14, 1, 3, 5, 7, 9, 11, 13, 15};

BST buildTree(const std::vector<int> &values)
{
    BST tree;

    for (int value : values)
        tree.insert(value);

    return tree;
}

std::vector<int> ascendingRange(int first, int last)
{
    std::vector<int> values;

    for (int value = first; value <= last; value++)
        values.push_back(value);

    return values;
}

std::vector<int> levelCounts(const LevelOrderReport &report)
{
    std::vector<int> counts;

    for (const Level &level : report.levels)
        counts.push_back(static_cast<int>(level.values.size()));

    return counts;
}

std::vector<std::vector<int>> levelValues(const LevelOrderReport &report)
{
    std::vector<std::vector<int>> values;

    for (const Level &level : report.levels)
        values.push_back(level.values);

    return values;
}

void showTree(const std::string &title, const BST &tree)
{
    std::cout << "== " << title << " ==\n";

    LevelOrderReport report = levelOrder(tree);
    printLevelOrder(report);

    std::cout << "\n";
    printLevelSummary(tree, report);
    std::cout << "\n";
}

void runDemo()
{
    std::cout << "Lab 10 - Level-Order Traversal of a Binary Search Tree\n\n";

    showTree("Sheet example", buildTree(kSheetExample));
    showTree("Balanced tree (values 1-15, inserted median-first)", buildTree(kBalancedOrder));
    showTree("Skewed tree (values 1-15, inserted ascending)", buildTree(ascendingRange(1, 15)));
    showTree("Empty tree", BST());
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

int runTests()
{
    // --- The lab sheet's expected output ----------------------------------
    BST example = buildTree(kSheetExample);
    LevelOrderReport exampleReport = levelOrder(example);

    const std::vector<std::vector<int>> expectedExample = {{50}, {30, 70}, {20, 40, 60, 80}};

    check(levelValues(exampleReport) == expectedExample,
          "sheet example produces exactly the expected level lines");
    check(exampleReport.width == 4, "sheet example width is 4");
    check(example.heightLevels() == 3 && example.heightEdges() == 2,
          "sheet example height is 3 levels (2 edges)");
    check(exampleReport.levels[0].values == std::vector<int>({example.root()->value}),
          "the root is level 1");

    // --- Balanced tree ------------------------------------------------------
    BST balanced = buildTree(kBalancedOrder);
    LevelOrderReport balancedReport = levelOrder(balanced);
    const std::vector<int> balancedCounts = levelCounts(balancedReport);

    check(balanced.size() == 15, "balanced tree holds 15 distinct nodes");
    check(balancedCounts == std::vector<int>({1, 2, 4, 8}),
          "balanced tree has 1, 2, 4, 8 nodes per level");
    check(balancedReport.width == 8, "balanced tree width is 8");
    check(balanced.heightLevels() == 4 && balanced.heightEdges() == 3,
          "balanced tree height is 4 levels (3 edges)");
    check(everyNodeVisitedOnce(balanced, balancedReport),
          "balanced tree visits every node exactly once");

    int visitedSum = 0;
    for (int count : balancedCounts)
        visitedSum += count;
    check(visitedSum == 15, "per-level counts add up to the total node count");

    // --- Skewed tree -------------------------------------------------------
    BST skewed = buildTree(ascendingRange(1, 15));
    LevelOrderReport skewedReport = levelOrder(skewed);

    check(skewed.size() == 15, "skewed tree holds 15 distinct nodes");
    check(skewedReport.levels.size() == 15, "skewed tree has one node per level");
    check(skewedReport.width == 1, "skewed tree width is 1");
    check(skewed.heightLevels() == 15 && skewed.heightEdges() == 14,
          "skewed tree height is 15 levels (14 edges)");
    check(everyNodeVisitedOnce(skewed, skewedReport),
          "skewed tree visits every node exactly once");
    check(balancedReport.width > skewedReport.width, "balanced tree is wider than the skewed tree");

    // --- Empty tree --------------------------------------------------------
    BST empty;
    LevelOrderReport emptyReport = levelOrder(empty);

    check(emptyReport.levels.empty(), "empty tree produces no levels");
    check(emptyReport.width == 0, "empty tree width is 0");
    check(emptyReport.visitedNodes == 0, "empty tree visits 0 nodes");
    check(empty.heightLevels() == 0 && empty.heightEdges() == -1,
          "empty tree height is 0 levels (-1 edges)");
    check(everyNodeVisitedOnce(empty, emptyReport), "empty tree passes the visit check without error");

    // --- Single node -------------------------------------------------------
    BST single;
    single.insert(7);
    LevelOrderReport singleReport = levelOrder(single);

    check(single.size() == 1, "single-node tree has size 1");
    check(levelValues(singleReport) == std::vector<std::vector<int>>({{7}}),
          "single node is the only level");
    check(single.heightLevels() == 1 && single.heightEdges() == 0,
          "single-node tree height is 1 level (0 edges)");

    // --- Duplicates are rejected ------------------------------------------
    BST duplicates;
    check(duplicates.insert(5), "first insert of 5 succeeds");
    check(!duplicates.insert(5), "second insert of 5 is rejected");
    check(duplicates.size() == 1, "rejected duplicate does not change the node count");

    // --- Lookup and BST ordering ------------------------------------------
    check(balanced.contains(1) && balanced.contains(15), "contains finds the smallest and largest values");
    check(!balanced.contains(0) && !balanced.contains(16), "contains rejects values that are not stored");

    const std::vector<int> ordered = balanced.inOrder();
    check(std::is_sorted(ordered.begin(), ordered.end()), "in-order traversal is ascending");
    check(ordered == ascendingRange(1, 15), "in-order traversal contains exactly 1..15");
    check(balanced.inOrder() == skewed.inOrder(),
          "balanced and skewed insertion orders store the same values");

    std::cout << "\n" << testsPassed << " passed, " << testsFailed << " failed\n";

    return testsFailed == 0 ? 0 : 1;
}

} // namespace

int main(int argc, char **argv)
{
    const std::string mode = argc > 1 ? argv[1] : "";

    if (mode == "--test")
        return runTests();

    if (mode == "--help") {
        std::cout << "usage: lab10 [--test]\n";
        std::cout << "  (no flag)  run the level-order demo\n";
        std::cout << "  --test     run the edge-case tests\n";
        return 0;
    }

    runDemo();
    std::cout << "Run with --test to execute the edge-case checks.\n";

    return 0;
}
