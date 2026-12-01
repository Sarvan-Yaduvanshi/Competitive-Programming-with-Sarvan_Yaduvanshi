/*
Author: Sarvan Yaduvanshi
Created : 2026-11-24 09:07:52
*/

/*
 * ============================================================================
 *  3331. Find Subtree Sizes After Changes
 * ============================================================================
 *  Platform   : LeetCode
 *  Problem No : 3331
 *  Difficulty : Medium
 *  Topics     : Array, Hash Table, String, Tree, Depth-First Search
 *  Companies  : Amazon, Microsoft, Google, Meta, Apple, Bloomberg, Uber
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  You are given a tree rooted at node 0 that consists of n nodes numbered
 *  from 0 to n - 1. The tree is represented by an array parent of size n,
 *  where parent[i] is the parent of node i. Since node 0 is the root,
 *  parent[0] == -1.
 *
 *  You are also given a string s of length n, where s[i] is the character
 *  assigned to node i.
 *
 *  We make the following changes on the tree one time simultaneously for
 *  all nodes x from 1 to n - 1:
 *
 *      - Find the closest node y to node x such that y is an ancestor of x,
 *        and s[x] == s[y].
 *      - If node y does not exist, do nothing.
 *      - Otherwise, remove the edge between x and its current parent and
 *        make node y the new parent of x by adding an edge between them.
 *
 *  Return an array answer of size n where answer[i] is the size of the
 *  subtree rooted at node i in the final tree.
 *
 * ----------------------------------------------------------------------------
 *  Example 1:
 *
 *      s = "abaabc"   (node : char)  0:a  1:b  2:a  3:a  4:b  5:c
 *
 *      Before:                         After:
 *
 *            0(a)                            0(a)
 *           /    \                         /  |  \
 *         1(b)   2(a)                   1(b) 2(a) 3(a)
 *        / | \                          / \
 *     3(a) 4(b) 5(c)                 4(b) 5(c)
 *
 *      Node 3 (a): ancestors 1(b), 0(a) -> closest match is 0.
 *                  Parent changes from 1 to 0.
 *      Node 4 (b): closest match is 1, same as its parent. No change.
 *      Node 2 (a): closest match is 0, same as its parent. No change.
 *
 *  Input  : parent = [-1,0,0,1,1,1], s = "abaabc"
 *  Output : [6,3,1,1,1,1]
 *  Explanation: The parent of node 3 will change from node 1 to node 0.
 *
 * ----------------------------------------------------------------------------
 *  Example 2:
 *
 *      s = "abbba"   0:a  1:b  2:b  3:b  4:a
 *
 *      Before:                         After:
 *
 *            0(a)                            0(a)
 *           /    \                         /  |  \
 *         1(b)   3(b)                   1(b) 3(b) 4(a)
 *          |                             |
 *         4(a)                          2(b)
 *          |
 *         2(b)
 *
 *      Node 4 (a): ancestors 1(b), 0(a) -> closest match is 0.
 *      Node 2 (b): ancestors 4(a), 1(b) -> closest match is 1.
 *      Both changes use the ORIGINAL tree (they happen at the same time).
 *
 *  Input  : parent = [-1,0,4,0,1], s = "abbba"
 *  Output : [5,2,1,1,1]
 *  Explanation:
 *      The following changes will happen at the same time:
 *      - The parent of node 4 will change from node 1 to node 0.
 *      - The parent of node 2 will change from node 4 to node 1.
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - n == parent.length == s.length
 *      - 1 <= n <= 10^5
 *      - 0 <= parent[i] <= n - 1 for all i >= 1.
 *      - parent[0] == -1
 *      - parent represents a valid tree.
 *      - s consists only of lowercase English letters.
 * ============================================================================
 */

#include <iostream>
#include <vector>
#include <string>
using namespace std;

static vector<int> findSubtreeSizes(const vector<int>& parent, const string& s) {
	const int n = static_cast<int>(parent.size());

	vector<vector<int>> adj(n);
	for (int i = 1; i < n; i++)
		adj[parent[i]].emplace_back(i);

	vector<int> newParent(n, -1);
	vector<int> last(26, -1);

	auto dfs1 = [&](auto&& self, const int node) -> void {
		const int char_idx = s[node] - 'a';
		const int old = last[char_idx];

		if (old != -1)
			newParent[node] = old;
		else
			newParent[node] = parent[node];

		last[char_idx] = node;

		for (const auto& child : adj[node])
			self(self, child);

		last[char_idx] = old;
	};

	dfs1(dfs1, 0);

	vector<vector<int>> modifiedAdj(n);
	for (int i = 1; i < n; i++)
		modifiedAdj[newParent[i]].emplace_back(i);

	vector<int> ans(n, 0);

	auto dfs2 = [&](auto&& self, const int node) -> int {
		int subTreeSize = 1;
		for (const auto& child : modifiedAdj[node])
			subTreeSize += self(self, child);

		ans[node] = subTreeSize;
		return subTreeSize;
	};

	dfs2(dfs2, 0);
	return ans;
}


static void solve() {
	int n; string s;
	cin >> n >> s;


	vector<int> parent(n);
	for (int i = 0; i < n; i++)
		cin >> parent[i];

	const auto ans = findSubtreeSizes(parent, s);
	cout << "Subtree sizes after changes: [";
	for (int i = 0; i < n; i++)
		cout << ans[i] << (i < n - 1 ? ", " : "");
	cout << "]\n";
}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}