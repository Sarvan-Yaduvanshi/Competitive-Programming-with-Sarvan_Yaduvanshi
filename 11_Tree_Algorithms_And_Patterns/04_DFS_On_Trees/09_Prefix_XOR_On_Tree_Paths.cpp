/*
╔══════════════════════════════════════════════════════════════════╗
║           09 — PREFIX XOR ON TREE PATHS USING DFS                ║
║           Zero to GM Level — Tree Traversals                     ║
╚══════════════════════════════════════════════════════════════════╝

 CONTENTS
 1. Root-to-node XOR: what cancels?
 2. Count nonempty downward paths with XOR K
 3. Sibling dry run: which two paths end at node 5?
 4. Four C++ templates: root pointers and adjacency lists
 5. Node weights, edge weights, and arbitrary endpoints
 6. Complexity, boundary cases, and practice

═══════════════════════════════════════════════════════════════════
 1. ROOT-TO-NODE XOR — WHAT CANCELS?
═══════════════════════════════════════════════════════════════════

 XOR (C++ ^) sets a bit when the two input bits differ.
 For example, 6 ^ 3 = 110₂ ^ 011₂ = 101₂ = 5. Three rules do
 the work on paths: x ^ 0 = x, x ^ x = 0, and XOR can be regrouped
 and reordered. A value appearing twice therefore cancels bit by bit.

 Let X[u] include the values of every vertex from the root through u.
 Imagine a position just above the root with prefix 0. Then:

     X[root] = value[root]
     X[child] = X[parent] ^ value[child]

 Along a chain with values 6 → 3 → 5, the prefixes are 6, 5, 0.
 To recover the suffix 3 → 5, XOR the final prefix with the prefix
 just before 3: 0 ^ 6 = 6. Direct check: 3 ^ 5 = 6.

 Need only the XOR from the root to each node? Store X[u] on entry
 and pass it by value to each child. Those per-node answers persist.
 A frequency map becomes useful when the starting ancestor can vary.

═══════════════════════════════════════════════════════════════════
 2. COUNT NONEMPTY DOWNWARD PATHS WITH XOR K
═══════════════════════════════════════════════════════════════════

 Fix endpoint u. For any ancestor a, including u itself,

     XOR(a → u) = X[u] ^ X[parent(a)].
     XOR(a → u) = K  precisely when  X[parent(a)] = X[u] ^ K.

 Why immediately BEFORE a? The shared prefix through parent(a)
 appears twice and cancels. The value at a must appear once.

 Before entering u, freq contains exactly the prefixes of its proper
 ancestors plus one imaginary prefix 0. Each occurrence of X[u]^K
 identifies a different valid starting vertex. This explains both
 the lookup key and the need for counts when prefixes repeat.

 Moment          Action                           Reason
 ───────────────────────────────────────────────────────────────────
 Before DFS      freq[0] = 1                      allow root starts
 Enter u         x = inherited ^ value[u]         include endpoint u
 Query           add count(x ^ K) to answer       count earlier starts
 Insert          ++freq[x]                        expose x to children
 Descend         give each child x by value       extend its own path
 Exit u          decrement freq[x]; erase at 0    restore parent's map

 For K=0, inserting before querying would count x against itself:
 an empty path. For a root whose value is 0, the correct initial
 lookup finds ONE zero (the imaginary prefix), yielding [root].
 On return, decrement just one occurrence; an ancestor may still
 own the same key. Keep the accumulated answer across siblings.

═══════════════════════════════════════════════════════════════════
 3. SIBLING DRY RUN — K = 3
═══════════════════════════════════════════════════════════════════

              1             ID      1  2  3  4  5  6  7
            /   \           Value   3  3  1  0  3  1  2
           2     3          X       3  0  2  0  3  3  0
          / \   / \
         4   5 6   7

 Maps show key:frequency AFTER the event. On entry the lookup reads
 the previous row's map. Start at {0:1}.

 Event     X   Need X^3  Added    Active map after event     Answer
 ──────────────────────────────────────────────────────────────────
 Enter 1   3       0       1      {0:1,3:1}                     1
 Enter 2   0       3       1      {0:2,3:1}                     2
 Enter 4   0       3       1      {0:3,3:1}                     3
 Exit  4   0       —       —      {0:2,3:1}                     3
 Enter 5   3       0       2      {0:2,3:2}                     5
 Exit  5   3       —       —      {0:2,3:1}                     5
 Exit  2   0       —       —      {0:1,3:1}                     5
 Enter 3   2       1       0      {0:1,2:1,3:1}                 5
 Enter 6   3       0       1      {0:1,2:1,3:2}                 6
 Exit  6   3       —       —      {0:1,2:1,3:1}                 6
 Enter 7   0       3       1      {0:2,2:1,3:1}                 7
 Exit  7   0       —       —      {0:1,2:1,3:1}                 7
 Exit  3   2       —       —      {0:1,3:1}                     7
 Exit  1   3       —       —      {0:1}                         7

 At 5, the imaginary zero gives [1,2,5]; the zero at 2 gives [5].
 The zero at 4 belonged to the previous branch. Forget its decrement
 and the lookup at 5 reports three starts. Erase the entire zero key
 when 4 exits and the lookup loses both valid starts.

 Check all seven paths by ID:
 [1], [2], [2,4], [1,2,5], [5], [1,3,6], [3,7].

═══════════════════════════════════════════════════════════════════
 4. FOUR C++ TEMPLATES
═══════════════════════════════════════════════════════════════════

 DSA reference templates use TreeNode with val, left, right and the
 shared ActiveXors class below. Word is an unsigned 64-bit bit pattern.
 Use a fresh ActiveXors active(k) per traversal. enter(x) reads the
 old frequency before installing x; leave(x) removes one copy.

 A. Binary tree, recursive. Call countBinary(root, 0, active).

     long long countBinary(TreeNode* u, Word before, ActiveXors& active) {
         if (!u) return 0;
         Word x = before ^ static_cast<Word>(u->val);
         long long total = active.enter(x);
         total += countBinary(u->left, x, active);
         total += countBinary(u->right, x, active);
         active.leave(x);
         return total;
     }

 B. Binary tree, iterative. The entry event carries the parent's
 prefix; the exit event carries this node's exact key for rollback.

     long long countBinaryIterative(TreeNode* root, Word k) {
         if (!root) return 0;
         struct Event { TreeNode* u; Word prefix; bool exit; };
         ActiveXors active(k);
         std::vector<Event> stack{{root, 0, false}};
         long long total = 0;
         while (!stack.empty()) {
             auto [u, prefix, exit] = stack.back();
             stack.pop_back();
             if (exit) {
                 active.leave(prefix);
                 continue;
             }
             Word x = prefix ^ static_cast<Word>(u->val);
             total += active.enter(x);
             stack.push_back({u, x, true});
             if (u->right) stack.push_back({u->right, x, false});
             if (u->left)  stack.push_back({u->left, x, false});
         }
         return total;
     }

 C and D below use 1-based undirected adjacency lists, skip the
 parent edge, and root the tree at 1. The iterative CP version
 keeps one frame per active node, pauses at each child, and rolls
 back only after the last neighbor. The driver uses this version.
*/

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <vector>

