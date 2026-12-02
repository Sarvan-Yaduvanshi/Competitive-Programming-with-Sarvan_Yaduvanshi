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

/*
 * ============================================================================
 * First Observation: Solve Two Separate Questions
 * ============================================================================
 *
 * Question A: What is the new parent of every node?
 *   - For each node x, look at its ANCESTORS IN THE ORIGINAL TREE.
 *   - The closest ancestor with s[ancestor] == s[x] becomes its new parent.
 *   - If no such ancestor exists, x keeps its original parent.
 *
 * Question B: What is the size of every subtree in the changed tree?
 *   - After finding every new parent, build the changed tree.
 *   - Then count each node and all its descendants in that tree.
 *
 * Do not mix these questions:
 *   - Parent changes are all based on the original tree and happen
 *     simultaneously.
 *   - Subtree sizes are calculated only after all new parents are known.
 *
 * ============================================================================
 * Dry Run: Example 2
 * ============================================================================
 *
 *   parent = [-1, 0, 4, 0, 1],  s = "abbba"
 *
 * Original tree:
 *
 *            0(a)
 *           /    \
 *         1(b)   3(b)
 *          |
 *         4(a)
 *          |
 *         2(b)
 *
 * Question A - find new parents using the ORIGINAL tree:
 *   - Node 1 (b): no b-ancestor -> keeps parent 0.
 *   - Node 2 (b): its ancestors are 4(a), 1(b), 0(a).
 *                 Closest b-ancestor is node 1 -> new parent is 1.
 *   - Node 3 (b): no b-ancestor -> keeps parent 0.
 *   - Node 4 (a): closest a-ancestor is node 0 -> new parent is 0.
 *
 *   newParent = [-1, 0, 1, 0, 0]
 *
 * Question B - build the changed tree and count subtrees:
 *
 *            0(a)
 *          /  |  \
 *       1(b) 3(b) 4(a)
 *        |
 *       2(b)
 *
 *   size[2] = 1
 *   size[1] = 1 + size[2] = 2
 *   size[3] = 1, size[4] = 1
 *   size[0] = 1 + size[1] + size[3] + size[4] = 5
 *
 *   Answer: [5, 2, 1, 1, 1]
 *
 * ============================================================================
 * Approach 1: Recursive DFS (Top-Down + Bottom-Up)
 * ============================================================================
 *
 * Phase 1 - top-down DFS on the original tree:
 *   - Build the original tree as an adjacency list.
 *   - Keep last[c], the most recently visited node with character c on the
 *     current root-to-node path.
 *   - When entering node x, last[s[x]] is its closest matching ancestor.
 *   - Save the old last[s[x]], update it to x, visit the children, then restore
 *     the saved value. Restoring is essential: siblings have different paths.
 *   - Record the answer in newParent[x]; this phase does not change the
 *     original tree used to find the other nodes' ancestors.
 *
 * Phase 2 - bottom-up DFS on the changed tree:
 *   - Build modifiedAdj from newParent.
 *   - Start each node's size at 1 for the node itself.
 *   - Add the sizes returned by all children and store the result.
 *
 * Time Complexity: O(n)
 *   - Each node and edge is visited a constant number of times.
 *
 * Space Complexity: O(n)
 *   - Adjacency lists, new-parent data, and answer use O(n) space.
 *   - Recursive call stack uses O(h), where h is tree height; worst case O(n).
 *
 * ============================================================================
 * Why Also Keep an Iterative Approach?
 * ============================================================================
 *
 * The constraint allows n = 100,000. A valid tree can be a chain, making
 * its height h = n. Recursive DFS would then make about 100,000 nested calls,
 * which can exceed the program's call-stack limit in some environments.
 * The iterative approach uses explicit vectors as stacks, so traversal depth
 * is stored in heap-allocated memory rather than the language call stack.
 * It still uses O(n) auxiliary memory; it avoids recursion-depth risk rather
 * than reducing the overall asymptotic space complexity.
 *
 * ============================================================================
 * Approach 2: Iterative DFS (Top-Down + Bottom-Up)
 * ============================================================================
 *
 * Phase 1 - simulate recursive entry/exit events:
 *   - Each stack item is {node, entering}.
 *   - On entry, save the previous last[s[node]] in oldLast[node], determine
 *     newParent[node], and set last[s[node]] = node.
 *   - Push an exit event, then push the children.
 *   - On exit, restore last[s[node]] from oldLast[node]. This exactly mirrors
 *     the recursive approach's path-state restoration.
 *
 * Phase 2 - build the changed tree and create a traversal order:
 *   - Build modifiedAdj from newParent.
 *   - Traverse from the root iteratively, recording parents before children.
 *
 * Phase 3 - accumulate subtree sizes in reverse order:
 *   - Initialize every answer to 1 (each node counts itself).
 *   - Visit the recorded order backwards, so every child is processed before
 *     its parent.
 *   - Add ans[node] to ans[newParent[node]].
 *
 * Time Complexity: O(n)
 *   - Each node and edge is processed a constant number of times.
 *
 * Space Complexity: O(n)
 *   - The adjacency lists, event stack, traversal order, and answer arrays
 *     are all linear in the number of nodes.
 */
