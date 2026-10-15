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

    tree[id] = (tree[id << 1] ^ tree[id << 1 | 1]);
  }

  long long query(int id, int l, int r, int ql, int qr) {
    if (ql > r || qr < l)
      return 0;

    if (ql <= l && qr >= r) {
      return tree[id];
    }

    int mid = (l + r) >> 1;

    return query(id << 1, l, mid, ql, qr) ^
           query(id << 1 | 1, mid + 1, r, ql, qr);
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
    int a, b;
    cin >> a >> b;
    cout << seg.query(1, 1, n, a, b) << "\n";
  }
}
