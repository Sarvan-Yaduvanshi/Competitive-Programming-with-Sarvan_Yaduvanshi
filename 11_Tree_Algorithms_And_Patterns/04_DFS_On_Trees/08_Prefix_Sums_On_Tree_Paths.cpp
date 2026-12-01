/*
╔══════════════════════════════════════════════════════════════════╗
║         08 — PREFIX SUMS ON TREE PATHS USING DFS                 ║
║         Zero to GM Level — Tree Traversals                       ║
╚══════════════════════════════════════════════════════════════════╝

 CONTENTS
 1. Turn a downward path into a difference
 2. The active frequency map: query, insert, explore, undo
 3. Sibling dry run with repeated prefixes
 4. Four C++ templates: binary pointers and CP adjacency lists
 5. Constraints, variations, and practice

═══════════════════════════════════════════════════════════════════
 1. TURN A DOWNWARD PATH INTO A DIFFERENCE
═══════════════════════════════════════════════════════════════════

 Given a rooted tree with signed NODE values, count the nonempty
 downward paths whose sum is K. A path may start at any ancestor
 and end at any descendant, including a single vertex. Two paths
 with different endpoints count separately even if their values match.

 Write P[u] for the sum from the root through u, including both.
 Give the imaginary parent of the root prefix 0. If a is an ancestor
 of u (possibly u itself), cancellation gives

     sum(a → u) = P[u] - P[parent(a)].

 At a fixed endpoint u, find every earlier prefix equal to P[u] - K.
 Each occurrence picks exactly one start: the next vertex after that
 prefix on the route to u. The imaginary prefix picks the root.

 Example: on 5 → -2 → 4, the prefixes including the imaginary
 prefix are 0, 5, 3, 7. At the last vertex and K=2, look for 7-2=5.
 The prefix 5 ends BEFORE the desired start, so the path is -2 → 4.

 If only root-to-node paths qualify, P[u] == K is sufficient. Allowing
 any starting ancestor is what makes a frequency map useful. A path
 between siblings turns upward and then downward; it needs a different
 counting argument (see section 5).

═══════════════════════════════════════════════════════════════════
 2. THE ACTIVE FREQUENCY MAP
═══════════════════════════════════════════════════════════════════

 Just before entering u, freq[x] counts occurrences of x from the
 imaginary prefix through u's parent. One counter is shared across
 the DFS. The inherited sum is a scalar passed by value.

 Moment      Operation                    Reason
 ───────────────────────────────────────────────────────────────────
 Start       freq[0] = 1                  Allow a path from the root
 Enter u     p = inherited + value[u]     Include u as the endpoint
 Query       answer += freq count(p-K)    Only earlier prefixes qualify
 Insert      ++freq[p]                    Children may use this prefix
 Explore     visit every child with p     Same invariant one level down
 Exit u      --freq[p]; erase if zero     Restore the parent's map

 Never undo answer: it counts valid paths already discovered across
 the whole tree. Undo exactly one occurrence of p: another ancestor
 or the imaginary prefix may have the same sum. Use find() to query
 a missing key without creating it.

 Correctness in two steps. On entry, the invariant and the difference
 formula count every valid start for u exactly once. On exit, undo
 restores the invariant before the next sibling. Every downward path
 has exactly one endpoint, so adding these endpoint counts gives the
 required total. Negative values need no special case.

═══════════════════════════════════════════════════════════════════
 3. SIBLING DRY RUN — WHY NODE 5 MUST FORGET NODE 4
═══════════════════════════════════════════════════════════════════

 Keep the chapter tree's IDs; give the nodes signed values. K = 0.

              1          Node ID    1   2   3   4   5   6   7
            /   \        Value      1  -1   2   0   0  -2  -3
           2     3       P          1   0   3   0   0   1   0
          / \   / \
         4   5 6   7

 Since K=0, the lookup key is p itself. Entries below show the ENTIRE
 frequency map after each event (prefix:count). Start with {0:1}.

 Event     p    Paths added at entry    Map after event       Total
 ───────────────────────────────────────────────────────────────────
 enter 1   1            0               {0:1,1:1}               0
 enter 2   0            1               {0:2,1:1}               1
 enter 4   0            2               {0:3,1:1}               3
 exit  4   0            —               {0:2,1:1}               3
 enter 5   0            2               {0:3,1:1}               5
 exit  5   0            —               {0:2,1:1}               5
 exit  2   0            —               {0:1,1:1}               5
 enter 3   3            0               {0:1,1:1,3:1}           5
 enter 6   1            1               {0:1,1:2,3:1}           6
 exit  6   1            —               {0:1,1:1,3:1}           6
 enter 7   0            1               {0:2,1:1,3:1}           7
 exit  7   0            —               {0:1,1:1,3:1}           7
 exit  3   3            —               {0:1,1:1}               7
 exit  1   1            —               {0:1}                   7

 At 5, the imaginary prefix gives 1→2→5 and node 2's prefix gives
 the single-node path [5]. If 4's occurrence remained, the lookup
 would return 3. Node 4 is a sibling; its prefix cannot start a
 downward suffix ending at 5. A set would make the opposite mistake:
 it would see only one zero and lose a valid path.

 Check by listing all seven paths (IDs):
   [1,2], [1,2,4], [4], [1,2,5], [5], [3,6], [1,3,7].

═══════════════════════════════════════════════════════════════════
 4. FOUR C++ TEMPLATES
═══════════════════════════════════════════════════════════════════

 All four use ActivePrefixes, defined immediately below the templates.
 Start each independent traversal with a fresh instance. enter(p)
 returns the number of new matches and installs p; leave(p) undoes it.

 DSA A — binary tree, recursive. TreeNode has val, left and right.
 Call with countBinary(root, 0, active). Each call returns its local
 matches plus both child totals. An empty tree returns zero.

     long long countBinary(TreeNode* u, long long before, ActivePrefixes& active) {
         if (!u) return 0;
         long long p = before + u->val;
         long long paths = active.enter(p);
         paths += countBinary(u->left, p, active);
         paths += countBinary(u->right, p, active);
         active.leave(p);
         return paths;
     }

 DSA B — binary tree, iterative. On an entry event the stored sum is
 the parent's prefix; on an exit event it is the exact key to undo.

     long long countBinaryIterative(TreeNode* root, long long k) {
         if (!root) return 0;
         ActivePrefixes active(k);
         struct Event { TreeNode* node; long long sum; bool exit; };
         std::vector<Event> stack{{root, 0, false}};
         long long paths = 0;
         while (!stack.empty()) {
             auto [u, sum, exit] = stack.back();
             stack.pop_back();
             if (exit) {
                 active.leave(sum);
                 continue;
             }
             long long p = sum + u->val;
             paths += active.enter(p);
             stack.push_back({u, p, true});
             if (u->right) stack.push_back({u->right, p, false});
             if (u->left)  stack.push_back({u->left, p, false});
         }
         return paths;
     }

 CP A and B below use a 1-based undirected tree rooted at 1. Pass the
 parent to avoid walking back. The iterative frame remembers its next
 neighbor, so even a high-degree node keeps one frame while exploring
 its children one at a time. Simply popping a node and immediately
 undoing its prefix would remove it before any child could query it.
*/

