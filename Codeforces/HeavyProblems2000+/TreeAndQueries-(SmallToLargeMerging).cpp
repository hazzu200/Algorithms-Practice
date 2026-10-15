#include <bits/stdc++.h>

using namespace std;

struct Query {
  int k, id;
};

int main() {
  int n, m;
  cin >> n >> m;

  vector<int> colors(n + 1);
  for (int i = 1; i <= n; i++)
    cin >> colors[i];
  vector<vector<int>> adj(n + 1);

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;

    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  vector<vector<Query>> queries(n + 1);
  for (int i = 0; i < m; i++) {
    int v, k;
    cin >> v >> k;
    queries[v].push_back({k, i});
  }

  vector<int> sz(n + 1, 0);

  vector<int> big(n + 1, 0);

  auto dfs1 = [&](auto &self, int u, int p) -> void {
    sz[u] = 1;
    int maxSub = 0;

    for (int v : adj[u]) {
      if (v != p) {
        self(self, v, u);
        sz[u] += sz[v];

        if (sz[v] > maxSub) {
          maxSub = sz[v];
          big[u] = v;
        }
      }
    }
  };
  dfs1(dfs1, 1, 0);
  vector<int> cnt(100005, 0);
  vector<int> at_least(100005, 0);
  vector<int> ans(m);

  int skip = 0;

  auto add = [&](auto &self, int u, int p, int delta) -> void {
    int c = colors[u];
    if (delta == 1) {
      cnt[c]++;
      at_least[cnt[c]]++;

    } else {
      at_least[cnt[c]]--;
      cnt[c]--;
    }

    for (int v : adj[u]) {
      if (v != p && v != skip) {

        self(self, v, u, delta);
      }
    }
  };

  auto dfs2 = [&](auto &self, int u, int p, bool keep) -> void {
    for (int v : adj[u]) {
      if (v != p && v != big[u]) {
        self(self, v, u, false);
      }
    }

    if (big[u]) {
      self(self, big[u], u, true);
      skip = big[u];
    }

    add(add, u, p, 1);
    skip = 0;

    for (auto &q : queries[u]) {
      if (q.k <= 100000) {
        ans[q.id] = at_least[q.k];
      } else {
        ans[q.id] = 0;
      }
    }
    if (!keep) {
      add(add, u, p, -1);
    }
  };
  dfs2(dfs2, 1, 0, true);

  for (int i = 0; i < m; i++) {
    cout << ans[i] << "\n";
  }

  return 0;
}
