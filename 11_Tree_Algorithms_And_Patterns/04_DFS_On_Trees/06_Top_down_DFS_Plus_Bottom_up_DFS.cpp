/*
╔══════════════════════════════════════════════════════════════════╗
║         06 — TOP-DOWN DFS AND BOTTOM-UP DFS ON TREES             ║
║         Zero to GM Level — Tree Traversals                       ║
╚══════════════════════════════════════════════════════════════════╝

 CONTENTS
 1. Discover the direction from the question
 2. Trace one call: enter, resume after a child, exit
 3. DSA templates: root pointers, recursive and iterative
 4. Path state: copy, share, restore
 5. Bottom-up design: what may cross the parent edge?
 6. Two passes: inside, outside, and rerooting
 7. A 2300-level worked transition: CF 708C Centroids
 8. CP templates, constraints, and runnable example
 9. Practice by dependency

═══════════════════════════════════════════════════════════════════
 1. DISCOVER THE DIRECTION FROM THE QUESTION
═══════════════════════════════════════════════════════════════════

              1              Use the tree from chapters 04 and 05.
            /   \            Root at 1; visit children left to right.
           2     3           Depth and height below count EDGES.
          / \   / \
         4   5 6   7

 How deep is node 2? Its parent already knows its own depth is 0.
 Send 0 + 1 down edge (1,2). Node 2 can give its answer on arrival,
 even before seeing a child. This is TOP-DOWN information.

 How tall is the subtree of 2? Ask 4 and 5 how far their deepest
 leaves are. Both return 0. Node 2 can now return 1 + max(0,0) = 1.
 This is BOTTOM-UP information.

 Fix the root before writing the recurrence. Across a parent-child
 edge, name the quantity that travels, its direction, and its base:

 Quantity             Direction        Base              Transition
 ───────────────────────────────────────────────────────────────────
 Depth                parent → child   root = 0          depth[p] + 1
 Root-to-node sum     parent → child   before root = 0   sum[p] + val[u]
 Maximum on path      parent → child   root = val[root]  max(prev,val[u])
 Subtree size         child → parent   leaf = 1          1 + Σ size[c]
 Subtree sum          child → parent   leaf = val[u]     val[u] + Σ sum[c]
 Height (edges)       child → parent   leaf = 0          max(0,1+h[c])
 Farthest anywhere    both ways        self at dist 0    see section 6

 In the height row take the maximum over all children. In a binary
 tree an empty child's height is -1, so the same formula handles leaves.
 For a node-count height convention, empty = 0 and leaf = 1 instead.

 Informal clue: “ancestors / path so far” suggests a parameter;
 “descendants / independently solved branches” suggests a return.
 The same problem can admit both designs. For root-to-leaf target
 sum, pass the remaining target down. For each node's subtree sum,
 combine its children's totals on the way up.

═══════════════════════════════════════════════════════════════════
 2. TRACE ONE CALL: ENTER, RESUME AFTER A CHILD, EXIT
═══════════════════════════════════════════════════════════════════

 On entry: the caller has supplied the inherited state for u.
 Between children: a completed child result can update a local total.
 On exit: all children have contributed; publish the finished result.

 Event              What is ready now?                 Action
 ───────────────────────────────────────────────────────────────────
 Enter 1            depth = 0                          start size at 1
   Enter 2          depth = 1                          start size at 1
     Enter/exit 4   depth = 2, leaf size = 1           return 1
   Resume 2         first child is complete            partial size = 2
     Enter/exit 5   depth = 2, leaf size = 1           return 1
   Exit 2           both children complete             return 3
 Resume 1           child 2 returned 3                 partial size = 4
   Explore 3        children 6 and 7 return 1 each     return 3
 Exit 1             both child subtrees complete       return 7

 Entry order  1 2 4 5 3 6 7     Exit order  4 5 2 6 7 3 1
 By node ID   1 2 3 4 5 6 7
 Depth        0 1 1 2 2 2 2     Size        7 3 3 1 1 1 1

 Why this works: depth is correct at the root, and each edge extends
 a correct path by one. For size, a leaf is correct; the children of
 u partition its proper descendants, so adding their correct counts
 and one counts every node in u's subtree exactly once.

═══════════════════════════════════════════════════════════════════
 3. DSA TEMPLATES — BINARY TREE WITH A ROOT POINTER
═══════════════════════════════════════════════════════════════════

 Assume Node has left/right pointers and integer depth/size fields.
 The fields make the answers visible at every node. For a fixed node
 type, external arrays keyed by unique IDs or maps keyed by pointer
 can hold the same answers. A node value may occur more than once.

 A. Recursive. Pass depth by value; return size to the caller.
 Call walk(root, 0). An empty root returns 0.

     int walk(Node* u, int depth) {
         if (!u) return 0;
         u->depth = depth;
         int left = walk(u->left, depth + 1);
         int right = walk(u->right, depth + 1);
         u->size = 1 + left + right;
         return u->size;
     }

 B. Iterative. An exit event stands for the work after both calls.
 Last pushed = first processed. Push exit BEFORE pushing children.

     void walkIterative(Node* root) {
         if (!root) return;
         struct Event { Node* u; int depth; bool exiting; };
         std::vector<Event> stack{{root, 0, false}};
         while (!stack.empty()) {
             auto [u, d, exiting] = stack.back();
             stack.pop_back();
             if (exiting) {
                 int left = u->left ? u->left->size : 0;
                 int right = u->right ? u->right->size : 0;
                 u->size = 1 + left + right;
             } else {
                 u->depth = d;
                 stack.push_back({u, d, true});
                 if (u->right) stack.push_back({u->right, d + 1, false});
                 if (u->left)  stack.push_back({u->left, d + 1, false});
             }
         }
     }

 After entering 2, the pending work is [exit 1, enter 3, exit 2,
 enter 5, enter 4], top at right. The event for exiting 2 can safely
 read both sizes: it stays below every event created by 4 and 5.

═══════════════════════════════════════════════════════════════════
 4. PATH STATE — COPY, SHARE, RESTORE
═══════════════════════════════════════════════════════════════════

 A scalar passed by value gives each call its own depth, bound, or
 sum. A shared path vector needs push on entry and pop on exit.
 A shared lastSeen[color] needs the previous entry saved and restored:
 the previous matching ancestor may still be active after u returns.

 Lifetime                     Example                  On exit
 ───────────────────────────────────────────────────────────────────
 Only this call               local partial size       return it
 Only this root-to-node path  prefix frequency         undo this entry
 Whole traversal              number of valid paths    keep it
 Permanent per-node answer    depth[u], size[u]        keep it

 Worked interview pattern — count downward paths of sum K.
 Let P be the root-to-u sum. A path ending at u has sum K whenever
 its starting point is just after an active prefix equal to P-K.
 Several ancestors can have the same prefix, so store a frequency.

     // Initialize once per tree: freq = {{0, 1}}, answer = 0.
     // freq maps long long prefix sums to counts; answer is long long.
     void countPaths(Node* u, long long before) {
         if (!u) return;
         long long p = before + u->val;
         auto hit = freq.find(p - K);
         if (hit != freq.end()) answer += hit->second;
         ++freq[p];
         countPaths(u->left, p);
         countPaths(u->right, p);
         if (--freq[p] == 0) freq.erase(p);
     }

 Test the order on a root of value 1 with two children of value 0,
 K = 0. Each child contributes one single-node path. The root's
 prefix 1 stays active for both children. If the first child leaves
 its extra copy behind, the second child counts a phantom third path.
 Looking up before inserting prevents counting an empty path at u.

 Iterative translation: put the inherited sum in ENTER. On ENTER,
 query, increment, then push EXIT(p) below both child events. On
 EXIT(p), decrement and erase exactly as above. The event ordering
 isolates siblings even when keys repeat. Hash lookups give expected
 O(n) total time; an ordered map gives O(n log n). Copying a full
 map or path at each call can cost Θ(n²) on a chain.

═══════════════════════════════════════════════════════════════════
 5. BOTTOM-UP DESIGN — WHAT MAY CROSS THE PARENT EDGE?
═══════════════════════════════════════════════════════════════════

 A parent often needs less information than the final answer.
 For a maximum-sum simple path in a binary tree, two profitable
 arms can meet at u. Only ONE arm can continue through u's parent:
 adding the parent to both arms would give u three path neighbors.

     // Nonempty input; initialize best to the smallest long long.
     long long gain(Node* u) {
         if (!u) return 0;
         long long a = std::max(0LL, gain(u->left));
         long long b = std::max(0LL, gain(u->right));
         best = std::max(best, u->val + a + b);
         return u->val + std::max(a, b);
     }

 At node 2 with child gains 4 and 5, the completed path 4→2→5
 scores 11. The gain offered to node 1 is 7. On an all-negative
 tree, best records the least-negative single node. Initializing
 best to zero would incorrectly allow an empty answer.

 For diameter in edges, use the same shape: each child offers
 1 + height[child]. Retain the two largest arm lengths from distinct
 children, padding with zeros. Their sum is the best path through u;
 their maximum is the height to pass up. On the chapter tree the
 arms at 1 are 2 and 2, yielding diameter 4.

 When a decision blocks a neighboring decision, return multiple
 states. Example — maximum number of matched edges in a subtree:
   free[u]    = optimum when edge (parent,u) is unused
   blocked[u] = optimum when that edge is used, excluding that edge
   base       = sum of free[c] over all children
   blocked[u] = base
   free[u]    = base + max(0, max_c(1 + blocked[c] - free[c]))

 Taking (u,c) spends u's one available match. Remove the old child
 contribution, replace it with blocked[c], and count the chosen edge.
 Both states are zero at a leaf. The root answer is free[root].
 Iteratively compute both in reverse discovery order. Their meaning
 already encodes the boundary condition; traversal order alone cannot
 decide whether two child solutions are compatible.

═══════════════════════════════════════════════════════════════════
 6. TWO PASSES — INSIDE, OUTSIDE, AND REROOTING
═══════════════════════════════════════════════════════════════════

 Can one DFS compute depth and size? Yes: depth is available on
 entry and size on exit. What if a child's inherited answer depends
 on its siblings? An early descent cannot use an unprocessed sibling.
 First collect all subtree summaries; then distribute outside results.

 Example A. D[u] = sum of distances from u to ALL vertices.
 First root the tree at r. D[r] is the sum of all depths. Compute
 size[] bottom-up. Move the viewpoint across (u,c): size[c] vertices
 get one step closer and n-size[c] get one farther away. Therefore

     D[c] = D[u] + n - 2 * size[c].

 On the chapter tree D[1] = 10. At 2 the sum is 10 + 7 - 6 = 11.
 At 4 it becomes 11 + 7 - 2 = 16. The executable in section 8
 implements this transfer. Use 64-bit totals: on a chain an endpoint
 sees n(n-1)/2. With edge length w, multiply the change by w.

 Example B. Farthest distance from each vertex (all unit edges).
 Let down[u] be the farthest distance within u's subtree. Let up[u]
 be the best distance to u itself or to a node outside its subtree.
 Initialize up[root] = 0. Pass to each child c:

     up[c] = 1 + max(up[u], best arm from a sibling of c, 0).
     farthest[u] = max(down[u], up[u]).

 At 2 the outside route through 1 reaches leaf 6 in three edges.
 At 4 that route has length four. To exclude c in O(1), store the
 largest two child arms with their child IDs. Two arms of equal
 length from DIFFERENT children must both survive.

 General template. Across edge u→v, send a summary of u's side with
 v's contribution excluded. For sums, subtract; for maxima, keep
 the best two sources. For an associative merge with identity e,
 build prefix and suffix aggregates over the neighbor contributions:

     pre[0] = e;     pre[i+1] = merge(pre[i], contribution[i])
     suf[d] = e;     suf[i]   = merge(contribution[i], suf[i+1])
     except(i) = merge(pre[i], suf[i+1])

 Include the incoming parent contribution among those neighbors.
 Apply the node's own contribution and edge transition as the state
 requires. All exclusions cost O(degree(u)) for constant-time merges.
 Rescanning every sibling for every child costs Θ(n²) on a star.

═══════════════════════════════════════════════════════════════════
 7. A 2300-LEVEL TRANSITION — CF 708C CENTROIDS
═══════════════════════════════════════════════════════════════════

 For EACH candidate u, can it become a centroid after at most one
 edge replacement? Removing a centroid leaves no part larger than
 H = floor(n/2). At most one component around u can exceed H.
 Call its size B. A move must shrink it by at least B-H vertices.

 Think of detaching a connected branch of size t from that component
 and reattaching it directly to u. The old component becomes B-t;
 the new branch has size t. Both fit exactly when B-H <= t <= H.
 Thus the only summary needed from a side is its LARGEST detachable
 branch of size at most H (zero means none).

 Root once. Let inside[u] be this largest branch on u's subtree side
 of its parent edge. If size[u] <= H, the whole side is optimal;
 otherwise take max inside[c] over children, defaulting to zero.
 For the root, the same recurrence serves as a summary of its children.

 Let outside[c] summarize the opposite side of edge (u,c).
 If n-size[c] <= H, the entire opposite side qualifies. Otherwise
 the best candidate is max(outside[u], inside[sibling] for siblings
 of c), defaulting to zero at the root. Keep two child maxima for
 exclusion. This is the second, top-down pass.

 To answer u, inspect each child side (size[c], inside[c]) and its
 parent side (n-size[u], outside[u]). If all fit, answer yes already.
 For the unique oversized side, test best >= B-H. These candidates
 cover the possible cuts: inside that component, the piece that moves
 is exactly the side of a cut edge away from u. Each side is visited
 O(1) times per edge across both passes. Total O(n) time and space.

 Tiny adversarial case: a five-node star, H=2. At a leaf, B=4 and
 the largest detachable branch in that side is another leaf of size 1.
 It needs 2, so the answer is no. At the center every part already fits.
 This case exposes implementations that accidentally reuse the excluded
 child's contribution or treat any oversized side as movable whole.
 Problem: https://codeforces.com/problemset/problem/708/C

═══════════════════════════════════════════════════════════════════
 8. CP TEMPLATES, CONSTRAINTS, AND RUNNABLE EXAMPLE
═══════════════════════════════════════════════════════════════════

 Use an undirected, connected tree with IDs 1..n and n >= 1.
 In recursiveLocal, depth flows down and size returns up. To use it,
 initialize depth and size arrays of length n+1, then call
 recursiveLocal(1, 0, 0, adj, depth, size). With a directed child list
 built from a parent array, iterate the children directly.

 The runnable version records a parent-before-child DFS order, scans
 backward for size, then forward for all distance sums. Reversing the
 order suffices for independent child merges. Shared path rollback
 needs nested entry/exit events or frames with a next-child index.

 Shape / operation                Resource to account for
 Single vertex                    depth 0, size 1, distance sum 0
 Complete binary, n <= 10^6       At most 20 real nodes on one path
 Chain, n = 200,000               Up to 200,000 recursive frames
 Star rooted at center            Only 2 levels; a push-all stack
                                  can hold n-1 pending children
 Constant-size states             Θ(n) time and O(n) saved arrays
 Binary ENTER/EXIT stack          O(h+1) entries for height h in edges
 Explicit next-child frames       O(h+1) frames even at high degree

 C++ has no portable safe recursion depth. Choose the iterative path
 for a possible deep chain. Reset counters, maps and output arrays for
 each independent tree. If only a single subtree summary is needed,
 recursion can return it using O(h+1) frames and no result array.
*/