using Word = std::uint64_t;

class ActiveXors {
    Word target;
    std::unordered_map<Word, int> frequency{{0, 1}};

public:
    explicit ActiveXors(Word k) : target(k) {}

    long long enter(Word prefix) {
        auto it = frequency.find(prefix ^ target);
        long long matches = it == frequency.end() ? 0 : it->second;
        ++frequency[prefix];
        return matches;
    }

    void leave(Word prefix) {
        auto it = frequency.find(prefix);
        if (--it->second == 0) frequency.erase(it);
    }
};

using Tree = std::vector<std::vector<int>>;
using Values = std::vector<Word>;

// CP A. Initialize ActiveXors active(k); call with u=1, parent=0, before=0.
long long countRecursive(int u, int parent, Word before, const Tree& adj,
                         const Values& value, ActiveXors& active) {
    Word p = before ^ value[u];
    long long paths = active.enter(p);
    for (int child : adj[u]) {
        if (child != parent)
            paths += countRecursive(child, u, p, adj, value, active);
    }
    active.leave(p);
    return paths;
}

// CP B. Frames simulate returning to the caller's neighbor loop.
long long countIterative(int root, Word k, const Tree& adj, const Values& value) {
    struct Frame { int node, parent; Word prefix; std::size_t next; };
    ActiveXors active(k);
    std::vector<Frame> stack{{root, 0, value[root], 0}};
    long long paths = active.enter(value[root]);

    while (!stack.empty()) {
        Frame& f = stack.back();
        if (f.next == adj[f.node].size()) {
            active.leave(f.prefix);
            stack.pop_back();
            continue;
        }
        int child = adj[f.node][f.next++];
        if (child == f.parent) continue;
        Word p = f.prefix ^ value[child];
        paths += active.enter(p);
        stack.push_back({child, f.node, p, 0});
    }
    return paths;
}

