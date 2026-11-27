/*
Author: Sarvan Yaduvanshi
Created : 2026-11-15 17:44:40
*/

/*
 * ============================================================================
 *  105. Construct Binary Tree from Preorder and Inorder Traversal
 * ============================================================================
 *  Platform   : LeetCode
 *  Problem No : 105
 *  Difficulty : Medium
 *  Topics     : Array, Hash Table, Divide and Conquer, Tree, Binary Tree
 *  Companies  : Amazon, Microsoft, Google, Meta, Apple, Bloomberg, Uber
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  Given two integer arrays preorder and inorder where preorder is the
 *  preorder traversal of a binary tree and inorder is the inorder traversal
 *  of the same tree, construct and return the binary tree.
 *
 * ----------------------------------------------------------------------------
 *  Example 1:
 *
 *      preorder : [3, 9, 20, 15, 7]
 *      inorder  : [9, 3, 15, 20, 7]
 *
 *      Built tree:
 *
 *                3
 *               / \
 *              9   20
 *                 /  \
 *                15   7
 *
 *      How it splits:
 *          preorder[0] = 3 is the ROOT.
 *          In inorder, 3 sits at index 1.
 *              Left of it  : [9]         -> left subtree (1 node)
 *              Right of it : [15, 20, 7] -> right subtree (3 nodes)
 *
 *  Input  : preorder = [3,9,20,15,7], inorder = [9,3,15,20,7]
 *  Output : [3,9,20,null,null,15,7]
 *
 * ----------------------------------------------------------------------------
 *  Example 2:
 *
 *      preorder : [-1]
 *      inorder  : [-1]
 *
 *      Built tree:
 *
 *          -1
 *
 *  Input  : preorder = [-1], inorder = [-1]
 *  Output : [-1]
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - 1 <= preorder.length <= 3000
 *      - inorder.length == preorder.length
 *      - -3000 <= preorder[i], inorder[i] <= 3000
 *      - preorder and inorder consist of unique values.
 *      - Each value of inorder also appears in preorder.
 *      - preorder is guaranteed to be the preorder traversal of the tree.
 *      - inorder is guaranteed to be the inorder traversal of the tree.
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
	/*
	 * ==========================================================================
	 * Approach 1: Hash Map + Recursion (Divide and Conquer)
	 * ==========================================================================
	 *
	 * Core idea:
	 *   1. The first value in preorder is always the root of the current subtree.
	 *   2. Search that root value in inorder to find the left and right subtrees.
	 *   3. Every node on the left side of the root belongs to the left subtree.
	 *   4. Every node on the right side of the root belongs to the right subtree.
	 *   5. Recursively repeat the same process for both subtrees.
	 *
	 * Why unordered_map:
	 *   - Finding the root position in inorder takes O(1) on average.
	 *   - This avoids scanning the inorder range repeatedly for every node.
	 *
	 * Algorithm:
	 *   - Build an unordered_map from inorder value -> inorder index.
	 *   - Keep a preorder index for the next root.
	 *   - For inorder range [inStart, inEnd]:
	 *       a) Take preorder[preIndex] as the root.
	 *       b) Find that value in inorder using the map.
	 *       c) Build the left subtree in [inStart, rootIndex - 1].
	 *       d) Build the right subtree in [rootIndex + 1, inEnd].
	 *
	 * Why O(n) average time:
	 *   - Each node is read once from preorder.
	 *   - Each map lookup is O(1) on average.
	 *   - The inorder range work is divided between recursive calls.
	 *
	 * Time Complexity:
	 *   - O(n) on average, where n is the number of nodes.
	 *
	 * Space Complexity:
	 *   - O(n) for the inorder hash map.
	 *   - O(h) for the recursive call stack, where h is tree height.
	 *   - O(n) auxiliary space in the worst case for a skewed tree.
	 */
	static TreeNode* buildTree(const vector<int>& preorder, const vector<int>& inorder) {
		const int n = inorder.size();

		// Create a map to store the index of each value in the inorder traversal for quick lookup
		unordered_map<int, int> in_position;
		in_position.reserve(n);
		for (int i = 0; i < n; i++)
			in_position[inorder[i]] = i;

		// Initialize a position index to keep track of the current root in the preorder traversal
		int preorderIndex = 0;

		// Define a recursive function to build the tree using DFS
		auto dfs = [&](auto&& self, int inStart, int inEnd) -> TreeNode* {
			// Base case: if the start index exceeds the end index, return nullptr (no node to create)
			if (inStart > inEnd)
				return nullptr;

			// Step 1: Get the current root value from the preorder traversal and increment the position index
			const int rootVal = preorder[preorderIndex++];

			// Step 2: Create a new TreeNode with the root value
			TreeNode* root = new TreeNode(rootVal);

			// Step 3: Find the index of the root value in the inorder traversal to determine the left and right subtrees
			const int inRoot = in_position[rootVal];

			// Step 4: Recursively build the left and right subtrees using the indices in the inorder traversal
			root->left = self(self, inStart, inRoot - 1); // Build left subtree
			root->right = self(self, inRoot + 1, inEnd);  // Build right subtree

			return root; // Return the constructed subtree rooted at 'root'
		};

		return dfs(dfs, 0, n - 1);
	}

	/*
	 * ==========================================================================
	 * Approach 2: Iterative Construction Using a Stack
	 * ==========================================================================
	 *
	 * Core idea:
	 *   - Preorder tells us the order in which nodes become roots.
	 *   - Inorder tells us which nodes are already fully placed.
	 *   - The stack stores nodes that are waiting for a left/right child.
	 *
	 * Algorithm:
	 *   - Create the first preorder node as the root and push it.
	 *   - For every remaining preorder node:
	 *       a) Pop nodes whose values match the current inorder value.
	 *       b) The last popped node becomes the parent candidate for a right child.
	 *       c) If nodes remain in the stack, the new node is the left child
	 *          of the stack top.
	 *       d) Otherwise, the new node is the right child of the last popped node.
	 *       e) Push the new node for future children.
	 *
	 * Invariant:
	 *   - The stack always contains ancestors that are not yet fully handled.
	 *   - inorderIndex marks the next node that has been completely processed.
	 *
	 * Time Complexity:
	 *   - O(n), because each preorder node is processed once and each node
	 *     is pushed and popped from the stack at most once.
	 *
	 * Space Complexity:
	 *   - O(h), where h is the height of the tree.
	 *   - O(n) in the worst case for a skewed tree.
	 *   - No extra inorder hash map is required.
	 */
	static TreeNode* buildTreeIterative(const vector<int>& preorder, const vector<int>& inorder) {
		if (preorder.empty() || inorder.empty())
			return nullptr;

		// Step 1: Create the root node from the first element of the preorder traversal
		TreeNode* root = new TreeNode(preorder[0]);

		// Step 2: Initialize a stack to keep track of the nodes and a pointer for the inorder traversal
		stack<TreeNode*> st;
		st.push(root);
		int inorderIndex = 0;

		for (int i = 1; i < preorder.size(); i++){
			TreeNode* last_popped = nullptr;   // Variable to keep track of the last popped node from the

			// Keep popping from the stack while the top of the stack matches the current inorder value
			while (!st.empty() && st.top()->val == inorder[inorderIndex]){
				last_popped = st.top();  // Update the last popped node
				st.pop();
				inorderIndex++;
			}

			// Step 3: Create a new node for the current value in the preorder traversal
			TreeNode* newNode = new TreeNode(preorder[i]);

			// Case 1: Build the left child until the stack is empty
			// If the stack is not empty, assign the new node as the left child of the top node in the stack
			if (!st.empty())
				st.top()->left = newNode;  // Assign the new node as the left child of the top node in the stack

			// Case 2: Build the right child after popping from the stack
			// If the stack is empty, assign the new node as the right child of the last popped node(becomes parent of the right child)
			else
				last_popped->right = newNode;

			// Step 4: Push the new node onto the stack for further processing
			st.push(newNode);
		}

		// Return the constructed binary tree rooted at 'root'
		return root;
	}

	// Approach 3: Using pointer arithmetic + Recursion + dfs + Divide and Conquer
	// Time Complexity: Average case: O(n), Worst case: O(n^2) (when the tree is skewed)
	// Space Complexity: O(n) for the recursion stack in the worst case (skewed tree)
	static TreeNode* buildTreeUsedPointer(const vector<int>& preorder, const vector<int>& inorder){
		int n = inorder.size();
		int preIndex = 0;

		// Helper function to build the tree using pointer arithmetic
		auto dfs = [&](auto&& self, int inStart, int inEnd) -> TreeNode*{
			// Base case: if the start index exceeds the end index, return nullptr (no node to create)
			if (inStart > inEnd)
				return nullptr;

			// Step 1: Get the current root value from the preorder traversal and increment the preIndex
			const int rootVal = preorder[preIndex++];

			// Step 2: Create a new TreeNode with the root value
			TreeNode* root = new TreeNode(rootVal);

			// Step 3: Find the index of the root value in the inorder traversal to determine the left and right subtrees
			int idx = inStart;
			while (idx <= inEnd && inorder[idx] != rootVal)
				idx++;

			// Step 4: Recursively build the left and right subtrees using the indices in the inorder traversal
			root->left = self(self, inStart, idx - 1); // Build left subtree
			root->right = self(self, idx + 1, inEnd);  // Build right subtree

			return root; // Return the constructed subtree rooted at 'root'
		};

		return dfs(dfs, 0, n - 1);
	}

};

