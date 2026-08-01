#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n, k;
  cin >> n >> k;
  vector<vector<int>> adj(n + 1);
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  auto check = [&](int x) -> bool {
    int cuts = 0;
    auto dfs = [&](auto &self, int u, int p) -> int {
      int sub = 1;
      for (int v : adj[u]) {
        if (v != p) {
          sub += self(self, v, u);
        }
      }

      if (sub >= x) {
        cuts++;
        return 0;
      }
      return sub;
    };

    dfs(dfs, 1, 0);
    return cuts >= k + 1;
  };

  int low = 1;
  int high = n;
  int ans = 1;
  while (low <= high) {
    int mid = low + (high - low) / 2;

    if (check(mid)) {
      ans = mid;
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  cout << ans << "\n";
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
