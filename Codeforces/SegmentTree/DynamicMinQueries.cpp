#include <bits/stdc++.h>
using namespace std;
struct SegTree {
  int n;
  vector<long long> tree;

  SegTree(int sz) {
    n = sz;
    tree.assign(4 * n, 0);
  }

  void build(int id, int l, int r, vector<long long> &a) {
    if (l == r) {
      tree[id] = a[l];
      return;
    }

    int mid = (l + r) >> 1;

    build(id << 1, l, mid, a);
    build(id << 1 | 1, mid + 1, r, a);

    tree[id] = min(tree[id << 1], tree[id << 1 | 1]);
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

    tree[id] = min(tree[id << 1], tree[id << 1 | 1]);
  }

  long long query(int id, int l, int r, int ql, int qr) {
    if (ql > r || qr < l)
      return LLONG_MAX;

    if (ql <= l && qr >= r) {
      return tree[id];
    }

    int mid = (l + r) >> 1;

    return min(query(id << 1, l, mid, ql, qr),
               query(id << 1 | 1, mid + 1, r, ql, qr));
  }
};

int main() {
  int n, q;
  cin >> n >> q;
  vector<long long> a(n + 1);

  for (int i = 1; i <= n; i++)
    cin >> a[i];
  SegTree seg(n);
  seg.build(1, 1, n, a);

  while (q--) {
    int type;
    cin >> type;

    if (type == 1) {
      int pos, val;
      cin >> pos >> val;

      seg.update(1, 1, n, pos, val);

    } else {
      int a, b;
      cin >> a >> b;
      cout << seg.query(1, 1, n, a, b) << "\n";
    }
  }
}
