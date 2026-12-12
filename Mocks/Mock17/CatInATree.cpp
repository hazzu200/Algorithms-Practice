#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int N, D;
  cin >> N >> D;

  vector<vector<int>> adj(N);
  vector<int> depth(N, 0);

  for (int i = 1; i < N; i++) {
    int p;
    cin >> p;
    adj[p].push_back(i);
    adj[i].push_back(p);
    depth[i] = depth[p] + 1;
  }

  vector<int> order(N);
  iota(order.begin(), order.end(), 0);
  sort(order.begin(), order.end(),
       [&](int a, int b) { return depth[a] > depth[b]; });

  vector<bool> blocked(N, false);

  auto block_zone = [&](auto &self, int u, int par, int dist) -> void {
    blocked[u] = true;
    if (dist == D - 1)
      return;
    for (int nxt : adj[u]) {
      if (nxt != par) {
        self(self, nxt, u, dist + 1);
      }
    }
  };

  int ans = 0;
  for (int u : order) {
    if (!blocked[u]) {
      ans++;
      block_zone(block_zone, u, -1, 0);
    }
  }

  cout << ans << "\n";
  return 0;
}
