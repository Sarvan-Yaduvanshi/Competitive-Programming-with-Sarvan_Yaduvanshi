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
	// Approach 1: Depth-First Search (DFS) with Tree Comparison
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

	// Approach 2: Depth-First Search(DFS) / Knuth-Morris-Pratt Algorithm (KMP)
	// Time Complexity: O(m + n), where m is the number of nodes in root and n is the number of nodes in subRoot.
	// Space Complexity: O(m + n), where m is the number of nodes in root and n is the number of nodes in subRoot.
	static bool isSubtreeKMP(TreeNode* root, TreeNode* subRoot){
		// Helper function to serialize a tree into a string using pre-order traversal
		auto serialize = [&](auto&& self, const TreeNode* node, string& str) -> void {
			// Case 1: current node is null, so append '#' to so corretly represent the structure of the tree
			if (node == nullptr) {
				str.push_back('#');
				return;
			}

			// Case 2: its separate the values of the nodes with a special character (e.g., '^') to avoid ambiguity
			str.push_back('^');

			// Case 3: Append the value of the current node to the string
			str += to_string(node->val);

			self(self, node->left, str);  // Recursively serialize the left subtree
			self(self, node->right, str); // Recursively serialize the right subtree
		};

		// KMP algorithm to check if pattern exists in text
		auto kmpSearch = [&](const string& text, const string& pattern) -> bool{
			const int n = static_cast<int>(text.size());
			const int m = static_cast<int>(pattern.size());
			vector<int> lps(m, 0); // Longest Prefix Suffix array

			// 1. Build the Longest Prefix Suffix (LPS) table in O(M)
			for (int i = 1, len = 0; i < m; ) {
				// Case 1: If the current character matches, increment both i and len, and set lps[i] to len
				if (pattern[i] == pattern[len])
					lps[i++] = ++len;
				// Case 2: Mismatch-> There may be a smaller prefix/suffix that we can reuse
				else if (len > 0)
					len = lps[len - 1];
				// Case 3: No prefix/suffix to reuse, set lps[i] to 0 and move to the next character
				else
					lps[i++] = 0;
			}

			// 2. Scan text using the LPS table in O(N)
			for (int i = 0, j = 0; i < n; ){
				// Case 1: If the current characters match, increment both i and j and check if we have found the entire pattern
				if (text[i] == pattern[j]){
					++i;
					++j;
					if (j == m) // Found the entire pattern
						return true;

				// Case 2: Mismatch after j matches, use the LPS table to avoid unnecessary comparisons
				} else if (j > 0)
					j = lps[j - 1];
				// Case 3: Mismatch at the beginning, move to the next character in the text
				else
					++i;
			}

			// Case 4: Pattern not found in the text
			return false;
		};

		string rootStr, subRootStr;
		serialize(serialize, root, rootStr);
		serialize(serialize, subRoot, subRootStr);

		// Use KMP algorithm to check if subRootStr is a substring of rootStr
		return kmpSearch(rootStr, subRootStr);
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

	// Approach 2: Depth-First Search(DFS) / Knuth-Morris-Pratt Algorithm (KMP)
	const bool resultKMP = Solution::isSubtreeKMP(root, subRoot);
	cout << "Is the subtree present (KMP)? " << (resultKMP ? "Yes" : "No") << endl;
}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}