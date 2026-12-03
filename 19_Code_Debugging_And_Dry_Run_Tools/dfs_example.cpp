#include "dfs_debugging.h"
#include "../11_Tree_Algorithms_And_Patterns/00_Tree_Utilities/01_BinaryTree.h"

// Return one extendable arm. best records the longest completed path in edges.
int dfs(const TreeNode* node, const char* branch, int& best, dfs_debug::Trace& trace) {
    auto frame = trace.call(branch, node ? "value " + std::to_string(node->val) : "null");
    frame.shared("best", best);
    if (!node) {
        frame.note("Empty subtree contributes zero edges");
        return frame.returning(0);
    }

    int left = dfs(node->left, "left", best, trace);
    frame.local("left", left);
    int right = dfs(node->right, "right", best, trace);
    frame.local("right", right);

    const bool extendLeft = node->left && node->left->val == node->val;
    const bool extendRight = node->right && node->right->val == node->val;
    frame.local("extendLeft", extendLeft);
    frame.local("extendRight", extendRight);
    left = extendLeft ? left + 1 : 0;
    right = extendRight ? right + 1 : 0;
    frame.local("left", left);
    frame.local("right", right);

    const int through = left + right;
    frame.local("through", through);
    best = std::max(best, through);
    frame.shared("best", best);
    return frame.returning(std::max(left, right));
}

int main() {
    //         5
    //       /   \
    //      4     5
    //     / \     \
    //    4   4     5
    TreeNode root(5), left(4), right(5), ll(4), lr(4), rr(5);
    root.left = &left;
    root.right = &right;
    left.left = &ll;
    left.right = &lr;
    right.right = &rr;

    dfs_debug::Trace trace;
    int best = 0;
    dfs(&root, "root", best, trace);
    std::cout << "Longest same-value path: " << best << " edges\n";
}
