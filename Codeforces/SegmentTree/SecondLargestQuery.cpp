#include <algorithm>
#include <bits/stdc++.h>
#include <iostream>
using namespace std;

struct Node {
  int mx1, c1;
  int mx2, c2;
};

struct SegTree {
  int n;
  vector<Node> tree;

  SegTree(int sz) {
    n = sz;
    tree.assign(4 * n, {-1, 0, -1, 0});
  }

  Node mergeNodes(Node left, Node right) {
    Node merged;
    merged.mx1 = max(left.mx1, right.mx1);

    merged.c1 = 0;
    if (left.mx1 == merged.mx1)
      merged.c1 += left.c1;
    if (right.mx1 == merged.mx1)
      merged.c1 += right.c1;

    merged.mx2 = -1;
    merged.c2 = 0;

    auto update = [&](int val, int count) {
      if (val > merged.mx2) {
        merged.mx2 = val;
        merged.c2 = count;
      } else if (val == merged.mx2) {
        merged.c2 += count;
      }
    };

    if (left.mx1 != merged.mx1)
      update(left.mx1, left.c1);
    if (left.mx2 != -1)
      update(left.mx2, left.c2);
    if (right.mx1 != merged.mx1)
      update(right.mx1, right.c1);
    if (right.mx2 != -1)
      update(right.mx2, right.c2);

    return merged;
  }

  void build(int id, int l, int r, vector<int> &a) {
    if (l == r) {
      tree[id] = {a[l], 1, -1, 0};
      return;
    }

    int mid = (l + r) >> 1;

    build(id << 1, l, mid, a);
    build(id << 1 | 1, mid + 1, r, a);

    tree[id] = mergeNodes(tree[id << 1], tree[id << 1 | 1]);
  }

  void update(int id, int l, int r, int pos, int val) {
    if (l == r) {
      tree[id] = {val, 1, -1, 0};
      return;
    }

    int mid = (l + r) >> 1;

    if (pos <= mid)
      update(id << 1, l, mid, pos, val);
    else
      update(id << 1 | 1, mid + 1, r, pos, val);

    tree[id] = mergeNodes(tree[id << 1], tree[id << 1 | 1]);
  }

  Node query(int id, int l, int r, int ql, int qr) {
    if (qr < l || r < ql)
      return {-1, 0, -1, 0};

    if (ql <= l && r <= qr)
      return tree[id];

    int mid = (l + r) >> 1;
    Node lefty = query(id << 1, l, mid, ql, qr);
    Node righy = query(id << 1 | 1, mid + 1, r, ql, qr);

    if (lefty.mx1 == -1)
      return righy;
    if (righy.mx1 == -1)
      return lefty;

    return mergeNodes(lefty, righy);
  }
};

int main() {
  int n, q;
  cin >> n >> q;
  vector<int> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  SegTree st(n);
  st.build(1, 0, n - 1, a);

  while (q--) {
    int type;
    cin >> type;
    if (type == 1) {
      int p, x;
      cin >> p >> x;
      p--;
      st.update(1, 0, n - 1, p, x);
    } else {
      int l, r;
      cin >> l >> r;
      l--;
      r--;

      Node res = st.query(1, 0, n - 1, l, r);

      if (res.mx2 == -1) {
        cout << 0 << "\n";
      } else {
        cout << res.c2 << "\n";
      }
    }
  }
  return 0;
}
