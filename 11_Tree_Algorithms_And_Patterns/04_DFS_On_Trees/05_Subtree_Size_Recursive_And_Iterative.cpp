/*
╔══════════════════════════════════════════════════════════════════╗
║       05 — SUBTREE SIZE: RECURSIVE AND ITERATIVE DFS             ║
║       Zero to GM Level — Tree Traversals                         ║
╚══════════════════════════════════════════════════════════════════╝

 TABLE OF CONTENTS
 ─────────────────
 1. What exactly are we counting?
 2. Recursive DFS: what a child returns
 3. Iterative DFS: when a count becomes final
 4. Reading answers from the counts
 5. Complexity and contest constraints
 6. Four C++ templates and a runnable example
 7. Practice problems

═══════════════════════════════════════════════════════════════════
 1. WHAT EXACTLY ARE WE COUNTING?
═══════════════════════════════════════════════════════════════════

              1             Use chapter 04's tree, rooted at 1.
            /   \           The subtree of 2 contains {2, 4, 5}.
           2     3          Its size is 3. Its proper descendant
          / \   / \         count is 2. Each node counts once,
         4   5 6   7        whatever value it holds.

     size[v] = 1 + sum of size[c] over the children c of v

 The 1 counts v. Each descendant belongs to exactly one child's
 subtree: its path from v starts with exactly one child edge.
 This is why addition counts every node once. A leaf has an empty
 child sum, so its size is 1. A missing binary child contributes 0.

 In a pointer tree the root and children are given. With undirected
 edges choose a root first: if we root the picture at 4, node 2's
 subtree contains all six vertices on its side of edge (4,2).
 Changing sibling order alone leaves every size unchanged.

═══════════════════════════════════════════════════════════════════
 2. RECURSIVE DFS: WHAT A CHILD RETURNS
═══════════════════════════════════════════════════════════════════

 Contract: a call stores and returns the size of its entire subtree.
 Start its local total at 1. After each child returns, add that
 child's finished count. When the loop ends, the total is final.

 Call finishing       Calculation                  Stored size
 ─────────────────────────────────────────────────────────────
 4, then 5            1 each                       1, 1
 2                    1 + size[4] + size[5]        3
 6, then 7            1 each                       1, 1
 3                    1 + size[6] + size[7]        3
 1                    1 + size[2] + size[3]        7

 The call for 2 stays alive while 4 runs. Its local total changes
 from 1 to 2 when 4 returns, then to 3 when 5 returns. That 3 flows
 up to node 1. Adding just 1 per child would count immediate children
 and miss their descendants. At node 1 it would give 3 instead of 7.

═══════════════════════════════════════════════════════════════════
 3. ITERATIVE DFS: WHEN A COUNT BECOMES FINAL
═══════════════════════════════════════════════════════════════════

 Root pointer — push right, then left. The left child comes off the
 stack first. Save each popped pointer in order; scan order backward
 to read each child's stored size before writing its parent's size.
 Section 6A traces both passes.

 CP adjacency list — the runnable sample numbers the same drawing
 from 0 through 6 (subtract 1 from each label). Its parent array is
 [-1, 0, 0, 1, 1, 2, 2]. The code pushes children in list order, so
 the higher-numbered sibling comes off the stack first.

 Discovery order         0  2  6  5  1  4  3
 Reverse scan            3  4  1  5  6  2  0      (start each size at 1)

 Node processed     Transfer to parent          Parent's new size
 3, then 4          add 1, then 1 to node 1     2, then 3
 1                  add 3 to node 0             4
 5, then 6          add 1, then 1 to node 2     2, then 3
 2                  add 3 to node 0             7
 0                  root has no parent          final root size = 7

═══════════════════════════════════════════════════════════════════
 4. READING ANSWERS FROM THE COUNTS
═══════════════════════════════════════════════════════════════════

 Question                            Answer after one traversal
 ──────────────────────────────────────────────────────────────────
 How many proper descendants of v?    size[v] - 1
 How many vertices outside v?         n - size[v]
 Cut edge (parent, child)?            size[child] and n - size[child]
 Remove v itself?                     One part of size[c] per child;
                                      parent side n - size[v], if v
                                      has a parent.

 Example: removing node 2 leaves parts of sizes 1, 1 and 4. Their
 sum is 6 because node 2 itself was removed. Cutting only (1,2)
 keeps both endpoints and gives parts of sizes 3 and 4.

 Chapter 04 cross-check: a preorder slice [first[v], past[v]) has
 size past[v] - first[v]. With a clock incremented at BOTH entry
 and exit, size = (tout[v] - tin[v] + 1) / 2. For node 3 the slice
 [4,7) and event interval [7,12] both give 3.

 A stored size answers a query in O(1) for the same rooted tree.
 Changing node values preserves counts. Attaching one leaf increases
 the size of each ancestor on its path to the root by one.

═══════════════════════════════════════════════════════════════════
 5. COMPLEXITY AND CONTEST CONSTRAINTS
═══════════════════════════════════════════════════════════════════

 All four templates take Θ(n) time. Recounting each subtree from
 scratch on a chain would visit n + (n-1) + ... + 1 nodes: Θ(n²).

 Method                       Working space beyond stored answers
 ──────────────────────────────────────────────────────────────────
 Binary / CP recursive        O(h + 1) call frames, h in edges
 Binary two-pass DFS          Θ(n) saved pointers; O(h + 1) stack
 CP reverse scan              O(n) for parents, order and stack

 Keeping every answer takes Θ(n) additional integer slots, either
 one field per node or one array. Both CP functions also build Θ(n)
 child lists and entries in total, so each uses Θ(n) extra space.

 Example input                Recursive depth       Iterative choice
 ──────────────────────────────────────────────────────────────────
 Single vertex                One real node         Both give 1
 Complete binary, n ≤ 10^6    ≤ 20 real nodes       Either fits shallow depth
 Chain, n = 200,000           200,000 real nodes    Use an explicit stack
 Star, root at center, n ≥ 2  Two real nodes        CP stack can hold n-1 leaves

 C++ has no portable safe recursion cutoff. Read the height bound;
 when only n is bounded, consider a chain. These templates assume
 sizes fit in int. For products such as s * (n - s), promote before
 multiplying: 1LL * s * (n - s).

═══════════════════════════════════════════════════════════════════
 6. FOUR C++ TEMPLATES
═══════════════════════════════════════════════════════════════════
 6A. DSA — binary-tree reference templates

 TreeNode has left and right child pointers and an integer subtreeSize.
 Both methods store a count in every node and return the root's count.

 static int binaryRecursive(TreeNode* root) {
     if (root == nullptr) return 0;

     const int left = binaryRecursive(root->left);
     const int right = binaryRecursive(root->right);
     root->subtreeSize = 1 + left + right;
     return root->subtreeSize;
 }

 Recursive dry run (labels 1..7 from the drawing):
 At 4, both null calls return 0, so 4 stores and returns 1. The call
 at 2 saves that return in left, then calls 5 and saves 1 in right.
 Node 2 stores 3 and returns it to 1. The right subtree repeats the
 calculation at 3. Node 1 now has left = 3 and right = 3, so it stores 7.
 Write order: 4, 5, 2, 6, 7, 3, 1.

 static int binaryIterative(TreeNode* root) {
     if (root == nullptr) return 0;

     std::vector<TreeNode*> order;
     std::vector<TreeNode*> st{root};
     while (!st.empty()) {
         TreeNode* node = st.back();
         st.pop_back();
         order.emplace_back(node);
         if (node->right != nullptr) st.emplace_back(node->right);
         if (node->left != nullptr) st.emplace_back(node->left);
     }

     const int sz = static_cast<int>(order.size());
     for (int i = sz - 1; i >= 0; --i) {
         TreeNode* node = order[i];
         const int leftSize = node->left ? node->left->subtreeSize : 0;
         const int rightSize = node->right ? node->right->subtreeSize : 0;
         node->subtreeSize = 1 + leftSize + rightSize;
     }
     return root->subtreeSize;
 }

 Iterative dry run (same labels; stack top at right):
 Pop and append      1       2       4      5     3       6     7
 Stack after push    [3,2]   [3,5,4] [3,5]  [3]   [7,6]   [7]   []

 Read order backward. Every child appeared after its parent during
 discovery, so both child fields are ready when a parent reads them.

 Node being written      7   6   3   5   4   2   1
 Left child size         0   0   1   0   0   1   3
 Right child size        0   0   1   0   0   1   3
 Stored subtreeSize      1   1   3   1   1   3   7

 6B. CP — runnable adjacency-list example (root 0, n >= 1)
*/

