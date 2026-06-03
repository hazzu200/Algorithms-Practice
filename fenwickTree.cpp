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

Fenwick<long long> ft(n);

ft.add(pos, x); // a[pos] += x

long long pref = ft.sum(r); // sum[1..r]

long long range = ft.query(l, r); // sum[l..r]

// idx += idx & -idx; // update

// idx -= idx & -idx; // prefix query

// x & -x             LSB
