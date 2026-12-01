/*
╔══════════════════════════════════════════════════════════════════╗
║          11 — NEAREST ANCESTOR WITH THE SAME VALUE               ║
║          Zero to GM Level — Tree Traversals                      ║
╚══════════════════════════════════════════════════════════════════╝

 CONTENTS
 1. Which node are we looking for?
 2. The entry and exit contract
 3. Sibling dry run: restore an old node or erase the key?
 4. Recursive and iterative templates: binary pointers and CP trees
 5. Complexity, boundary cases, and extensions
 6. Practice, including CSES

═══════════════════════════════════════════════════════════════════
 1. WHICH NODE ARE WE LOOKING FOR?
═══════════════════════════════════════════════════════════════════

              1:A             From 4, walk upward: 2:A, then 1:A.
            /     \           Both match. Node 2 is closer.
          2:A     3:B         From 7:C, walk upward: 3:B, then 1:A.
         /   \   /   \        Neither matches. Node 6:C is a sibling.
       4:A  5:A 6:C  7:C

 For every u, return the deepest STRICT ancestor with label[u].
 The search begins at u's parent, so u cannot answer its own query.
 Return a node ID (or a pointer) because the label is already known.
 The root always has no answer. Depth determines proximity on this
 single path; numerical IDs and DFS discovery order across branches
 tell us nothing about proximity.

 Walking up the parent chain works for one query. On a chain whose
 labels are all different, doing it for every node takes Θ(n²).
 During one DFS, the parent already knows the active ancestor path.
 Keep its deepest node for each label in last.

═══════════════════════════════════════════════════════════════════
 2. THE ENTRY AND EXIT CONTRACT
═══════════════════════════════════════════════════════════════════

 Just before entering u, last[x] is the deepest vertex labeled x on
 the path from the root through u's parent. Missing key means absent.

 Enter u with label x:
     previous  = last[x] if present, otherwise NONE
     answer[u] = previous        // read BEFORE installing u
     last[x]   = u               // children may now answer with u

 Explore all children. Keep previous in THIS call or frame.

 Exit u:
     if previous exists: last[x] = previous
     otherwise:          erase x

 Why it works: every ancestor of a child is either u or an ancestor
 of u. Installing u changes exactly one key and makes its value the
 deepest match for that label. Restoring the saved entry recreates
 the parent's path exactly. Each sibling therefore starts with the
 right map. The answers already written stay in the result.

 Chapter 10 stored multiplicity. Here a count of 2 for A at node 4
 would tell us a match exists, but the required answer is ID 2.
 Copy the previous ID or pointer into the frame. A saved hash-map
 iterator can be invalidated when descendants insert more keys.

═══════════════════════════════════════════════════════════════════
 3. SIBLING DRY RUN — TWO DIFFERENT KINDS OF UNDO
═══════════════════════════════════════════════════════════════════

 In each map, A:2 means “the deepest active A is node 2.”
 On entry, the saved value is also the answer. A dash means absent.

 Event       Saved on entry / used on exit       Map AFTER event
 ─────────────────────────────────────────────────────────────────
 Enter 1:A   —  → answer[1] = -1                 {A:1}
 Enter 2:A   1  → answer[2] = 1                  {A:2}
 Enter 4:A   2  → answer[4] = 2                  {A:4}
 Exit  4:A   restore 2                           {A:2}
 Enter 5:A   2  → answer[5] = 2                  {A:5}
 Exit  5:A   restore 2                           {A:2}
 Exit  2:A   restore 1                           {A:1}
 Enter 3:B   —  → answer[3] = -1                 {A:1,B:3}
 Enter 6:C   —  → answer[6] = -1                 {A:1,B:3,C:6}
 Exit  6:C   erase C                             {A:1,B:3}
 Enter 7:C   —  → answer[7] = -1                 {A:1,B:3,C:7}
 Exit  7:C   erase C                             {A:1,B:3}
 Exit  3:B   erase B                             {A:1}
 Exit  1:A   erase A                             {}

 By vertex ID:  -1  1  -1  2  2  -1  -1

 At 5, skipping undo gives the impossible answer 4; blindly erasing
 A gives -1. Only restoring 2 works. At 7, C had no previous owner,
 so erasing C really is correct. This pair of sibling tests catches
 both failure modes.

═══════════════════════════════════════════════════════════════════
 4. FOUR C++ TEMPLATES
═══════════════════════════════════════════════════════════════════

 The shared LastSeen template below maps an integer label to its
 deepest active node. install(label,node) returns the previous owner.
 restore(label,previous) undoes exactly that install. Its sentinel
 must be distinct from every real node: nullptr for binary pointers,
 -1 for positive CP vertex IDs. Label -1 itself is perfectly valid.

 DSA A. Recursive binary tree. TreeNode has val, left and right.
 Use LastSeen<const TreeNode*> last(nullptr) and an empty ByNode out.
 Both child calls share last; each call owns its copy of previous.

     using ByNode = std::unordered_map<const TreeNode*, const TreeNode*>;

     void binaryRecursive(const TreeNode* u, LastSeen<const TreeNode*>& last,
                          ByNode& out) {
         if (!u) return;
         const TreeNode* previous = last.install(u->val, u);
         out[u] = previous;
         binaryRecursive(u->left, last, out);
         binaryRecursive(u->right, last, out);
         last.restore(u->val, previous);
     }

 DSA B. Iterative binary tree. An exit event carries the saved
 pointer. A fresh lookup on exit would find u itself.

     ByNode binaryIterative(const TreeNode* root) {
         ByNode out;
         if (!root) return out;
         LastSeen<const TreeNode*> last(nullptr);
         struct Event { const TreeNode* node; bool exit; const TreeNode* old; };
         std::vector<Event> stack{{root, false, nullptr}};
         while (!stack.empty()) {
             auto [u, exit, old] = stack.back();
             stack.pop_back();
             if (exit) {
                 last.restore(u->val, old);
                 continue;
             }
             const TreeNode* previous = last.install(u->val, u);
             out[u] = previous;
             stack.push_back({u, true, previous});
             if (u->right) stack.push_back({u->right, false, nullptr});
             if (u->left)  stack.push_back({u->left, false, nullptr});
         }
         return out;
     }

 CP C and D below use 1-based undirected adjacency lists. Pass the
 parent to skip the edge back. In the iterative version answer[u]
 already holds the previous ID, so it doubles as the saved value on
 exit. This works because each answer is written once and retained.
*/

