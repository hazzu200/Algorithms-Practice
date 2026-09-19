#include <bits/stdc++.h>

using namespace std;

struct Node {
  long long sum;
};

struct SegTree {
  int n;
  vector<Node> tree;

  Node mergeNode(Node left, Node right) {
    Node parent;
    parent.sum = left.sum + right.sum;

    return parent;
  }

  SegTree(int sz) {
    n = sz;
    tree.assign(4 * n, {0});
  };

  void update(int id, int l, int r, int pos, long long val) {
    if (l == r) {
      tree[id].sum += val;
      return;
    }

    int mid = (l + r) >> 1;
    if (pos <= mid) {
      update(id << 1, l, mid, pos, val);
    } else {
      update(id << 1 | 1, mid + 1, r, pos, val);
    }

    tree[id] = mergeNode(tree[id << 1], tree[id << 1 | 1]);
  }

  Node query(int id, int l, int r, int ql, int qr) {
    if (qr < l || r < ql)
      return {0};

    if (ql <= l && r <= qr) {
      return tree[id];
    }

    int mid = (l + r) >> 1;

    Node leftRes = query(id << 1, l, mid, ql, qr);
    Node rightRes = query(id << 1 | 1, mid + 1, r, ql, qr);

    return mergeNode(leftRes, rightRes);
  }
};

int main() {

  int n, k;
  cin >> n >> k;

  vector<long long> a(n);

  vector<long long> sortedA(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
    sortedA[i] = a[i];
  }

  sort(sortedA.begin(), sortedA.end());

  int uniqueN = sortedA.size();

  vector<SegTree> st(k + 1, SegTree(uniqueN + 1));

  for (int i = 0; i < n; i++) {
    int rank =
        lower_bound(sortedA.begin(), sortedA.end(), a[i]) - sortedA.begin() + 1;
    st[0].update(1, 1, uniqueN, rank, 1);
    for (int j = 1; j <= k; j++) {
      Node prevSum = st[j - 1].query(1, 1, uniqueN, 1, rank - 1);
      if (prevSum.sum > 0) {
        st[j].update(1, 1, uniqueN, rank, prevSum.sum);
      }
    }
  }

  Node totalAns = st[k].query(1, 1, uniqueN, 1, uniqueN);
  cout << totalAns.sum << "\n";
}
