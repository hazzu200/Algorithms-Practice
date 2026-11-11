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

  int root = 1;

  for (int i = 1; i <= n; i++) {
    if (adj[i].size() > 1) {
      root = i;
      break;
    }
  }
  vector<int> leaves;
  auto dfs = [&](auto self, int u, int p) -> void {
    if (adj[u].size() == 1) {
      leaves.push_back(u);
      return;
    }
    for (int v : adj[u]) {
      if (v != p)
        self(self, v, u);
    }
  };

  dfs(dfs, root, 0);

  int leafCount = leaves.size();

  int edgesNeeded = (leafCount + 1) / 2;
  int halfLeaves = leafCount / 2;

  cout << edgesNeeded << "\n";

  for (int i = 0; i < edgesNeeded; ++i) {
    cout << leaves[i] << " " << leaves[i + halfLeaves] << "\n";
  }

  return 0;
}
