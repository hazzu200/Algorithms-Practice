#include <bits/stdc++.h>
using namespace std;

struct SqrtDecomposition {
  int n, B;
  vector<long long> a, block;

  SqrtDecomposition(const vector<long long> &arr) {
    a = arr;
    n = a.size();

    B = sqrt(n) + 1;
    block.assign(B, 0);

    for (int i = 0; i < n; i++) {
      block[i / B] += a[i];
    }
  }

  long long query(int l, int r) {
    long long ans = 0;

    while (l <= r) {
      if (l % B == 0 && l + B - 1 <= r) {
        ans += block[l / B];
        l += B;
      } else {
        ans += a[l];
        l++;
      }
    }

    return ans;
  }

  void update(int idx, long long val) {
    block[idx / B] -= a[idx];
    a[idx] = val;
    block[idx / B] += a[idx];
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;

  vector<long long> a(n);
  for (auto &x : a)
    cin >> x;

  SqrtDecomposition sq(a);

  int q;
  cin >> q;

  while (q--) {
    int type;
    cin >> type;

    if (type == 1) {
      int l, r;
      cin >> l >> r;
      --l, --r; // if input is 1-indexed

      cout << sq.query(l, r) << '\n';
    } else {
      int idx;
      long long val;
      cin >> idx >> val;
      --idx; // if input is 1-indexed

      sq.update(idx, val);
    }
  }

  return 0;
}
