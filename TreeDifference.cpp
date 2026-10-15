#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200005;
const int LOG = 20;

vector<int> adj[MAXN];
int up[MAXN][LOG];
int depth[MAXN];
int diff[MAXN];
int ans[MAXN];

// 1. Build Binary Lifting Table & Compute Depths
void dfs_lca(int u, int p, int d) {
  up[u][0] = p;
  depth[u] = d;

  for (int i = 1; i < LOG; i++) {
    up[u][i] = up[up[u][i - 1]][i - 1];
  }

  for (int v : adj[u]) {
    if (v != p) {
      dfs_lca(v, u, d + 1);
    }
  }
}

// 2. Query LCA using Binary Lifting
int get_lca(int u, int v) {
  if (depth[u] < depth[v])
    swap(u, v);

  int diff_depth = depth[u] - depth[v];
  for (int i = 0; i < LOG; i++) {
    if ((diff_depth >> i) & 1) {
      u = up[u][i];
    }
  }

  if (u == v)
    return u;

  for (int i = LOG - 1; i >= 0; i--) {
    if (up[u][i] != up[v][i]) {
      u = up[u][i];
      v = up[v][i];
    }
  }

  return up[u][0];
}
void add_path(int u, int v) {
  int lca = get_lca(u, v);
  diff[u] += 1;
  diff[v] += 1;
  diff[lca] -= 1;

  int p = up[lca][0]; // Parent of LCA
  if (p != 0) {
    diff[p] -= 1;
  }
}

void dfs_collect(int u, int p) {
  ans[u] = diff[u];

  for (int v : adj[u]) {
    if (v != p) {
      dfs_collect(v, u);
      ans[u] += ans[v]; // Propagate values bottom-up
    }
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, m;
  if (!(cin >> n >> m))
    return 0;

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  dfs_lca(1, 0, 0);

  while (m--) {
    int u, v;
    cin >> u >> v;
    add_path(u, v);
  }

  dfs_collect(1, 0);

  for (int i = 1; i <= n; i++) {
    cout << ans[i] << (i == n ? "" : " ");
  }
  cout << "\n";

  return 0;
}
