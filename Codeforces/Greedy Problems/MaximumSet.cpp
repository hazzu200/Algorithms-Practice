#include <bits/stdc++.h>

using namespace std;
#define ll long long

const int MOD = 998244353;
int main() {
  int t;
  cin >> t;
  while (t--) {
    int l, r;
    cin >> l >> r;
    ll p = 1;
    ll current = l;
    while (current * 2 <= r) {
      p++;
      current *= 2;
    }

    long long pow2 = 1;
    for (int i = 0; i < p - 1; i++) {
      pow2 *= 2;
    }

    ll max2Started = r / pow2;
    ll count2 = max(0LL, max2Started - l + 1);
    ll count3 = 0;
    if (p >= 2) {
      ll pow2reducedbaby = pow2 / 2;
      ll maxStart3 = r / (3 * pow2reducedbaby);

      ll validStarts = max(0LL, maxStart3 - l + 1);
      count3 = validStarts * (p - 1);
    }

    ll ans = (count2 + count3) % MOD;

    cout << p << " " << ans << "\n";
  }
}
