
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
  int n;
  cin >> n;
  vector<int> a(n);
  for (int i = 0; i < n; i++)
    cin >> a[i];

  map<int, int> freqL;
  vector<int> L(n);
  vector<int> R(n);
  map<int, int> freqR;

  for (int i = 0; i < n; i++) {
    L[i] = ++freqL[a[i]];
  }

  for (int i = n - 1; i >= 0; i--) {
    R[i] = ++freqR[a[i]];
  }
  long long ans = 0;
  Fenwick<long long> ft(n);
  for (int i = 0; i < n; i++) {
    ans += i - ft.sum(R[i]);
    ft.add(L[i], 1);
  }

  cout << ans << "\n";
}
