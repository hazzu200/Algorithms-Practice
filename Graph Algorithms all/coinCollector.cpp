#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> g, gt;
vector<long long> coins;
vector<bool> visited;
vector<int> order;
vector<int> comp;
vector<long long> scc_coins;
vector<long long> dp;

void dfs1(int u) {
    visited[u] = true;
    for (int v : g[u]) if (!visited[v]) dfs1(v);
    order.push_back(u);
}

void dfs2(int u, int c) {
    comp[u] = c;
    scc_coins[c] += coins[u];
    for (int v : gt[u]) if (comp[v] == -1) dfs2(v, c);
}

long long solve() {
    // 1️⃣ Kosaraju first pass
    order.clear();
    visited.assign(n + 1, false);
    for (int i = 1; i <= n; i++) if (!visited[i]) dfs1(i);

    // 2️⃣ Kosaraju second pass
    comp.assign(n + 1, -1);
    scc_coins.clear();
    scc_coins.resize(n + 1, 0);
    int scc_count = 0;
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        if (comp[u] == -1) dfs2(u, scc_count++);
    }

    // 3️⃣ Build SCC DAG
    vector<vector<int>> dag(scc_count);
    for (int u = 1; u <= n; u++) {
        for (int v : g[u]) {
            int cu = comp[u], cv = comp[v];
            if (cu != cv) dag[cu].push_back(cv);
        }
    }

    // remove duplicates
    for (int i = 0; i < scc_count; i++) {
        sort(dag[i].begin(), dag[i].end());
        dag[i].erase(unique(dag[i].begin(), dag[i].end()), dag[i].end());
    }

    // 4️⃣ DP on SCC DAG in **reverse Kosaraju order**
    dp.assign(scc_count, 0);
    for (int i = 0; i < scc_count; i++) dp[i] = scc_coins[i];

    for (int i = scc_count - 1; i >= 0; i--) {
        int u = i; // SCC index
        for (int v : dag[u]) dp[u] = max(dp[u], scc_coins[u] + dp[v]);
    }

    return *max_element(dp.begin(), dp.end());
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;
    coins.assign(n + 1, 0);
    g.assign(n + 1, {});
    gt.assign(n + 1, {});

    for (int i = 1; i <= n; i++) cin >> coins[i];
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        gt[b].push_back(a);
    }

    cout << solve() << "\n";
}