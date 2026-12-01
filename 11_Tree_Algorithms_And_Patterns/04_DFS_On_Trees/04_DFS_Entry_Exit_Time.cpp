/*
╔══════════════════════════════════════════════════════════════════╗
║       04 — DFS ENTRY/EXIT TIME (tin/tout) — FOUNDATION           ║
║       Zero to GM Level — Tree Traversals                         ║
╚══════════════════════════════════════════════════════════════════╝

═══════════════════════════════════════════════════════════════════
 WHY THIS IS IMPORTANT
═══════════════════════════════════════════════════════════════════

 DFS entry/exit times are the FOUNDATION for:
   ✅ Euler tour techniques
   ✅ Subtree queries (is u in subtree of v?)
   ✅ Flattening tree to array for segment tree
   ✅ LCA algorithms
   ✅ Many advanced tree techniques

 Read in order: timestamp rule → worked trace → two interval conventions
 → implementation → practice.

═══════════════════════════════════════════════════════════════════
 CONCEPT
═══════════════════════════════════════════════════════════════════

 During DFS, maintain a global TIMER.
 For each node v:
   tin[v]  = time when we ENTER v (start visiting)
   tout[v] = time when we EXIT v (finish visiting all descendants)

 KEY PROPERTY:
   u is in the SUBTREE of v  ⟺  tin[v] ≤ tin[u] ≤ tout[u] ≤ tout[v]

 Why it works: think of entry as opening a parenthesis and exit as
 closing it. A child finishes while its parent's call is still open.
 Two subtree intervals are therefore either nested or disjoint; they
 cannot partially overlap. The inclusive check counts v itself.
 For a proper ancestor, also require u != v.

 Timestamps depend on the chosen root and child order. Reordering
 siblings changes the numbers but preserves ancestry. Changing the
 root or tree edges can change ancestry; preprocess again.

═══════════════════════════════════════════════════════════════════
 DETAILED DRY RUN
═══════════════════════════════════════════════════════════════════

 Tree:
              1
            /   \
           2     3
          / \   / \
         4   5 6   7

 DFS from root=1 (timer starts at 0):

 ┌──────────────────────────────────────────────────────────────┐
 │ Action              │ Timer │ tin[] updated │ tout[] updated │
 ├─────────────────────┼───────┼───────────────┼────────────────┤
 │ Enter 1             │ 0→1   │ tin[1]=0      │                │
 │   Enter 2           │ 1→2   │ tin[2]=1      │                │
 │     Enter 4         │ 2→3   │ tin[4]=2      │                │
 │     Exit 4          │ 3→4   │               │ tout[4]=3      │
 │     Enter 5         │ 4→5   │ tin[5]=4      │                │
 │     Exit 5          │ 5→6   │               │ tout[5]=5      │
 │   Exit 2            │ 6→7   │               │ tout[2]=6      │
 │   Enter 3           │ 7→8   │ tin[3]=7      │                │
 │     Enter 6         │ 8→9   │ tin[6]=8      │                │
 │     Exit 6          │ 9→10  │               │ tout[6]=9      │
 │     Enter 7         │ 10→11 │ tin[7]=10     │                │
 │     Exit 7          │ 11→12 │               │ tout[7]=11     │
 │   Exit 3            │ 12→13 │               │ tout[3]=12     │
 │ Exit 1              │ 13→14 │               │ tout[1]=13     │
 └─────────────────────┴───────┴───────────────┴────────────────┘

 Result:
 ┌──────┬─────┬──────┐
 │ Node │ tin │ tout │
 ├──────┼─────┼──────┤
 │  1   │  0  │  13  │
 │  2   │  1  │  6   │
 │  3   │  7  │  12  │
 │  4   │  2  │  3   │
 │  5   │  4  │  5   │
 │  6   │  8  │  9   │
 │  7   │ 10  │  11  │
 └──────┴─────┴──────┘

 VISUALIZE on a timeline:

 Event    0   1   2   3   4   5   6   7   8   9  10  11  12  13
 Action  +1  +2  +4  -4  +5  -5  -2  +3  +6  -6  +7  -7  -3  -1
         +v opens v's call; -v closes it. Subtrees 2 and 3 are disjoint.

 CHECK: Is node 4 in subtree of 2?
   tin[2]=1 ≤ tin[4]=2 ≤ tout[4]=3 ≤ tout[2]=6  ✅ YES!

 CHECK: Is node 6 in subtree of 2?
   Node 2 exits at 6 before node 6 enters at 8.    ❌ NO!

 CHECK: Is node 5 ancestor of 1?
   tin[5]=4 ≤ tin[1]=0?  NO! 0 < 4               ❌ NO!

═══════════════════════════════════════════════════════════════════
 APPLICATIONS
═══════════════════════════════════════════════════════════════════

 1. SUBTREE CHECK in O(1):
    isInSubtree(u, v) = (tin[v] ≤ tin[u] && tout[u] ≤ tout[v])

 2. ANCESTOR CHECK in O(1):
    isAncestor(u, v) = (tin[u] ≤ tin[v] && tout[v] ≤ tout[u])

 3. FLATTEN TREE TO ARRAY:
    The event clock runs twice per node. The preorder array grows once.
    Keep separate coordinates for these two sequences:

    Convention          Record on entry         Record on exit
    Event clock         tin[v] = timer++        tout[v] = timer++
    Preorder positions  first[v] = order.size() past[v] = order.size()

    Append v to order immediately after saving first[v]. All descendants
    are appended before v exits. Its slice is [first[v], past[v]):
    include first, stop just before past. A leaf has a one-element slice.

    order = [1, 2, 4, 5, 3, 6, 7]
    Node 3: event interval [7,12]; preorder slice [4,7) gives 3,6,7.
    Event time 7 would already be past the end of this seven-node array.

 4. SUBTREE SIZE:
    Each node in a subtree contributes one entry and one exit. Hence
    size(v) = (tout[v] - tin[v] + 1) / 2 = past[v] - first[v].
    Leaf 6 gives (9 - 8 + 1) / 2 = 1. The root's slice covers all N.
    The k-th preorder node in a subtree (1-based k) is order[first[v]
    + k - 1], provided 1 <= k <= past[v] - first[v].

 5. RECORD THE SAME EVENTS WITH A BINARY-TREE ROOT POINTER:
    For this sketch, tin and tout are maps keyed by node pointer so
    repeated node values stay distinct. Start with timer = 0.

      void stamp(TreeNode* node) {
          if (!node) return;
          tin[node] = timer++;
          stamp(node->left);
          stamp(node->right);
          tout[node] = timer++;
      }

    In the CP representation, loop over neighbors and skip the parent
    in place of the two child calls. In the iterative code below, a
    frame saves the next neighbor to inspect. Stamp exit only when
    that frame has exhausted the list. Popping a node just to discover
    its children would stamp the exit too early.

═══════════════════════════════════════════════════════════════════
 COMPLEXITY
═══════════════════════════════════════════════════════════════════

 ┌──────────────────────────┬────────────┬──────────────┐
 │ Operation                │ Time       │ Space        │
 ├──────────────────────────┼────────────┼──────────────┤
 │ Compute tin/tout (DFS)   │ O(N)       │ O(N)         │
 │ Is u in subtree of v?    │ O(1)       │ O(1)         │
 │ Is u ancestor of v?      │ O(1)       │ O(1)         │
 └──────────────────────────┴────────────┴──────────────┘

═══════════════════════════════════════════════════════════════════
 The arrays take O(N) space. With height H in edges, at most H+1
 frames are live. A chain of 200,000 nodes can need 200,000 frames;
 the program stores them in a vector to avoid deep recursive calls.

═══════════════════════════════════════════════════════════════════
 CODE
═══════════════════════════════════════════════════════════════════
*/

