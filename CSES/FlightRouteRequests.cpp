#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  cin >> n >> m;

  vector<int> parent(n + 1), sz(n + 1, 1);
  iota(parent.begin(), parent.end(), 0);

  auto find = [&](auto &self, int x) -> int {
    if (parent[x] == x)
      return x;
    return parent[x] = self(self, parent[x]);
  };

  auto unite = [&](int a, int b) {
    a = find(find, a);
    b = find(find, b);
    if (a == b)
      return;
    if (sz[a] < sz[b])
      swap(a, b);
    parent[b] = a;
    sz[a] += sz[b];
  };

  vector<vector<int>> adj(n + 1);
  vector<int> inDeg(n + 1, 0);

  for (int i = 0; i < m; i++) {
    int a, b;
    cin >> a >> b;
    unite(a, b);
    adj[a].push_back(b);
    inDeg[b]++;
  }

  queue<int> q;
  for (int i = 1; i <= n; i++) {
    if (inDeg[i] == 0) {
      q.push(i);
    }
  }

  vector<int> peeled(n + 1, 0);
  while (!q.empty()) {
    int u = q.front();
    q.pop();

    int root = find(find, u);
    peeled[root]++;

    for (int v : adj[u]) {
      if (--inDeg[v] == 0) {
        q.push(v);
      }
    }
  }

  long long ans = 0;
  for (int i = 1; i <= n; i++) {
    if (find(find, i) == i) {
      if (peeled[i] == sz[i]) {
        ans += sz[i] - 1;
      } else {
        ans += sz[i];
      }
    }
  }

  cout << ans << "\n";
  return 0;
}
