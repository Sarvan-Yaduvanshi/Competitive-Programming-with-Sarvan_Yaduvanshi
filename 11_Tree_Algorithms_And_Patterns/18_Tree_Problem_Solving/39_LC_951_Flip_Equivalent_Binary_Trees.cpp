/*
Author: Sarvan Yaduvanshi
Created : 2026-12-03 01:08:50
*/

/*
 * ============================================================================
 *  951. Flip Equivalent Binary Trees
 * ============================================================================
 *  Platform   : LeetCode
 *  Problem No : 951
 *  Difficulty : Medium
 *  Topics     : Tree, Depth-First Search, Binary Tree
 *  Companies  : Amazon, Microsoft, Google, Meta, Apple, Bloomberg, Adobe
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  For a binary tree T, we can define a flip operation as follows: choose
 *  any node, and swap the left and right child subtrees.
 *
 *  A binary tree X is flip equivalent to a binary tree Y if and only if we
 *  can make X equal to Y after some number of flip operations.
 *
 *  Given the roots of two binary trees root1 and root2, return true if the
 *  two trees are flip equivalent or false otherwise.
 *
 * ----------------------------------------------------------------------------
 *  Example 1:
 *
 *      root1:                        root2:
 *
 *              1                             1
 *            /   \                         /   \
 *           2     3                       3     2
 *          / \   /                         \   / \
 *         4   5 6                           6 4   5
 *            / \                                 / \
 *           7   8                               8   7
 *
 *      Flips : at node 1 (children 2,3 -> 3,2)
 *              at node 3 (child 6 moves from left to right)
 *              at node 5 (children 7,8 -> 8,7)
 *
 *  Input  : root1 = [1,2,3,4,5,6,null,null,null,7,8],
 *           root2 = [1,3,2,null,6,4,5,null,null,null,null,8,7]
 *  Output : true
 *  Explanation: We flipped at nodes with values 1, 3, and 5.
 *
 * ----------------------------------------------------------------------------
 *  Example 2:
 *
 *      root1 : (empty tree)        root2 : (empty tree)
 *
 *  Input  : root1 = [], root2 = []
 *  Output : true
 *
 * ----------------------------------------------------------------------------
 *  Example 3:
 *
 *      root1 : (empty tree)        root2 :  1
 *
 *  Input  : root1 = [], root2 = [1]
 *  Output : false
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - The number of nodes in each tree is in the range [0, 100].
 *      - Each tree will have unique node values in the range [0, 99].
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
	// Approach 1: Recursive DFS
	// Time Complexity: O(min(N1, N2)) where N1 and N2 are the number of nodes in the two trees.
	// Space Complexity: O(min(H1, H2)) where H1 and H2 are the heights of the two trees.
	static bool flipEquiv(const TreeNode* root1, const TreeNode* root2) {
		// Handle edge cases where one or both trees are empty
		if (root1 == nullptr || root2 == nullptr)
			return root1 == root2;

		// Recursive DFS function to check flip equivalence
		auto dfs = [&](auto&& self, const TreeNode* node1, const TreeNode* node2) -> bool{
			// Case 1: Both nodes are null, they are equivalent
			if (node1 == nullptr && node2 == nullptr)
				return true;

			// Case 2: One node is null and the other is not, they are not equivalent
			if (node1 == nullptr | node2 == nullptr)
				return false;

			// Case 3: The values of the nodes are different, they are not equivalent
			if (node1->val != node2->val)
				return false;

			// There are two possibilities for the children of the nodes:
			// 1. No flip: Just simple check if the left child of node1 is equivalent to the left child of node2
			// and the right child of node1 is equivalent to the right child of node2.
			const bool noFlip = self(self, node1->left, node1->left) &&
				          self(self, node1->right, node2->right);

			// If no flip is possible, imdiately return true, otherwise check for the flip case.
			if (noFlip)
				return true;

			// 2. Flip: Check if the left child of node1 is equivalent to the right child of node2
			// and the right child of node1 is equivalent to the left child of node2
			const bool flip = self(self, node1->left, node2->right) &&
					    self(self, node1->right, node2->left);

			// Return true if either no flip or flip case is satisfied, otherwise return false
			return noFlip || flip;
		};

		return dfs(dfs, root1, root2);
	}

	// Approach 2: Iterative DFS using Stack
	// Time Complexity: O(min(N1, N2)) where N1 and N2 are the number of nodes in the two trees.
	// Space Complexity: O(min(H1, H2)) where H1 and H2 are the heights of the two trees.
	static bool flipEquivIterative(TreeNode* root1, TreeNode* root2){
		// Handle edge cases where one or both trees are empty
		if (root1 == nullptr || root2 == nullptr)
			return root1 == root2;

		stack<pair<TreeNode*, TreeNode*>> stk;
		stk.push({root1, root2});

		while (!stk.empty()){
			auto [node1, node2] = stk.top();
			stk.pop();

			// If both nodes are null, continue to the next pair
			if (node1 == nullptr && node2 == nullptr)
				continue;

			// If one node is null and the other is not, they are not equivalent
			if (node1 == nullptr || node2 == nullptr)
				return false;

			// If the values of the nodes are different, they are not equivalent
			if (node1->val != node2->val)
				return false;

			// There are two possibilities for the children of the nodes:
			// 1. No flip: Just simple check if the left child of node1 is equivalent to the left child of node2
			// and the right child of node1 is equivalent to the right child of node2.
			const bool noFlip = (node1->left && node2->left &&
								node1->left->val == node2->left->val) ||
								(!node1->left && !node2->left);

			// If no flip is possible, push the children of the nodes onto the stack for further comparison
			if (noFlip){
				stk.push({node1->left, node2->left});
				stk.push({node1->right, node2->right});

			// 2. Flip: Check if the left child of node1 is equivalent to the right child of node2
			// and the right child of node1 is equivalent to the left child of node2
			} else {
				stk.push({node1->left, node2->right});
				stk.push({node1->right, node2->left});
			}
		}

		return true; // If all pairs of nodes are equivalent, return true
	}

	// Approach 3: Iterative BFS using Queue
	// Time Complexity: O(min(N1, N2)) where N1 and N2 are the number of nodes in the two trees.
	// Space Complexity: O(min(H1, H2)) where H1 and H2 are the heights of the two trees.
	static bool flipEquivBFS(TreeNode* root1, TreeNode* root2){
		// Handle edge cases where one or both trees are empty
		if (root1 == nullptr || root2 == nullptr)
			return root1 == root2;

		queue<pair<TreeNode*, TreeNode*>> q;
		q.push({root1, root2});

		while (!q.empty()){
			auto [node1, node2] = q.front();
			q.pop();

			// If both nodes are null, continue to the next pair
			if (node1 == nullptr && node2 == nullptr)
				continue;

			// If one node is null and the other is not, they are not equivalent
			if (node1 == nullptr || node2 == nullptr)
				return false;

			// If the values of the nodes are different, they are not equivalent
			if (node1->val != node2->val)
				return false;

			// There are two possibilities for the children of the nodes:
			// 1. No flip: Just simple check if the left child of node1 is equivalent to the left child of node2
			// and the right child of node1 is equivalent to the right child of node2.
			const bool noFlip = (node1->left && node2->left &&
								node1->left->val == node2->left->val) ||
								(!node1->left && !node2->left);

			// If no flip is possible, push the children of the nodes onto the queue for further comparison
			if (noFlip){
				q.push({node1->left, node2->left});
				q.push({node1->right, node2->right});

			// 2. Flip: Check if the left child of node1 is equivalent to the right child of node2
			// and the right child of node1 is equivalent to the left child of node2
			} else {
				q.push({node1->left, node2->right});
				q.push({node1->right, node2->left});
			}
		}

		return true; // If all pairs of nodes are equivalent, return true
	}
};

static void solve(){
	int n, m;
	cout << "Enter number of nodes in the first tree: ";
	cin >> n;

	vector<int> values(n);
	cout << "Enter the values of the nodes (space-separated): ";
	for (int& val : values)
		cin >> val;

	cout << "Enter number of nodes in the second tree: ";
	cin >> m;
	vector<int> values2(m);
	cout << "Enter the values of the nodes (space-separated): ";
	for (int& val : values2)
		cin >> val;

	// Build the first tree and print it
	TreeNode* root = buildTree(values);
	TreeVisualization::printTree(root);

	// Build the second tree and print it
	TreeNode* root2 = buildTree(values2);
	TreeVisualization::printTree(root2);

	// Approach 1: Recursive DFS
	const bool isFlipEquivRecursive = Solution::flipEquiv(root, root2);
	cout << "Are the two trees flip equivalent (Recursive DFS)? " << (isFlipEquivRecursive ? "Yes" : "No") << endl;

	// Approach 2: Iterative DFS using Stack
	const bool isFlipEquivIterative = Solution::flipEquivIterative(root, root2);
	cout << "Are the two trees flip equivalent (Iterative DFS)? " << (isFlipEquivIterative ? "Yes" : "No") << endl;

	// Approach 3: Iterative BFS using Queue
	const bool isFlipEquivBFS = Solution::flipEquivBFS(root, root2);
	cout << "Are the two trees flip equivalent (Iterative BFS)? " << (isFlipEquivBFS ? "Yes" : "No") << endl;
}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}