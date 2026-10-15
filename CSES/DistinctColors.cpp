#include <bits/stdc++.h>

using namespace std;

int main() {
  int n;
  cin >> n;

  vector<vector<int>> adj(n + 1);

  vector<int> color(n + 1);

  for (int i = 1; i <= n; i++)
    cin >> color[i];

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;

    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  vector<set<int>> st(n + 1);
  vector<int> ans(n + 1, 0);
  auto dfs = [&](auto self, int u, int p) -> void {
    st[u].insert(color[u]);
    for (int v : adj[u]) {
      if (v != p) {
        self(self, v, u);
        if (st[v].size() > st[u].size()) {
          st[u].swap(st[v]);
        }

        for (int c : st[v]) {
          st[u].insert(c);
        }

        st[v].clear();
      }
    }

    ans[u] = st[u].size();
  };

  dfs(dfs, 1, 0);

  for (int i = 1; i <= n; i++)
    cout << ans[i] << (i == n ? "" : " ");
  cout << "\n";
}
