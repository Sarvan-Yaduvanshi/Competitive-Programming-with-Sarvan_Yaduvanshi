/*
╔══════════════════════════════════════════════════════════════════╗
║        10 — FREQUENCY MAPS ON TREE PATHS USING DFS               ║
║        Zero to GM Level — Tree Traversals                        ║
╚══════════════════════════════════════════════════════════════════╝

 CONTENTS
 1. What does the map represent?
 2. The two transitions that change the distinct count
 3. Sibling dry run: a new label and a repeated label
 4. Four C++ templates: DSA root pointers and CP adjacency lists
 5. Complexity, constraints, and variations
 6. Practice: path colors and the CSES subtree extension

═══════════════════════════════════════════════════════════════════
 1. WHAT DOES THE MAP REPRESENT?
═══════════════════════════════════════════════════════════════════

 For every vertex u, count the different labels on the path from the
 root through u, including both endpoints. Return one answer per vertex.
 Vertices have identities; labels can repeat.

              1:A             Path to 4: A, B, C  →  3 distinct
            /     \           Path to 5: A, B, A  →  2 distinct
          2:B     3:A         Path to 3: A, A     →  1 distinct
         /   \   /   \
       4:C  5:A 6:B  7:D

 In chapters 08 and 09 a key represented an accumulated prefix.
 Here the key is the node's own label. Start with an EMPTY map.
 Before entering u, freq[x] counts x from the root through u's parent.
 After inserting label[u], it counts x through u itself. This is
 the moment to record answer[u].

═══════════════════════════════════════════════════════════════════
 2. THE TWO TRANSITIONS THAT CHANGE THE DISTINCT COUNT
═══════════════════════════════════════════════════════════════════

 Move     Count of label x     Effect on number of distinct labels
 Enter    0 → 1                Increase by one
 Enter    c → c+1, c ≥ 1       Already present; no change
 Exit     c → c-1, c ≥ 2       An ancestor still holds x; no change
 Exit     1 → 0                Remove x; decrease by one

 Template:
     enter:   ++freq[label[u]]
     record:  answer[u] = freq.size()      // only positive counts stored
     explore: visit every child
     exit:    decrement freq[label[u]]; erase its key if the count is 0

 Why it works: insertion adds the one new vertex on the path. Each
 child restores that state before its sibling starts. After the last
 child, removing exactly one occurrence restores the parent's path.
 The stored answer survives the undo. An explicit distinct counter
 is optional with a map; its number of live keys already is the answer.

 A set with unconditional erase fails on A → A: exiting the child
 would remove the root's A. For distinct counts alone a set can work
 if every frame remembers whether its own insertion added the key
 and erases only in that case. Counts also let us ask “how many A's?”

═══════════════════════════════════════════════════════════════════
 3. SIBLING DRY RUN — THE PATH CHANGES, SAVED ANSWERS STAY
═══════════════════════════════════════════════════════════════════

 Map below is AFTER the event. The right column is written on entry.

 Event        Active map          What changed?             answer[u]
 ────────────────────────────────────────────────────────────────────
 Enter 1:A    {A:1}               first A                      1
 Enter 2:B    {A:1,B:1}           first B                      2
 Enter 4:C    {A:1,B:1,C:1}       first C                      3
 Exit  4:C    {A:1,B:1}           C reaches zero; erase
 Enter 5:A    {A:2,B:1}           A already present            2
 Exit  5:A    {A:1,B:1}           A still belongs to 1
 Exit  2:B    {A:1}               B reaches zero; erase
 Enter 3:A    {A:2}               only A on [1,3]              1
 Enter 6:B    {A:2,B:1}           first B on this branch       2
 Exit  6:B    {A:2}               erase B
 Enter 7:D    {A:2,D:1}           first D                      2
 Exit  7:D    {A:2}               erase D
 Exit  3:A    {A:1}               keep root's A
 Exit  1:A    {}                  path is empty again

 By vertex ID: [1, 2, 1, 3, 2, 2, 2].

 If C survives the return from 4, sibling 5 sees three keys and
 writes 3 instead of 2. A subtler bug is freq[C] becoming zero but
 staying in the map: freq.size() would give the same wrong answer.

═══════════════════════════════════════════════════════════════════
 4. FOUR C++ TEMPLATES
═══════════════════════════════════════════════════════════════════

 DSA templates (reference code). TreeNode has val, left and right.
 Use the ActiveLabels helper defined below. The result is keyed by
 node pointer so nodes with equal values still receive separate answers.
 Start each traversal with an empty result map.

 A. Recursive. Start with ActiveLabels active; visit(root, active, out).

     using ByNode = std::unordered_map<const TreeNode*, int>;

     void visit(const TreeNode* u, ActiveLabels& active, ByNode& out) {
         if (!u) return;
         out[u] = active.enter(u->val);
         visit(u->left, active, out);
         visit(u->right, active, out);
         active.leave(u->val);
     }

 B. Iterative. An exit event remembers whose label to remove.
 Push exit first so both subtrees finish before it runs.

     void visitIterative(const TreeNode* root, ByNode& out) {
         if (!root) return;
         struct Event { const TreeNode* node; bool exit; };
         std::vector<Event> stack{{root, false}};
         ActiveLabels active;
         while (!stack.empty()) {
             auto [u, exit] = stack.back();
             stack.pop_back();
             if (exit) {
                 active.leave(u->val);
                 continue;
             }
             out[u] = active.enter(u->val);
             stack.push_back({u, true});
             if (u->right) stack.push_back({u->right, false});
             if (u->left) stack.push_back({u->left, false});
         }
     }

 C and D below are runnable CP templates. The tree is connected,
 undirected, and indexed 1..n; the sample roots it at 1. Skip the
 parent edge. In the iterative version each frame remembers the next
 neighbor, so a wide star uses at most two live traversal frames.
*/

