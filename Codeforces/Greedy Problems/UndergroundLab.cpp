#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200005;
vector<int> adj[MAXN];

bool visited[MAXN];
vector<int> path;

void dfs(int u) {
  visited[u] = true;
  path.push_back(u);

  for (int v : adj[u]) {
    if (!visited[v]) {
      dfs(v);
      path.push_back(u);
    }
  }
}

int main() {
  int n, m, k;
  cin >> n >> m >> k;

  for (int i = 0; i < m; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  dfs(1);

  int limit = (2 * n + k - 1) / k;
  int idx = 0;

  for (int i = 0; i < k; i++) {
    vector<int> clonePath;

    for (int j = 0; j < limit && idx < (int)path.size(); j++) {
      clonePath.push_back(path[idx++]);
    }

    if (clonePath.empty()) {
      cout << "1 1" << "\n";
    } else {
      cout << clonePath.size() << " ";
      for (int node : clonePath) {
        cout << node << " ";
      }

      cout << "\n";
    }
  }
}
