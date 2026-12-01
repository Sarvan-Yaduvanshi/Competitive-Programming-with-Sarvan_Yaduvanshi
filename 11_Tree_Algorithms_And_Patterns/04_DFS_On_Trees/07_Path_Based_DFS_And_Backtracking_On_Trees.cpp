/*
╔══════════════════════════════════════════════════════════════════╗
║         07 — PATH-BASED DFS AND BACKTRACKING ON TREES            ║
║         Zero to GM Level — Tree Traversals                       ║
╚══════════════════════════════════════════════════════════════════╝

 CONTENTS
 1. What path does the question mean?
 2. Choosing state and deciding what to undo
 3. Sibling dry run: the moment before visiting 5
 4. DSA templates: collect root-to-leaf paths with a target sum
 5. Downward paths: use prefixes to choose the starting point
 6. CP templates: answer ancestor queries from the active path
 7. Costs, boundary cases, and practice

═══════════════════════════════════════════════════════════════════
 1. WHAT PATH DOES THE QUESTION MEAN?
═══════════════════════════════════════════════════════════════════

              1             Root the chapter tree at 1.
            /   \           On entry to 2, the path is [1,2].
           2     3          On entry to 4, it is [1,2,4].
          / \   / \         After leaving 4, it is [1,2] again.
         4   5 6   7

 Every vertex has exactly one path from the root. DFS can maintain
 that path incrementally: choose a child, extend the path, explore,
 then remove the extension. This last step is backtracking.

 Endpoints allowed           Where to examine the active path
 ──────────────────────────────────────────────────────────────
 Root → current node         At every entry
 Root → leaf                 At a leaf, after including its value
 Any ancestor → current      A suffix of the active path at entry
 Any node → any node         May cross two child branches at their
                             common ancestor (chapter 06, two arms)

 Example: 2→5 is a suffix of [1,2,5]. The path 4→2→5 is valid in
 the tree but never appears on one root-to-node stack. Reading the
 endpoint rule first prevents choosing the wrong traversal.

═══════════════════════════════════════════════════════════════════
 2. CHOOSING STATE AND DECIDING WHAT TO UNDO
═══════════════════════════════════════════════════════════════════

 Ask what the next child needs and what must still be true when it
 returns. Carry the smallest state that answers the question.

 Need                         Carry                       On return
 ───────────────────────────────────────────────────────────────────
 Sum, depth, max, XOR         scalar passed by value      automatic
 Actual route / k-th ancestor vector of nodes on path     pop once
 Multiplicity of a value      frequency map               decrement;
                                                          erase at zero
 Closest ancestor of a color  last node/depth per color   restore old entry
 Parities for small alphabet  bit mask passed by value    automatic
 All accepted paths           separate result container   retain each copy

 The invariant for shared state: immediately before entering u it
 describes the root-to-parent path. During the visit it describes
 the root-to-u path. On return it must equal its original contents.

 For a proper-ancestor query, inspect the state BEFORE inserting u.
 For a path ending at u, usually include u FIRST. A shared set alone
 loses multiplicity: on colors red→red, erasing red when the child
 exits would also erase the root's presence. Keep counts or save the
 previous mapping. A bool recording whether insertion actually added
 a key also suffices when only membership matters.

═══════════════════════════════════════════════════════════════════
 3. SIBLING DRY RUN — THE MOMENT BEFORE VISITING 5
═══════════════════════════════════════════════════════════════════

 Give each node its label as its value. Collect root-to-leaf paths
 whose sum is 8. The sum is local to each call; path is shared.

 Event                 Active path        Local sum     Result so far
 ───────────────────────────────────────────────────────────────────
 Enter 1               [1]                    1         []
 Enter 2               [1,2]                  3         []
 Enter leaf 4          [1,2,4]                7         []
 Exit 4; resume 2      [1,2]                  3         []
 Enter leaf 5          [1,2,5]                8         [[1,2,5]]
 Exit 5; resume 2      [1,2]                  3         [[1,2,5]]
 Exit 2; resume 1      [1]                    1         [[1,2,5]]
 Visit 3, then 6, 7    [1,3,6], [1,3,7]     10,11       [[1,2,5]]
 Exit 1                []                     —         [[1,2,5]]

 Forget to pop 4 and the call at 5 sees [1,2,4,5]. Its scalar sum
 can STILL correctly equal 8, so checking the count of matches alone
 misses the bug. Verify the actual saved route. Copy it at the leaf;
 subsequent pops edit the working path.

═══════════════════════════════════════════════════════════════════
 4. DSA TEMPLATES — BINARY TREE WITH A ROOT POINTER
═══════════════════════════════════════════════════════════════════

 Assume TreeNode has val, left, right. Use std::vector (abbreviated
 vector below). Start the recursive version with sum = 0 and empty
 path and out vectors. An empty root produces no paths.

 A. Recursive. Use one cleanup point for both leaves and internal nodes.

     void collect(TreeNode* u, long long sum, long long target,
                  vector<int>& path, vector<vector<int>>& out) {
         if (!u) return;
         path.push_back(u->val);
         sum += u->val;
         if (!u->left && !u->right && sum == target)
             out.push_back(path);
         collect(u->left, sum, target, path, out);
         collect(u->right, sum, target, path, out);
         path.pop_back();
     }

 B. Iterative. The pending stack holds future work; path contains only
 the branch currently being explored. Schedule exit below the children.

     vector<vector<int>> collectIterative(TreeNode* root, long long target) {
         vector<vector<int>> out;
         if (!root) return out;
         struct Event { TreeNode* u; long long sum; bool exit; };
         vector<Event> pending{{root, 0, false}};
         vector<int> path;
         while (!pending.empty()) {
             auto [u, sum, exit] = pending.back();
             pending.pop_back();
             if (exit) {
                 path.pop_back();
                 continue;
             }
             sum += u->val;
             path.push_back(u->val);
             if (!u->left && !u->right && sum == target)
                 out.push_back(path);
             pending.push_back({u, sum, true});
             if (u->right) pending.push_back({u->right, sum, false});
             if (u->left)  pending.push_back({u->left, sum, false});
         }
         return out;
     }

 At 2 the pending events (top at right) are exit1, enter3, exit2,
 enter5, enter4. Processing enter4 places exit4 above enter5, so
 path.pop_back() runs before the sibling reads path.

 Pruning needs a proof. A running sum of 10 can still reach target 8
 through a child worth -2. A consecutive-cat limit, in contrast, is
 permanently violated once a forbidden run has already occurred on
 the route. If pruning after a shared push, perform its matching pop.

═══════════════════════════════════════════════════════════════════
 5. DOWNWARD PATHS — CHOOSE THE START WITH A PREFIX
═══════════════════════════════════════════════════════════════════

 For “sum K anywhere downward,” trying every suffix at every node
 can cost Θ(n²) on a chain. Let P be the sum from root through u.
 A suffix ending at u has sum K for each earlier prefix equal to P-K.
 Keep prefix frequencies for the active ancestors only.

     Before DFS: freq[0] = 1, answer = 0       // Empty prefix before root
     On entry:   P = inherited + value[u]
                 answer += count of (P-K) in freq
                 ++freq[P]
     Recurse:    pass P to each child
     On exit:    --freq[P]; erase the key if its count becomes zero

 Query before inserting: for K=0 a new prefix would match itself
 and count an empty path. To see why rollback matters, use a root
 valued 1 and two children both valued 0. Each child has P=1 and
 should see exactly one earlier prefix 1. If the left child leaves
 its entry behind, the right child reports two matches instead of one.

 Expected Θ(n) time with a hash map; O(n log n) with an ordered map.
 Erasing zero counts keeps active keys within O(h+1), h in edges.
 Use a wide integer for sums and the count: on a zero-valued chain
 with K=0, all n(n+1)/2 nonempty downward paths qualify.

═══════════════════════════════════════════════════════════════════
 6. CP TEMPLATES — ANSWER QUERIES WHILE THE PATH EXISTS
═══════════════════════════════════════════════════════════════════

 Task: find the ancestor k edges above u. Batch the queries by their
 endpoint before DFS; keep each original query index for output.
 On entering u, path[d] is u, where d = path.size()-1. The answer is
 path[d-k] if k <= d, otherwise -1 (k is nonnegative).

 At 5, path = [1,2,5]. k=1 returns 2, k=2 returns 1, k=3 returns -1.
 When 3 is entered later, path = [1,3]. The earlier node at depth 1
 has been replaced naturally by popping and pushing.

 Both CP templates below accept a rooted list of children. The driver
 builds it directly from boss IDs, so there is no parent edge to skip.
 With undirected input, also carry the parent and skip it. A rooted
 leaf has no children; the root of a one-node tree is a leaf too.

 The recursive template mirrors push → answer → children → pop.
 The iterative template saves the next-child index. Its frame stays
 live until its last child returns, giving one frame per path node
 even for a root with 200,000 children.
*/

