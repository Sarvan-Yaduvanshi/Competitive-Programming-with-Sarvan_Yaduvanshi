/*
╔══════════════════════════════════════════════════════════════════╗
║          12 — K-TH ANCESTOR WITH THE SAME VALUE                  ║
║          Zero to GM Level — Tree Traversals                      ║
╚══════════════════════════════════════════════════════════════════╝

 CONTENTS
 1. What does k count?
 2. One stack per value: query, push, explore, pop
 3. Sibling dry run: why node 4 must leave before node 5
 4. Four C++ templates: binary pointers and CP adjacency lists
 5. Constraints, edge cases, and query variations
 6. Related practice, including CSES

═══════════════════════════════════════════════════════════════════
 1. WHAT DOES k COUNT?
═══════════════════════════════════════════════════════════════════

 From u's parent, walk toward the root. Count only ancestors whose
 value equals u's value. Return the identity of the k-th match,
 counting from 1. The current node is excluded.

 Example path (ID:value):  1:A → 2:B → 3:A → 4:B → 5:A
 At 5 the matching ancestors, nearest first, are 3 and 1.
 k=1 gives 3; k=2 gives 1; k=3 has no answer. The second match is
 four edges above 5. The rank counts matches, not edges.

 Chapter 11 remembered the last A. To reach the second or third A,
 retain all active A nodes in depth order. A vector used as a stack
 supports push/pop at the back AND direct lookup by rank.

═══════════════════════════════════════════════════════════════════
 2. ONE STACK PER VALUE
═══════════════════════════════════════════════════════════════════

 Before entering u, bucket[x] contains exactly its strict ancestors
 labeled x, from shallowest at the front to deepest at the back.
 Let S = bucket[value[u]], m = its length:

     1. Query    If m >= k, answer[u] = S[m-k]; otherwise NONE.
     2. Push     Append u to S. Children can now count u.
     3. Explore  Visit every child, sharing the buckets.
     4. Pop      Remove u from S. Erase the bucket if it is empty.

 Index check: m=3, S=[a,b,c]. The nearest (k=1) is S[2]=c.
 The third (k=3) is S[0]=a. Check the length before subtracting;
 vector.size() is unsigned. The problem requires k >= 1.

 Why it works: at the root every bucket is empty. Pushing u adds
 exactly the one new ancestor that its children gain. After all
 descendants return, u is again the last entry in its bucket, so
 one pop restores the original state. Other label buckets need no
 change at this exit. A saved answer remains valid after the pop.

═══════════════════════════════════════════════════════════════════
 3. SIBLING DRY RUN — k = 2
═══════════════════════════════════════════════════════════════════

 Reuse chapter 11's tree. Labels are letters; the numbers are IDs.

                1:A
              /     \
            2:A     3:B
           /   \   /   \
         4:A  5:A 6:C  7:C

 Event      Bucket for this label BEFORE     Answer     Bucket AFTER
 ───────────────────────────────────────────────────────────────────
 Enter 1:A              []                    none        [1]
 Enter 2:A              [1]                   none        [1,2]
 Enter 4:A              [1,2]                  1          [1,2,4]
 Exit  4:A              [1,2,4]                —          [1,2]
 Enter 5:A              [1,2]                  1          [1,2,5]
 Exit  5:A              [1,2,5]                —          [1,2]
 Exit  2:A              [1,2]                  —          [1]
 Enter 3:B              []                    none        [3]
 Enter 6:C              []                    none        [6]
 Exit  6:C              [6]                    —          erased
 Enter 7:C              []                    none        [7]
 Exit  7:C              [7]                    —          erased
 Exit  3:B              [3]                    —          erased
 Exit  1:A              [1]                    —          erased

 By vertex ID:  -1  -1  -1  1  1  -1  -1

 At 5 the two valid A ancestors are 2, then 1. If 4 was never popped,
 the bucket reads [1,2,4]; rank 2 now returns 2. That wrong answer
 looks plausible because 2 really IS an ancestor. Check its rank.
 Erasing the whole A bucket at 4 would instead lose both ancestors.

═══════════════════════════════════════════════════════════════════
 4. FOUR C++ TEMPLATES
═══════════════════════════════════════════════════════════════════

 The shared PathBuckets helper below uses integer labels and stores
 either IDs or pointers. enter reads the answer BEFORE pushing the
 current node. leave pops exactly one identity. Start each traversal
 with fresh buckets. Pointer results use nullptr for a missing match;
 the CP templates use -1 for missing and positive integers for IDs.

 DSA A. Recursive binary tree. TreeNode has val, left, and right.
 Start with PathBuckets<const TreeNode*> buckets(nullptr) and an
 empty NodeAnswers out. Duplicate values still get separate answers.

     using NodeAnswers = std::unordered_map<const TreeNode*, const TreeNode*>;

     void binaryRecursive(const TreeNode* u, int k,
                          PathBuckets<const TreeNode*>& buckets, NodeAnswers& out) {
         if (!u) return;
         out[u] = buckets.enter(u->val, u, k);
         binaryRecursive(u->left, k, buckets, out);
         binaryRecursive(u->right, k, buckets, out);
         buckets.leave(u->val);
     }

 DSA B. Iterative binary tree. Schedule an exit below the child
 entries. When enter-4 finishes scheduling its children, exit-4 is
 still above enter-5; the sibling cannot run before cleanup.

     NodeAnswers binaryIterative(const TreeNode* root, int k) {
         NodeAnswers out;
         if (!root) return out;
         PathBuckets<const TreeNode*> buckets(nullptr);
         struct Event { const TreeNode* node; bool exit; };
         std::vector<Event> pending{{root, false}};
         while (!pending.empty()) {
             auto [u, exit] = pending.back();
             pending.pop_back();
             if (exit) {
                 buckets.leave(u->val);
                 continue;
             }
             out[u] = buckets.enter(u->val, u, k);
             pending.push_back({u, true});
             if (u->right) pending.push_back({u->right, false});
             if (u->left)  pending.push_back({u->left, false});
         }
         return out;
     }

 CP C and D use 1-based undirected adjacency lists. The caller chooses
 the root. Skip the parent edge. The iterative frame stays active until
 its last neighbor has been examined, which gives a precise pop point.
*/

