#include <bits/stdc++.h>
using namespace std;

struct Node {
  int gcdVal;
  int count;
};

struct SegTree {
  int n;
  vector<Node> tree;

  SegTree(int sz) {
    n = sz;
    tree.assign(4 * n, {0, 0});
  }
  Node merge(Node left, Node right) {
    if (left.gcdVal == 0)
      return right;
    if (right.gcdVal == 0)
      return left;

    Node parent;
    parent.gcdVal = gcd(left.gcdVal, right.gcdVal);
    parent.count = 0;
    if (left.gcdVal == parent.gcdVal)
      parent.count += left.count;
    if (right.gcdVal == parent.gcdVal)
      parent.count += right.count;

    return parent;
  }
  void build(int id, int l, int r, vector<int> &a) {
    if (l == r) {
      tree[id] = {a[l], 1};
      return;
    }

    int mid = (l + r) >> 1;

    build(id << 1, l, mid, a);
    build(id << 1 | 1, mid + 1, r, a);

    tree[id] = merge(tree[id << 1], tree[id << 1 | 1]);
  }
  Node query(int id, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) {
      return {0, 0};
    }

    if (ql <= l && qr >= r) {

      return tree[id];
    }

    int mid = (l + r) >> 1;
    Node leftRes = query(id << 1, l, mid, ql, qr);
    Node rightRes = query(id << 1 | 1, mid + 1, r, ql, qr);

    return merge(leftRes, rightRes);
  }
};
int main() {
  int n;
  cin >> n;
  vector<int> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }
  SegTree st(n);
  st.build(1, 0, n - 1, a);

  int t;
  cin >> t;
  while (t--) {
    int l, r;
    cin >> l >> r;
    Node result = st.query(1, 0, n - 1, l - 1, r - 1);

    cout << (r - l + 1) - result.count << "\n";
  }
}