#include <iostream>
#include <vector>
#include <cstddef>

using namespace std;
#define nl '\n'


static vector<vector<int>> adj;  // declare adjacency list (2D vector)
static vector<int> tin, tout, dfsOrder, first, past;

struct Frame {
    int node, parent;
    size_t nextNeighbor;
};

static void dfs(int root) {
    int timer = 0;
    vector<Frame> stack;
    auto enter = [&](const int node, const int parent) {
        tin[node] = timer++;
        first[node] = static_cast<int>(dfsOrder.size());
        dfsOrder.push_back(node);
        stack.push_back({node, parent, 0});
    };

    enter(root, -1);
    while (!stack.empty()) {
        auto& [node, parent, nextNeighbor] = stack.back();
        int v = node;
        if (nextNeighbor == adj[v].size()) {
            tout[v] = timer++;
            past[v] = static_cast<int>(dfsOrder.size());
            stack.pop_back();
        } else {
            int child = adj[v][nextNeighbor++];
            if (child != parent) enter(child, v);
        }
    }
}

// O(1) check: is u in subtree of v?
static bool isInSubtree(const int u, const int v) {
    return tin[v] <= tin[u] && tout[u] <= tout[v];
}

// O(1) check: is u an ancestor of v?
static bool isAncestor(const int u, const int v) {
    return isInSubtree(v, u);
}

