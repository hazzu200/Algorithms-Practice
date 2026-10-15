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

  for (int j = 1; j < LOG; j++) {
    up[u][j] = up[up[u][j - 1]][j - 1];
  }

  for (int v : adj[u]) {
    if (v != p) {
      dfs(v, u, d + 1);
    }
  }
}

int getLCA(int u, int v) {
  if (depth[u] < depth[v]) {
    swap(u, v);
  }

  int diff = depth[u] - depth[v];

  for (int j = 0; j < LOG; j++) {
    if ((diff >> j) & 1) {
      u = up[u][j];
    }
  }

  if (u == v) {
    return u;
  }
  for (int j = LOG - 1; j >= 0; j--) {
    if (up[u][j] != up[v][j]) {
      u = up[u][j];
      v = up[v][j];
    }
  }

  return up[u][0];
}
