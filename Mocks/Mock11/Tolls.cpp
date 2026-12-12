#include <bits/stdc++.h>

using namespace std;

int main() {
  int k, n, m, o;
  cin >> k >> n >> m >> o;

  vector<vector<pair<int, int>>> adj(n);

  for (int i = 0; i < m; i++) {
    int a, b, t;
    cin >> a >> b >> t;
    adj[a].push_back({b, t});
  }

  vector<vector<pair<int, int>>> qs(n);
  for (int i = 0; i < o; i++) {
    int a, b;
    cin >> a >> b;
    qs[a].push_back({b, i});
  }

  const int INF = 1e9;
  vector<int> ans(o, -1);

  for (int s = 0; s < n; s++) {
    if (qs[s].empty())
      continue;

    vector<int> dist(n, INF);
    priority_queue<pair<int, int>, vector<pair<int, int>>,
                   greater<pair<int, int>>>
        pq;
    dist[s] = 0;
    pq.push({0, s});

    while (!pq.empty()) {
      auto [d, u] = pq.top();
      pq.pop();
      if (d > dist[u])
        continue;

      for (auto [v, t] : adj[u]) {
        if (dist[u] + t < dist[v]) {
          dist[v] = dist[u] + t;
          pq.push({dist[v], v});
        }
      }
    }

    for (auto [b, idx] : qs[s]) {
      if (dist[b] != INF)
        ans[idx] = dist[b];
    }
  }

  for (int i = 0; i < o; i++) {
    cout << ans[i] << '\n';
  }
}
