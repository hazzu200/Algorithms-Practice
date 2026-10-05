#include <bits/stdc++.h>

using namespace std;

struct SegTree {
  int n;
  vector<long long> tree;

  SegTree(int sz) {
    n = sz;
    tree.assign(4 * n, 0);
  }

  void build(int id, int l, int r, string &a) {
    if (l == r) {
      tree[id] = 1 << (a[l] - 'a');
      return;
    }

    int mid = (l + r) >> 1;
    build(id << 1, l, mid, a);
    build(id << 1 | 1, mid + 1, r, a);
    tree[id] = tree[id << 1] | tree[id << 1 | 1];
  }
  void update(int id, int l, int r, int pos, char val) {
    if (l == r) {
      tree[id] = 1 << (val - 'a');
      return;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid) {
      update(id << 1, l, mid, pos, val);
    } else {
      update(id << 1 | 1, mid + 1, r, pos, val);
    }

    tree[id] = tree[id << 1] | tree[id << 1 | 1];
  }

  long long query(int id, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) {
      return 0;
    }
    if (ql <= l && r <= qr) {
      return tree[id];
    }

    int mid = (l + r) >> 1;
    int p1 = query(id << 1, l, mid, ql, qr);
    int p2 = query(id << 1 | 1, mid + 1, r, ql, qr);

    return p1 | p2;
  }
};

int main() {
  string s;
  cin >> s;
  int q;
  cin >> q;
  int n = s.size();
  SegTree tree(n);
  tree.build(1, 0, n - 1, s);
  while (q--) {
    int type;
    cin >> type;

    if (type == 1) {
      int pos;
      char c;
      cin >> pos >> c;
      pos--;

      tree.update(1, 0, n - 1, pos, c);
    } else {
      int l, r;
      cin >> l >> r;
      l--;
      r--;

      long long mask = tree.query(1, 0, n - 1, l, r);
      cout << __builtin_popcountll(mask) << "\n";
    }
  }
}
