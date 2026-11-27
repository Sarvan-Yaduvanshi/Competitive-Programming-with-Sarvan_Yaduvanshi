/*
Author: Sarvan Yaduvanshi
Created : 2026-11-24 09:16:55
*/

/*
 * ============================================================================
 *  2246. Longest Path With Different Adjacent Characters
 * ============================================================================
 *  Platform   : LeetCode
 *  Problem No : 2246
 *  Difficulty : Hard
 *  Topics     : Array, String, Tree, Depth-First Search, Graph,
 *               Topological Sort
 *  Companies  : Amazon, Microsoft, Google, Meta, Apple, Bloomberg, Uber
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  You are given a tree (i.e. a connected, undirected graph that has no
 *  cycles) rooted at node 0 consisting of n nodes numbered from 0 to n - 1.
 *  The tree is represented by a 0-indexed array parent of size n, where
 *  parent[i] is the parent of node i. Since node 0 is the root,
 *  parent[0] == -1.
 *
 *  You are also given a string s of length n, where s[i] is the character
 *  assigned to node i.
 *
 *  Return the length of the longest path in the tree such that no pair of
 *  adjacent nodes on the path have the same character assigned to them.
 *
 * ----------------------------------------------------------------------------
 *  Example 1:
 *
 *      s = "abacbe"   (node : char)  0:a  1:b  2:a  3:c  4:b  5:e
 *
 *                  0(a)
 *                /      \
 *             1(b)      2(a)
 *             /  \        \
 *          3(c)  4(b)     5(e)
 *
 *      Best path : 3(c) -> 1(b) -> 0(a)    (3 nodes, all different
 *                  neighbors: c-b, b-a)
 *      Same length: 0 -> 1 -> 3 (same path read from the top)
 *
 *      Path through 1 using 3 and 4 is NOT allowed: 4(b) has the same
 *      character as its parent 1(b).
 *
 *  Input  : parent = [-1,0,0,1,1,2], s = "abacbe"
 *  Output : 3
 *  Explanation: The longest path where each two adjacent nodes have
 *               different characters in the tree is the path:
 *               0 -> 1 -> 3. The length of this path is 3, so 3 is
 *               returned.
 *               It can be proven that there is no longer path that
 *               satisfies the conditions.
 *
 * ----------------------------------------------------------------------------
 *  Example 2:
 *
 *      s = "aabc"   0:a  1:a  2:b  3:c
 *
 *                  0(a)
 *                / |  \
 *            1(a) 2(b) 3(c)
 *
 *      Best path : 2(b) -> 0(a) -> 3(c)    (3 nodes)
 *      Node 1 is skipped: it has the same character as node 0.
 *
 *  Input  : parent = [-1,0,0,0], s = "aabc"
 *  Output : 3
 *  Explanation: The longest path where each two adjacent nodes have
 *               different characters is the path: 2 -> 0 -> 3. The length
 *               of this path is 3, so 3 is returned.
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - n == parent.length == s.length
 *      - 1 <= n <= 10^5
 *      - 0 <= parent[i] <= n - 1 for all i >= 1
 *      - parent[0] == -1
 *      - parent represents a valid tree.
 *      - s consists of only lowercase English letters.
 * ============================================================================
 */