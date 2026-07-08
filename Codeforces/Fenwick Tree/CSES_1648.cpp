#include <bits/stdc++.h>
using namespace std;
template <typename T> struct Fenwick {
  int n;
  vector<T> bit;

  Fenwick(int n) : n(n), bit(n + 1, 0) {}

  void add(int idx, T val) {
    for (; idx <= n; idx += idx & -idx)
      bit[idx] += val;
  }

  T sum(int idx) {
    T res = 0;
    for (; idx > 0; idx -= idx & -idx)
      res += bit[idx];
    return res;
  }

  T query(int l, int r) { return sum(r) - sum(l - 1); }
};

int main() {
  int n, q;
  cin >> n >> q;
  Fenwick<long long> fw(n);
  vector<long long> arr(n + 1);
  for (int i = 1; i <= n; i++) {
    long long x;
    cin >> x;
    fw.add(i, x);
    arr[i] = x;
  }

  while (q--) {
    int type;
    cin >> type;
    if (type == 1) {
      int k;
      long long u;
      cin >> k >> u;
      long long delta = u - arr[k];
      arr[k] = u;

      fw.add(k, delta);
    } else {
      int l, r;
      cin >> l >> r;
      cout << fw.query(l, r) << "\n";
    }
  }
}
