#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, s, q, e;
  if (!(cin >> n >> s >> q >> e))
    return 0;

  vector<vector<tuple<int, long long, int>>> adj(n + 1);
  for (int i = 1; i <= n - 1; i++) {
    int u, v;
    long long w;
    cin >> u >> v >> w;
    adj[u].push_back({v, w, i});
    adj[v].push_back({u, w, i});
  }

  vector<int> shops(s);
  for (int i = 0; i < s; i++) {
    cin >> shops[i];
  }

  vector<int> tin(n + 1), tout(n + 1), down(n);
  int timer = 0;
  auto dfs = [&](auto &self, int u, int p) -> void {
    tin[u] = ++timer;
    for (auto [v, w, id] : adj[u]) {
      if (v == p)
        continue;
      down[id] = v;
      self(self, v, u);
    }
    tout[u] = timer;
  };
  dfs(dfs, e, 0);

  auto in_sub = [&](int u, int v) {
    return tin[v] <= tin[u] && tin[u] <= tout[v];
  };

  while (q--) {
    int idx, r;
    cin >> idx >> r;
    int v = down[idx];

    if (!in_sub(r, v)) {
      cout << "escaped\n";
      continue;
    }

    vector<long long> dist(n + 1, -1);
    queue<int> bfs;
    dist[r] = 0;
    bfs.push(r);
    while (!bfs.empty()) {
      int u = bfs.front();
      bfs.pop();
      for (auto [nxt, w, id] : adj[u]) {
        if (dist[nxt] == -1) {
          dist[nxt] = dist[u] + w;
          bfs.push(nxt);
        }
      }
    }

    priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                   greater<pair<long long, int>>>
        pq;
    for (int c : shops) {
      pq.push({dist[c], c});
    }

    long long ans = -1;
    while (!pq.empty()) {
      auto [d, c] = pq.top();
      pq.pop();
      if (in_sub(c, v)) {
        ans = d;
        break;
      }
    }

    if (ans == -1)
      cout << "oo\n";
    else
      cout << ans << "\n";
  }

  return 0;
}