#include <cstddef>
#include <iostream>
#include <unordered_map>
#include <vector>

using Label = long long;
using Tree = std::vector<std::vector<int>>;

template <typename Node>
class PathBuckets {
    Node missing;
    std::unordered_map<Label, std::vector<Node>> byValue;

public:
    explicit PathBuckets(Node missingNode) : missing(missingNode) {}

    // k >= 1. Copy the identity before push_back can reallocate storage.
    Node enter(Label value, Node current, int k) {
        auto& nodes = byValue[value];
        auto rank = static_cast<std::size_t>(k);
        Node answer = nodes.size() >= rank ? nodes[nodes.size() - rank] : missing;
        nodes.push_back(current);
        return answer;
    }

    void leave(Label value) {
        auto it = byValue.find(value);
        it->second.pop_back();
        if (it->second.empty()) byValue.erase(it);
    }
};

// C. Initialize PathBuckets<int> buckets(-1), answer(n+1,-1);
// call cpRecursive(root, 0, k, adj, value, buckets, answer).
void cpRecursive(int u, int parent, int k, const Tree& adj,
                 const std::vector<Label>& value, PathBuckets<int>& buckets,
                 std::vector<int>& answer) {
    answer[u] = buckets.enter(value[u], u, k);
    for (int child : adj[u]) {
        if (child != parent)
            cpRecursive(child, u, k, adj, value, buckets, answer);
    }
    buckets.leave(value[u]);
}