#include <iostream>
#include <vector>
using namespace std;

// Approach 1: Recursive DFS
// Time Complexity: O(n)
// Space Complexity: O(H) where H is the height of the tree (due to recursion stack)
static vector<int> findSubtreeSizes(const vector<int>& parent) {
    const int n = static_cast<int>(parent.size());

	// Build the adjacency list representation of the tree
    vector<vector<int>> adj(n);
    for (int i = 1; i < n; i++)
        adj[parent[i]].emplace_back(i);

    vector<int> ans(n, 0);

	// Calculate the size of each subtree using DFS
    auto dfs = [&](auto&& self, const int node) -> int {
    	// Count the current node
        int subTreeSize = 1;

    	// Recursively count the size of each child subtree
        for (const auto& child : adj[node])
            subTreeSize += self(self, child);

    	// Store the size of the subtree rooted at the current node
        ans[node] = subTreeSize;

    	// Return the size of the subtree to the parent call
        return subTreeSize;
    };

    dfs(dfs, 0);
    return ans;
}

// Approach 2: Iterative DFS
// Time Complexity: O(n)
// Space Complexity: O(n) for the stack used in DFS
static vector<int> findSubtreeSizesIterative(const vector<int>& parent){
	const int n = static_cast<int>(parent.size());

	// Build the adjacency list representation of the tree
	vector<vector<int>> adj(n);
	for (int i = 1; i < n; i++)
		adj[parent[i]].emplace_back(i);

	// Step 1: Generate a DFS order where parents appear before children.
	vector<int> order;
	order.reserve(n); // Reserve space for n nodes to avoid reallocations
	vector<int> st;
	st.reserve(n); // Reserve space for n nodes to avoid reallocations
	st.emplace_back(0); // Start DFS from the root node (0)


	// Use a stack to perform iterative DFS and record the order of nodes
	while(!st.empty()){
		// Pop the last node from the stack and add it to the order
		int node = st.back();
		st.pop_back();

		// Add the current node to the order of nodes
		order.emplace_back(node);

		// Explore all children of the current node and add them to the stack for further processing
		for(const auto& child : adj[node])
			st.emplace_back(child);
	}

	// Step 2: Reverse the order to process children before parents.
	vector<int> subTreeSize(n, 1);
	const int sz = static_cast<int>(order.size());
    for (int i = sz - 1; i >= 0; i--){
	    const int node = order[i];
    	if (parent[node] != -1) // Ensure the node has a parent before updating its parent's subtree size
        	subTreeSize[parent[node]] += subTreeSize[node];
    }

	return subTreeSize;
}

