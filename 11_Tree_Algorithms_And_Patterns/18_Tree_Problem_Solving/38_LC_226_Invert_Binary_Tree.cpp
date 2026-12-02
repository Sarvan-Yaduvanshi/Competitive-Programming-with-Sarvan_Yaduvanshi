/*
Author: Sarvan Yaduvanshi
Created : 2026-12-03 01:07:27
*/

/*
 * ============================================================================
 *  226. Invert Binary Tree
 * ============================================================================
 *  Platform   : LeetCode
 *  Problem No : 226
 *  Difficulty : Easy
 *  Topics     : Tree, Depth-First Search, Breadth-First Search,
 *               Binary Tree
 *  Companies  : Amazon, Microsoft, Google, Meta, Apple, Bloomberg, Adobe
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  Given the root of a binary tree, invert the tree, and return its root.
 *
 * ----------------------------------------------------------------------------
 *  Example 1:
 *
 *      Before:                    After:
 *
 *            4                          4
 *          /   \                      /   \
 *         2     7                    7     2
 *        / \   / \                  / \   / \
 *       1   3 6   9                9   6 3   1
 *
 *      Every node swaps its LEFT and RIGHT child.
 *
 *  Input  : root = [4,2,7,1,3,6,9]
 *  Output : [4,7,2,9,6,3,1]
 *
 * ----------------------------------------------------------------------------
 *  Example 2:
 *
 *      Before:        After:
 *
 *          2              2
 *         / \            / \
 *        1   3          3   1
 *
 *  Input  : root = [2,1,3]
 *  Output : [2,3,1]
 *
 * ----------------------------------------------------------------------------
 *  Example 3:
 *
 *      (empty tree)
 *
 *  Input  : root = []
 *  Output : []
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - The number of nodes in the tree is in the range [0, 100].
 *      - -100 <= Node.val <= 100
 * ============================================================================
 */