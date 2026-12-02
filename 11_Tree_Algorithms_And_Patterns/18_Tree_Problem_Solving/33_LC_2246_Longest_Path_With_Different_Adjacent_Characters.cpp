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

#include <iostream>
#include <vector>
using namespace std;

using vec = vector<int>;
using vvec = vector<vector<int>>;


// Appraoch 1: Bottom-up DFS (Recursive)
static int longestPath(const vec& parent, const string& s) {
	const int n = static_cast<int>(parent.size());

	// Build adjacency list
	vvec adj(n);
	for (int i = 1; i < n; i++)
		adj[parent[i]].emplace_back(i);

	// ans will store the length of the longest path found so far (1->itself)
	int ans = 1;

	// DFS function to compute the longest path starting from a given node
	auto dfs = [&](auto&& self, const int node) -> int {
		int best1 = 0; // Length of the longest path from the current node to a leaf
		int best2 = 0; // Length of the second longest path from the current node to a leaf

		// Explore all children of the current node
		for (const int& child : adj[node]){
			// Recursively compute the longest path from the child node to a leaf
			// Why we call dfs(v) before checking whether the edge is valid.
			// Suppose node u and child v have the same character.
			// We cannot extend a path from v through u.
			// But there might be a very long valid path entirely inside the subtree of v.
			// We must still explore that subtree so that its answer can be considered globally.
			// This is a common mistake to avoid.
			const int child_path = self(self, child);

			// If the character of the child node is the same as the current node, skip it
			if (s[node] == s[child])
				continue;

			// Update the best1 and best2 values based on the length of the path from the child node
			if (child_path > best1){
				best2 = best1;
				best1 = child_path;
			} else if (child_path > best2)
				best2 = child_path;
		}

		// Update the global answer with the longest path found so far
		// The longest path through the current node is 1 (the current node itself) + best1 + best2
		ans = max(ans, 1 + best1 + best2);

		// Return only one branch to the parent
		return 1 + best1;
	};

	dfs(dfs, 0);
	return ans;
}

// Appraoch 2: Bottom-up DFS (Iterative)
static int longestPathIterative(const vec& parent, const string& s) {
	const int n = static_cast<int>(parent.size());

	// Build adjacency list
	vvec adj(n);
	for (int i = 1; i < n; i++)
		adj[parent[i]].emplace_back(i);

	// Step 1: Get an order where parents come before children
	vec order;
	order.reserve(n);
	vec st;
	st.reserve(n);
	st.emplace_back(0);

	while (!st.empty()){
		// Pop the top node from the stack and add it to the order list
		const int node = st.back();
		st.pop_back();

		// Add the current node to the order list, ensuring that parents come before their children
		order.emplace_back(node);

		// Push all children of the current node onto the stack for further processing
		for (const int& child : adj[node])
			st.emplace_back(child);
	}

	// Step 2: Calculate the longest path bottom-up dp
	int ans = 1;
	vec down(n, 1); // down[i] will store the length of the longest path from node i to a leaf

	// Process nodes in reverse order (from leaves to root)
	for (int i = n - 1; i >= 0; i--){
		// Get the current node from the order list
		const int node = order[i];
		int best1 = 0; // Length of the longest path from the current node to a leaf
		int best2 = 0; // Length of the second longest path from the current node to a leaf

		// Explore all children of the current node
		for (const int& child : adj[node]){
			// Recursively compute the longest path from the child node to a leaf
			const int child_path = down[child];

			// If the character of the child node is the same as the current node, skip it
			if (s[node] == s[child])
				continue;

			// Update the best1 and best2 values based on the length of the path from the child node
			if (child_path > best1){
				best2 = best1;
				best1 = child_path;
			} else if (child_path > best2)
				best2 = child_path;
		}

		// Best downward path starting from node is 1 (the current node itself) + best1
		down[node] = 1 + best1;

		// Update the global answer with the longest path found so far
		// The longest path through the current node is 1 (the current node itself) + best1 + best2
		ans = max(ans, 1 + best1 + best2);
	}

	return ans;
}

static void solve() {
	int n; string s;
	cin >> n >> s;

	vector<int> parent(n);
	for (int i = 0; i < n; i++)
		cin >> parent[i];

	// Approach 1: Bottom-Up DFS (Recursive)
	const auto ans = longestPath(parent, s);
	cout << "Bottom-Up DFS (Recursive) : " << ans << "\n";

	// Approach 2: Bottom-Up DFS (Iterative)
	const auto ans2 = longestPathIterative(parent, s);
	cout << "Bottom-Up DFS (Iterative) : " << ans2 << "\n";
}

int main(){
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	solve();
	return 0;
}