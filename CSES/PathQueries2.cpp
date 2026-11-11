#include <bits/stdc++.h>

using namespace std;
const int MAXN = 200005;
vector<int> adj[MAXN];
int a[MAXN], sz[MAXN], heavy[MAXN], parent[MAXN], depth[MAXN];
int head[MAXN], pos[MAXN], flatVal[MAXN];
int currPos = 0;

struct SegTree {
  int n;
  vector<int> tree;

  SegTree(int sz) {
    n = sz;
    tree.assign(4 * n, 0);
  }

  void build(int id, int l, int r, vector<int> &a) {
    if (l == r) {
      tree[id] = a[l];
      return;
    }

    int mid = (l + r) >> 1;

    build(id << 1, l, mid, a);
    build(id << 1 | 1, mid + 1, r, a);

    tree[id] = max(tree[id << 1], tree[id << 1 | 1]);
  }

  void update(int id, int l, int r, int pos, int val) {
    if (l == r) {
      tree[id] = val;
      return;
    }

    int mid = (l + r) >> 1;

    if (pos <= mid) {
      update(id << 1, l, mid, pos, val);
    } else {
      update(id << 1 | 1, mid + 1, r, pos, val);
    }

    tree[id] = max(tree[id << 1], tree[id << 1 | 1]);
  }

  long long query(int id, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) {
      return 0LL;
    }

    if (ql <= l && qr >= r) {
      return tree[id];
    }

    int mid = (l + r) >> 1;
    return max(query(id << 1, l, mid, ql, qr),
               query(id << 1 | 1, mid + 1, r, ql, qr));
  }
};

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int n, q;
  cin >> n >> q;

  for (int i = 1; i <= n; i++)
    cin >> a[i];

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  auto dfsSz = [&](auto self, int u, int p, int d) -> void {
    sz[u] = 1;
    int maxSz = 0;
    parent[u] = p;
    depth[u] = d;
    for (int v : adj[u]) {
      if (v != p) {
        self(self, v, u, d + 1);
        sz[u] += sz[v];

        if (sz[v] > maxSz) {
          maxSz = sz[v];
          heavy[u] = v;
        }
      }
    }
  };

  int currPos = 0;
  vector<int> pos(n + 1, 0);
  vector<int> flatVal(n + 1, 0);
  auto dfsHld = [&](auto self, int u, int h) -> void {
    head[u] = h;
    pos[u] = ++currPos;
    flatVal[currPos] = a[u];
    if (heavy[u] != 0) {
      self(self, heavy[u], h);
    }

    for (int v : adj[u]) {
      if (v != parent[u] && v != heavy[u]) {
        self(self, v, v);
      }
    }
  };
  dfsSz(dfsSz, 1, 0, 0);
  dfsHld(dfsHld, 1, 1);
  SegTree seg(n);
  seg.build(1, 1, n, flatVal);
  auto queryPath = [&](int u, int v) -> long long {
    long long res = 0LL;

    while (head[u] != head[v]) {
      if (depth[head[v]] > depth[head[u]])
        swap(u, v);

      res = max(res, seg.query(1, 1, n, pos[head[u]], pos[u]));
      u = parent[head[u]];
    }

    if (depth[u] > depth[v])
      swap(u, v);

    res = max(res, seg.query(1, 1, n, pos[u], pos[v]));
    return res;
  };

  while (q--) {
    int type;
    cin >> type;
    if (type == 1) {
      int s, x;

      cin >> s >> x;
      a[s] = x;
      seg.update(1, 1, n, pos[s], x);
    } else {
      int a, b;
      cin >> a >> b;
      cout << queryPath(a, b) << "\n";
    }
  }
}
