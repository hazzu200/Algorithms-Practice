#include <bits/stdc++.h>
using namespace std;

struct Node {
  long long totalSum = 0;
  long long maxprefixSum = 0;
};

struct SegTree {
  int n;
  vector<Node> tree;

  SegTree(int sz) {
    n = sz;
    tree.resize(4 * n);
  }

  Node merge(const Node &left, const Node &right) {
    Node res;
    res.totalSum = left.totalSum + right.totalSum;
    res.maxprefixSum =
        max(left.maxprefixSum, left.totalSum + right.maxprefixSum);
    return res;
  }

  void build(int id, int l, int r, const vector<long long> &a) {
    if (l == r) {
      tree[id].totalSum = a[l];
      tree[id].maxprefixSum = max(0LL, a[l]);
      return;
    }

    int mid = (l + r) >> 1;

    build(id << 1, l, mid, a);
    build(id << 1 | 1, mid + 1, r, a);

    tree[id] = merge(tree[id << 1], tree[id << 1 | 1]);
  }

  void update(int id, int l, int r, int pos, long long val) {
    if (l == r) {
      tree[id].totalSum = val;
      tree[id].maxprefixSum = max(0LL, val);
      return;
    }

    int mid = (l + r) >> 1;

    if (pos <= mid) {
      update(id << 1, l, mid, pos, val);
    } else {
      update(id << 1 | 1, mid + 1, r, pos, val);
    }

    tree[id] = merge(tree[id << 1], tree[id << 1 | 1]);
  }

  Node query(int id, int l, int r, int ql, int qr) {
    if (ql <= l && qr >= r) {
      return tree[id];
    }

    int mid = (l + r) >> 1;

    if (qr <= mid) {
      return query(id << 1, l, mid, ql, qr);
    }
    if (ql > mid) {
      return query(id << 1 | 1, mid + 1, r, ql, qr);
    }

    return merge(query(id << 1, l, mid, ql, qr),
                 query(id << 1 | 1, mid + 1, r, ql, qr));
  }
};

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, q;
  if (!(cin >> n >> q))
    return 0;

  vector<long long> a(n + 1);
  for (int i = 1; i <= n; i++)
    cin >> a[i];

  SegTree sg(n);
  sg.build(1, 1, n, a);

  while (q--) {
    int type;
    cin >> type;
    if (type == 1) {
      int k;
      long long u;
      cin >> k >> u;
      sg.update(1, 1, n, k, u);
    } else {
      int a_idx, b_idx;
      cin >> a_idx >> b_idx;
      cout << sg.query(1, 1, n, a_idx, b_idx).maxprefixSum << "\n";
    }
  }

  return 0;
}