static void solve(){
	int n, m;
	cout << "Enter number of nodes in preorder tree: ";
	cin >> n;

	vector<int> preorder(n);
	cout << "Enter the values of the nodes (space-separated): ";
	for (int& val : preorder)
		cin >> val;

	cout << "Enter number of nodes in inorder tree: ";
	cin >> m;
	vector<int> inorder(m);
	cout << "Enter the values of the nodes (space-separated): ";
	for (int& val : inorder)
		cin >> val;

	// Approach 1: Using unordered_map + Recursion + dfs + Divide and Conquer
	TreeNode* root_combined = Solution::buildTree(preorder, inorder);
	cout << "Constructed Binary Tree from Preorder and Inorder Traversal:" << endl;
	TreeVisualization::printTree(root_combined);

	// Approach 2: Iterative Use Stack
	TreeNode* root_iterative = Solution::buildTreeIterative(preorder, inorder);
	cout << "Constructed Binary Tree from Preorder and Inorder Traversal (Iterative):" << endl;
	TreeVisualization::printTree(root_iterative);

	// Approach 3: Using pointer arithmetic + Recursion + dfs + Divide and Conquer
	TreeNode* root_pointer = Solution::buildTreeUsedPointer(preorder, inorder);
	cout << "Constructed Binary Tree from Preorder and Inorder Traversal (Pointer Arithmetic):" << endl;
	TreeVisualization::printTree(root_pointer);
}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}