/*
Author: Sarvan Yaduvanshi
Created : 2026-12-03 01:04:23
*/

/*
 * ============================================================================
 *  2415. Reverse Odd Levels of Binary Tree
 * ============================================================================
 *  Platform   : LeetCode
 *  Problem No : 2415
 *  Difficulty : Medium
 *  Topics     : Tree, Depth-First Search, Breadth-First Search,
 *               Binary Tree
 *  Companies  : Amazon, Microsoft, Google, Meta, Apple, Bloomberg, Adobe
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  Given the root of a perfect binary tree, reverse the node values at each
 *  odd level of the tree.
 *
 *      - For example, suppose the node values at level 3 are
 *        [2,1,3,4,7,11,29,18], then it should become
 *        [18,29,11,7,4,3,1,2].
 *
 *  Return the root of the reversed tree.
 *
 *  A binary tree is perfect if all parent nodes have two children and all
 *  leaves are on the same level.
 *
 *  The level of a node is the number of edges along the path between it and
 *  the root node.
 *
 * ----------------------------------------------------------------------------
 *  Example 1:
 *
 *      Before:                       After:
 *
 *              2    level 0                  2
 *            /   \                         /   \
 *           3     5  level 1  (odd)       5     3
 *          / \   / \                     / \   / \
 *         8  13 21 34  level 2          8  13 21 34
 *
 *  Input  : root = [2,3,5,8,13,21,34]
 *  Output : [2,5,3,8,13,21,34]
 *  Explanation:
 *      The tree has only one odd level.
 *      The nodes at level 1 are 3, 5 respectively, which are reversed and
 *      become 5, 3.
 *
 * ----------------------------------------------------------------------------
 *  Example 2:
 *
 *      Before:        After:
 *
 *          7              7
 *         / \            / \
 *       13   11        11   13      level 1 (odd) reversed
 *
 *  Input  : root = [7,13,11]
 *  Output : [7,11,13]
 *  Explanation:
 *      The nodes at level 1 are 13, 11, which are reversed and become
 *      11, 13.
 *
 * ----------------------------------------------------------------------------
 *  Example 3:
 *
 *      Level 0 : [0]                                   (even, unchanged)
 *      Level 1 : [1, 2]                  -> [2, 1]     (odd, reversed)
 *      Level 2 : [0, 0, 0, 0]                          (even, unchanged)
 *      Level 3 : [1, 1, 1, 1, 2, 2, 2, 2]
 *                                -> [2, 2, 2, 2, 1, 1, 1, 1]  (odd, reversed)
 *
 *  Input  : root = [0,1,2,0,0,0,0,1,1,1,1,2,2,2,2]
 *  Output : [0,2,1,0,0,0,0,2,2,2,2,1,1,1,1]
 *  Explanation:
 *      The odd levels have non-zero values.
 *      The nodes at level 1 were 1, 2, and are 2, 1 after the reversal.
 *      The nodes at level 3 were 1, 1, 1, 1, 2, 2, 2, 2, and are
 *      2, 2, 2, 2, 1, 1, 1, 1 after the reversal.
 *
 * ----------------------------------------------------------------------------
 *  Level numbering (edges from the root, root is level 0):
 *      level 0 -> even, level 1 -> ODD, level 2 -> even, level 3 -> ODD ...
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - The number of nodes in the tree is in the range [1, 2^14].
 *      - 0 <= Node.val <= 10^5
 *      - root is a perfect binary tree.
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
	static TreeNode* reverseOddLevels(TreeNode* root) {
		auto dfs = [&](auto&& self, TreeNode* leftNode, TreeNode* rightNode, const int depth) -> void {
			// Base case: If either leftNode or rightNode is nullptr, return
			if (leftNode == nullptr || rightNode == nullptr)
				return;

			// If the current depth is odd, swap the values of leftNode and rightNode
			if (depth & 1)
				swap(leftNode->val, rightNode->val);

			// Two possible pairs of children to traverse:
			// 1. leftNode->left with rightNode->right (reverse the left subtree with the right subtree)
			// 2. leftNode->right with rightNode->left (reverse the right subtree with the left subtree)
			self(self, leftNode->left, rightNode->right, depth + 1);
			self(self, leftNode->right, rightNode->left, depth + 1);
		};

		if (root == nullptr)
			return root;

		// Start the DFS traversal from the left and right children of the root at depth 1
		dfs(dfs, root->left, root->right, 1);

		// Return the root of the modified tree
		return root;
	}

	// Approach 2: BFS(Iterative)
	// Time Complexity: O(n), where n is the number of nodes in the tree.
	// Space Complexity: O(n), where n is the number of nodes in the tree.
	static TreeNode* reverseOddLevelsUseBfs(TreeNode* root){
		if (root == nullptr)
			return root;

		queue<TreeNode*> q;
		q.emplace(root);
		bool is_oddLevel = false; // Flag to track whether the current level is odd or even

		while (!q.empty()){
			const size_t sz = q.size();
			vector<TreeNode*> oddLevel; // Vector to store nodes at the current odd level
			oddLevel.reserve(sz);

			for (size_t i = 0; i < sz; i++){
				const auto node = q.front();
				q.pop();

				// If the current level is odd, add the node to the oddLevel vector
				if (is_oddLevel)
					oddLevel.emplace_back(node);

				if (node->left != nullptr)
					q.push(node->left);

				if (node->right != nullptr)
					q.push(node->right);
			}

			// If the current level is odd, reverse the values of the nodes in the oddLevel vector
			const int n = static_cast<int>(oddLevel.size());
			for (int i = 0; i < n / 2; i++)
				// Swap the values of the nodes at the current odd level
				swap(oddLevel[i]->val, oddLevel[n - i - 1]->val);

			// Toggle the is_oddLevel flag for the next level
			is_oddLevel = !is_oddLevel;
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

	// cout << "Original Tree:\n";
	TreeNode* root = buildTree(values);
	TreeVisualization::printTree(root);

	// Approach 1: DFS(Recursive)
	root = Solution::reverseOddLevels(root);
	cout << "\nTree after reversing odd levels (DFS):\n";
	TreeVisualization::printTree(root);

	// Rebuild the tree to its original state for the next approach
	root = buildTree(values);

	// Approach 2: BFS(Iterative)
	root = Solution::reverseOddLevelsUseBfs(root);
	cout << "\nTree after reversing odd levels (BFS):\n";
	TreeVisualization::printTree(root);

}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}