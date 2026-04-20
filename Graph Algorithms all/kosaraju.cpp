// kosaraju algorithm is used to find if the graph is ssc or strongly connected or not

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj, rev; // adjacency list & reversed graph
vector<int> visited, order, scc; // visited array, finishing order, temporary SCC storage
vector<int> kingdom; // kingdom label for each planet

void dfs1(int u) {
    visited[u] = 1;
    for (int v : adj[u]) {
        if (!visited[v]) dfs1(v);
    }
    order.push_back(u); // push after exploring all descendants
}

void dfs2(int u, int label) {
    kingdom[u] = label;
    for (int v : rev[u]) {
        if (kingdom[v] == -1) dfs2(v, label);
    }
}

int main() {
    int n, m;
    cin >> n >> m;

    adj.assign(n + 1, vector<int>());
    rev.assign(n + 1, vector<int>());
    visited.assign(n + 1, 0);
    kingdom.assign(n + 1, -1);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        rev[b].push_back(a);
    }

    // Step 1: DFS on original graph to get finishing order
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) dfs1(i);
    }

    reverse(order.begin(), order.end()); // process in reverse finishing order

    // Step 2: DFS on reversed graph to find SCCs
    int label = 1;
    for (int u : order) {
        if (kingdom[u] == -1) {
            dfs2(u, label++);
        }
    }

    // Output number of kingdoms and kingdom labels
    cout << label - 1 << "\n";
    for (int i = 1; i <= n; i++) cout << kingdom[i] << " ";
    cout << "\n";

    return 0;
}