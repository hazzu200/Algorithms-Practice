#include <bits/stdc++.h>

using namespace std;

const long long INF = 1e18;
const int LOG = 20;
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, s, q, e;
  cin >> n >> s >> q >> e;

  vector<vector<pair<int, long long>>> adj(n + 1);
  vector<pair<int, int>> edges(n);

  for (int i = 1; i < n; i++) {
    int a, b;
    long long w;
    cin >> a >> b >> w;
    adj[a].push_back({b, w});
    adj[b].push_back({a, w});
    edges[i] = {a, b};
  }

  vector<bool> hasShop(n + 1, false);

  for (int i = 0; i < n; i++) {
    int c;
    cin >> c;
    hasShop[c] = true;
  }

  vector<int> tin(n + 1, 0), tout(n + 1, 0), depth(n + 1, 0);
  vector<long long> dist(n + 1, 0), bestDown(n + 1, 0);
  vector<vector<int>> up(n + 1, vector<int>(LOG, 0));

  int timer = 0;
  auto dfs = [&](auto &self, int u, int p) -> void {
    tin[u] = ++timer;
    up[u][0] = p;

    bestDown[u] = hasShop[u] ? 0 : INF;

    for (auto [v, w] : adj[u]) {
      if (v == p)
        continue;
      depth[v] = depth[u] + 1;
      dist[v] = dist[u] + w;
      self(self, v, u);
      if (bestDown[v] != INF) {
        bestDown[u] = min(bestDown[u], w + bestDown[v]);
      }
    }

    tout[u] = timer;
  };
  dfs(dfs, e, 0);

  vector<long long> score(n + 1, 0);

  for (int i = 1; i <= n; i++) {
    if (bestDown[i] != INF) {
      score[i] = bestDown[i] - dist[i];
    }
  }

  vector<vector<long long>> minScore(n + 1, vector<long long>(LOG, INF));

  for (int u = 1; u <= n; u++) {
    minScore[u][0] = bestDown[u];
  }

  for (int k = 1; k < LOG; k++) {
    for (int u = 1; u <= n; u++) {
      up[u][k] = up[up[u][k - 1]][k - 1];
      minScore[u][k] = min(minScore[u][k - 1], minScore[up[u][k - 1]][k - 1]);
    }
  }

  while (q--) {
    int idx, R;
    cin >> idx >> R;

    auto [u, v] = edges[idx];
    if (depth[u] > depth[v])
      swap(u, v);

    if (tin[v] <= tin[R] && tout[R] <= tout[v]) {
      cout << "escaped \n";
      continue;
    }
    if (bestDown[v] == INF) {
      cout << "oo" << "\n";
      continue;
    }

    int diff = depth[R] - depth[v];

    int curr = R;
    long long best = INF;

    for (int k = 0; k < LOG; k++) {
      if ((diff >> k) & 1) {
        best = min(best, minScore[curr][k]);
        curr = up[curr][k];
      }
    }

    best = min(best, score[v]);

    cout << dist[R] + best << "\n";
  }
}
