/*
Author: Sarvan Yaduvanshi
Created : 2026-11-15 17:45:57
*/

/*
 * ============================================================================
 *  106. Construct Binary Tree from Inorder and Postorder Traversal
 * ============================================================================
 *  Platform   : LeetCode
 *  Problem No : 106
 *  Difficulty : Medium
 *  Topics     : Array, Hash Table, Divide and Conquer, Tree, Binary Tree
 *  Companies  : Amazon, Microsoft, Google, Meta, Apple, Bloomberg, Uber
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  Given two integer arrays inorder and postorder where inorder is the
 *  inorder traversal of a binary tree and postorder is the postorder
 *  traversal of the same tree, construct and return the binary tree.
 *
 * ----------------------------------------------------------------------------
 *  Example 1:
 *
 *      inorder   : [9, 3, 15, 20, 7]
 *      postorder : [9, 15, 7, 20, 3]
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
 *          postorder LAST item = 3 is the ROOT.
 *          In inorder, 3 sits at index 1.
 *              Left of it  : [9]         -> left subtree (1 node)
 *              Right of it : [15, 20, 7] -> right subtree (3 nodes)
 *
 *  Input  : inorder = [9,3,15,20,7], postorder = [9,15,7,20,3]
 *  Output : [3,9,20,null,null,15,7]
 *
 * ----------------------------------------------------------------------------
 *  Example 2:
 *
 *      inorder   : [-1]
 *      postorder : [-1]
 *
 *      Built tree:
 *
 *          -1
 *
 *  Input  : inorder = [-1], postorder = [-1]
 *  Output : [-1]
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - 1 <= inorder.length <= 3000
 *      - postorder.length == inorder.length
 *      - -3000 <= inorder[i], postorder[i] <= 3000
 *      - inorder and postorder consist of unique values.
 *      - Each value of postorder also appears in inorder.
 *      - inorder is guaranteed to be the inorder traversal of the tree.
 *      - postorder is guaranteed to be the postorder traversal of the tree.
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
	 *   1. The last value in postorder is always the root of the current subtree.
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
	 *   - Keep a postorder index starting from the last element.
	 *   - For inorder range [inStart, inEnd]:
	 *       a) Take postorder[postIndex] as the root.
	 *       b) Find that value in inorder using the map.
	 *       c) Build the right subtree in [rootIndex + 1, inEnd].
	 *       d) Build the left subtree in [inStart, rootIndex - 1].
	 *
	 * Why build right first:
	 *   - Postorder is processed from right to left.
	 *   - Moving backward produces right-subtree roots before left-subtree roots.
	 *
	 * Why O(n) average time:
	 *   - Each node is read once from postorder.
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
	static TreeNode* buildTree(const vector<int>& inorder, const vector<int>& postorder){
		const int n = inorder.size();

		// Create a map to store the index of each value in the inorder traversal for quick lookup
		unordered_map<int, int> in_position;
		in_position.reserve(n);
		for (int i = 0; i < n; i++)
			in_position[inorder[i]] = i;

		// Initialize the position index to the last element of the postorder array
		int position_index = n - 1;

		// Define a recursive function to build the tree using DFS
		auto dfs = [&](auto&& self, int inStart, int inEnd) -> TreeNode* {
			// Base case: if the start index exceeds the end index, return nullptr (no node to create)
			if (inStart > inEnd)
				return nullptr;

			// Step 1: Get the current root value from the postorder array using the position index
			const int rootVal = postorder[position_index--];

			// Step 2: Create a new TreeNode with the root value
			TreeNode* root = new TreeNode(rootVal);

			// Step 3: Find the index of the root value in the inorder array using the map
			const int inRoot = in_position[rootVal];

			// Step 4: Recursively build the right and left subtrees(First right, then left because of postorder traversal)
			root->right = self(self, inRoot + 1, inEnd);
			root->left = self(self, inStart, inRoot - 1);

			return root;
		};

		return dfs(dfs, 0, n - 1);
	}

	/*
	 * ==========================================================================
	 * Approach 2: Iterative Construction Using a Stack
	 * ==========================================================================
	 *
	 * Core idea:
	 *   - Process postorder backward because the last node is the root.
	 *   - Process inorder backward because the current last inorder node
	 *     is the next node that should be attached while moving upward.
	 *   - The stack stores nodes whose parents or child directions are not
	 *     fully determined yet.
	 *
	 * Algorithm:
	 *   - Create the last postorder node as the root and push it.
	 *   - Set inorderIndex to the last inorder position.
	 *   - For every remaining postorder node from right to left:
	 *       a) Pop nodes whose values match the current inorder value.
	 *       b) Save the last popped node as the parent candidate.
	 *       c) Create the new node from postorder.
	 *       d) If a node was popped, attach the new node as the left child
	 *          of the last popped node.
	 *       e) Otherwise, attach the new node as the right child of the stack top.
	 *       f) Push the new node onto the stack.
	 *
	 * Invariant:
	 *   - The stack contains an ancestor chain while moving backward
	 *     through postorder.
	 *   - inorderIndex marks the next inorder node that is fully processed.
	 *
	 * Time Complexity:
	 *   - O(n), because every postorder node is processed once and every node
	 *     is pushed and popped from the stack at most once.
	 *
	 * Space Complexity:
	 *   - O(h), where h is the height of the tree.
	 *   - O(n) in the worst case for a skewed tree.
	 *   - No extra inorder hash map is required.
	 */
	static TreeNode* buildTreeIterative(const vector<int>& inorder, const vector<int>& postorder){
		if (inorder.empty())
			return nullptr;

		const int n = inorder.size();
		int inIndex = n - 1; // Index for inorder traversal

		// Step 1: Create a root node using the last element of the postorder array and initialize a stack to keep track of nodes
		TreeNode* root = new TreeNode(postorder[n - 1]);
		stack<TreeNode*> st;
		st.push(root);

		for (int i = n  - 2; i >= 0; i--){
			// Track the last popped node to determine where to attach the new node (if null, attach as right child; otherwise, attach as left child)
			TreeNode* last_popped = nullptr;

			// Step 2: Pop nodes from the stack while the top node's value matches the current inorder value,
			// indicating that we are moving up the tree
			while (!st.empty() && st.top()->val == inorder[inIndex]){
				last_popped = st.top();
				st.pop();
				inIndex--;
			}

			// Step 3: Create a new node with the current postorder value and attach it to the appropriate parent node
			TreeNode* newNode = new TreeNode(postorder[i]);

			// Case 1: If last_popped is not null, attach the new node as the left child of the last popped node
			if (last_popped != nullptr)
				last_popped->left = newNode; // Attach as left child if a node was popped

			// Case 2: If last_popped is null, attach the new node as the right child of the top node in the stack
			else
				st.top()->right = newNode; // Otherwise, attach as right child

			st.push(newNode); // Push the new node onto the stack
		}

		return root; // Return the constructed binary tree's root node
	}

};

static void solve(){
	int n, m;

	cout << "Enter number of nodes in inorder tree: ";
	cin >> n;
	vector<int> inorder(n);
	cout << "Enter the values of the nodes (space-separated): ";
	for (int& val : inorder)
		cin >> val;

	cout << "Enter number of nodes in postorder tree: ";
	cin >> m;
	vector<int> postorder(m);
	cout << "Enter the values of the nodes (space-separated): ";
	for (int& val : postorder)
		cin >> val;

	// Approach 1: DFS + unordered_map + Divide and Conquer(Recursion)
	TreeNode* root_combined = Solution::buildTree(inorder, postorder);
	cout << "\nConstructed Binary Tree (DFS + unordered_map + Divide and Conquer):\n";
	TreeVisualization::printTree(root_combined);

	// Approach 2: Iterative + Stack
	TreeNode* root_iterative = Solution::buildTreeIterative(inorder, postorder);
	cout << "\nConstructed Binary Tree (Iterative + Stack):\n";
	TreeVisualization::printTree(root_iterative);
}


int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}