#include <bits/stdc++.h>

using namespace std;
const int MAXN = 200005;

const int LOG = 20;

vector<int> adj[MAXN];
int depth[MAXN];
int sz[MAXN];

int par[MAXN];
int heavy[MAXN];
int pos[MAXN];
int flatVal[MAXN];
int head[MAXN];
int val[MAXN];
void dfsSz(int u, int p, int d) {
  depth[u] = d;

  par[u] = p;
  sz[u] = 1;
  heavy[u] = 0;
  int maxSz = 0;

  for (int v : adj[u]) {
    if (v != p) {
      dfs(v, u, d + 1);

      sz[u] += sz[v];

      if (maxSz < sz[v]) {
        heavy[u] = v;
        maxSz = sz[v];
      }
    }
  }
}
int counter = 0;

void dfsHLD(int u, int h) {
  head[u] = h;
  pos[u] = ++counter;
  flatVal[pos[u]] = val[u];

  if (heavy[u] != 0) {
    dfsHLD(heavy[u], h);
  }

  for (int v : adj[u]) {
    if (v != heavy[u] && v != par[u]) {
      dfsHLD(v, v);
    }
  }
}
int query1D(int l, int r) { return 0; }
int queryPath(int u, int v) {
  int res = 0;
  while (head[u] != head[v]) {
    if (depth[u] < depth[v])
      swap(u, v);

    res = max(res, query1D(pos[head[u]], pos[u]));

    u = par[head[u]];
  }
  if (depth[u] > depth[v]) {
    swap(u, v);
  }

  res = max(res, query1D(pos[u], pos[v]));
}