static vector<int> findSubtreeSizes(const vector<int>& parent, const string& s) {
	const int n = static_cast<int>(parent.size());

	// Build the adjacency list representation of the tree
	vector<vector<int>> adj(n);
	for (int i = 1; i < n; i++)
		adj[parent[i]].emplace_back(i);

	vector<int> newParent(n, -1); // newParent[i] will store the new parent of node i after changes
	vector<int> last(26, -1);   // last[c] will store the last node encountered with character c during DFS

	// Phase 1: Top-Down DFS to determine the new parents after changes
	auto dfs1 = [&](auto&& self, const int node) -> void {
		// Get the index of the character assigned to the current node
		const int char_idx = s[node] - 'a';

		// Store the previous last node for this character before updating it
		const int old = last[char_idx];

		// Case 1: If there is a previous node with the same character, set it as the new parent
		if (old != -1)
			// Set the new parent of the current node to the last node with the same character
			newParent[node] = old;
		// Case 2: If there is no previous node with the same character, keep the original parent
		else
			newParent[node] = parent[node];

		// Update the last node for this character to the current node (further children latest node with this character)
		last[char_idx] = node;

		// Recursively call DFS for all children of the current node
		for (const auto& child : adj[node])
			self(self, child);

		// Restore the last node for this character to its previous value after returning from DFS
		last[char_idx] = old;
	};

	dfs1(dfs1, 0);

	// Build the modified adjacency list representation of the tree after changes
	vector<vector<int>> modifiedAdj(n);
	for (int i = 1; i < n; i++)
		modifiedAdj[newParent[i]].emplace_back(i);

	// Store the sizes of the subtrees rooted at each node after changes
	vector<int> ans(n, 0);

	// Phase 2: Bottom-Up DFS to calculate the sizes of the subtrees after changes
	auto dfs2 = [&](auto&& self, const int node) -> int {
		// count the current node itself
		int subTreeSize = 1;

		// Recursively calculate the sizes of the subtrees for all children of the current node and add them to the current subtree size
		for (const auto& child : modifiedAdj[node])
			subTreeSize += self(self, child);

		// Store the calculated subtree size for the current node in the answer array
		ans[node] = subTreeSize;

		// Return the size of the subtree rooted at the current node to its parent in the recursion stack
		return subTreeSize;
	};

	dfs2(dfs2, 0);
	return ans;
}

// Approach 2: Iterative DFS (Top-Down + Bottom-Up)
static vector<int> findSubtreeSizesIterative(const vector<int>& parent, const string& s){
	const int n = static_cast<int>(parent.size());

	// STEP 1: Build the original tree
	vector<vector<int>> adj(n);
	for (int i = 1; i < n; i++)
		adj[parent[i]].emplace_back(i);

	// STEP 2: Find the final parent of every node
	// newParent[i] will store the new parent of node i after changes
	vector<int> newParent(n, -1);

	vector<int> last(26, -1);    // last[c] will store the last node encountered with character c during DFS
	vector<int> oldLast(n, -1);    // oldLast[i] will store the previous last node for the character of node i before updating it

	// {node, entering or exiting}
	vector<pair<int, bool>> st;
	st.emplace_back(0, true); // Start DFS from the root node (0) and mark it as entering

	while (!st.empty()){
		// Pop the top element from the stack to process the current node and its state (entering or exiting)
		const auto [node, entering] = st.back();
		st.pop_back();

		// Get the index of the character assigned to the current node
		const int char_idx = s[node] - 'a';

		// Case 1: Entering the node (first time visiting it)
		if (entering) {
			// Save previous path information
			oldLast[node] = last[char_idx];

			// Find the closest matching ancestor (if any) and set it as the new parent of the current node
			if (last[char_idx] != -1)
				newParent[node] = last[char_idx];

			// Case 2: If there is no previous node with the same character, keep the original parent
			else
				newParent[node] = parent[node];

			// Include current node in the path
			last[char_idx] = node;

			// Exit event
			st.emplace_back(node, false);

			// Enter children
			const int sz = static_cast<int>(adj[node].size());
			for (int i = sz - 1; i >= 0; i--)
				st.emplace_back(adj[node][i], true);

		// Case 2: Exiting the node (after processing all its children)
		} else
			// Restore previous path information
			last[char_idx] = oldLast[node];
	}

	// STEP 3: Build the modified tree after changes
	vector<vector<int>> modifiedAdj(n);
	for (int i = 1; i < n; i++)
		modifiedAdj[newParent[i]].emplace_back(i);

	// STEP 4: Get an order where parents come before children
	vector<int> order;
	order.reserve(n);
	vector<int> st2;
	st2.reserve(n);
	st2.emplace_back(0);

	while (!st2.empty()){
		// Pop the top node from the stack and add it to the order list
		const auto node = st2.back();
		st2.pop_back();

		// Add the current node to the order list, ensuring that parents come before their children
		order.emplace_back(node);

		// Push all children of the current node onto the stack for further processing
		for (const int& child : modifiedAdj[node])
			st2.emplace_back(child);
	}

	// STEP 5: Calculate subtree sizes bottom-up
	vector<int> ans(n, 1);
	for (int i = n - 1; i >= 0; i--){
		const int node = order[i];
		if (newParent[node] != -1)
			ans[newParent[node]] += ans[node];
	}

	return ans;
}


static void solve() {
	int n; string s;
	cin >> n >> s;


	vector<int> parent(n);
	for (int i = 0; i < n; i++)
		cin >> parent[i];

	// Approach 1: Top-Down + Bottom-Up DFS (Recursive)
	const auto ans = findSubtreeSizes(parent, s);
	cout << "Top-Down + Bottom-Up DFS (Recursive) : [";
	for (int i = 0; i < n; i++)
		cout << ans[i] << (i < n - 1 ? ", " : "");
	cout << "]\n";

	// Approach 2: Iterative DFS
	const auto ans2 = findSubtreeSizesIterative(parent, s);
	cout << "Iterative DFS (Top-Down + Bottom-Up) : [";
	for (int i = 0; i < n; i++)
		cout << ans2[i] << (i < n - 1 ? ", " : "");
	cout << "]\n";
}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}