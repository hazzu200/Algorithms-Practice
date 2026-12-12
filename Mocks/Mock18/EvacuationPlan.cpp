#include <bits/stdc++.h>
#include <cstdio>

using namespace std;
const int LOG = 20;
const int MAXN = 100005;
const int INF = 1e9;
struct Edge {
  int u, v, w;
  bool operator<(const Edge &other) const { return w > other.w; }
};

struct DSU {
  vector<int> parent, sz;

  DSU(int n) : parent(n + 1), sz(n + 1, 1) {
    iota(parent.begin(), parent.end(), 0);
  }

  int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
  bool unite(int x, int y) {
    int a = find(x);
    int b = find(y);

    if (a == b)
      return false;
    if (sz[a] < sz[b])
      swap(a, b);

    parent[b] = a;
    sz[a] += sz[b];
    return true;
  }
};

vector<pair<int, int>> adj[MAXN];
vector<pair<int, int>> mst[MAXN];

int p[MAXN];
int depth[MAXN];
int up[MAXN][LOG];
int minScore[MAXN][LOG];

void dfs(int u, int p, int d, int WtoP) {
  depth[u] = d;
  up[u][0] = p;
  minScore[u][0] = WtoP;

  for (int j = 1; j < LOG; j++) {
    up[u][j] = up[up[u][j - 1]][j - 1];
    minScore[u][j] = min(minScore[u][j - 1], minScore[up[u][j - 1]][j - 1]);
  }

  for (auto [v, w] : mst[u]) {
    if (v == p)
      continue;
    dfs(v, u, d + 1, w);
  }
}
int query(int u, int v) {
  int ans = INF;
  if (depth[u] < depth[v])
    swap(u, v);
  int diff = depth[u] - depth[v];

  for (int i = LOG - 1; i >= 0; i--) {
    if ((diff >> i) & 1) {
      ans = min(ans, minScore[u][i]);
      u = up[u][i];
    }
  }

  if (u == v)
    return ans;

  for (int i = LOG - 1; i >= 0; i--) {
    if (up[u][i] != up[v][i]) {
      ans = min({ans, minScore[u][i], minScore[v][i]});
      u = up[u][i];
      v = up[v][i];
    }
  }

  ans = min({ans, minScore[u][0], minScore[v][0]});
  return ans;
}
int main() {
  int n, m;
  cin >> n >> m;

  vector<Edge> raw(m);

  for (int i = 0; i < m; i++) {
    int u, v, w;
    cin >> u >> v >> w;
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});

    raw[i] = {u, v, w};
  }

  fill(p + 1, p + n + 1, INF);
  priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;

  int k;
  cin >> k;
  for (int i = 0; i < k; i++) {
    int g;
    cin >> g;

    p[g] = 0;
    pq.push({0, g});
  }

  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();
    if (d > p[u])
      continue;

    for (auto [v, w] : adj[u]) {
      if (p[u] + w < p[v]) {
        p[v] = p[u] + w;
        pq.push({p[v], v});
      }
    }
  }

  vector<Edge> edges(m);

  for (int i = 0; i < m; i++) {
    int u = raw[i].u;
    int v = raw[i].v;

    edges[i] = {u, v, min(p[u], p[v])};
  }

  sort(edges.begin(), edges.end());

  DSU dsu(n);

  int added = 0;
  for (const auto &e : edges) {
    if (dsu.unite(e.u, e.v)) {
      mst[e.u].push_back({e.v, e.w});
      mst[e.v].push_back({e.u, e.w});
      if (++added == n - 1)
        break;
    }
  }

  dfs(1, 1, 0, INF);

  int q;
  cin >> q;
  while (q--) {
    int s, t;
    cin >> s >> t;

    cout << query(s, t) << "\n";
  }
}
