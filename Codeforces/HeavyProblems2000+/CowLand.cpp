#include <bits/stdc++.h>
using namespace std;

struct SegTree {
  int n;
  vector<long long> tree;

  SegTree(int sz) {
    n = sz;
    tree.resize(4 * n);
  }

  void build(int id, int l, int r, vector<int> &a) {
    if (l == r) {
      tree[id] = a[l];
      return;
    }

    int mid = (l + r) >> 1;
    build(id << 1, l, mid, a);
    build(id << 1 | 1, mid + 1, r, a);

    tree[id] = tree[id << 1] ^ tree[id << 1 | 1];
  }

  void update(int id, int l, int r, int pos, int val) {
    if (l == r) {
      tree[id] = val;
      return;
    }

    int mid = (l + r) >> 1;
    if (pos <= mid)
      update(id << 1, l, mid, pos, val);
    else
      update(id << 1 | 1, mid + 1, r, pos, val);

    tree[id] = tree[id << 1] ^ tree[id << 1 | 1];
  }

  long long query(int id, int l, int r, int ql, int qr) {
    if (ql > r || l > qr) {
      return 0;
    }

    if (ql <= l && qr >= r) {
      return tree[id];
    }

    int mid = (l + r) >> 1;
    return query(id << 1, l, mid, ql, qr) ^
           query(id << 1 | 1, mid + 1, r, ql, qr);
  }
};

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  freopen("cowland.in", "r", stdin);
  freopen("cowland.out", "w", stdout);

  int n, q;
  if (!(cin >> n >> q))
    return 0;

  vector<int> val(n + 1);
  for (int i = 1; i <= n; i++) {
    cin >> val[i];
  }

  vector<vector<int>> adj(n + 1);
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  vector<int> depth(n + 1);
  vector<int> sz(n + 1);
  vector<int> parent(n + 1);

  auto dfs_sz = [&](auto &self, int u, int p) -> void {
    sz[u] = 1;
    parent[u] = p;
    for (int &v : adj[u]) {
      if (v == p)
        continue;
      depth[v] = depth[u] + 1;
      self(self, v, u);

      sz[u] += sz[v];

      if (adj[u][0] == p || sz[v] > sz[adj[u][0]]) {
        swap(v, adj[u][0]);
      }
    }
  };

  depth[1] = 0;
  dfs_sz(dfs_sz, 1, 0);

  int timer = 0;
  vector<int> head(n + 1);
  vector<int> pos(n + 1);
  vector<int> flat_val(n);

  auto dfs_hld = [&](auto &self, int u, int p, int top) -> void {
    head[u] = top;
    pos[u] = timer++;
    flat_val[pos[u]] = val[u];

    for (int v : adj[u]) {
      if (v == p)
        continue;
      if (v == adj[u][0]) {
        self(self, v, u, top);
      } else {
        self(self, v, u, v);
      }
    }
  };

  dfs_hld(dfs_hld, 1, 0, 1);

  SegTree st(n);
  st.build(1, 0, n - 1, flat_val);

  auto queryPath = [&](int u, int v) -> int {
    int res = 0;
    while (head[u] != head[v]) {
      if (depth[head[u]] < depth[head[v]])
        swap(u, v);

      res ^= st.query(1, 0, n - 1, pos[head[u]], pos[u]);
      u = parent[head[u]];
    }

    if (depth[u] > depth[v])
      swap(u, v);

    res ^= st.query(1, 0, n - 1, pos[u], pos[v]);

    return res;
  };

  for (int i = 0; i < q; i++) {
    int type, a, b;
    cin >> type >> a >> b;
    if (type == 1) {
      st.update(1, 0, n - 1, pos[a], b);
    } else {
      cout << queryPath(a, b) << "\n";
    }
  }

  return 0;
}
