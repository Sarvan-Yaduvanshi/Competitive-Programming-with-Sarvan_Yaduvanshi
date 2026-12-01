/*
          ╔════════════════════════════════════════════════════╗
          ║          01 — DFS INTRODUCTION AND MECHANICS       ║
          ║                  Tree Algorithms                   ║
          ╚════════════════════════════════════════════════════╝

TABLE OF CONTENTS
─────────────────
 1. Depth-first search on a tree
 2. Two recursive templates: child pointers and adjacency lists
 3. A dry run of the call stack
 4. Local variables and shared state
 5. When DFS needs a visited array
 6. Complexity and contest constraints

══════════════════════════════════════════════════════════════════════
 1. DEPTH-FIRST SEARCH ON A TREE
══════════════════════════════════════════════════════════════════════

 Depth-first search (DFS) follows one child and explores its entire
 subtree before moving to the next child. Choosing a starting vertex
 gives an undirected tree a root. Each other vertex has one parent,
 the neighbor on its unique path back to the root.

 Use this tree throughout. Read each adjacency list from left to right.

             1                adj[1] = {2, 3}
            / \               adj[2] = {1, 4, 5}
           2   3              adj[3] = {1}
          / \                 adj[4] = {2}
         4   5                adj[5] = {2}

 Starting at 1, DFS reaches 4 before 3, even though 3 is closer to
 the root. The call at 1 is still waiting for the subtree of 2.
 Changing the neighbor order can change the traversal order.

══════════════════════════════════════════════════════════════════════
 2. TWO RECURSIVE TEMPLATES
══════════════════════════════════════════════════════════════════════

 A. Binary tree given as a root pointer (common in DSA interviews)
 ──────────────────────────────────────────────────────────────────
 Here the input already identifies the root. A TreeNode holds a value
 and two child pointers. Either child can be missing.

     struct TreeNode {
         int val;
         TreeNode* left = nullptr;
         TreeNode* right = nullptr;
     };

     void dfs(TreeNode* root) {
         if (root == nullptr) return;
         // Preorder: process root->val here to visit before children.
         dfs(root->left);
         // Inorder: process it here to visit between the two children.
         dfs(root->right);
         // Postorder: process it here to visit after both children.
     }

 Call dfs(root) with the pointer supplied by the problem. In each
 call, root points to the root of that particular subtree. In the
 picture, root->left points to node 2 and root->right to node 3.
 At leaf 4 both fields are null, so each child call returns at once.
 An empty tree takes the same base case on the very first call.

 Following only child pointers moves strictly downward in a valid
 binary tree. Each node is reached once without parent or visited
 tracking. Node values may repeat; the pointers identify the nodes.

 B. Undirected tree given as edges (common in competitive programming)
 ─────────────────────────────────────────────────────────────────────
 Assume a nonempty, undirected tree with vertices 1 through n.
 adj is a shared adjacency list containing each edge in both directions.
 Start with dfs(1, 0). Vertex 0 serves as the root's missing parent.

     void dfs(int u, int parent) {
         // Entry: u has been reached.
         for (int v : adj[u]) {
             if (v == parent) continue;
             dfs(v, u);
             // The entire subtree of v has now been explored.
         }
         // Exit: every child of u has finished.
     }

 Why skip the parent? At vertex 4, the list still contains 2.
 Following that edge would take us straight back to the caller.
 Every other neighbor leads to a new subtree because a tree has a
 unique path between any two vertices.

 An edge list gives no intrinsic left or right child. The chosen root
 determines which neighbors are children, and their list order
 determines which subtree DFS explores first. A node can have any
 number of children.

 Where is the base case? A leaf has no child to call. Its loop ends
 after skipping the parent, and the function returns naturally.
 For a one-vertex tree, the root's adjacency list is already empty.

══════════════════════════════════════════════════════════════════════
 3. A DRY RUN OF THE CALL STACK
══════════════════════════════════════════════════════════════════════

 A frame holds one active call's parameters, local state and place
 to resume. The top frame runs while its callers wait below it.

 Event             Active vertices (top at right)    What happens next
 ────────────────────────────────────────────────────────────────────
 Enter 1           [1]                               Call 2
 Enter 2           [1, 2]                            Skip 1, call 4
 Enter 4           [1, 2, 4]                         Skip 2, return
 Return from 4     [1, 2]                            Resume 2, call 5
 Enter 5           [1, 2, 5]                         Skip 2, return
 Return from 5     [1, 2]                            Finish 2's loop
 Return from 2     [1]                               Resume 1, call 3
 Enter 3           [1, 3]                            Skip 1, return
 Return from 3     [1]                               Finish 1's loop
 Return from 1     []                                Traversal complete

 In the pointer version, dfs(4's left child) and dfs(4's right child)
 both return immediately on null. Then the waiting call at node 2
 resumes just after dfs(root->left), with its own root still pointing
 to 2. Its next call follows root->right to 5. In the adjacency-list
 version, the loop at 2 advances to neighbor 5 at the same point.

 Record u at entry (preorder)    1  2  4  5  3
 Record u at exit  (postorder)   4  5  2  3  1

 For this binary tree, recording the node between its left and right
 calls gives inorder: 4  2  5  1  3. The two named child positions
 give that middle visit a precise meaning.

 Reading the active frames from bottom to top gives the path from
 the root to the current vertex. After 4 returns, it has been
 visited even though it no longer appears on that path.

══════════════════════════════════════════════════════════════════════
 4. LOCAL VARIABLES AND SHARED STATE
══════════════════════════════════════════════════════════════════════

 At dfs(v, u), the child's parameters bind to copies of the two
 argument values. For dfs(4, 2), the new frame has u = 4 and
 parent = 2. The waiting frame still has u = 2 and its loop is at
 v = 4. On return, the child's ordinary locals reach the end of their
 lifetime. The caller continues just after dfs(v, u), then advances
 its own loop to v = 5.

 Consider two quantities we might want to observe during the walk.

     int entered = 0;                      // Shared across calls

     void dfs(int u, int parent, int depth) {
         ++entered;                        // One increment per entry
         for (int v : adj[u]) {
             if (v == parent) continue;
             dfs(v, u, depth + 1);         // Child gets its own depth
         }
     }

 Start this version with dfs(1, 0, 0). At entry to 4, depth is 2
 and entered is 3. On return to 2, its depth is still 1 and entered
 is still 3. At entry to 5, depth is 2 again and entered becomes 4.

 depth describes a position on the current path. entered describes
 the traversal so far. Returning from a call leaves writes to shared
 objects in effect. Passing a counter by reference (int& entered)
 also shares one object across frames. Reset a shared visit counter
 to zero before each independent traversal or test case.

══════════════════════════════════════════════════════════════════════
 5. WHEN DFS NEEDS A VISITED ARRAY
══════════════════════════════════════════════════════════════════════

 If the input may contain cycles, a neighbor other than the parent
 can already be on the path. In a triangle, skipping only the parent
 still permits the walk 1 → 2 → 3 → 1. Track discovery explicitly.

     // visited is shared and initially false for every vertex.
     void dfs(int u) {
         visited[u] = true;
         for (int v : adj[u]) {
             if (!visited[v]) dfs(v);
         }
     }

 Mark on entry, before exploring neighbors. Leave the mark in place
 on return so a later edge cannot start a second visit. One call
 explores the component reachable from the start. For a disconnected
 undirected graph, start a new call at each still-unvisited vertex.

══════════════════════════════════════════════════════════════════════
 6. COMPLEXITY AND CONTEST CONSTRAINTS
══════════════════════════════════════════════════════════════════════

 On an adjacency-list tree of n vertices, DFS enters n calls and inspects 2(n − 1)
 adjacency entries. Each edge appears once at each endpoint.
 Time is Θ(n). For a full graph traversal with visited, the same
 counting argument gives Θ(V + E) time with adjacency lists.

 Let h be the greatest root-to-leaf distance in edges. At most h + 1
 real vertices are active together, so the recursive traversal uses
 Θ(h + 1) auxiliary space. The input adjacency lists take Θ(n) space
 separately. A visited array adds Θ(V) space for the graph template.

 The binary template also takes Θ(n) time for a nonempty tree: each
 node makes exactly two child calls, and each null call returns in
 constant time. A null call can add one frame beyond the active
 real vertices, so the stack bound stays Θ(h + 1).

 Tree shape (n vertices)            Peak frames for real vertices
 ────────────────────────────────────────────────────────────────────
 One vertex                         1
 Star rooted at its center, n ≥ 2   2
 Balanced binary tree               Θ(log n) as n grows
 Chain rooted at one end            n

 Reading a constraint such as n ≤ 200,000 means allowing a chain
 with 200,000 active calls unless the problem bounds the height.
 C++ gives no portable safe recursion depth. Stack limits and the
 memory used by each call vary. A shallow tree can be practical for
 recursion even when it has many vertices.

 For a potentially deep tree, an iterative DFS can keep pending work
 in a vector used as a stack. For entry order alone, pop a vertex
 and its parent, visit it, then push its children in reverse adjacency
 order. The last child pushed is the first one processed. This takes
 Θ(n) time and can hold Θ(n) pending vertices, even on a star.

 For binary-tree preorder with an explicit stack, start by pushing
 the root if it exists. Pop and visit one node, then push its non-null
 right child followed by its non-null left child. The left child is
 now on top, giving the same entry order as the recursive template.

 To reproduce the recursive pauses and exits as well, store a frame
 with the vertex, parent and index of its next neighbor. Advance the
 index before pushing a child. When a frame runs out of neighbors,
 record its exit and pop it. This version holds at most h + 1 frames
 in dynamically allocated storage and avoids deep recursive calls.
*/

int main() {
	return 0;
}
