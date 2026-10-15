#include <bits/stdc++.h>

using namespace std;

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
      return LLONG_MIN;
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
  int n, q;
  cin >> n >> q;

  vector<int> a(n + 1, 0);
  for (int i = 1; i <= n; i++)
    cin >> a[i];

  vector<vector<int>> adj(n + 1);

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  vector<int> tin(n + 1, 0);
  vector<int> tout(n + 1, 0);
  vector<int> flatVal(n + 1, 0);
  int timer = 0;

  auto dfs = [&](auto self, int u, int p) -> void {
    tin[u] = ++timer;
    flatVal[timer] = a[u];
    for (int v : adj[u]) {
      if (v != p)
        self(self, v, u);
    }

    tout[u] = timer;
  };

  dfs(dfs, 1, 0);

  SegTree seg(n);
  seg.build(1, 1, n, flatVal);

  while (q--) {
    int type;
    cin >> type;

    if (type == 1) {
      int s;
      long long x;
      cin >> s >> x;

      a[s] = x;
      seg.update(1, 1, n, tin[s], x);
    } else {
      int s;
      cin >> s;

      cout << seg.query(1, 1, n, tin[s], tout[s]) << "\n";
    }
  }
}
