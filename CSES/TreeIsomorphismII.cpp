#include <bits/stdc++.h>

using namespace std;
void solve() {
  int n;
  cin >> n;
  vector<vector<int>> adj1(n + 1), adj2(n + 1);

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj1[u].push_back(v);
    adj1[v].push_back(u);
  }

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj2[u].push_back(v);
    adj2[v].push_back(u);
  }

  auto getCentroid = [&](const vector<vector<int>> &adj) -> vector<int> {
    vector<int> sz(n + 1, 1), centroid;

    auto dfs = [&](auto &self, int u, int p) -> void {
      bool isCentroid = true;

      for (int v : adj[u]) {
        if (v == p)
          continue;
        self(self, v, u);

        sz[u] += sz[v];
        if (sz[v] > n / 2)
          isCentroid = false;
      }
      if (n - sz[u] > n / 2) {
        isCentroid = false;
      }

      if (isCentroid)
        centroid.push_back(u);
    };

    dfs(dfs, 1, 0);
    return centroid;
  };
  vector<int> c1 = getCentroid(adj1);
  vector<int> c2 = getCentroid(adj2);

  if (c1.size() != c2.size()) {
    cout << "NO\n";
    return;
  }
  map<vector<int>, int> idOf;
  auto dfs = [&](auto &self, int u, int p, int whichTree) -> int {
    vector<int> children;
    if (whichTree == 1) {
      for (int v : adj1[u]) {
        if (v == p)
          continue;
        children.push_back(self(self, v, u, whichTree));
      }
    } else {
      for (int v : adj2[u]) {
        if (v == p)
          continue;
        children.push_back(self(self, v, u, whichTree));
      }
    }

    sort(children.begin(), children.end());
    auto it = idOf.find(children);
    if (it != idOf.end())
      return it->second;
    int newId = idOf.size();
    return idOf[move(children)] = newId;
  };

  int root1 = dfs(dfs, c1[0], 0, 1);
  bool same = false;
  for (int r2 : c2) {
    if (dfs(dfs, r2, 0, 2) == root1) {
      same = true;
      break;
    }
  }

  cout << (same ? "YES" : "NO");
  cout << "\n";
  return;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--)
    solve();
}
