#include <algorithm>
#include <bits/stdc++.h>

using namespace std;
#define ll long long
const ll MOD = 1000000007;

ll power(ll base, ll exp) {
  ll res = 1;
  while (exp > 0) {
    if (exp % 2 == 1) {
      res = (res * base) % MOD;
    }

    base = (base * base) % MOD;

    exp = exp / 2;
  }

  return res;
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n, m;
    cin >> n >> m;

    ll totalOR = 0;
    for (int i = 0; i < m; i++) {
      int l, r;
      cin >> l >> r;
      int x;
      cin >> x;
      totalOR |= x;
    }

    ll noOfSubsequences = power(2, n - 1);
    ll ans = (totalOR * noOfSubsequences) % MOD;
    cout << ans << "\n";
  }
}
