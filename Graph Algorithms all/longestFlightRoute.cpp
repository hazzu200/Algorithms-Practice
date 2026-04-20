#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> adj;
vector<int> visited, topo, dp, parent;

void dfs(int u) {
    visited[u] = 1;
    for (int v : adj[u]) {
        if (!visited[v]) dfs(v);
    }
    topo.push_back(u); // push after visiting neighbors
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    adj.resize(n + 1);
    visited.assign(n + 1, 0);
    dp.assign(n + 1, INT_MIN);
    parent.assign(n + 1, -1);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
    }

    // DFS topo sort starting from node 1
    dfs(1);
    reverse(topo.begin(), topo.end()); // now topo[0] = 1

    // DP for longest path
    dp[1] = 1; // start at node 1
    for (int u : topo) {
        if (dp[u] == INT_MIN) continue; // unreachable
        for (int v : adj[u]) {
            if (dp[u] + 1 > dp[v]) {
                dp[v] = dp[u] + 1;
                parent[v] = u;
            }
        }
    }

    if (dp[n] == INT_MIN) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }

    // Reconstruct path
    vector<int> path;
    int cur = n;
    while (cur != -1) {
        path.push_back(cur);
        cur = parent[cur];
    }
    reverse(path.begin(), path.end());

    cout << path.size() << "\n";
    for (int x : path) cout << x << " ";
    cout << "\n";

    return 0;
}