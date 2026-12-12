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

  int root1 = dfs(dfs, 1, 0, 1);
  int root2 = dfs(dfs, 1, 0, 2);
  if (root1 == root2)
    cout << "YES";
  else
    cout << "NO";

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
