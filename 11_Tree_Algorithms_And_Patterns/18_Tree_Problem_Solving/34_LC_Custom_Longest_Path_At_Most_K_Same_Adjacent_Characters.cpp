/*
Author: Sarvan Yaduvanshi
Created : 2026-12-03 00:50:40
*/

/*
 * ============================================================================
 *  Longest Path With At Most K Same-Character Adjacent Pairs
 *  (Variant of LeetCode 2246. Longest Path With Different Adjacent Characters)
 * ============================================================================
 *  Platform   : Custom Variant (based on LeetCode 2246)
 *  Problem No : N/A (custom problem, not on LeetCode)
 *  Difficulty : Hard
 *  Topics     : Tree, Depth-First Search, Dynamic Programming on Trees,
 *               Tree DP with Budget (Knapsack on Tree), Graph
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
 *  assigned to node i, and an integer k.
 *
 *  A pair of adjacent nodes on a path is called a "bad pair" if both nodes
 *  have the same character assigned to them.
 *
 *  Return the number of nodes in the longest path in the tree such that the
 *  path contains AT MOST k bad pairs.
 *
 *  Note: k = 0 means no adjacent pair may share a character. This is the
 *  original problem (LeetCode 2246).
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
 *      Bad edges (same character on both ends):  0-2 (a,a)  and  1-4 (b,b)
 *
 *      Best path : 3(c) -> 1(b) -> 0(a) -> 2(a) -> 5(e)   (5 nodes)
 *      Its bad pairs : only 0-2   -> 1 bad pair, 1 <= k
 *
 *      Path 4 -> 1 -> 0 -> 2 -> 5 also has 5 nodes, but it has 2 bad pairs
 *      (1-4 and 0-2), so it is NOT allowed when k = 1.
 *
 *  Input  : parent = [-1,0,0,1,1,2], s = "abacbe", k = 1
 *  Output : 5
 *  Explanation: The longest path in the whole tree has 5 nodes. The path
 *               3 -> 1 -> 0 -> 2 -> 5 has exactly 1 bad pair (0-2), so it
 *               is valid.
 *
 * ----------------------------------------------------------------------------
 *  Example 2:
 *
 *      s = "aabbbc"   0:a  1:a  2:b  3:b  4:b  5:c
 *
 *      0(a) -> 1(a) -> 2(b) -> 3(b) -> 4(b) -> 5(c)     (a chain)
 *
 *      Bad edges : 0-1 (a,a),  2-3 (b,b),  3-4 (b,b)
 *
 *      Best path : 1 -> 2 -> 3 -> 4 -> 5   (5 nodes)
 *      Its bad pairs : 2-3 and 3-4  -> 2 bad pairs, 2 <= k
 *
 *      The whole chain (6 nodes) has 3 bad pairs, so it is NOT allowed.
 *
 *  Input  : parent = [-1,0,1,2,3,4], s = "aabbbc", k = 2
 *  Output : 5
 *  Explanation: Dropping node 0 removes the bad pair 0-1, leaving 2 bad
 *               pairs. That is the longest path with at most 2 bad pairs.
 *               (With k = 1 the answer would be 3.)
 *
 * ----------------------------------------------------------------------------
 *  Example 3:   (k = 0, same as LeetCode 2246 Example 2)
 *
 *      s = "aabc"   0:a  1:a  2:b  3:c
 *
 *                  0(a)
 *                / |  \
 *            1(a) 2(b) 3(c)
 *
 *      Bad edges : 0-1 (a,a)
 *
 *      Best path : 2(b) -> 0(a) -> 3(c)    (3 nodes, 0 bad pairs)
 *
 *  Input  : parent = [-1,0,0,0], s = "aabc", k = 0
 *  Output : 3
 *  Explanation: With k = 0 node 1 cannot sit next to node 0. The best path
 *               is 2 -> 0 -> 3.
 *
 * ----------------------------------------------------------------------------
 *  Example 4:   (all characters same)
 *
 *      s = "aaaa"   0:a  1:a  2:a  3:a
 *
 *      0(a) -> 1(a) -> 2(a) -> 3(a)     (a chain, every edge is bad)
 *
 *      Best path : any 2 nodes, for example 0 -> 1   (1 bad pair)
 *      Three nodes would need 2 bad pairs, more than k.
 *
 *  Input  : parent = [-1,0,1,2], s = "aaaa", k = 1
 *  Output : 2
 *  Explanation: Every edge is a bad pair, and k = 1 allows only one edge.
 *               (With k = 0 the answer would be 1, a single node.)
 *
 * ----------------------------------------------------------------------------
 *  How this differs from LeetCode 2246:
 *
 *      Rule        | 2246                       | This variant
 *      ------------+----------------------------+--------------------------
 *      Bad pair    | not allowed at all         | allowed, at most k times
 *      Input       | parent, s                  | parent, s, k
 *      k = 0       | -                          | same as 2246
 *      DP state    | dp[node]                   | dp[node][j], j = 0..k
 *      Time        | O(n)                       | O(n * k)
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - n == parent.length == s.length
 *      - 1 <= n <= 10^5
 *      - 0 <= parent[i] <= n - 1 for all i >= 1
 *      - parent[0] == -1
 *      - parent represents a valid tree.
 *      - s consists of only lowercase English letters.
 *      - 0 <= k <= 100
 * ============================================================================
 */

#include <iostream>
#include <vector>
using namespace std;

using vec = vector<int>;
using vvec = vector<vector<int>>;

static void solve(){
	int n; 
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}