#include <bits/stdc++.h>

using namespace std;

struct SegTree {
  struct Node {
    long long sum;
    int l, r;
    Node() : sum(0), l(0), r(0) {}
  };

  int n;
  int root;
  int nodecnt;
  vector<Node> tree;

  SegTree(int sz, int maxnodes) {
    n = sz;
    tree.assign(maxnodes, Node());
    nodecnt = 0;
    root = 0;
  }

  int newnode() {
    tree[++nodecnt] = Node();
    return nodecnt;
  }

  void update(int &id, int l, int r, int pos, int val) {
    if (!id)
      id = newnode();

    if (l == r) {
      tree[id].sum += val;
      return;
    }

    int mid = (l + r) >> 1;

    if (pos <= mid)
      update(tree[id].l, l, mid, pos, val);
    else
      update(tree[id].r, mid + 1, r, pos, val);

    tree[id].sum = tree[tree[id].l].sum + tree[tree[id].r].sum;
  }

  long long query(int id, int l, int r, int ql, int qr) {
    if (!id || qr < l || ql > r)
      return 0;

    if (ql <= l && qr >= r)
      return tree[id].sum;

    int mid = (l + r) >> 1;

    return query(tree[id].l, l, mid, ql, qr) +
           query(tree[id].r, mid + 1, r, ql, qr);
  }

  // --- NEW: Merge and Split ---

  int merge(int L, int R) {
    if (!L)
      return R;
    if (!R)
      return L;

    tree[L].sum += tree[R].sum;

    tree[L].l = merge(tree[L].l, tree[R].l);
    tree[L].r = merge(tree[L].r, tree[R].r);

    return L;
  }

  int split(int &curr, int l, int r, int ql, int qr) {
    if (!curr || ql > r || qr < l)
      return 0;

    if (ql <= l && r <= qr) {
      int extracted = curr;
      curr = 0;
      return extracted;
    }

    int extracted = newnode();
    int mid = (l + r) >> 1;

    tree[extracted].l = split(tree[curr].l, l, mid, ql, qr);
    tree[extracted].r = split(tree[curr].r, mid + 1, r, ql, qr);

    tree[curr].sum = tree[tree[curr].l].sum + tree[tree[curr].r].sum;
    tree[extracted].sum =
        tree[tree[extracted].l].sum + tree[tree[extracted].r].sum;

    if (tree[curr].sum == 0)
      curr = 0;

    return extracted;
  }
};
