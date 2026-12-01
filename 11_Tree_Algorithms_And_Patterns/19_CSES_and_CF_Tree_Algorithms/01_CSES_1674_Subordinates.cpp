/*
 * ============================================================================
 *  Subordinates
 * ============================================================================
 *  Author: Sarvan Yaduvanshi
 *  Created: 2026-11-30 10:38:36
 *  Platform     : CSES Problem Set
 *  Problem Name : Subordinates
 *  Section      : Tree Algorithms
 *  Difficulty   : Easy-Medium
 *  Topics       : Tree, Depth-First Search, Dynamic Programming on Trees,
 *                 Subtree Size
 *  Time Limit   : 1.00 s
 *  Memory Limit : 512 MB
 * ----------------------------------------------------------------------------
 *
 *  Problem Statement:
 *  Given the structure of a company, your task is to calculate for each
 *  employee the number of their subordinates.
 *
 * ----------------------------------------------------------------------------
 *  Input:
 *  The first input line has an integer n: the number of employees. The
 *  employees are numbered 1, 2, ..., n, and employee 1 is the general
 *  director of the company.
 *
 *  After this, there are n - 1 integers: for each employee 2, 3, ..., n
 *  their direct boss in the company.
 *
 * ----------------------------------------------------------------------------
 *  Output:
 *  Print n integers: for each employee 1, 2, ..., n the number of their
 *  subordinates.
 *
 * ----------------------------------------------------------------------------
 *  Constraints:
 *      - 1 <= n <= 2 * 10^5
 *
 * ----------------------------------------------------------------------------
 *  Example:
 *
 *      Input:
 *          5
 *          1 1 2 3
 *
 *      Output:
 *          4 1 1 0 0
 *
 *      Company tree (boss -> employees):
 *
 *                    1
 *                  /   \
 *                 2     3
 *                 |     |
 *                 4     5
 *
 *      Boss list : employee 2 -> 1, employee 3 -> 1,
 *                  employee 4 -> 2, employee 5 -> 3
 *
 *      Employee 1 : subordinates = 2, 3, 4, 5   -> 4
 *      Employee 2 : subordinates = 4            -> 1
 *      Employee 3 : subordinates = 5            -> 1
 *      Employee 4 : no subordinates             -> 0
 *      Employee 5 : no subordinates             -> 0
 *
 * ----------------------------------------------------------------------------
 *  Note: "subordinates" means ALL people below an employee (direct and
 *  indirect), not only direct reports. So the answer for employee x is
 *  (subtree size of x) - 1.
 * ============================================================================
 */

#ifndef __APPLE__
    #pragma GCC optimize("Ofast")
    #pragma GCC optimize("unroll-loops")
#endif

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <iomanip>
#include <numeric>
#include <random>
#include <chrono>

using namespace std;

// --- Type Definitions ---
using i64 = long long;
using u64 = unsigned long long;
using ld  = long double;
template<class T> using vec = vector<T>;
template<class T> using vvec = vector<vector<T>>;
using pii = pair<int, int>;
using pll = pair<i64, i64>;

// --- Constants ---
constexpr i64 INF64 = 4e18;
constexpr int INF32 = 2e9;
constexpr i64 MOD   = 1'000'000'007LL;
constexpr i64 MOD9  = 998'244'353LL;
constexpr ld PI     = 3.14159265358979323846;

// --- Random Number Generator ---
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

// --- Macros ---
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) ((int)(x).size())
#define pb push_back
#define eb emplace_back
#define fi first
#define se second

// Input helper
template<class T>
void read(vec<T> &v) {
    for (auto &x : v) cin >> x;
}
#define nl '\n'
#define YES cout << "YES" << nl
#define NO cout << "NO" << nl

inline i64 gcd(i64 a, i64 b) { return std::gcd(a, b); }
inline i64 lcm(i64 a, i64 b) { return (a / std::gcd(a, b)) * b; }

inline i64 modpow(i64 base, i64 exp, i64 mod = MOD) {
    i64 res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

static void solve() {
    // Read input
    int n; cin >> n;

    // Given the parent array (1-based indexing) and 2 <= i <= n, parent[i] is the parent of node i.
    vec<int> parent(n + 1);
    for (int i = 2; i <= n; i++)
        cin >> parent[i];

    // Build the adjacency list representation of the tree (1-based indexing)
    vvec<int> adj(n + 1);
    // For each node i (2 <= i <= n), add it as a child of its parent in the adjacency list.
    for (int i = 2; i <= n; i++)
        adj[parent[i]].eb(std::move(i));


    // Approach 1: Use DFS (Recursive) to calculate the size of each subtree
    /*
    vec ans(n + 1, 0);
    auto dfs = [&](auto&& self, const int u) -> int {
        // Initialize the size of the current subtree to 1 (counting the current node itself)
        int subTreeSize = 1;

        // Call the DFS function recursively for each child of the current node u
        for (const int& v : adj[u])
            // Add the size of the subtree rooted at child v to the size of the current subtree
            subTreeSize += self(self, v);

        // Store the size of the subtree current node u (excluding itself) in the ans array
        ans[u] = subTreeSize - 1;

        // Return the size of the subtree rooted at node u to its parent call
        return subTreeSize;
    };
    dfs(dfs, 1);
    */

    // Approach 2: Use DFS (Iterative) to calculate the size of each subtree
    // Avoid recursion depth issues for large trees by using an iterative DFS approach with a stack.
    // If the tree is skewed or has a large depth, the recursive approach may lead to stack overflow.
    // The iterative approach uses an explicit stack to manage the nodes to be processed,
    // allowing it to handle deeper trees without hitting recursion limits.

    // Step 1: Generate a DFS traversal order of the nodes starting from the root (node 1).
    // This order will be used to calculate subtree sizes in a bottom-up manner.
    vec<int> order;  // Store the DFS traversal order of the nodes
    order.reserve(n); // Reserve space for n nodes to avoid reallocations
    vec<int> st{1}; // used vector as a stack to perform iterative DFS, starting with the root node (1) (also used stack)

    while (!st.empty()){
        // Pop the last node (LIFO) from the stack to process it
        const int u = st.back();
        st.pop_back();

        // Add the current node u to the DFS traversal order
        order.eb(u);

        // Push all children of the current node u onto the stack for further processing
        for (const auto& v : adj[u])
            st.eb(v);
    }

    // Step 2: Calculate the size of each subtree using the DFS traversal order.
    vec<int> subTreeSize(n + 1, 1);

    // Calculate subtree sizes in reverse order of the DFS traversal (bottom-up).
    // The child must return its subtree size before its parent can finish calculating its own subtree size.
    for (int i = n - 1; i > 0; i--){
        // Get the current node u from the DFS traversal order (starting from the last node in the order)
        const int u = order[i];

        // Add the size of the subtree rooted at node u to its parent's subtree size.
        subTreeSize[parent[u]] += subTreeSize[u];
    }

    // Print the size of each subtree
    for (int i = 1; i < sz(subTreeSize); i++)
        cout << subTreeSize[i] - 1 << " ";
    cout << nl;
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}