static void solve() {
	int n; cin >> n;

	vector<int> parent(n);
    for (int i = 0; i < n; i++)
        cin >> parent[i];

	const auto ansRecursive = findSubtreeSizes(parent);
	cout << "Subtree sizes (Recursive DFS): [";
	for (int i = 0; i < n; i++)
		cout << ansRecursive[i] << (i < n - 1 ? ", " : "");
    cout << "]\n";

	const auto ansIterative = findSubtreeSizesIterative(parent);
    cout << "Subtree sizes (Iterative DFS): [";
	for (int i = 0; i < n; i++)
        cout << ansIterative[i] << (i < n - 1 ? ", " : "");
	cout << "]\n";
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}

/*
 Sample Input:
 7
 -1 0 0 1 1 2 2

Sample Output:
    Subtree sizes (Recursive DFS): [7, 3, 3, 1, 1, 1, 1]
    Subtree sizes (Iterative DFS): [7, 3, 3, 1, 1, 1, 1]

═══════════════════════════════════════════════════════════════════
 7. PRACTICE — FOUR USES OF SUBTREE SIZE
═══════════════════════════════════════════════════════════════════

 1. CSES 1674 — Subordinates
	Return each employee's proper descendant count. Direct bosses
	are supplied in the input. A manager with no reports answers 0.
	https://cses.fi/problemset/task/1674/

 2. LeetCode 2265 — Count Nodes Equal to Average of Subtree
	Return (sum, count) from each binary subtree. The count from
	this chapter supplies the denominator at every node.
	https://leetcode.com/problems/count-nodes-equal-to-average-of-subtree/

 3. LeetCode 1145 — Binary Tree Coloring Game
	At the chosen vertex, measure the left, right and parent-side
	regions. Can the second player claim a region larger than n/2?
	https://leetcode.com/problems/binary-tree-coloring-game/

 4. LeetCode 230 — Kth Smallest Element in a BST (follow-up)
	With stored subtree sizes, let L be the current left subtree's
	size. Rank L+1 selects the current node. Smaller ranks go left;
	larger ranks go right with k reduced by L+1. A query takes
	O(h+1); after insertions or deletions update affected counts.
	https://leetcode.com/problems/kth-smallest-element-in-a-bst/
*/