#include <cstddef>
#include <iostream>
#include <unordered_map>
#include <vector>

using Label = long long;
using Tree = std::vector<std::vector<int>>;

class ActiveLabels {
    std::unordered_map<Label, int> frequency;

public:
    int enter(Label value) {
        ++frequency[value];
        return static_cast<int>(frequency.size());
    }

    void leave(Label value) {
        auto it = frequency.find(value);  // Each exit matches an entry.
        if (--it->second == 0) frequency.erase(it);
    }
};

// C. Allocate answer(n+1), create an empty ActiveLabels, and call at (root, 0).
void visitRecursive(int u, int parent, const Tree& adj,
                    const std::vector<Label>& value, ActiveLabels& active,
                    std::vector<int>& answer) {
    answer[u] = active.enter(value[u]);
    for (int child : adj[u]) {
        if (child != parent)
            visitRecursive(child, u, adj, value, active, answer);
    }
    active.leave(value[u]);
}

// D. The driver uses this version for arbitrary tree height.
std::vector<int> distinctOnPaths(int root, const Tree& adj,
                                 const std::vector<Label>& value) {
    struct Frame { int node, parent; std::size_t nextChild; };
    ActiveLabels active;
    std::vector<int> answer(adj.size());
    std::vector<Frame> stack{{root, 0, 0}};
    answer[root] = active.enter(value[root]);

    while (!stack.empty()) {
        Frame& f = stack.back();
        if (f.nextChild == adj[f.node].size()) {
            active.leave(value[f.node]);
            stack.pop_back();
            continue;
        }
        int child = adj[f.node][f.nextChild++];
        if (child == f.parent) continue;
        answer[child] = active.enter(value[child]);
        stack.push_back({child, f.node, 0});
    }
    return answer;
}

// Input: n >= 1, n integer labels, n-1 undirected edges. Output in ID order.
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
    auto answer = distinctOnPaths(1, adj, value);
    for (int u = 1; u <= n; ++u)
        std::cout << answer[u] << (u == n ? '\n' : ' ');
    return 0;
}

/*
 Sample input (A=10, B=20, C=30, D=40)       Sample output
 7                                          1 2 1 3 2 2 2
 10 20 10 30 10 20 40
 1 2
 1 3
 2 4
 2 5
 3 6
 3 7

═══════════════════════════════════════════════════════════════════
 5. COMPLEXITY, CONSTRAINTS, AND VARIATIONS
═══════════════════════════════════════════════════════════════════

 Let h be tree height in edges and U the total number of unique labels.
 Each node enters and exits once. The active map holds at most
 min(U, h+1) keys; traversal storage is O(h+1), output O(n).
 Hashing gives expected O(n) time. Pathological collisions can push
 it to O(n²). For ordered maps with O(log(n+1)) operations, the total
 is O(n log(n+1)); use ordered storage for pointer outputs as well
 if the entire DSA implementation needs that worst-case guarantee.

 Dense labels 0..U-1: use a frequency vector and a distinct counter.
     On entry: if (++freq[x] == 1) ++distinct;
     On exit:  if (--freq[x] == 0) --distinct;
 The vector's size is its capacity in labels, so record distinct.
 Large, sparse, or negative IDs: hash them directly, or sort and
 compress once in O(n log n), followed by a deterministic O(n) DFS.

 Boundary checks:
 • Single vertex: answer 1, even when its label is 0 or negative.
 • One label everywhere: every answer is 1; counts still grow on descent.
 • All labels unique: answer[u] = depth[u]+1, counting the root.
 • A chain of 200,000 nodes can need 200,000 frames. Use the iterative
   template for that input; copying a map at each step can cost Θ(n²).

 Reusing the map:
 • First appearance on this path? Check absence BEFORE inserting u.
 • Exactly once on the path? Keep a singleton counter. Entry 0→1
   adds one; 1→2 removes one. On exit apply the reverse transitions.
 • Equality of the two counts is a useful check: all values on the path
   are unique exactly when distinct == depth[u]+1.

═══════════════════════════════════════════════════════════════════
 6. PRACTICE — READ WHICH VERTICES THE QUERY INCLUDES
═══════════════════════════════════════════════════════════════════

 1. AtCoder ABC198 E — Unique Color. Report nodes whose own color
    appears for the first time on their root path. Read the frequency
    before incrementing, then undo on exit. Output good IDs in order.
    https://atcoder.jp/contests/abc198/tasks/abc198_e?lang=en

 2. CSES 1139 — Distinct Colors. This problem counts colors in each
    SUBTREE. Compare node 2 in our picture: its root path contains
    {A,B}, while its subtree contains {A,B,C}. The root's corresponding
    answers are 1 and 4. To solve the CSES version, merge child color
    sets bottom-up, moving smaller sets into larger ones and saving
    each child's answer before its set is reused. Alternatively use
    chapter 04's preorder intervals and offline distinct-range queries.
    https://cses.fi/problemset/task/1139/

 3. LeetCode 3425 — Longest Special Path. Find a downward path with
    distinct values and maximum weighted length. Track last-seen depths
    to advance the start of a valid suffix; restore the previous depth
    on exit. A distinct count alone cannot locate the repeated value.
    https://leetcode.com/problems/longest-special-path/
*/
