#include <bits/stdc++.h>

using namespace std;

int main() {
  int n;
  cin >> n;
  vector<vector<int>> adj(n + 1);
  for (int i = 0; i < n - 1; i++) {
    int a, b;
    cin >> a >> b;

    adj[a].push_back(b);
    adj[b].push_back(a);
  }

  vector<int> memo(n + 1, -1);

  int ans = 0;

  auto solve = [&](auto &self, int u, int p) -> int {
    if (adj[u].size() == 1 & p != 0)
      return 0;
    if (memo[u] != -1)
      return memo[u];

    int kids = (int)adj[u].size() - (p != 0);
    int res = kids;
    for (int v : adj[u]) {
      if (v == p)
        continue;
      res = max(res, kids - 1 + self(self, v, u));
    }
    return memo[u] = res;
  };
  auto dfs = [&](auto &self, int u, int p) -> void {
    int kids = (int)adj[u].size() - (p != 0);

    int up = (p != 0);
    int best1 = -1e9, best2 = -1e9;
    for (int v : adj[u]) {
      if (v == p)
        continue;
      int val = solve(solve, v, u);

      if (val > best1) {
        best2 = best1;
        best1 = val;
      } else if (val > best2) {
        best2 = val;
      }
      self(self, v, u);
    }

    if (kids >= 1)
      ans = max(ans, up + (kids - 1) + best1);
    if (kids >= 2)
      ans = max(ans, up + (kids - 2) + best1 + best2);
  };

  dfs(dfs, 1, 0);
  cout << ans << "\n";
}
