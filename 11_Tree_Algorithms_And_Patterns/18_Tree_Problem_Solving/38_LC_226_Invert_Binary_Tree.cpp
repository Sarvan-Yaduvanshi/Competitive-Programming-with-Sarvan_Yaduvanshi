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
	// Approach 1: DFS(Recursive)
	// Time Complexity: O(n), where n is the number of nodes in the tree. Each node is visited once.
	// Space Complexity: O(h), where h is the height of the tree. The maximum depth of the recursion stack is equal to the height of the tree.
	static TreeNode* invertTree(TreeNode* root){
		auto dfs = [&](auto&& self, TreeNode* node) -> TreeNode* {
			// Base case: If the current node is null, return null
			if (node == nullptr)
				return nullptr;

			// Swap the left and right children of the current node
			swap(node->left, node->right);

			// Recursively call the function for the left and right children
			self(self, node->left);
			self(self, node->right);

			// Return the current node after inverting its children
			return root;
		};

		return dfs(dfs, root);
	}

	// Approach 2: BFS(Iterative)
	// Time Complexity: O(n), where n is the number of nodes in the tree. Each node is visited once.
	// Space Complexity: O(n), where n is the number of nodes in the tree.
	static TreeNode* invertTreeUseBFS(TreeNode* root){
		if (root == nullptr)
			return root;

		queue<TreeNode*> q;
		q.emplace(root);

		while (!q.empty()){
			const auto node = q.front();
			q.pop();

			// Swap the left and right children of the current node
			swap(node->left, node->right);

			if (node->left != nullptr)
				q.emplace(node->left);

			if (node->right != nullptr)
				q.emplace(node->right);
		}

		return root;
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

	cout << "Original Tree:\n";
	TreeNode* root = buildTree(values);
	TreeVisualization::printTree(root);

	// Invert the binary tree using DFS
	root = Solution::invertTree(root);
	cout << "\nInverted Tree (DFS):\n";
	TreeVisualization::printTree(root);

	// Invert the binary tree back to original using BFS
	root = Solution::invertTreeUseBFS(root);
	cout << "\nInverted Tree back to Original (BFS):\n";
	TreeVisualization::printTree(root);
}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}