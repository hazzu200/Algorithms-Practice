#include <bits/stdc++.h>
#include <climits>
using namespace std;

struct SegTree {
  int n;
  vector<long long> tree;

  SegTree(int sz) {
    n = sz;
    tree.assign(4 * n, LLONG_MAX);
  }

  void build(int id, int l, int r, vector<int> &a) {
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
    if (qr < l || r < ql)
      return LLONG_MAX;

    if (ql <= l && r <= qr)
      return tree[id];

    int mid = (l + r) >> 1;
    return min(query(id << 1, l, mid, ql, qr),
               query(id << 1 | 1, mid + 1, r, ql, qr));
  }
};

int main() {
  int n, q;
  cin >> n >> q;
  vector<int> a(n);
  for (int i = 0; i < n; i++)
    cin >> a[i];
  SegTree s(n);
  s.build(1, 0, n - 1, a);
  while (q--) {
    int l, r;
    cin >> l >> r;
    l--;
    r--;

    cout << s.query(1, 0, n - 1, l, r) << "\n";
  }
}
