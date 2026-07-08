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
  vector<int> a(n + 1);
  vector<pair<int, int>> seasons(n);
  for (int i = 1; i <= n; i++) {
    cin >> a[i];
    seasons[i - 1] = {a[i], i};
  }
  sort(seasons.begin(), seasons.end(), greater<pair<int, int>>());

  Fenwick<int> ft(n);
  long long ans = 0;
  int ptr = 0;
  for (int i = n; i >= 1; i--) {
    while (ptr < n && seasons[ptr].first >= i) {
      ft.add(seasons[ptr].second, 1);
      ptr++;
    }

    int upper = min(a[i], n);
    if (upper > i) {
      ans += ft.query(i + 1, upper);
    }
  }

  cout << ans << "\n";
}
