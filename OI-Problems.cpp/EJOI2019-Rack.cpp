#include <bits/stdc++.h>

using namespace std;
const int MOD = 1000000007;
int main() {
  long long n, k;
  cin >> n >> k;

  long long c = k;
  long long ans = 1;

  auto power = [&](long long base, long long exp) {
    long long res = 1;
    base %= MOD;
    while (exp > 0) {
      if (exp & 1) {
        res = (res * base) % MOD;
      }
      base = (base * base) % MOD;
      exp /= 2;
    }

    return res;
  };

  for (int i = 0; i < n; i++) {
    if (c == 1)
      break;

    if (c & 1) {
      c = (c + 1) >> 1;
    } else {
      ans = (ans + power(2, n - i - 1)) % MOD;
      c /= 2;
    }
  }

  cout << ans << "\n";
}
