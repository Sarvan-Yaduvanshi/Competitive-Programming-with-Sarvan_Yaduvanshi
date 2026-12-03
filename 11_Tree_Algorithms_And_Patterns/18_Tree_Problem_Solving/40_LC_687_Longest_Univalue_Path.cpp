/*
Author: Sarvan Yaduvanshi
Created : 2026-12-03 01:09:52
*/

/*
 * ============================================================================
 *  687. Longest Univalue Path
 * ============================================================================
 *  Platform   : LeetCode
 *  Problem No : 687
 *  Difficulty : Medium
 *  Topics     : Tree, Depth-First Search, Binary Tree
 *  Companies  : Amazon, Microsoft, Google, Meta, Apple, Bloomberg, Adobe
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  Given the root of a binary tree, return the length of the longest path,
 *  where each node in the path has the same value. This path may or may not
 *  pass through the root.
 *
 *  The length of the path between two nodes is represented by the number of
 *  edges between them.
 *
 * ----------------------------------------------------------------------------
 *  Example 1:
 *
 *                  5
 *                /   \
 *               4     5
 *              / \     \
 *             1   1     5
 *
 *      Longest path : 5 -> 5 -> 5   (right side: root 5, its child 5,
 *                                    and that child's right child 5)
 *      Edges        : 2
 *
 *      Path 1 -> 4 -> 1 is NOT valid: values are not all the same.
 *
 *  Input  : root = [5,4,5,1,1,null,5]
 *  Output : 2
 *  Explanation: The shown image shows that the longest path of the same
 *               value (i.e. 5).
 *
 * ----------------------------------------------------------------------------
 *  Example 2:
 *
 *                  1
 *                /   \
 *               4     5
 *              / \     \
 *             4   4     5
 *
 *      Longest path : 4 -> 4 -> 4   (node 4 with its two children 4 and 4,
 *                                    the path goes child -> node -> child)
 *      Edges        : 2
 *
 *      The path does NOT pass through the root 1.
 *      The right side 5 -> 5 has only 1 edge (root 1 breaks the chain).
 *
 *  Input  : root = [1,4,5,4,4,null,5]
 *  Output : 2
 *  Explanation: The shown image shows that the longest path of the same
 *               value (i.e. 4).
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - The number of nodes in the tree is in the range [0, 10^4].
 *      - -1000 <= Node.val <= 1000
 *      - The depth of the tree will not exceed 1000.
 * ============================================================================
 */

#include "../../19_Code_Debugging_And_Dry_Run_Tools/dfs_debugging.h"
#include "../00_Tree_Utilities/01_BinaryTree.h"
#include "../00_Tree_Utilities/02_Print_BinaryTree.h"

/*
 * Definition for a binary tree node.
 * struct TreeNode {
 *   int val;
 *   TreeNode *left;
 *   TreeNode *right;
 *   TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *   TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *   TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
public:
	// Approach 1: Bottom-Up DFS (Depth-First Search)
	// Time Complexity : O(n)
	// Space Complexity: O(h) where h is the height of the tree (due to recursion stack)
	static int longestUnivaluePath(const TreeNode* root){
		int ans = 0;

		// Lambda Bottom-Up DFS function to calculate the longest univalue path
		auto dfs = [&](auto&& self, const TreeNode* node) -> int{
			// Base case: If the node is null, return 0
			if (node == nullptr)
				return 0;

			// Recursive case: Calculate the longest univalue path for left and right children
			int left_path = self(self, node->left);
			int right_path = self(self, node->right);

			// Case 1: If the left child exists and has the same value as the current node, increment left_path
			left_path =
				(!node->left || node->left->val != node->val) ? 0 : left_path + 1;

			// Case 2: If the right child exists and has the same value as the current node, increment right_path
			right_path =
				(!node->right || node->right->val != node->val) ? 0 : right_path + 1;

			// Update the global answer with the maximum path length found so far
			ans = max(ans, left_path + right_path);

			// Return the maximum path length for the current node to its parent
			return max(left_path, right_path);
		};

		dfs(dfs, root);
		return ans;
	}

	// Approach 2: Iterative DFS (Depth-First Search) using a stack
	// Time Complexity : O(n)
	// Space Complexity: O(h) where h is the height of the tree (due to stack)
	static int longestUnivaluePathIterative(TreeNode* root){
		if (root == nullptr)
			return 0;

		// Map to store the length of the longest univalue path for each node
		unordered_map<TreeNode*, int> path_length;
		int ans = 0;

		// Stack to perform iterative DFS, storing pairs of (node, is_visited)
		stack<pair<TreeNode*, bool>> st;
		st.push({root, false}); // Start with the root node, not visited yet

		while (!st.empty()){
			// Pop the top element from the stack
			const auto [node, visited] = st.top();
			st.pop();

			// Case 1: If the node has been visited, calculate the longest univalue path for this node
			if (visited){
				int left_path = 0;
				int right_path = 0;

				// If the left child exists and has the same value as the current node, increment left_path
				if (node->left && node->left->val == node->val)
					left_path = path_length[node->left] + 1;

				// If the right child exists and has the same value as the current node, increment right_path
				if (node->right && node->right->val == node->val)
					right_path = path_length[node->right] + 1;

				// Update the global answer with the maximum path length found so far
				ans = max(ans, left_path + right_path);

				// Store the maximum path length for the current node to its parent
				path_length[node] = max(left_path, right_path);

			// Case 2: If the node has not been visited, push it back onto the stack as visited and push its children onto the stack
			} else{
				// Push the current node back onto the stack as visited (to verify its children later)
				st.emplace(node, true);

				// Push the left child onto the stack if it exists
				if (node->left)
					st.emplace(node->left, false);

				// Push the right child onto the stack if it exists
				if (node->right)
					st.emplace(node->right, false);
			}
		}

		return ans;
	}

};

static void solve(){
	int n;
	cout << "Enter number of nodes in the tree: ";
	cin >> n;

	vector<int> values(n);
	cout << "Enter the values of the nodes (space-separated): ";
	for (int& val : values)
		cin >> val;

	TreeNode* root = buildTree(values);
	TreeVisualization::printTree(root);

	// Approach 1: Bottom-Up DFS (Depth-First Search)
	const int longest_path = Solution::longestUnivaluePath(root);
	cout << "Longest Univalue Path Length: " << longest_path << endl;

	// Approach 2: Iterative DFS (Depth-First Search) using a stack
	const int longest_path_iterative = Solution::longestUnivaluePathIterative(root);
	cout << "Longest Univalue Path Length (Iterative): " << longest_path_iterative << endl;
}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}

// Sample Input:
// Enter number of nodes in the tree: 7
// Enter the values of the nodes (space-separated): 5 4 5 1 1 -1 5
// Sample Output:
// Longest Univalue Path Length: 2

// Sample Input:
// Enter number of nodes in the tree: 26
// Enter the values of the nodes (space-separated): 5 4 5 4 4 5 3 4 4 -1 -1 -1 4 -1 -1 4 -1 -1 4 -1 4 4 -1 -1 4 4
// Sample Output:
// Longest Univalue Path Length: 6