static void solve() {
    int n;
    cin >> n;

	// Initialize adjacency list and tin/tout arrays
    adj.assign(n + 1, {});
    tin.assign(n + 1, 0);
    tout.assign(n + 1, 0);
    dfsOrder.clear();
    first.resize(n + 1);
    past.resize(n + 1);

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].emplace_back(v);
        adj[v].emplace_back(u);
    }

    dfs(1);

    // Print tin/tout
    cout << "Entry/Exit Times:" << nl;
    cout << "┌──────┬─────┬──────┐" << nl;
    cout << "│ Node │ tin │ tout │" << nl;
    cout << "├──────┼─────┼──────┤" << nl;
    for (int i = 1; i <= n; i++) {
        cout << "│  " << i << "   │  " << tin[i] << "  │  " << tout[i] << "   │" << nl;
    }
    cout << "└──────┴─────┴──────┘" << nl;

    // DFS order
    cout << nl << "DFS Order: ";
    for (const int x : dfsOrder)
    	cout << x << " ";
    cout << nl;

    // Subtree ranges in DFS order
    cout << nl << "Subtree ranges in DFS order array:" << nl;
    for (int v = 1; v <= n; ++v) {
        cout << "  " << v << " -> [" << first[v] << ", " << past[v] << ")" << nl;
    }

    // Process queries
    int q;
    cin >> q;
    while (q--) {
        int u, v;
        cin >> u >> v;
        if (isInSubtree(u, v)) {
            cout << "  Node " << u << " IS in subtree of " << v << nl;
        } else if (isAncestor(u, v)) {
            cout << "  Node " << v << " IS in subtree of " << u << nl;
        } else {
            cout << "  Nodes " << u << " and " << v << " are unrelated by ancestry" << nl;
        }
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
4
4 2
6 2
1 7
5 3

Output:
Entry/Exit Times:
┌──────┬─────┬──────┐
│ Node │ tin │ tout │
├──────┼─────┼──────┤
│  1   │  0  │  13  │
│  2   │  1  │  6   │
│  3   │  7  │  12  │
│  4   │  2  │  3   │
│  5   │  4  │  5   │
│  6   │  8  │  9   │
│  7   │  10 │  11  │
└──────┴─────┴──────┘

DFS Order: 1 2 4 5 3 6 7

Subtree ranges in DFS order array:
  1 -> [0, 7)
  2 -> [1, 4)
  3 -> [4, 7)
  4 -> [2, 3)
  5 -> [3, 4)
  6 -> [5, 6)
  7 -> [6, 7)
  Node 4 IS in subtree of 2
  Nodes 6 and 2 are unrelated by ancestry
  Node 7 IS in subtree of 1
  Nodes 5 and 3 are unrelated by ancestry

═══════════════════════════════════════════════════════════════════
 PRACTICE — ONE DISTINCT USE OF THE INTERVAL PER PROBLEM
═══════════════════════════════════════════════════════════════════

 1. GFG — Query for ancestor-descendant relationship in a tree
    Guided exercise. Preprocess once, then answer each pair by containment.
    Try a node paired with itself, a grandchild, and two siblings.
    https://www.geeksforgeeks.org/dsa/query-ancestor-descendant-relationship-tree/

 2. CSES 1674 — Subordinates
    Count proper descendants for every employee. Which unit must you
    subtract from a subtree's size? A leaf should report zero.
    https://cses.fi/problemset/task/1674/

 3. Codeforces 1006E — Military Problem
    Find the k-th officer reached from u. Visit children in increasing
    officer number, then index into u's preorder slice. Check its length
    first: k can exceed the number of officers reachable from u.
    https://codeforces.com/problemset/problem/1006/E

 4. LeetCode 2458 — Height of Binary Tree After Subtree Removal Queries
    Interview-style extension. Removing one subtree leaves the preorder
    prefix before first[v] and the suffix from past[v]. Store each node's
    original depth; prefix and suffix maxima give the greatest surviving
    depth in O(1) per independent query. Use -1 for an empty side.
    https://leetcode.com/problems/height-of-binary-tree-after-subtree-removal-queries/

═══════════════════════════════════════════════════════════════════
 KEY TAKEAWAYS
═══════════════════════════════════════════════════════════════════
 ✅ tin[v] = entry time, tout[v] = exit time during DFS
 ✅ u in subtree of v ⟺ tin[v] ≤ tin[u] && tout[u] ≤ tout[v]
 ✅ This is O(1) ancestor/subtree check!
 ✅ DFS order flattens tree → subtree = contiguous segment
 ✅ Foundation for Euler Tour, segment tree on tree, and more
═══════════════════════════════════════════════════════════════════
*/