#include <cstddef>
#include <iostream>
#include <unordered_map>
#include <vector>

using Label = long long;
using Tree = std::vector<std::vector<int>>;

template <typename Node>
class LastSeen {
    Node missing;
    std::unordered_map<Label, Node> owner;

public:
    explicit LastSeen(Node missingNode) : missing(missingNode) {}

    Node install(Label label, Node node) {
        auto [it, inserted] = owner.try_emplace(label, node);
        if (inserted) return missing;
        Node previous = it->second;
        it->second = node;
        return previous;
    }

    void restore(Label label, Node previous) {
        if (previous == missing) owner.erase(label);
        else owner.at(label) = previous;
    }
};

// C. Start with LastSeen<int> last(-1), answer(n+1,-1), and (root,0).
void cpRecursive(int u, int parent, const Tree& adj,
                 const std::vector<Label>& value, LastSeen<int>& last,
                 std::vector<int>& answer) {
    answer[u] = last.install(value[u], u);
    for (int child : adj[u]) {
        if (child != parent)
            cpRecursive(child, u, adj, value, last, answer);
    }
    last.restore(value[u], answer[u]);
}

// D. Each frame remembers where to resume in the adjacency list.
std::vector<int> cpIterative(int root, const Tree& adj,
                             const std::vector<Label>& value) {
    struct Frame { int node, parent; std::size_t next; };
    LastSeen<int> last(-1);
    std::vector<int> answer(adj.size(), -1);
    std::vector<Frame> stack{{root, 0, 0}};
    answer[root] = last.install(value[root], root);

    while (!stack.empty()) {
        Frame& f = stack.back();
        if (f.next == adj[f.node].size()) {
            last.restore(value[f.node], answer[f.node]);
            stack.pop_back();
            continue;
        }
        int child = adj[f.node][f.next++];
        if (child == f.parent) continue;
        answer[child] = last.install(value[child], child);
        stack.push_back({child, f.node, 0});
    }
    return answer;
}

