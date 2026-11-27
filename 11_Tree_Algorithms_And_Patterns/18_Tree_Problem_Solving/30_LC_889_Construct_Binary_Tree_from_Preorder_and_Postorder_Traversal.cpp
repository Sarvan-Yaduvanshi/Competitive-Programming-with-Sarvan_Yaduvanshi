/*
Author: Sarvan Yaduvanshi
Created : 2026-11-22 01:11:30
*/

/*
 * ============================================================================
 *  889. Construct Binary Tree from Preorder and Postorder Traversal
 * ============================================================================
 *  Platform   : LeetCode
 *  Problem No : 889
 *  Difficulty : Medium
 *  Topics     : Array, Hash Table, Divide and Conquer, Tree, Binary Tree
 *  Companies  : Amazon, Microsoft, Google, Meta, Apple, Bloomberg, Uber
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  Given two integer arrays, preorder and postorder where preorder is the
 *  preorder traversal of a binary tree of distinct values and postorder is
 *  the postorder traversal of the same tree, reconstruct and return the
 *  binary tree.
 *
 *  If there exist multiple answers, you can return any of them.
 *
 * ----------------------------------------------------------------------------
 *  Example 1:
 *
 *      preorder  : [1, 2, 4, 5, 3, 6, 7]
 *      postorder : [4, 5, 2, 6, 7, 3, 1]
 *
 *      Built tree:
 *
 *                  1
 *                /   \
 *               2     3
 *              / \   / \
 *             4   5 6   7
 *
 *      How it splits:
 *          preorder[0] = 1 is the ROOT (also postorder LAST item).
 *          preorder[1] = 2 is the LEFT child root.
 *          In postorder, 2 sits at index 2, so the left subtree has
 *          2 + 1 = 3 nodes: [4, 5, 2].
 *              Left  : pre [2,4,5]  | post [4,5,2]
 *              Right : pre [3,6,7]  | post [6,7,3]
 *
 *  Input  : preorder = [1,2,4,5,3,6,7], postorder = [4,5,2,6,7,3,1]
 *  Output : [1,2,3,4,5,6,7]
 *
 * ----------------------------------------------------------------------------
 *  Example 2:
 *
 *      preorder  : [1]
 *      postorder : [1]
 *
 *      Built tree:
 *
 *          1
 *
 *  Input  : preorder = [1], postorder = [1]
 *  Output : [1]
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - 1 <= preorder.length <= 30
 *      - 1 <= preorder[i] <= preorder.length
 *      - All the values of preorder are unique.
 *      - postorder.length == preorder.length
 *      - 1 <= postorder[i] <= postorder.length
 *      - All the values of postorder are unique.
 *      - It is guaranteed that preorder and postorder are the preorder
 *        traversal and postorder traversal of the same binary tree.
 *
 * ----------------------------------------------------------------------------
 *  Compare the 3 "Construct Binary Tree" problems:
 *
 *      Problem | Arrays given         | Unique | Root taken from   | Index
 *              |                      | tree?  |                   | moves
 *      --------+----------------------+--------+-------------------+---------
 *      105     | preorder + inorder   | Yes    | preorder FRONT    | forward
 *      106     | inorder + postorder  | Yes    | postorder BACK    | backward
 *      889     | preorder + postorder | No     | preorder FRONT    | ranges
 *              |                      | (any)  | (left root = [+1])|
 *
 *      Problem | Build order      | Split point found by       | Map stores
 *      --------+------------------+----------------------------+-----------
 *      105     | LEFT then RIGHT  | root position in inorder   | inorder pos
 *      106     | RIGHT then LEFT  | root position in inorder   | inorder pos
 *      889     | LEFT then RIGHT  | pre[l+1] position in post  | postorder pos
 *
 *      Problem | Time | Space | Main trap
 *      --------+------+-------+----------------------------------------------
 *      105     | O(n) | O(n)  | build LEFT before RIGHT (shared preIdx)
 *      106     | O(n) | O(n)  | build RIGHT before LEFT (shared postIdx)
 *      889     | O(n) | O(n)  | leaf check first, leftSize = idx - postL + 1
 *
 *      Why 889 is not unique: a node with ONE child can be left or right,
 *      both give the same pre and post arrays. Inorder (105, 106) removes
 *      this doubt, so those two have exactly one answer.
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
	 * Approach 1: unordered_map + Recursion + Divide and Conquer
	 * ==========================================================================
	 *
	 * Core idea:
	 *   1. preorder[0] is the root of the complete binary tree.
	 *   2. In preorder, the next node preorder[preorder_idx] is the left
	 *      child root when the current range has more than one node.
	 *   3. Find this left child root in postorder using its postorder index.
	 *   4. Use the index distance to calculate the size of the left subtree.
	 *   5. Recursively build the left and right subtrees within postorder ranges.
	 *
	 * Why unordered_map:
	 *   - It provides the postorder position of a value in O(1) average time.
	 *   - This avoids searching the postorder array for every recursive call.
	 *
	 * Algorithm:
	 *   - Store postorderValue -> postorderIndex in unordered_map.
	 *   - Initialize preorder_idx = 0.
	 *   - dfs(inStart, inEnd) represents the current postorder range.
	 *   - Take preorder[preorder_idx++] as the current root.
	 *   - If inStart == inEnd, the current node is a leaf.
	 *   - Otherwise, find the left child root as preorder[preorder_idx].
	 *   - Find its postorder index idx.
	 *   - Calculate leftSize = idx - inStart + 1.
	 *   - Build the left subtree in [inStart, inStart + leftSize - 1].
	 *   - Build the right subtree in [inStart + leftSize, inEnd - 1].
	 *
	 * Range meaning:
	 *   - inStart and inEnd track the postorder nodes belonging to the
	 *     current subtree.
	 *   - The left subtree contains leftSize nodes.
	 *   - The right subtree excludes the current root, so inEnd - 1 is used.
	 *
	 * Time Complexity:
	 *   - O(n) on average, where n is the number of nodes.
	 *   - Each preorder node is created once.
	 *   - Each left-child postorder lookup is O(1) on average.
	 *
	 * Space Complexity:
	 *   - O(n) for the postorder unordered_map.
	 *   - O(h) for the recursive call stack, where h is the tree height.
	 *   - O(n) auxiliary space in the worst case for a skewed tree.
	 */
	static TreeNode* constructFromPrePost(const vector<int>& preorder, const vector<int>& postorder){
		// Build a map to store the index of each value in the postorder array
		const int n = postorder.size();
		unordered_map<int, int> in_pos;
		in_pos.reserve(n);
		for (int i = 0; i < n; i++)
			in_pos[postorder[i]] = i;

		// Initialize a global index to keep track of the current position in the preorder array
		int preorder_idx = 0;

		// Recursive function to construct the binary tree
		auto dfs = [&](auto&& self, int inStart, const int inEnd) -> TreeNode*{
			// Base Case: If the current index exceeds the size of the preorder array or
			// if the start index is greater than the end index, return nullptr
			if (preorder_idx >= n || inStart > inEnd)
				return nullptr;

			// Create a root node with the current value from the preorder array and increment the index
			TreeNode* root = new TreeNode(preorder[preorder_idx++]);

			// If the start index is equal to the end index, it means we have reached a leaf node, so return the root
			if (inStart == inEnd)
				return root;

			// Step 1: find the left child root in the preorder array, which is the next value after the current root
			const int leftRoot = preorder[preorder_idx];

			// Step 2: find the index of the left child root in the postorder array using the map
			const int idx = in_pos[leftRoot];

			// Step 3: calculate the size of the left subtree based on the index found in the postorder array
			const int leftSize = idx - inStart + 1;

			// Step 4: Recursively construct the left and right subtrees using the calculated indices
			root->left = self(self, inStart, inStart + leftSize - 1); // left subtree
			root->right = self(self, inStart + leftSize, inEnd - 1);        // right subtree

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
	 *   - Process preorder from left to right.
	 *   - The stack keeps the ancestors whose left/right child is not yet known.
	 *   - Postorder is used only to detect that a top ancestor has been completed.
	 *   - Once an ancestor is matched in postorder, it is popped and the next
	 *     preorder node is attached to the updated tree position.
	 *
	 * Algorithm:
	 *   - Create preorder[0] as the root and push it onto the stack.
	 *   - Initialize post_idx = 0.
	 *   - For each remaining preorder node:
	 *       a) Pop the stack while its top value equals postorder[post_idx].
	 *       b) Increment post_idx after every pop.
	 *       c) Create the new node from preorder[i].
	 *       d) If the stack top has no left child, attach the new node as left.
	 *       e) Otherwise, attach the new node as right.
	 *       f) Push the new node onto the stack.
	 *
	 * Invariant:
	 *   - The stack contains nodes waiting to receive children.
	 *   - Popping is performed when postorder confirms that a subtree is complete.
	 *   - If the stack top already has a left child, the next node becomes right.
	 *
	 * Time Complexity:
	 *   - O(n), because every preorder node is processed once.
	 *   - Every node is pushed onto the stack once and popped at most once.
	 *
	 * Space Complexity:
	 *   - O(h), where h is the height of the tree.
	 *   - O(n) in the worst case for a skewed tree.
	 *   - No unordered_map is used.
	 */
	static TreeNode* constructFromPrePostIterative(const vector<int>& preorder, const vector<int>& postorder){
		const int n = postorder.size();
		int post_idx = 0; // Keep track of the current index in the postorder array

		// Create the root node using the first value in the preorder array and initialize a stack to keep track of the nodes
		TreeNode* root = new TreeNode(preorder[0]);
		stack<TreeNode*> st;
		st.push(root);

		// Iterate through the preorder array starting from the second element
		for (int i = 1; i < n; i++){
			// While the stack is not empty and the value at the top of the stack matches
			// the current value in the postorder array, pop the stack and increment the postorder index
			while (!st.empty() && st.top()->val == postorder[post_idx]){
				st.pop();
				post_idx++;
			}

			// Create a new node using the current value in the preorder array
			TreeNode* node = new TreeNode(preorder[i]);

			// Case 1: If the left child of the node at the top of the stack is null, assign the new node as the left child
			if (st.top()->left == nullptr)
				st.top()->left = node;

			// Case 2: If the left child is not null, assign the new node as the right child
			else
				st.top()->right = node;

			// Push the new node onto the stack to continue building the tree
			st.push(node);
		}

		return root;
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

	cout << "Enter number of nodes in postorder tree: ";
    cin >> m;
	vector<int> postorder(m);
    cout << "Enter the values of the nodes (space-separated): ";
	for (int& val : postorder)
        cin >> val;

	// Approach 1: DFS + unordered_map + Divide and Conquer(Recursion)
	TreeNode* root1 = Solution::constructFromPrePost(preorder, postorder);
    cout << "Constructed Binary Tree from Preorder and Postorder Traversal (Approach 1):" << endl;
    TreeVisualization::printTree(root1);

	// Approach 2: Iterative + Stack
	TreeNode* root2 = Solution::constructFromPrePostIterative(preorder, postorder);
    cout << "Constructed Binary Tree from Preorder and Postorder Traversal (Approach 2):" << endl;
    TreeVisualization::printTree(root2);
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}
