#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200005;

vector<int> adj[MAXN];
int par[MAXN], depth[MAXN], sz[MAXN], heavy[MAXN];
int head[MAXN], pos[MAXN], val[MAXN], flatVal[MAXN];
int curPos = 0;

void dfs_sz(int u, int p, int d) {
  par[u] = p;
  depth[u] = d;
  sz[u] = 1;
  heavy[u] = 0;
  int max_sz = 0;

  for (int v : adj[u]) {
    if (v != p) {
      dfs_sz(v, u, d + 1);
      sz[u] += sz[v];
      if (sz[v] > max_sz) {
        max_sz = sz[v];
        heavy[u] = v;
      }
    }
  }
}

void dfs_hld(int u, int h) {
  head[u] = h;
  pos[u] = ++curPos;
  flatVal[curPos] = val[u];
  if (heavy[u] != 0) {
    dfs_hld(heavy[u], h);
  }

  for (int v : adj[u]) {
    if (v != par[u] && v != heavy[u]) {
      dfs_hld(v, v);
    }
  }
}

int query_1D(int l, int r) { return 0; }

int query_path(int u, int v) {
  int res = 0;

  while (head[u] != head[v]) {
    if (depth[head[u]] < depth[head[v]]) {
      swap(u, v);
    }

    res = max(res, query_1D(pos[head[u]], pos[u]));
    u = par[head[u]];
  }

  if (depth[u] > depth[v]) {
    swap(u, v);
  }

  res = max(res, query_1D(pos[u], pos[v]));
  return res;
}