#include <cstddef>
#include <iostream>
#include <vector>

struct Query {
    int k;
    int outputIndex;
};

using Children = std::vector<std::vector<int>>;
using Queries = std::vector<std::vector<Query>>;

void answerHere(int u, const Queries& queries, const std::vector<int>& path,
                std::vector<int>& answers) {
    int depth = static_cast<int>(path.size()) - 1;
    for (const Query& query : queries[u]) {
        answers[query.outputIndex] = query.k <= depth ? path[depth - query.k] : -1;
    }
}

void visitRecursive(int u, const Children& children, const Queries& queries,
                    std::vector<int>& path, std::vector<int>& answers) {
    path.push_back(u);
    answerHere(u, queries, path, answers);
    for (int child : children[u])
        visitRecursive(child, children, queries, path, answers);
    path.pop_back();
}

void visitIterative(int root, const Children& children, const Queries& queries,
                    std::vector<int>& answers) {
    struct Frame { int node; std::size_t nextChild; };
    std::vector<int> path{root};
    std::vector<Frame> stack{{root, 0}};
    answerHere(root, queries, path, answers);

    while (!stack.empty()) {
        Frame& frame = stack.back();
        if (frame.nextChild == children[frame.node].size()) {
            path.pop_back();
            stack.pop_back();
            continue;
        }
        int child = children[frame.node][frame.nextChild++];
        path.push_back(child);
        stack.push_back({child, 0});
        answerHere(child, queries, path, answers);
    }
}

