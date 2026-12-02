/*
Author: Sarvan Yaduvanshi
Created : 2026-12-03 01:01:03
*/

/*
 * ============================================================================
 *  101. Symmetric Tree
 * ============================================================================
 *  Platform   : LeetCode
 *  Problem No : 101
 *  Difficulty : Easy
 *  Topics     : Tree, Depth-First Search, Breadth-First Search,
 *               Binary Tree
 *  Companies  : Amazon, Microsoft, Google, Meta, Apple, Bloomberg, Adobe
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  Given the root of a binary tree, check whether it is a mirror of itself
 *  (i.e., symmetric around its center).
 *
 * ----------------------------------------------------------------------------
 *  Example 1:
 *
 *                  1
 *                /   \
 *               2     2
 *              / \   / \
 *             3   4 4   3
 *
 *      Left side  : 2 -> (3, 4)
 *      Right side : 2 -> (4, 3)     <== exact mirror of the left side
 *
 *  Input  : root = [1,2,2,3,4,4,3]
 *  Output : true
 *
 * ----------------------------------------------------------------------------
 *  Example 2:
 *
 *                  1
 *                /   \
 *               2     2
 *                \     \
 *                 3     3
 *
 *      Left side  : 2 has only a RIGHT child 3
 *      Right side : 2 has only a RIGHT child 3
 *      A mirror would need the right side to have a LEFT child 3.
 *
 *  Input  : root = [1,2,2,null,3,null,3]
 *  Output : false
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - The number of nodes in the tree is in the range [1, 1000].
 *      - -100 <= Node.val <= 100
 *
 * ----------------------------------------------------------------------------
 *  Follow up: Could you solve it both recursively and iteratively?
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
	// Core Idea: A tree is symmetric if the left subtree is a mirror reflection of the right subtree.
	//            Thats means first node of left subtree should be equal to last node of right subtree and so on.
	//            So we can use a recursive function to compare the left and right subtrees.
	// Time Complexity : O(n) where n is the number of nodes in the tree.
	// Space Complexity: O(h) where h is the height of the tree (due to recursion stack).
	static bool isSymmetric(const TreeNode* root) {
		auto dfs = [&](auto&& self, const TreeNode* leftNode, const TreeNode* rightNode) -> bool {
			// Case 1: Both nodes are null, so they are symmetric.
			if (leftNode == nullptr && rightNode == nullptr)
				return true;

			// Case 2: One of the nodes is null, so they are not symmetric.
			if (leftNode == nullptr || rightNode == nullptr)
				return false;

			// Case 3: Both nodes values are not equal, so they are not symmetric.
			if (leftNode->val != rightNode->val)
				return false;

			// Case 4: Recursively check the left subtree of the left node with the right subtree of the right node
			//         and the right subtree of the left node with the left subtree of the right node.
			return self(self, leftNode->left, rightNode->right) &&
				   self(self, leftNode->right, rightNode->left);
		};

		// If the root is null, the tree is symmetric.
		if (root == nullptr)
			return true;

		// Start the recursive DFS with the left and right children of the root.
		return dfs(dfs, root->left, root->right);
	}

	// Approach 2: Iterative BFS
	// Core Idea: We can use a queue to perform a level-order traversal of the tree
	//            and compare the nodes at each level to check for symmetry.
	// Time Complexity : O(n) where n is the number of nodes in the tree.
	// Space Complexity: O(n) where n is the number of nodes in the tree (in the worst case, all nodes are at the same level).
	static bool isSymmetricIterative(const TreeNode* root){
		// If the root is null, the tree is symmetric.
		if (root == nullptr)
			return true;

		// Initialize a queue to store pairs of nodes to compare.
		queue<pair<TreeNode*, TreeNode*>> q;
		q.emplace(root->left, root->right);

		while (!q.empty()) {
			auto [leftNode, rightNode] = q.front();
			q.pop();

			// Case 1: Both nodes are null, so they are symmetric.
			if (leftNode == nullptr && rightNode == nullptr)
				continue;

			// Case 2: One of the nodes is null, so they are not symmetric.
			if (leftNode == nullptr || rightNode == nullptr)
				return false;

			// Case 3: Both nodes values are not equal, so they are not symmetric.
			if (leftNode->val != rightNode->val)
				return false;

			// Case 4: Add the children of the nodes to the queue for further comparison.
			q.emplace(leftNode->left, rightNode->right);
			q.emplace(leftNode->right, rightNode->left);
		}

		// If we have compared all nodes and found them symmetric, return true.
		return true;
	}

	// Approach 3: Iterative DFS
	// Core Idea: We can use a stack to perform a depth-first traversal of the tree
	//            and compare the nodes at each level to check for symmetry.
	// Time Complexity : O(n) where n is the number of nodes in the tree.
	// Space Complexity: O(n) where n is the number of nodes in the tree (in the worst case, all nodes are at the same level).
	static bool isSymmetricIterativeDFS(const TreeNode* root){
		// If the root is null, the tree is symmetric.
		if (root == nullptr)
			return true;

		// Initialize a stack to store pairs of nodes to compare.
		stack<pair<TreeNode*, TreeNode*>> st;
		st.emplace(root->left, root->right);

		while (!st.empty()) {
			auto [leftNode, rightNode] = st.top();
			st.pop();

			// Case 1: Both nodes are null, so they are symmetric.
			if (leftNode == nullptr && rightNode == nullptr)
				continue;

			// Case 2: One of the nodes is null, so they are not symmetric.
			if (leftNode == nullptr || rightNode == nullptr)
				return false;

			// Case 3: Both nodes values are not equal, so they are not symmetric.
			if (leftNode->val != rightNode->val)
				return false;

			// Case 4: Add the children of the nodes to the stack for further comparison.
			st.emplace(leftNode->left, rightNode->right);
			st.emplace(leftNode->right, rightNode->left);
		}

		// If we have compared all nodes and found them symmetric, return true.
		return true;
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

	// Approach 1: Recursive DFS
	const bool isSymmetricRecursive = Solution::isSymmetric(root);
	cout << "Is the tree symmetric (Recursive DFS)? " << (isSymmetricRecursive ? "Yes" : "No") << endl;

	// Approach 2: Iterative BFS
	const bool isSymmetricIterative = Solution::isSymmetricIterative(root);
	cout << "Is the tree symmetric (Iterative BFS)? " << (isSymmetricIterative ? "Yes" : "No") << endl;

	// Approach 3: Iterative DFS
	const bool isSymmetricIterativeDFS = Solution::isSymmetricIterativeDFS(root);
	cout << "Is the tree symmetric (Iterative DFS)? " << (isSymmetricIterativeDFS ? "Yes" : "No") << endl;
}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}