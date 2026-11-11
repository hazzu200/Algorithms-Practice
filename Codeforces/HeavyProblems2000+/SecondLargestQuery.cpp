#include <bits/stdc++.h>

using namespace std;

struct Node {
  long long max1, cnt1;
  long long max2, cnt2;

  Node() {
    max1 = -1;
    cnt1 = 0;
    max2 = -1;
    cnt2 = 0;
  }

  Node(int val) {
    max1 = val;
    cnt1 = 1;
    max2 = -1;
    cnt2 = 0;
  }
};
struct SegTree {
  int n;
  vector<Node> tree;

  SegTree(int sz) {
    n = sz;
    tree.assign(4 * n, Node());
  }

  Node merge(const Node &a, const Node &b) {
    Node res;
    pair<long long, long long> c[4] = {
        {a.max1, a.cnt1},
        {a.max2, a.cnt2},
        {b.max1, b.cnt1},
        {b.max2, b.cnt2},
    };

    for (auto &p : c) {
      int val = p.first, cnt = p.second;

      if (val == -1 || cnt == 0)
        continue;

      if (val > res.max1) {
        res.max2 = res.max1;
        res.cnt2 = res.cnt1;
        res.max1 = val;
        res.cnt1 = cnt;
      } else if (val == res.max1) {
        res.cnt1 += cnt;
      } else if (val > res.max2) {
        res.max2 = val;
        res.cnt2 = cnt;
      } else if (val == res.max2) {
        res.cnt2 += cnt;
      }
    }
    return res;
  }

  void build(int id, int l, int r, vector<long long> &a) {
    if (l == r) {
      tree[id] = Node(a[l]);
      return;
    }

    int mid = (l + r) >> 1;

    build(id << 1, l, mid, a);
    build(id << 1 | 1, mid + 1, r, a);

    tree[id] = merge(tree[id << 1], tree[id << 1 | 1]);
  }
  void update(int id, int l, int r, long long val, int pos) {
    if (l == r) {
      tree[id] = Node(val);
      return;
    }

    int mid = (l + r) >> 1;

    if (pos <= mid)
      update(id << 1, l, mid, val, pos);
    else
      update(id << 1 | 1, mid + 1, r, val, pos);

    tree[id] = merge(tree[id << 1], tree[id << 1 | 1]);
  }

  Node query(int id, int l, int r, int ql, int qr) {
    if (qr < l || ql > r) {
      return Node();
    }

    if (qr >= r && ql <= l) {
      return tree[id];
    }
    int mid = (l + r) >> 1;
    return merge(query(id << 1, l, mid, ql, qr),
                 query(id << 1 | 1, mid + 1, r, ql, qr));
  }
};

int main() {
  int n, q;
  cin >> n >> q;

  vector<long long> a(n + 1, 0);
  for (int i = 1; i <= n; i++)
    cin >> a[i];

  SegTree seg(n);
  seg.build(1, 1, n, a);

  while (q--) {
    int type;
    cin >> type;
    if (type == 1) {
      int p;
      long long x;
      cin >> p >> x;
      seg.update(1, 1, n, x, p);
    } else {
      int l, r;
      cin >> l >> r;

      Node answer = seg.query(1, 1, n, l, r);
      cout << answer.cnt2 << "\n";
    }
  }
}