#include <iostream>
#include <vector>

using Tree = std::vector<std::vector<int>>;

static int recursiveLocal(const int u, const int parent, const int inheritedDepth, const Tree& adj,
                          std::vector<int>& depth, std::vector<int>& size) {
    depth[u] = inheritedDepth;
    int total = 1;
    for (const int& child : adj[u]) {
        if (child == parent) continue;
        total += recursiveLocal(child, u, inheritedDepth + 1, adj, depth, size);
    }
    size[u] = total;
    return total;
}

struct Results {
    std::vector<int> depth, size;
    std::vector<long long> distanceSum;
};

static Results iterativeAll(int root, const Tree& adj) {
    const int n = static_cast<int>(adj.size()) - 1;
    Results result;
    result.depth.assign(n + 1, 0);
    result.size.assign(n + 1, 1);
    result.distanceSum.assign(n + 1, 0);
    std::vector<int> parent(n + 1, 0), stack{root}, order;

    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        order.push_back(u);
        result.distanceSum[root] += result.depth[u];
        for (auto it = adj[u].rbegin(); it != adj[u].rend(); ++it) {
            int child = *it;
            if (child == parent[u]) continue;
            parent[child] = u;
            result.depth[child] = result.depth[u] + 1;
            stack.push_back(child);
        }
    }

    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        int u = *it;
        if (u != root) result.size[parent[u]] += result.size[u];
    }
    for (int u : order) {
        if (u == root) continue;
        result.distanceSum[u] = result.distanceSum[parent[u]] + n
                              - 2LL * result.size[u];
    }
    return result;
}

