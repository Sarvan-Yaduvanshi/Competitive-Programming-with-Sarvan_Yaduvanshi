/*
Author: Sarvan Yaduvanshi
Created : 2026-11-15 17:54:31
*/

/*
 * ============================================================================
 *  1008. Construct Binary Search Tree from Preorder Traversal
 * ============================================================================
 *  Platform   : LeetCode
 *  Problem No : 1008
 *  Difficulty : Medium
 *  Topics     : Array, Stack, Tree, Binary Search Tree, Monotonic Stack,
 *               Binary Tree
 *  Companies  : Amazon, Microsoft, Google, Meta, Apple, Bloomberg, Uber
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  Given an array of integers preorder, which represents the preorder
 *  traversal of a BST (i.e., binary search tree), construct the tree and
 *  return its root.
 *
 *  It is guaranteed that there is always possible to find a binary search
 *  tree with the given requirements for the given test cases.
 *
 *  A binary search tree is a binary tree where for every node, any
 *  descendant of Node.left has a value strictly less than Node.val, and any
 *  descendant of Node.right has a value strictly greater than Node.val.
 *
 *  A preorder traversal of a binary tree displays the value of the node
 *  first, then traverses Node.left, then traverses Node.right.
 *
 * ----------------------------------------------------------------------------
 *  Example 1:
 *
 *      preorder : [8, 5, 1, 7, 10, 12]
 *
 *      Built tree:
 *
 *                  8
 *                /   \
 *               5     10
 *              / \      \
 *             1   7      12
 *
 *      How it splits:
 *          8 is the ROOT (first item).
 *          Values < 8  : [5, 1, 7]  -> left subtree
 *          Values > 8  : [10, 12]   -> right subtree
 *
 *  Input  : preorder = [8,5,1,7,10,12]
 *  Output : [8,5,10,1,7,null,12]
 *
 * ----------------------------------------------------------------------------
 *  Example 2:
 *
 *      preorder : [1, 3]
 *
 *      Built tree:
 *
 *          1
 *           \
 *            3
 *
 *      3 > 1, so 3 goes to the RIGHT of 1.
 *
 *  Input  : preorder = [1,3]
 *  Output : [1,null,3]
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - 1 <= preorder.length <= 100
 *      - 1 <= preorder[i] <= 1000
 *      - All the values of preorder are unique.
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
	// Approach 1: Using Stack(Iterative)
	static TreeNode* bstFromProorderUseStack(const vector<int>& preorder){
		// if the preorder is empty, return nullptr
		if (preorder.empty())
			return nullptr;

		// Create the root node with the first value in the preorder array
		TreeNode* root = new TreeNode(preorder[0]);
		stack<TreeNode*> st; // Stack to keep track of the nodes
		st.push(root);       // Push the root node onto the stack

		// Iterate through the remaining values in the preorder array
		for (int i = 1; i < preorder.size(); i++){
			// Create a new node for the current value
			auto node = new TreeNode(preorder[i]);
			TreeNode* last_popped = nullptr; // Track the last popped node from the stack

			// Monotonic Descreasing Stack: Pop nodes from the stack until we find a node with a value greater than the current node's value
			while (!st.empty() && st.top()->val < node->val){
				last_popped = st.top(); // store last before popping
				st.pop();
			}

			// Case 1: if last_popped not nullptr than means current value is greater than last popped value,
			// so it should be the right child of last popped node
			if (last_popped != nullptr)
				last_popped->right = node;
			// Case 2: if last_popped is nullptr than means current value is less than the top of stack value,
			// so it should be the left child of the top of stack node
			else
				st.top()->left = node;

			//	push the current node onto the stack for future comparisons
			st.push(node);
		}

		return root;
	}

	// Approach 2: Using Recursion
	static TreeNode* bstFromProorderUseRecursive(const vector<int>& preorder){
		// if the preorder is empty, return nullptr
		if (preorder.empty())
			return nullptr;

		// Initialize an index to keep track of the current position in the preorder array
		int idx = 0;

		// Recursive function to construct the BST
		auto dfs = [&](auto&& self, const int lower, const int upper) -> TreeNode* {
			// Base case: if the index has reached the end of the preorder array, return nullptr
			if (idx == preorder.size())
				return nullptr;

			// Create a new node with the current value in the preorder array
			const int val = preorder[idx];

			// Check if the current value is within the valid range (lower, upper) for a BST node
			if (val < lower || val > upper)
				return nullptr;

			// Create a new TreeNode with the current value and increment the index
			TreeNode* root = new TreeNode(val);
			idx++; // Move to the next value in the preorder array

			// Recursively construct the left and right subtrees with updated bounds
			root->left = self(self, lower, val);
			root->right = self(self, val, upper);

			return root;
		};

		// Start the recursive construction of the BST with initial bounds of INT_MIN and INT_MAX 
		return dfs(dfs, INT_MIN, INT_MAX);
	}

};

static void solve(){
	int n;
	cout << "Enter number of nodes in the preorder: ";
	cin >> n;

	vector<int> values(n);
	cout << "Enter the values of the nodes (space-separated): ";
	for (int& val : values)
		cin >> val;

	// Approach 1: Using Stack
	TreeNode* bst1 = Solution::bstFromProorderUseStack(values);
	cout << "BST constructed using Stack approach:\n";
	TreeVisualization::printTree(bst1);

	// Approach 2: Using Recursion
	TreeNode* bst2 = Solution::bstFromProorderUseRecursive(values);
	cout << "BST constructed using Recursive approach:\n";
	TreeVisualization::printTree(bst2);
}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}