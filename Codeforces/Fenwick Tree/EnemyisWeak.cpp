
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

  vector<int> sortedArr = a;
  sort(sortedArr.begin(), sortedArr.end());
  sortedArr.erase(unique(sortedArr.begin(), sortedArr.end()), sortedArr.end());

  int maxRank = sortedArr.size();

  Fenwick<int> ftL(maxRank);
  Fenwick<int> ftR(maxRank);

  vector<long long> left(n), right(n);

  for (int i = 0; i < n; i++) {
    int r = lower_bound(sortedArr.begin(), sortedArr.end(), a[i]) -
            sortedArr.begin() + 1;

    left[i] = i - ftL.sum(r);
    ftL.add(r, 1);
  }

  for (int i = n - 1; i >= 0; i--) {
    int r = lower_bound(sortedArr.begin(), sortedArr.end(), a[i]) -
            sortedArr.begin() + 1;

    right[i] = ftR.sum(r - 1);
    ftR.add(r, 1);
  }

  long long ans = 0;
  for (int i = 0; i < n; i++) {
    ans += left[i] * right[i];
  }

  cout << ans << "\n";
}
