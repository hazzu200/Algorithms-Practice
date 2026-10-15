#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;

vector<int> adj[MAXN];
int color[MAXN];
int ans[MAXN];
set<int> st[MAXN];

void dfs(int u, int p) {
  st[u].insert(color[u]);

  for (int v : adj[u]) {
    if (v == p)
      continue;

    dfs(v, u);

    if (st[v].size() > st[u].size()) {
      swap(st[u], st[v]);
    }

    for (int c : st[v]) {
      st[u].insert(c);
    }

    st[v].clear();
  }

  ans[u] = st[u].size();
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  if (!(cin >> n))
    return 0;

  for (int i = 1; i <= n; i++) {
    cin >> color[i];
  }

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  dfs(1, 0);

  for (int i = 1; i <= n; i++) {
    cout << ans[i] << (i == n ? "" : " ");
  }
  cout << "\n";

  return 0;
}
