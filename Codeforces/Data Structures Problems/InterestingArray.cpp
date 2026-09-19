#include <bits/stdc++.h>

using namespace std;

const int ALLONES = (1 << 30) - 1;

struct SegTree {
  int n;
  vector<int> tree;

  SegTree(int sz) {
    n = sz;
    tree.assign(4 * n + 1, 0);
  }

  void build(int id, int l, int r, const vector<int> &a) {
    if (l == r) {
      tree[id] = a[l];
      return;
    }

    int mid = (l + r) >> 1;
    build(id << 1, l, mid, a);
    build(id << 1 | 1, mid + 1, r, a);
    tree[id] = tree[id << 1] & tree[id << 1 | 1];
  }

  int query(int id, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) {
      return ALLONES;
    }

    if (ql <= l && r <= qr) {
      return tree[id];
    }

    int mid = (l + r) >> 1;
    return query(id << 1, l, mid, ql, qr) &
           query(id << 1 | 1, mid + 1, r, ql, qr);
  }
};

struct Query {
  int l, r, q;
};

void solve() {
  int n, m;
  cin >> n >> m;

  vector<Query> queries(m);

  vector<vector<int>> diff(n + 2, vector<int>(30, 0));

  for (int i = 0; i < m; i++) {
    cin >> queries[i].l >> queries[i].r >> queries[i].q;

    for (int k = 0; k < 30; k++) {
      if ((queries[i].q >> k) & 1) {
        diff[queries[i].l][k] += 1;
        diff[queries[i].r + 1][k] -= 1;
      }
    }
  }

  vector<int> a(n + 1, 0);

  for (int k = 0; k < 30; k++) {
    int constraints = 0;

    for (int i = 1; i <= n; i++) {
      constraints += diff[i][k];
      if (constraints > 0) {
        a[i] |= (1 << k);
      }
    }
  }

  SegTree st(n);
  st.build(1, 1, n, a);

  for (int i = 0; i < m; i++) {
    int actual = st.query(1, 1, n, queries[i].l, queries[i].r);

    if (actual != queries[i].q) {
      cout << "NO" << "\n";
      return;
    }
  }

  cout << "YES" << "\n";
  for (int i = 1; i <= n; i++) {
    cout << a[i] << " ";
  }
  cout << "\n";
}
int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
}
