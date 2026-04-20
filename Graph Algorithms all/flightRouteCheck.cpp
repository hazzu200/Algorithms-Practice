//its a cses problem 

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj, radj;
vector<bool> reachable, canReachStart;

void dfs(int u, vector<vector<int>> &graph, vector<bool> &vis) {
    vis[u] = true;
    for (int v : graph[u]) {
        if (!vis[v]) dfs(v, graph, vis);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    adj.resize(n + 1);
    radj.resize(n + 1);
    reachable.resize(n + 1, false);
    canReachStart.resize(n + 1, false);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        radj[v].push_back(u); // reverse edge
    }

    dfs(1, adj, reachable);      // forward DFS
    dfs(1, radj, canReachStart); // reverse DFS

    for (int i = 1; i <= n; i++) {
        if (!reachable[i]) {
            cout << "NO\n1 " << i << "\n";
            return 0;
        }
        if (!canReachStart[i]) {
            cout << "NO\n" << i << " 1\n";
            return 0;
        }
    }

    cout << "YES\n";
    return 0;
}