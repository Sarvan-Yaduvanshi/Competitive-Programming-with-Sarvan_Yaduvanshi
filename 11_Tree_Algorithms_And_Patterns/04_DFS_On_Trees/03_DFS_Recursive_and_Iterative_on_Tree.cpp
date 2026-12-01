/*
╔══════════════════════════════════════════════════════════════════╗
║       03 — DFS ON TREES (Recursive & Iterative)                  ║
║       Zero to GM Level — Tree Traversals                         ║
╚══════════════════════════════════════════════════════════════════╝

TABLE OF CONTENTS
─────────────────
 1. DFS on Trees vs Graphs
 2. Recursive DFS (The Standard)
 3. Iterative DFS with Stack
 4. DFS Preorder & Postorder on General Trees
 5. Detailed Dry Run
 6. Complexity and Constraint Ranges
 7. Code

═══════════════════════════════════════════════════════════════════
 1. DFS ON TREES vs GRAPHS
═══════════════════════════════════════════════════════════════════

 On general graphs: mark each discovered vertex to visit it once.
 On TREES:  Just track PARENT — no visited[] needed!

 Why? Trees have no cycles. The only way to "go back" is
 through the parent edge. So just skip the parent.

 Pattern:
   void dfs(int v, int parent) {
       for (int u : adj[v]) {
           if (u == parent) continue;  // skip parent
           dfs(u, v);
       }
   }

 With child pointers in a binary tree, both links already point downward.

═══════════════════════════════════════════════════════════════════
 2. RECURSIVE DFS — THE STANDARD
═══════════════════════════════════════════════════════════════════

 Template:
   void dfs(int v, int par) {
       // PREORDER: process v BEFORE children
       cout << v << " ";

       for (int u : adj[v]) {
           if (u == par) continue;
           dfs(u, v);
       }

       // POSTORDER: process v AFTER children
   }

 Call: dfs(root, -1);

═══════════════════════════════════════════════════════════════════
 3. ITERATIVE DFS WITH STACK
═══════════════════════════════════════════════════════════════════

 To avoid a deep call stack, keep pending (node, parent) pairs:

   stack<pair<int,int>> stk;  // (node, parent)
   stk.push({root, -1});
   while (!stk.empty()) {
       auto [v, par] = stk.top(); stk.pop();
       // process v
       for (int u : adj[v]) {
           if (u == par) continue;
           stk.push({u, v});
       }
   }

 The forward loop above reverses sibling order at each node. The root
 is still first. To match recursive preorder, push siblings in reverse
 adjacency order (see iterativeDFS below).

 Binary-tree equivalent (root pointer):
   stack<TreeNode*> pending;
   if (root) pending.push(root);
   while (!pending.empty()) {
       TreeNode* node = pending.top();
       pending.pop();
       cout << node->val << ' ';
       if (node->right) pending.push(node->right);
       if (node->left)  pending.push(node->left);
   }
 Push right first so left is popped first. An empty root prints nothing.

═══════════════════════════════════════════════════════════════════
 4. PREORDER vs POSTORDER ON GENERAL TREES
═══════════════════════════════════════════════════════════════════

 Tree:
            1
          / | \
         2  3  4
        / \
       5   6

 PREORDER (process node FIRST, then children):
   Visit 1 → Visit 2 → Visit 5 → Visit 6 → Visit 3 → Visit 4
   Output: 1 2 5 6 3 4

   Dry run:
     dfs(1, -1):
       print 1
       dfs(2, 1):
         print 2
         dfs(5, 2): print 5, no children
         dfs(6, 2): print 6, no children
       dfs(3, 1): print 3, no children
       dfs(4, 1): print 4, no children

 POSTORDER (process children FIRST, then node):
   Visit 5 → Visit 6 → Visit 2 → Visit 3 → Visit 4 → Visit 1
   Output: 5 6 2 3 4 1

   Dry run:
     dfs(1, -1):
       dfs(2, 1):
         dfs(5, 2): no children, print 5
         dfs(6, 2): no children, print 6
         print 2
       dfs(3, 1): no children, print 3
       dfs(4, 1): no children, print 4
       print 1

 🔑 KEY INSIGHT:
   Preorder: Node → each child subtree in order
   Postorder: Each child subtree in order → Node
   Preorder is good for "top-down" processing (root first)
   Postorder is good for "bottom-up" processing (leaves first)

═══════════════════════════════════════════════════════════════════
 5. DETAILED DRY RUN
═══════════════════════════════════════════════════════════════════

 Tree:
              1
            /   \
           2     3
          / \   / \
         4   5 6   7

 adj[1]=[2,3], adj[2]=[1,4,5], adj[3]=[1,6,7]
 adj[4]=[2], adj[5]=[2], adj[6]=[3], adj[7]=[3]

 Recursive DFS from root=1, parent=-1:

 Call Stack Trace:
 ┌────────────────────────────────────────────────────────────┐
 │ dfs(1, -1)                                                 │
 │   Process 1 (preorder)                                     │
 │   Neighbors of 1: [2, 3]                                   │
 │     2 ≠ -1 → dfs(2, 1)                                     │
 │   ┌──────────────────────────────────────────────────────┐ │
 │   │ dfs(2, 1)                                            │ │
 │   │   Process 2 (preorder)                               │ │
 │   │   Neighbors of 2: [1, 4, 5]                          │ │
 │   │     1 == parent(1) → SKIP                            │ │
 │   │     4 ≠ 1 → dfs(4, 2)                                │ │
 │   │   ┌────────────────────────────────────────────────┐ │ │
 │   │   │ dfs(4, 2)                                      │ │ │
 │   │   │   Process 4 (preorder)                         │ │ │
 │   │   │   Neighbors of 4: [2]                          │ │ │
 │   │   │     2 == parent(2) → SKIP                      │ │ │
 │   │   │   Process 4 (postorder)                        │ │ │
 │   │   └────────────────────────────────────────────────┘ │ │
 │   │     5 ≠ 1 → dfs(5, 2)                                │ │
 │   │   ┌────────────────────────────────────────────────┐ │ │
 │   │   │ dfs(5, 2)                                      │ │ │
 │   │   │   Process 5 (preorder)                         │ │ │
 │   │   │   Neighbors of 5: [2]                          │ │ │
 │   │   │     2 == parent(2) → SKIP                      │ │ │
 │   │   │   Process 5 (postorder)                        │ │ │
 │   │   └────────────────────────────────────────────────┘ │ │
 │   │   Process 2 (postorder)                              │ │
 │   └──────────────────────────────────────────────────────┘ │
 │     3 ≠ -1 → dfs(3, 1)                                     │
 │   ┌──────────────────────────────────────────────────────┐ │
 │   │ dfs(3, 1)                                            │ │
 │   │   Process 3 (preorder)                               │ │
 │   │   Neighbors of 3: [1, 6, 7]                          │ │
 │   │     1 == parent(1) → SKIP                            │ │
 │   │     6 → dfs(6, 3): Process 6                         │ │
 │   │     7 → dfs(7, 3): Process 7                         │ │
 │   │   Process 3 (postorder)                              │ │
 │   └──────────────────────────────────────────────────────┘ │
 │   Process 1 (postorder)                                    │
 └────────────────────────────────────────────────────────────┘

 PREORDER:  1 2 4 5 3 6 7
 POSTORDER: 4 5 2 6 7 3 1

═══════════════════════════════════════════════════════════════════
 6. COMPLEXITY AND CONSTRAINT RANGES
═══════════════════════════════════════════════════════════════════

 ┌──────────────────────────┬────────────┬─────────────────────┐
 │ Operation                │ Time       │ Space               │
 ├──────────────────────────┼────────────┼─────────────────────┤
 │ Recursive DFS            │ O(N)       │ O(H) call stack     │
 │ Iterative DFS            │ O(N)       │ O(N) explicit stack │
 │ DFS on tree              │ O(N)       │ O(N) adj list       │
 └──────────────────────────┴────────────┴─────────────────────┘

 H counts the vertices on the longest root-to-leaf path, including
 the root. The recursive stack peaks at H frames. The iterative
 preorder stack holds siblings waiting to be explored. For the tree
 in section 5, after popping 2 it contains [3, 5, 4], with 4 on top.
 The table below counts traversal stack entries only; storing the
 adjacency lists and result vectors separately costs O(N) space.

 N (inclusive)      Tree rooted as shown      Recursive peak   Iterative peak
 ────────────────────────────────────────────────────────────────────────────
 1 to 1,000         Chain, root at one end    1 to 1,000       1
 1,001 to 100,000   Chain, root at one end    1,001 to 100,000 1
 100,001 to 10^6    Chain, root at one end    100,001 to 10^6  1
 1 to 10^6          Complete binary tree      At most 20       At most 20
 2 to 10^6          Star, root at center      2                N − 1

 These are stack counts for the given shapes. C++ has no portable
 recursion-depth cutoff: the stack budget and bytes per call vary.
 For N ≤ 200,000 with unknown shape, allow for a 200,000-node chain.
 Use an explicit stack if that depth cannot be supported. For a wide
 tree, budget memory for the pending siblings as well.

 The sample driver deliberately runs both methods. On a deep chain,
 select an iterative implementation for every pass, including subtree
 sizes. One option is to record each parent during iterative preorder,
 initialize each size to 1, then scan the order backward, adding each
 non-root node's size to its parent's size.

═══════════════════════════════════════════════════════════════════
 7. CODE
═══════════════════════════════════════════════════════════════════
*/


