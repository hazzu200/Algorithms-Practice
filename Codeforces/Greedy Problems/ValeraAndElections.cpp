#include <bits/stdc++.h>

using namespace std;

const int MAXN = 100005;

vector<pair<int, int>> adj[MAXN];

vector<int> ans;

bool dfs(int u, int p, bool isBad) {
  bool selected = false;

  for (auto edge : adj[u]) {
    int v = edge.first;
    int type = edge.second;

    if (v != p) {
      selected |= dfs(v, u, (type == 2));
    }
  }

  if (!selected && isBad) {
    ans.push_back(u);
    return true;
  }

  return selected;
}

int main() {
  int n;
  cin >> n;

  for (int i = 0; i < n - 1; i++) {
    int u, v, t;
    cin >> u >> v >> t;
    adj[u].push_back({v, t});
    adj[v].push_back({u, t});
  }

  dfs(1, 0, false);

  cout << ans.size() << "\n";

  for (int i = 0; i < ans.size(); i++) {
    cout << ans[i] << (i == ans.size() - 1 ? "" : " ");
  }
  cout << "\n";
}
