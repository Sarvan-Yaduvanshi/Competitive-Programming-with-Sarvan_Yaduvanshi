#include <iostream>
#include <vector>

using namespace std;

static void dfs(vector<vector<int>>& adj, int u, int parent, vector<int>& ans) {
	for (const int v : adj[u]){
		if (v != parent){
			ans[v] = adj[u].size();
		} else
			ans[v] = adj[u].size() - 1;
	}
}

static void solve() {
	int n; cin >> n;

	// Suppose 0 based index
	vector<vector<int>> adj(n + 1);
	for (int i = 0; i < n - 1; i++){
		int u, v;
		cin >> u >> v;

		adj[u].emplace_back(v);
		adj[v].emplace_back(u);
	}

	int root = 1;
	vector<int> dfs_traversal(n + 1, 0);
	dfs(adj, root, -1, dfs_traversal);

	cout << "[";
	for (int i = 1; i <= n; i++) {
		cout << "Node " << i << ": " << dfs_traversal[i] << '\n';
	}
	cout << "]\n";
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();

	return 0;
}