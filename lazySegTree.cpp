#include <bits/stdc++.h>

using namespace std;

struct LazySegTree {
  int n;
  vector<long long> tree;
  vector<long long> lazy;

  LazySegTree(int sz) {
    n = sz;
    tree.assign(4 * n, 0);
    lazy.assign(4 * n, 0);
  }

  void push(int id, int l, int r) {
    if (lazy[id] != 0) {
      int mid = (l + r) >> 1;

      tree[id << 1] += lazy[id] * (mid - l + 1);
      lazy[id << 1] += lazy[id];

      tree[id << 1 | 1] += lazy[id] * (r - mid);
      lazy[id << 1 | 1] += lazy[id];
      lazy[id] = 0;
    }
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

  void update(int id, int l, int r, int ql, int qr, int val) {
    if (qr < l || r < ql) {
      return;
    }

    if (ql <= l && r <= qr) {
      tree[id] += 1LL * val * (r - l + 1);
      lazy[id] += val;
      return;
    }

    push(id, l, r);

    int mid = (l + r) >> 1;
    update(id << 1, l, mid, ql, qr, val);
    update(id << 1 | 1, mid + 1, r, ql, qr, val);

    tree[id] = tree[id << 1] + tree[id << 1 | 1];
  }

  long long query(int id, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) {
      return 0;
    }
    if (ql <= l && r <= qr) {
      return tree[id];
    }

    push(id, l, r);
    int mid = (l + r) >> 1;

    return query(id << 1, l, mid, ql, qr) +
           query(id << 1 | 1, mid + 1, r, ql, qr);
  }
};