// Input: n followed by n-1 undirected edges. Root at 1.
// Output: one row per vertex, in ID order.
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin >> n) || n < 1) return 0;
    Tree adj(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    const Results result = iterativeAll(1, adj);
    std::cout << "node depth size distanceSum\n";
    for (int u = 1; u <= n; ++u) {
        std::cout << u << ' ' << result.depth[u] << ' ' << result.size[u]
                  << ' ' << result.distanceSum[u] << '\n';
    }
}

/*
 Sample input             Sample output
 7                        node depth size distanceSum
 1 2                      1 0 7 10
 1 3                      2 1 3 11
 2 4                      3 1 3 11
 2 5                      4 2 1 16
 3 6                      5 2 1 16
 3 7                      6 2 1 16
                          7 2 1 16

═══════════════════════════════════════════════════════════════════
 9. PRACTICE BY DEPENDENCY
═══════════════════════════════════════════════════════════════════

 A. Inherit one quantity. Say exactly what it means before updating it.

 • LC 1448 — Count Good Nodes in Binary Tree. Pass the greatest value
   on the ancestor path; equality counts. Try a negative-valued root.
   https://leetcode.com/problems/count-good-nodes-in-binary-tree/
 • LC 98 — Validate Binary Search Tree. Pass two open bounds.
   An ancestor several levels up can invalidate a locally legal child.
   https://leetcode.com/problems/validate-binary-search-tree/
 • GFG — Node and Ancestor Max Diff. Maximize ancestor minus proper
   descendant. Try passing the largest ancestor down, then solve again
   by returning the smallest descendant-side value upward.
   https://www.geeksforgeeks.org/problems/maximum-difference-between-node-and-its-ancestor/1
 • LC 437 — Path Sum III. Query active prefix frequencies, insert,
   explore, undo. Include two equal prefix sums in a hand trace.
   https://leetcode.com/problems/path-sum-iii/

 B. Return a summary. Decide what an empty subtree contributes.

 • LC 110 — Balanced Binary Tree. Return height or a failure marker;
   recomputing heights from scratch can repeat entire subtree walks.
   https://leetcode.com/problems/balanced-binary-tree/
 • LC 124 — Binary Tree Maximum Path Sum. Separate a gain the parent
   can extend from a two-arm path completed at the current node.
   https://leetcode.com/problems/binary-tree-maximum-path-sum/
 • LC 968 — Binary Tree Cameras. Distinguish a camera at the root of
   a subtree, a covered node, and a node still requesting coverage.
   https://leetcode.com/problems/binary-tree-cameras/
 • CSES — Tree Matching. Use the two edge-availability states in §5.
   https://cses.fi/problemset/task/1130/
 • CF 767C — Garland (2000). In postorder, when selecting a non-root
   component to cut, decide what residual sum its parent receives.
   https://codeforces.com/problemset/problem/767/C

 C. Combine directions. Name the contribution that must be excluded.

 • LC 834 — Sum of Distances in Tree. Derive the edge transfer in §6;
   adapt the chapter's 1-based driver to the problem's 0-based IDs.
   https://leetcode.com/problems/sum-of-distances-in-tree/
 • CSES — Tree Distances I. Compute each vertex's farthest distance
   with inside and outside arms; test two equally deep siblings.
   https://cses.fi/problemset/task/1132/
 • CF 1324F — Maximum White Subtree (1800). Score black as -1 and
   white as +1. When sending the parent's side down, first exclude
   the receiving child's positive contribution.
   https://codeforces.com/problemset/problem/1324/F
 • CF 708C — Centroids (2300). Implement §7. Test a chain of even
   length, a star, and two candidates tied for the largest branch.
   https://codeforces.com/problemset/problem/708/C
 • CF 633F — The Chocolate Spree (2600). Two vertex-disjoint paths
   can be separated by cutting an edge on the route between them.
   Compute the best complete path on BOTH sides of each cut. A side
   summary needs an extendable arm as well as its best internal path.
   Combine the two sides' complete paths, then maximize over cuts.
   https://codeforces.com/problemset/problem/633/F
*/
