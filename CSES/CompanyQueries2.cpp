#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200005;

const int LOG = 20;

vector<int> adj[MAXN];
int up[MAXN][LOG];
int depth[MAXN];
void dfs(int u, int p, int d) {
  depth[u] = d;
  up[u][0] = p;

  for (int i = 1; i < LOG; i++) {
    up[u][i] = up[up[u][i - 1]][i - 1];
  }

  for (int v : adj[u]) {
    if (v != p) {
      dfs(v, u, d + 1);
    }
  }
}

int getKth(int u, int v) {
  if (depth[u] < depth[v])
    swap(v, u);

  int diff = depth[u] - depth[v];

  for (int i = 0; i < LOG; i++) {
    if ((diff >> i) & 1)
      u = up[u][i];
  }

  if (u == v)
    return v;

  for (int i = LOG - 1; i >= 0; i--) {
    if (up[u][i] != up[v][i]) {
      u = up[u][i];
      v = up[v][i];
    }
  }

  return up[u][0];
}
int main() {
  int n, q;
  cin >> n >> q;

  for (int i = 2; i <= n; i++) {
    int x;
    cin >> x;
    adj[x].push_back(i);
  }

  dfs(1, 0, 0);

  while (q--) {
    int x, k;
    cin >> x >> k;
    cout << getKth(x, k) << "\n";
  }
}
