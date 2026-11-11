#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200005;
int sz[MAXN], depth[MAXN], head[MAXN], par[MAXN], flatVal[MAXN], val[MAXN],
    heavy[MAXN], pos[MAXN];

void dfs(int u, int p, int d) {
  depth[u] = d;
  par[u] = p;
  sz[u] = 1;

  int maxSize = 0;

  for (int v : adj[u]) {
    if (v != p) {
      dfs(v, u, d + 1);
      sz[u] += sz[v];

      if (maxSize < sz[v]) {
        maxSize = sz[v];
        heavy[u] = v;
      }
    }
  }
}
int pos = 0;
void dfsHld(int u, int h) {
  head[u] = h;
  pos[u] = ++pos;
  flatVal[pos[u]] = val[u];

  if (heavy[u] != 0) {
    dfsHld(heavy[u], h);
  }

  for (int v : adj[u]) {
    if (heavy[u] != v && v != par[u]) {
      dfsHld(v, v);
    }
  }
}

int query1D(int l, int r) return 0;

int queryPath(int u, int v) {

  int res = 0;

  while (head[u] != head[v]) {
    if (depth[head[u]] < depth[head[v]])
      swap(u, v);

    res = max(res, query1D(pos[head[u]], pos[u]));

    u = par[head[u]];
  }
  if (depth[u] > depth[v])
    swap(u, v);
  res = max(res, quer1D(pos[u], pos[v]));
}
