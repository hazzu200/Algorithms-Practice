#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

struct MergeSortTree {
  int n;
  vector<vector<int>> tree;
  vector<vector<long long>> pref;

  MergeSortTree(int sz) {
    n = sz;
    tree.resize(4 * n);
    pref.resize(4 * n);
  }

  void build(int id, int l, int r, const vector<int> &a) {
    if (l == r) {
      tree[id] = {a[l]};
      pref[id] = {(long long)a[l]};
      return;
    }

    int mid = (l + r) >> 1;
    int lc = id << 1;
    int rc = id << 1 | 1;

    build(lc, l, mid, a);
    build(rc, mid + 1, r, a);

    tree[id].resize(tree[lc].size() + tree[rc].size());
    merge(tree[lc].begin(), tree[lc].end(), tree[rc].begin(), tree[rc].end(),
          tree[id].begin());

    pref[id].resize(tree[id].size());
    pref[id][0] = tree[id][0];
    for (size_t i = 1; i < tree[id].size(); i++) {
      pref[id][i] = pref[id][i - 1] + tree[id][i];
    }
  }

  long long query(int id, int l, int r, int ql, int qr, long long X) {
    if (qr < l || ql > r) {
      return 0;
    }

    if (ql <= l && r <= qr) {
      int idx =
          upper_bound(tree[id].begin(), tree[id].end(), X) - tree[id].begin();
      if (idx == 0)
        return 0;
      return pref[id][idx - 1];
    }

    int mid = (l + r) >> 1;
    return query(id << 1, l, mid, ql, qr, X) +
           query(id << 1 | 1, mid + 1, r, ql, qr, X);
  }
};

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int N;
  if (!(cin >> N))
    return 0;

  vector<int> A(N);
  for (int i = 0; i < N; i++) {
    cin >> A[i];
  }

  MergeSortTree mst(N);
  mst.build(1, 0, N - 1, A);

  int Q;
  cin >> Q;

  long long B = 0;

  while (Q--) {
    long long alpha, beta, gamma;
    cin >> alpha >> beta >> gamma;

    long long L = alpha ^ B;
    long long R = beta ^ B;
    long long X = gamma ^ B;

    if (L > R)
      swap(L, R);

    B = mst.query(1, 0, N - 1, L - 1, R - 1, X);
    cout << B << "\n";
  }

  return 0;
}
