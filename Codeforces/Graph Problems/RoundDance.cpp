#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<set<int>> unique(n + 1);

    for (int i = 1; i <= n; i++) {
      int x;
      cin >> x;
      unique[i].insert(x);
      unique[x].insert(i);
    }
    vector<vector<int>> adj(n + 1);
    for (int i = 1; i <= n; i++) {
      for (int x : unique[i]) {
        adj[i].push_back(x);
      }
    }

    vector<bool> visited(n + 1, false);
    int cycles = 0;
    int chains = 0;

    auto dfs = [&](auto self, int u, bool &isChain) -> void {
      visited[u] = true;
      if (adj[u].size() == 1) {
        isChain = true;
      }

      for (int v : adj[u]) {
        if (!visited[v]) {
          self(self, v, isChain);
        }
      }
    };

    for (int i = 1; i <= n; i++) {
      if (!visited[i]) {
        bool isChain = false;
        dfs(dfs, i, isChain);

        if (isChain) {
          chains++;
        } else {
          cycles++;
        }
      }
    }

    int maxi = cycles + chains;
    int mini = cycles + (chains > 0 ? 1 : 0);
    cout << mini << " " << maxi << "\n";
  }
}
