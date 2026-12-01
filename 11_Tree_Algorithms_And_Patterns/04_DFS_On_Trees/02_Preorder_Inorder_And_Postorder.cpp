/*
          ╔════════════════════════════════════════════════════╗
          ║          02 — PREORDER, INORDER AND POSTORDER      ║
          ║                  Tree Algorithms                   ║
          ╚════════════════════════════════════════════════════╝

TABLE OF CONTENTS
─────────────────
 1. One walk, three recording points
 2. Binary tree — DFS from a root pointer
 3. Dry run — follow the call at node 2
 4. CP tree — DFS over an adjacency list
 5. When does inorder have a meaning?

══════════════════════════════════════════════════════════════════════
 1. ONE WALK, THREE RECORDING POINTS
══════════════════════════════════════════════════════════════════════

 Use the tree from chapter 01. Start at 1 and explore 2 before 3.

             1                adj[1] = {2, 3}
            / \               adj[2] = {1, 4, 5}
           2   3              adj[3] = {1}
          / \                 adj[4] = {2}
         4   5                adj[5] = {2}

 Imagine pausing the call at node 2. When should it record the 2?

 Preorder    On arrival, before either child.          2  4  5
 Inorder     After its left subtree, before its right. 4  2  5
 Postorder   On departure, after both subtrees.        4  5  2

 Each row describes the same subtree. The recursive calls follow
 the same route in all three cases. Only the recording point moves.

══════════════════════════════════════════════════════════════════════
 2. BINARY TREE — DFS FROM A ROOT POINTER
══════════════════════════════════════════════════════════════════════

 Assume each TreeNode has val, left and right fields. Start with
 dfs(root) and three empty output vectors. A missing child returns
 immediately and contributes no value.

     void dfs(TreeNode* root) {
         if (root == nullptr) return;

         preorder.push_back(root->val);      // Enter this node
         dfs(root->left);
         inorder.push_back(root->val);       // Left subtree finished
         dfs(root->right);
         postorder.push_back(root->val);     // Both subtrees finished
     }

 To collect a single order, keep its push_back and both child calls.

══════════════════════════════════════════════════════════════════════
 3. DRY RUN — FOLLOW THE CALL AT NODE 2
══════════════════════════════════════════════════════════════════════

 Read downward. Each number is appended to the column where it
 appears. At a leaf, both null calls return immediately, so its
 three recording points fit on one row.

 Event                              Preorder    Inorder    Postorder
 ────────────────────────────────────────────────────────────────────
 Enter 1                               1
   Enter 2                             2
     Process leaf 4                    4           4           4
   Resume 2 after its left child                   2
     Process leaf 5                    5           5           5
   Finish 2                                                    2
 Resume 1 after its left subtree                   1
   Process leaf 3                      3           3           3
 Finish 1                                                      1

 Full preorder     1  2  4  5  3
 Full inorder      4  2  5  1  3
 Full postorder    4  5  2  3  1

 Why does 5 precede 1 in inorder? Node 5 belongs to the left
 subtree of 1. The entire call on 2 must finish before the call
 on 1 can reach its middle line.

══════════════════════════════════════════════════════════════════════
 4. CP TREE — DFS OVER AN ADJACENCY LIST
══════════════════════════════════════════════════════════════════════

 Start with dfs(1, 0) and empty output vectors. The input is an
 undirected tree labeled 1 through n. Skip the edge back to the
 parent and explore the remaining neighbors in their listed order.

     void dfs(int u, int parent) {
         preorder.push_back(u);             // Enter u
         for (int v : adj[u]) {
             if (v == parent) continue;
             dfs(v, u);
         }
         postorder.push_back(u);            // Every child finished
     }

 At 2, append 2 to preorder. Skip neighbor 1. Enter and finish 4,
 then enter and finish 5. Only now append 2 to postorder. With the
 lists above, the two output sequences match the dry run exactly.

 Entry is a useful time to pass information downward, such as a
 child's depth. At exit, every child's result is ready, which is
 the right time to finish a subtree size.

══════════════════════════════════════════════════════════════════════
 5. WHEN DOES INORDER HAVE A MEANING?
══════════════════════════════════════════════════════════════════════

 Standard binary-tree inorder needs two distinct child positions.
 A plain adjacency list records neighbors. Even with a chosen root
 and at most two children per node, a single child is ambiguous:

     2          2         Both drawings give adj[2] = {4}.
    /            \
   4              4       Inorder gives 4 2 on the left, 2 4 on the right.

 For a general rooted tree with three children, there are two gaps
 between consecutive children. Preorder and postorder still have
 clear recording points. An inorder-like traversal needs an extra
 rule specifying which gap to use.

 If a CP problem supplies left and right child IDs, use those slots
 directly. With 1-based IDs and 0 meaning “missing”, this is the same
 binary traversal as the pointer version:

     void inorderDfs(int u) {
         if (u == 0) return;
         inorderDfs(leftChild[u]);
         inorder.push_back(u);
         inorderDfs(rightChild[u]);
     }

 Cost for a nonempty tree: each traversal takes Θ(n) time. For
 height h measured in edges, recursion uses Θ(h + 1) stack space.
 Storing a complete output order takes another Θ(n) space.
*/

int main() {
    return 0;
}