// Input: n K, n unsigned 64-bit node values in vertex ID order, then n-1 undirected edges.
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    Word k;
    if (!(std::cin >> n >> k) || n < 1) return 0;
    Values value(n + 1);
    for (int u = 1; u <= n; ++u) std::cin >> value[u];
    Tree adj(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    std::cout << countIterative(1, k, adj, value) << '\n';
    return 0;
}

/*
 Sample input                      Sample output
 7 3                               7
 3 3 1 0 3 1 2
 1 2
 1 3
 2 4
 2 5
 3 6
 3 7

═══════════════════════════════════════════════════════════════════
 5. NODE WEIGHTS, EDGE WEIGHTS, AND ARBITRARY ENDPOINTS
═══════════════════════════════════════════════════════════════════

 What is labeled?      Inclusive XOR along the path between u and v
 Node values           X[u] ^ X[v] ^ value[LCA(u,v)]
 Edge weights          E[u] ^ E[v], with E[root] = 0

 LCA is the lowest common ancestor. Both node prefixes include it,
 so XORing them removes it twice; restore its value once. Example
 on the chapter tree: path 4→2→5 has XOR 0^3^3 = 0. Its endpoint
 prefixes alone give 0^3 = 3; restoring value[2] gives 0.
 For u=v the node formula returns value[u]; the edge formula gives 0.

 For edge weights, compute E[child] = E[parent] ^ edgeWeight.
 The shared edges cancel completely. For downward paths with at
 least one edge, seed the REAL root prefix 0 once, then query/insert
 from each child onward. Querying the root against an imaginary zero
 would introduce an empty-edge path for K=0.

 When should a map persist across siblings? For ANY unordered pair
 of distinct endpoints in an edge-weighted tree, all vertices qualify
 as earlier partners. Process each E[u] once in any order: start with
 an EMPTY global map, add freq[E[u]^K], then insert E[u]. Keep all
 entries. Each pair is counted at its later endpoint, including pairs
 across sibling branches. The downward-only problem in section 2
 needs rollback precisely because only ancestors may supply a start.

═══════════════════════════════════════════════════════════════════
 6. COMPLEXITY, BOUNDARY CASES, AND PRACTICE
═══════════════════════════════════════════════════════════════════

 Each vertex enters and exits once. Expected time is O(n) with a
 hash map; worst-case collisions can cost O(n²). An ordered map
 gives O(n log(n+1)) worst-case time. Height h is measured in edges.
 With zero-count keys erased, live map entries and traversal frames
 require O(h+1) auxiliary space beyond the tree. Use find for lookup
 so a missing key does not install a zero-count entry.

 • One node: the answer is 1 exactly when its value equals K.
 • All-zero chain: for K=0 all n(n+1)/2 downward paths qualify.
   At n=200,000 this is 20,000,100,000. Use a wide count even when
   every XOR fits in one bit; the iterative version handles the depth.
 • A prefix larger than K can still become K after another XOR.
   XOR prefixes have no monotonicity for pruning or binary search.

 Practice — change one part of the chapter's question at a time:

 1. CSES 1650 — Range Xor Queries. The array is a single chain.
    Set pref[0]=0. For 1-based inclusive [l,r], use pref[r]^pref[l-1].
    Here the start is supplied by the query, so a frequency map is optional.
    https://cses.fi/problemset/task/1650/

 2. Chapter exercise — run the seven-node sample, then count the
    downward paths with K=0. Before running, list them by endpoint.
    Answer: 6 paths — [1,2], [1,2,4], [4], [2,5], [3,6], [1,3,7].

 3. LeetCode 1457 — Pseudo-Palindromic Paths in a Binary Tree.
    Carry a prefix parity mask: toggle 1 << digit at each node.
    At a leaf, at most one set bit means the path can be rearranged
    into a palindrome. Pass the mask by value; repeated digits cancel.
    https://leetcode.com/problems/pseudo-palindromic-paths-in-a-binary-tree/

 4. Codeforces 1760G — SlavicG's Favorite Problem. Compute edge
    XORs reachable from a without entering b, and compare with XORs
    from b to other vertices. The allowed endpoints determine which
    prefix sets to retain across branches.
    https://codeforces.com/problemset/problem/1760/G
*/
