#include <bits/stdc++.h>

using namespace std;
int main() {
  int n, q;
  cin >> n >> q;

  vector<int> a(n + 1, 0);
  for (int i = 1; i <= n; i++)
    cin >> a[i];

  vector<vector<int>> adj(n + 1);

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  vector<long long> bit(n + 1, 0);
  auto update = [&](int idx, long long val) -> void {
    for (; idx <= n; idx += idx & -idx) {
      bit[idx] += val;
    }
  };
  auto sum = [&](int idx) -> long long {
    long long sum = 0;
    for (; idx > 0; idx -= idx & -idx) {
      sum += bit[idx];
    }

    return sum;
  };
  vector<int> tin(n + 1, 0);
  vector<int> tout(n + 1, 0);
  int timer = 0;

  auto dfs = [&](auto self, int u, int p) -> void {
    tin[u] = ++timer;
    for (int v : adj[u]) {
      if (v != p)
        self(self, v, u);
    }

    tout[u] = timer;
  };

  dfs(dfs, 1, 0);
  for (int i = 1; i <= n; i++) {
    update(tin[i], a[i]);
    update(tout[i] + 1, -a[i]);
  }

  while (q--) {

    int type;
    cin >> type;
    if (type == 1) {
      int s;
      long long x;

      cin >> s >> x;

      long long diff = x - a[s];

      a[s] = x;
      update(tin[s], diff);
      update(tout[s] + 1, -diff);
    } else {
      int s;
      cin >> s;
      cout << sum(tin[s]) << "\n";
    }
  }
}