#include <iostream>
#include <vector>
#include <stack>
#include <utility>

using namespace std;
#define nl '\n'

static vector<vector<int>> adj; // declare adjacency list (2D vector)
// METHOD 1: Recursive preorder and postorder
static vector<int> preorderResult, postorderResult;

static void dfsRecursive(int v, const int par) {
    preorderResult.emplace_back(v);   // PREORDER: visit node first

    for (const int& u : adj[v]) {
        if (u == par) continue;  // skip parent (no visited[] needed!)
        dfsRecursive(u, v);
    }

    postorderResult.emplace_back(v);  // POSTORDER: visit node after all children
}

// METHOD 2: Iterative DFS with Stack (for large trees)
static vector<int> iterativeDFS(int root) {
    vector<int> order;
    stack<pair<int, int>> st; // (node, parent)
    st.push({root, -1});

    while (!st.empty()) {
        auto [v, par] = st.top();
        st.pop();

        order.emplace_back(v);

        // Push in reverse order so first neighbor is processed first
        for (auto it = adj[v].rbegin(); it != adj[v].rend(); ++it) {
            int u = *it;
            if (u == par) continue;
            st.push({u, v});
        }
    }
    return order;
}

// ═══════════════════════════════════════════════════════════════
// METHOD 3: DFS with subtree size computation (very common!)
// ═══════════════════════════════════════════════════════════════
static vector<int> subSize;