#include <cstddef>
#include <iostream>
#include <unordered_map>
#include <vector>

class ActivePrefixes {
    long long target;
    std::unordered_map<long long, int> frequency{{0, 1}};

public:
    explicit ActivePrefixes(long long k) : target(k) {}

    long long enter(long long prefix) {
        auto it = frequency.find(prefix - target);
        long long matches = it == frequency.end() ? 0 : it->second;
        ++frequency[prefix];
        return matches;
    }

    void leave(long long prefix) {
        auto it = frequency.find(prefix);
        if (--it->second == 0) frequency.erase(it);
    }
};

using Tree = std::vector<std::vector<int>>;
using Values = std::vector<long long>;

// CP A. Initialize ActivePrefixes active(k); call with u=1, parent=0, before=0.
long long countRecursive(int u, int parent, long long before, const Tree& adj,
                         const Values& value, ActivePrefixes& active) {
    long long p = before + value[u];
    long long paths = active.enter(p);
    for (int child : adj[u]) {
        if (child != parent)
            paths += countRecursive(child, u, p, adj, value, active);
    }
    active.leave(p);
    return paths;
}

// CP B. Frames simulate returning to the caller's neighbor loop.
long long countIterative(int root, long long k, const Tree& adj, const Values& value) {
    struct Frame { int node, parent; long long prefix; std::size_t next; };
    ActivePrefixes active(k);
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
        long long p = f.prefix + value[child];
        paths += active.enter(p);
        stack.push_back({child, f.node, p, 0});
    }
    return paths;
}