// Input: n >= 1, n signed integer labels, then n-1 undirected edges.
// Root at 1; print the nearest matching ancestor ID for each vertex.
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin >> n) || n < 1) return 0;
    Tree adj(n + 1);
    std::vector<Label> value(n + 1);
    for (int u = 1; u <= n; ++u) std::cin >> value[u];
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    auto answer = cpIterative(1, adj, value);
    for (int u = 1; u <= n; ++u)
        std::cout << answer[u] << (u == n ? '\n' : ' ');
    return 0;
}

/*
 Sample input (A=10, B=20, C=30)       Sample output
 7                                    -1 1 -1 2 2 -1 -1
 10 10 20 10 10 30 30
 1 2
 1 3
 2 4
 2 5
 3 6
 3 7

═══════════════════════════════════════════════════════════════════
 5. COMPLEXITY, BOUNDARY CASES, AND EXTENSIONS
═══════════════════════════════════════════════════════════════════

 Expected O(n) time with hashing. For height h in edges and U labels,
 the active map holds at most min(U,h+1) keys. These implementations
 use O(h+1) traversal space plus O(n) answers and input storage.
 Hash collisions can degrade worst-case time. For 26 lowercase letters,
 index a 26-slot array initialized to NONE and use the same save/restore.
 For arbitrary integer labels, coordinate compression plus an array
 costs O(n log n) preprocessing and gives deterministic O(n) traversal
 for ID-indexed results.

 Check these cases:
 • Single node or all distinct labels: every answer is missing.
 • All labels equal: every non-root answer is its immediate parent.
 • A repeated label several levels up: skip the intervening labels.
 • A chain of 200,000 nodes: use explicit frames for unbounded depth.

 If the question asks for distance, store depths and compute
 depth[u] - depth[answer[u]] when a match exists. For the k-th
 matching ancestor (k >= 1), keep a stack of active IDs per label.
 Before pushing u, take element size-k if at least k entries exist;
 pop on exit. One last-seen ID suffices for the nearest match.

═══════════════════════════════════════════════════════════════════
 6. PRACTICE — CHANGE ONE PART OF THE QUERY
═══════════════════════════════════════════════════════════════════

 1. LeetCode 3331 — Find Subtree Sizes After Changes (direct use).
    The new parent is the nearest same-character strict ancestor when
    one exists, otherwise the original parent. All changes are
    simultaneous: discover matches on the ORIGINAL tree. Once final
    parents are known, compute sizes bottom-up as in chapter 05.
    https://leetcode.com/problems/find-subtree-sizes-after-changes/

 2. AtCoder ABC198 E — Unique Color (existence only).
    A node is good exactly when install returns NONE. Keep the marked
    IDs, restore on exit, then output good nodes in increasing order.
    https://atcoder.jp/contests/abc198/tasks/abc198_e?lang=en

 3. LeetCode 1766 — Tree of Coprimes (change the matching rule).
    Keep the deepest active node for each value 1..50. Before installing
    u, inspect values coprime to value[u] and select the candidate with
    greatest depth. Comparing candidate IDs would give the wrong order.
    https://leetcode.com/problems/tree-of-coprimes/

 4. CSES 1687 — Company Queries I (distance-based ancestor queries).
    The boss k levels above u can have any label. Group queries by u
    before DFS, push u on the active path, and answer with path[depth-k]
    or -1. Pop on exit. Chapter 07 gives this O(n+q) offline method.
    As a follow-up, restrict the boss to u's label and use the per-label
    stack from section 5; query that stack before pushing u.
    https://cses.fi/problemset/task/1687/
*/
