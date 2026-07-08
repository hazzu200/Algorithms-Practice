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

    tree[id] = tree[id << 1] ^ tree[id << 1 | 1];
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

    tree[id] = tree[id << 1] ^ tree[id << 1 | 1];
  }

  int query(int id, int l, int r, int targetIdx) {
    int ans = 0;
    if (l == r) {
      return 0;
    }

    int mid = (l + r) / 2;
    int leftChild = 2 * id;
    int rightChild = 2 * id + 1;

    if (targetIdx <= mid) {
      ans = query(leftChild, l, mid, targetIdx);

      if (tree[rightChild] > tree[leftChild]) {
        int size = r - mid;
        ans += size;
      }
    } else {
      ans = query(rightChild, mid + 1, r, targetIdx);
      if (tree[leftChild] >= tree[rightChild]) {
        int size = mid - l + 1;
        ans += size;
      }
    }

    return ans;
  }
};

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n, q;
    cin >> n >> q;
    int totalCows = 1 << n;

    vector<int> a(totalCows + 1);
    for (int i = 1; i <= totalCows; i++)
      cin >> a[i];

    SegTree st(totalCows);
    st.build(1, 1, totalCows, a);

    while (q--) {
      int b, c;
      cin >> b >> c;
      int originalVal = a[b];
      st.update(1, 1, totalCows, b, c);

      cout << st.query(1, 1, totalCows, b) << "\n";
      st.update(1, 1, totalCows, b, originalVal);
    }
  }
}