// D. Each frame stores where the suspended neighbor loop will resume.
std::vector<int> cpIterative(int root, int k, const Tree& adj,
                             const std::vector<Label>& value) {
    struct Frame { int node, parent; std::size_t next; };
    std::vector<int> answer(adj.size(), -1);
    std::vector<Frame> stack{{root, 0, 0}};
    PathBuckets<int> buckets(-1);
    answer[root] = buckets.enter(value[root], root, k);

    while (!stack.empty()) {
        Frame& f = stack.back();
        if (f.next == adj[f.node].size()) {
            buckets.leave(value[f.node]);
            stack.pop_back();
            continue;
        }
        int child = adj[f.node][f.next++];
        if (child == f.parent) continue;
        answer[child] = buckets.enter(value[child], child, k);
        stack.push_back({child, f.node, 0});
    }
    return answer;
}

// Input: n k, then n integer labels, then n-1 edges. Root at vertex 1.
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, k;
    if (!(std::cin >> n >> k) || n < 1 || k < 1) return 0;
    std::vector<Label> value(n + 1);
    for (int u = 1; u <= n; ++u) std::cin >> value[u];
    Tree adj(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    auto answer = cpIterative(1, k, adj, value);
    for (int u = 1; u <= n; ++u)
        std::cout << answer[u] << (u == n ? '\n' : ' ');
    return 0;
}

/*
 Sample input (A=10, B=20, C=30)        Sample output
 7 2                                   -1 -1 -1 1 1 -1 -1
 10 10 20 10 10 30 30
 1 2
 1 3
 2 4
 2 5
 3 6
 3 7

═══════════════════════════════════════════════════════════════════
 5. COMPLEXITY, EDGE CASES, AND QUERY VARIATIONS
═══════════════════════════════════════════════════════════════════

 Each vertex pushes and pops once. Rank lookup by vector index takes
 O(1) even for large k. Hashing and amortized vector growth give O(n)
 expected total time. Traversal frames and live bucket entries each
 number O(h+1), h in edges. Vectors can retain spare capacity after
 pops; total allocated storage including input and output is O(n).
 A chain of 200,000 nodes is a reason to use explicit frames.

 • k=1 reproduces chapter 11. With all labels equal, the answer is
   the ordinary k-th ancestor. With all labels distinct, all are missing.
 • If k exceeds the number of matches, answer NONE even when the
   depth exceeds k. Equal values in completed sibling branches never count.
 • With a small known alphabet, use an array of vectors indexed by
   label. For sparse labels, compression followed by indexed vectors
   gives deterministic O(n log n) preprocessing and O(n) traversal
   for the ID-based implementation.

 Different k per vertex? Pass k[u] at entry; the bucket is the same.
 Many offline queries (u,k)? Group them by u and look up every rank
 BEFORE pushing u once. Store answers by query index. With n nodes
 and q queries this takes expected O(n+q) time.

 Queries arriving AFTER the traversal? Build near[u], the nearest
 matching ancestor from chapter 11. Following near twice reaches the
 second match. These links form a forest of same-label chains toward
 the roots (several nodes can share one parent). Binary lifting over
 these links supports O(log n) queries with O(n log n) preprocessing
 time and space. Jumping on the original parent links would count edges.

═══════════════════════════════════════════════════════════════════
 6. PRACTICE — NAME WHAT IS BEING RANKED
═══════════════════════════════════════════════════════════════════

 1. Chapter exercise — run the sample at k=1, 2 and 3. For node 5
    the outputs must be 2, 1 and -1 respectively. Then change node 2
    to B: node 5 still has depth 2, but only one matching ancestor.

 2. CSES 1687 — Company Queries I. The original problem ranks ALL
    ancestors by distance. For an offline solution, keep one stack
    for the entire active path and group queries by employee. To
    practice the labeled variant, give employees department labels
    and index only the employee's department stack before pushing.
    https://cses.fi/problemset/task/1687/

 3. LeetCode 3331 — Find Subtree Sizes After Changes. Its parent
    selection is the k=1 case on character labels. Discover parents
    on the original tree, then compute the resulting subtree sizes.
    https://leetcode.com/problems/find-subtree-sizes-after-changes/

 4. AtCoder ABC198 E — Unique Color. Ask whether the strict-ancestor
    bucket is empty before pushing the current node. This isolates
    the missing-match case without needing a rank.
    https://atcoder.jp/contests/abc198/tasks/abc198_e?lang=en
*/