// Company Queries I input: n q, bosses of employees 2..n, then q pairs u k.
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    Children children(n + 1);
    for (int u = 2; u <= n; ++u) {
        int boss;
        std::cin >> boss;
        children[boss].push_back(u);
    }
    Queries queries(n + 1);
    for (int i = 0; i < q; ++i) {
        int u, k;
        std::cin >> u >> k;
        queries[u].push_back({k, i});
    }
    std::vector<int> answers(q);
    visitIterative(1, children, queries, answers);
    for (int ancestor : answers) std::cout << ancestor << '\n';
    return 0;
}

/*
 Sample input                  Sample output (one line per query)
 7 5                           2
 1 1 2 2 3 3                   3
 5 1                           1
 6 1                           -1
 5 2                           -1
 3 2
 1 1

═══════════════════════════════════════════════════════════════════
 7. COSTS, BOUNDARY CASES, AND PRACTICE
═══════════════════════════════════════════════════════════════════

 Let L be the sum of lengths of the output paths, h the height in edges.
 Both binary templates take Θ(n+L) time and O(h+1) working space
 beyond the output for a nonempty tree. Copying an accepted route
 costs its length. Copying the partial route at EVERY edge can cost
 Θ(n²) even when no route is accepted.

 Both CP templates take Θ(n+q) time, O(h+1) traversal space and
 O(n+q) total storage including input, grouped queries, and answers.
 On a chain with n=200,000, the iterative frames avoid deep function
 calls. After leaving the root the working path must be empty.

 Check a single matching root, sibling leaves with duplicate values,
 negative values, a query deeper than the root, and several queries
 for one vertex in a different order from the DFS traversal.

 Practice — each problem asks for a different piece of path state:

 1. LeetCode 113 — Path Sum II. Carry sum and route; copy at a matching
    leaf. A matching sum at an internal node is insufficient.
    https://leetcode.com/problems/path-sum-ii/

 2. GFG — Sum Nodes on Longest Path. Carry depth and sum. Compare
    leaves by length first, then sum; keep the overall winner.
    https://www.geeksforgeeks.org/problems/sum-of-the-longest-bloodline-of-a-tree/1

 3. Codeforces 580C — Kefa and Park. Pass the consecutive-cat count
    by value, reset on an unmarked vertex, prune an invalid branch.
    https://codeforces.com/problemset/problem/580/C

 4. LeetCode 1457 — Pseudo-Palindromic Paths in a Binary Tree.
    Toggle a digit's bit in a by-value mask. At a leaf at most one
    bit may be set; (mask & (mask - 1)) == 0 also accepts zero.
    https://leetcode.com/problems/pseudo-palindromic-paths-in-a-binary-tree/

 5. CSES 1687 — Company Queries I. Group queries by endpoint and
    index the current path as in section 6. Works offline because
    all queries are known before the traversal and the tree is fixed.
    https://cses.fi/problemset/task/1687/

 6. LeetCode 437 — Path Sum III. Count every nonempty downward path
    using the active prefix frequencies from section 5.
    https://leetcode.com/problems/path-sum-iii/

 7. LeetCode 1766 — Tree of Coprimes. For each allowed value, keep
    its deepest active occurrence. Query compatible values before
    installing the current occurrence and restore its predecessor.
    https://leetcode.com/problems/tree-of-coprimes/

 8. LeetCode 3425 — Longest Special Path. Maintain the left boundary
    of a distinct-value suffix by depth. Save and restore last-seen
    depths; use root distances for weighted length. On equal lengths
    compare node counts as the statement requires.
    https://leetcode.com/problems/longest-special-path/
*/