// Input: n K, n signed values in vertex ID order, then n-1 undirected edges.
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    long long k;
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
 Sample input                    Sample output
 7 0                             7
 1 -1 2 0 0 -2 -3
 1 2
 1 3
 2 4
 2 5
 3 6
 3 7

═══════════════════════════════════════════════════════════════════
 5. COSTS, VARIATIONS, AND PRACTICE
═══════════════════════════════════════════════════════════════════

 Each vertex enters and exits once. std::unordered_map gives expected
 O(n) total time; collisions can degrade this to O(n²). std::map gives
 O(n log(n+1)) worst-case time. Live keys and traversal frames take
 O(h+1) auxiliary space for height h in edges, excluding input.
 Lookup via operator[] would insert keys for misses and weaken the
 path-space argument unless those entries were also cleaned up.

 Test                        What it checks
 Single node valued K        Count 1, including K=0
 Chain of m zeros, K=0       Count m(m+1)/2; frequency beats membership
 Negative weights            A prefix exceeding K may later drop to K
 Sibling leaves              A completed branch cannot supply a prefix
 Chain of 200,000 zeros      20,000,100,000 paths; use 64-bit answers
                             and an explicit stack for unbounded depth

 Store prefix sums and K in a type wide enough for P, P-K and the
 final count. For n <= 200,000 and |value|, |K| <= 10^9, signed
 64-bit arithmetic covers all three.

 Edge weights: define P[root]=0 and add the incoming edge weight.
 For nonempty ancestor-to-descendant EDGE paths, seed the root's
 actual prefix once, then query/insert when entering each child.
 There is no imaginary prefix above the root in that convention.

 Known arbitrary endpoints u,v: let w be their lowest common ancestor.
 For node values, sum(u,v) = P[u]+P[v]-2P[w]+value[w]. For edge
 weights omit the final node value. These are single-query formulas;
 counting all arbitrary endpoint pairs needs a separate algorithm.

 Practice, in order:
 1. LeetCode 437 — Path Sum III. Direct application: either binary
    template counts signed downward paths in expected linear time.
    https://leetcode.com/problems/path-sum-iii/

 2. Codeforces 1714G — Path Prefixes. Maintain two edge-prefix sums.
    The positive b-weights make the active b-prefix vector sorted.
    Binary-search it on entry and pop on exit. Here the query asks
    for a bound on a prefix, rather than an exact frequency.
    https://codeforces.com/problemset/problem/1714/G

 3. CSES 1138 — Path Queries. With value updates, changing u by delta
    shifts the root-prefix sum of every descendant by delta. Use
    chapter 04's subtree interval and a Fenwick tree for range add /
    point query on top of the initial prefix sums.
    https://cses.fi/problemset/task/1138/

 4. CSES 2080 — Fixed-Length Paths I. Advanced extension: endpoints
    may be in different branches and length counts edges. At a centroid,
    seed depth 0 once. Query depths from a child subtree against
    previous subtrees for K-depth BEFORE inserting that child's depths.
    Recurse on the components. Deferring insertion avoids counting
    same-component paths at the wrong centroid.
    https://cses.fi/problemset/task/2080/
*/
