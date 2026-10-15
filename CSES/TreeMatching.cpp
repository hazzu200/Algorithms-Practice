#include <bits/stdc++.h>

using namespace std;

int main() {
  int n;
  cin >> n;

  vector<vector<int>> adj(n + 1);

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  vector<bool> taken(n + 1, false);
  int ans = 0;
  auto dfs = [&](auto self, int u, int p) -> void {
    for (int v : adj[u]) {
      if (v != p)
        self(self, v, u);
    }

    if (!taken[u] && !taken[p] && p != 0) {
      taken[u] = true;
      taken[p] = true;
      ans++;
    }
  };

  dfs(dfs, 1, 0);

  cout << ans << "\n";
}
