#include <bits/stdc++.h>
using namespace std;

struct SegTree {
  int n;
  vector<long long> tree;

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

    tree[id] = tree[id << 1] + tree[id << 1 | 1];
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

    tree[id] = tree[id << 1] + tree[id << 1 | 1];
  }

  long long query(int id, int l, int r, int ql, int qr) {
    if (qr < l || r < ql)
      return 0;

    if (ql <= l && r <= qr)
      return tree[id];

    int mid = (l + r) >> 1;

    return query(id << 1, l, mid, ql, qr) +
           query(id << 1 | 1, mid + 1, r, ql, qr);
  }
};
int main() {
  vector<int> a = {1, 2, 3, 4, 5};

  SegTree st(a.size());

  st.build(1, 0, a.size() - 1, a);

  cout << st.query(1, 0, a.size() - 1, 1, 3) << '\n';

  st.update(1, 0, a.size() - 1, 2, 10);

  cout << st.query(1, 0, a.size() - 1, 1, 3) << '\n';
}
