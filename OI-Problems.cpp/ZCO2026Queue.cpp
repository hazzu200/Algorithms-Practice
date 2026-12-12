#include <bits/stdc++.h>

using namespace std;
#define ll long long

struct SegTree {
  int size;
  vector<ll> tree, lazy;

  SegTree(int n) {
    size = n;
    tree.assign(4 * n + 5, 0);
    lazy.assign(4 * n + 5, 0);
  }

  void push(int node) {
    if (lazy[node] != 0) {
      ll val = lazy[node];
      tree[node << 1] += val;
      lazy[node << 1] += val;
      tree[node << 1 | 1] += val;
      lazy[node << 1 | 1] += val;
      lazy[node] = 0;
    }
  }

  void build(int node, int l, int r, const vector<ll> &a) {
    if (l == r) {
      tree[node] = a[l];
      return;
    }

    int mid = (l + r) >> 1;
    build(node << 1, l, mid, a);
    build(node << 1 | 1, mid + 1, r, a);
    tree[node] = min(tree[node << 1], tree[node << 1 | 1]);
  }

  void update(int node, int l, int r, int ql, int qr, ll val) {
    if (ql > qr || l > qr || r < ql) {
      return;
    }
    if (ql <= l && qr >= r) {
      tree[node] += val;
      lazy[node] += val;
      return;
    }

    push(node);
    int mid = (l + r) >> 1;
    update(node << 1, l, mid, ql, qr, val);
    update(node << 1 | 1, mid + 1, r, ql, qr, val);
    tree[node] = min(tree[node << 1], tree[node << 1 | 1]);
  }
  void update(int ql, int qr, ll val) { update(1, 0, size - 1, ql, qr, val); }
  ll queryMin() { return tree[1]; };
};
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, q;
  cin >> n >> q;

  vector<ll> a(n + 1), b(n + 1);

  for (int i = 1; i <= n; i++)
    cin >> a[i];
  for (int i = 1; i <= n; i++)
    cin >> b[i];

  vector<ll> prefA(n + 1, 0), suffB(n + 2, 0);
  vector<ll> initCost(n + 1, 0);
  for (int i = 1; i <= n; i++)
    prefA[i] = prefA[i - 1] + a[i];
  for (int i = n; i >= 1; i--)
    suffB[i] = suffB[i + 1] + b[i];
  for (int k = 0; k <= n; k++) {
    initCost[k] = prefA[k] + suffB[k + 1];
  }

  SegTree st(n + 1);
  st.build(1, 0, n, initCost);

  cout << st.queryMin();

  while (q--) {
    int idx;

    ll newA, newB;
    cin >> idx >> newA >> newB;

    ll diffA = newA - a[idx];
    ll diffB = newB - b[idx];
    a[idx] = newA;
    b[idx] = newB;
    st.update(idx, n, diffA);
    st.update(0, idx - 1, diffB);

    cout << " " << st.queryMin();
  }
  cout << "\n";
}
