/*
Author: Sarvan Yaduvanshi
Created : 2026-12-03 01:02:17
*/

/*
 * ============================================================================
 *  572. Subtree of Another Tree
 * ============================================================================
 *  Platform   : LeetCode
 *  Problem No : 572
 *  Difficulty : Easy
 *  Topics     : Tree, Depth-First Search, String Matching, Binary Tree,
 *               Hash Function
 *  Companies  : Amazon, Microsoft, Google, Meta, Apple, Bloomberg, Adobe
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  Given the roots of two binary trees root and subRoot, return true if
 *  there is a subtree of root with the same structure and node values of
 *  subRoot and false otherwise.
 *
 *  A subtree of a binary tree tree is a tree that consists of a node in
 *  tree and all of this node's descendants. The tree tree could also be
 *  considered as a subtree of itself.
 *
 * ----------------------------------------------------------------------------
 *  Example 1:
 *
 *      root:        3              subRoot:    4
 *                 /   \                       / \
 *                4     5                     1   2
 *               / \
 *              1   2
 *
 *      The node 4 in root, with ALL its descendants (1, 2), matches subRoot.
 *
 *  Input  : root = [3,4,5,1,2], subRoot = [4,1,2]
 *  Output : true
 *
 * ----------------------------------------------------------------------------
 *  Example 2:
 *
 *      root:        3              subRoot:    4
 *                 /   \                       / \
 *                4     5                     1   2
 *               / \
 *              1   2
 *                 /
 *                0
 *
 *      Node 4 in root has an extra descendant 0 under node 2.
 *      A subtree must match with ALL descendants, so it does not match.
 *
 *  Input  : root = [3,4,5,1,2,null,null,null,null,0], subRoot = [4,1,2]
 *  Output : false
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - The number of nodes in the root tree is in the range [1, 2000].
 *      - The number of nodes in the subRoot tree is in the range [1, 1000].
 *      - -10^4 <= root.val <= 10^4
 *      - -10^4 <= subRoot.val <= 10^4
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
	// Approach: Depth-First Search (DFS) with Tree Comparison
	// Time Complexity: O(m * n), where m is the number of nodes in root and n is the number of nodes in subRoot.
	// In the worst case, we may need to compare every node in root with every node in subRoot.
	// Space Complexity: O(h), where h is the height of the tree.
	static bool isSubtree(const TreeNode* root, TreeNode* subRoot) {
		// Helper function to check if two trees are the same
		auto isSameTree = [&](auto&& self, const TreeNode* root1, const TreeNode* root2) -> bool {
			// Case 1: Both trees are empty also they are same
			if (root1 == nullptr && root2 == nullptr)
				return true;

			// Case 2: One of the trees is empty, but not both
			if (root1 == nullptr || root2 == nullptr)
				return false;

			// Case 3: Both trees are non-empty, check if the values of the current nodes are equal
			if (root1->val != root2->val)
				return false;

			// Recursively check the left and right subtrees
			return self(self, root1->left, root2->left) &&
				   self(self, root1->right, root2->right);
		};

		// Base case: If the main tree is empty, it cannot contain any subtree
		if (root == nullptr)
			return false;

		// Case 1: If the current node's value matches the subRoot's value, check if the trees are the same
		if (root->val == subRoot->val && isSameTree(isSameTree, root, subRoot))
			return true;

		// Case 2: Recursively check the left and right subtrees of the main tree
		return isSubtree(root->left, subRoot) ||
			   isSubtree(root->right, subRoot);
	}
};

static void solve(){
	int n, m;

	cout << "Enter number of nodes in the tree: ";
	cin >> n;
	vector<int> tree(n);
	cout << "Enter the values of the main tree nodes (use -1 for null nodes): ";
	for (int& val : tree)
		cin >> val;

	cout << "Enter number of nodes in the subtree: ";
	cin >> m;
	vector<int> subValues(m);
	cout << "Enter the values of the subtree nodes (use -1 for null nodes): ";
	for (int& val : subValues)
		cin >> val;

	TreeNode* root = buildTree(tree);
	TreeVisualization::printTree(root);

	TreeNode* subRoot = buildTree(subValues);
	TreeVisualization::printTree(subRoot);

	// Approach 1: Depth-First Search (DFS) with Tree Comparison
	const bool result = Solution::isSubtree(root, subRoot);
	cout << "Is the subtree present? " << (result ? "Yes" : "No") << endl;

}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}