static void dfsSubtreeSize(const int currNode, const int parent) {
    subSize[currNode] = 1;
    for (const int& nbr : adj[currNode]) {
        if (nbr == parent)
        	continue;

        dfsSubtreeSize(nbr, currNode);
        subSize[currNode] += subSize[nbr];
    }
}

static void solve() {
    int n; cin >> n;

	// Read edges and build adjacency list
    adj.assign(n + 1, {});
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Recursive DFS
    preorderResult.clear();
    postorderResult.clear();
    dfsRecursive(1, -1);

	// Print Preorder result
    cout << "Recursive DFS:" << nl;
    cout << "  Preorder:  ";
    for (const auto x : preorderResult)
    	cout << x << " ";
    cout << nl;

	// Print Postorder result
    cout << "  Postorder: ";
    for (const int x : postorderResult)
    	cout << x << " ";
    cout << nl;

    // Iterative DFS
    const vector<int> iterOrder = iterativeDFS(1);
    cout << nl << "Iterative DFS: ";
    for (const int x : iterOrder)
    	cout << x << " ";
    cout << nl;

    // Subtree sizes
    subSize.assign(n + 1, 0);
    dfsSubtreeSize(1, -1);
    cout << nl << "Subtree sizes:" << nl;
    for (int i = 1; i <= n; i++) {
        cout << "  sub[" << i << "] = " << subSize[i] << nl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int TC = 1;
    cin >> TC;
    while (TC--) solve();

    return 0;
}

/*
═══════════════════════════════════════════════════════════════════
 SAMPLE INPUT / OUTPUT
═══════════════════════════════════════════════════════════════════

Input:
1
7
1 2
1 3
2 4
2 5
3 6
3 7

Tree:
         1
        / \
       2   3
      / \ / \
     4  5 6  7

Output:
Recursive DFS:
  Preorder:  1 2 4 5 3 6 7
  Postorder: 4 5 2 6 7 3 1

Iterative DFS: 1 2 4 5 3 6 7

Subtree sizes:
  sub[1] = 7
  sub[2] = 3
  sub[3] = 3
  sub[4] = 1
  sub[5] = 1
  sub[6] = 1
  sub[7] = 1

═══════════════════════════════════════════════════════════════════
 KEY TAKEAWAYS
═══════════════════════════════════════════════════════════════════
 ✅ DFS on tree: skip parent, no visited[] needed
 ✅ Pattern: dfs(v, par) { for u in adj[v]: if u≠par: dfs(u,v) }
 ✅ Preorder: process before children (top-down)
 ✅ Postorder: process after children (bottom-up)
 ✅ Choose recursion by maximum depth and available stack space
 ✅ Subtree size: sub[v] = 1 + Σ sub[child] (most common DFS usage)
═══════════════════════════════════════════════════════════════════
*/
