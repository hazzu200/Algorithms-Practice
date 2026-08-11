#include <bits/stdc++.h>

using namespace std;

#define ll long long
const int MOD = 998244353;
const int MAX = 300005;
ll fact[MAX];

ll power(ll base, ll exp) {
  ll res = 1;
  base %= MOD;
  while (exp > 0) {
    if (exp & 1) {
      res = (res * base) % MOD;
    }
    base = (base * base) % MOD;
    exp >>= 1;
  }

  return res;
}

ll modInv(ll n) { return power(n, MOD - 2); }

ll nCr(int n, int r) {
  if (r < 0 || r > n)
    return 0;

  ll num = fact[n];
  ll den = fact[r] * fact[n - r] % MOD;

  return (num * modInv(den)) % MOD;
}
int main() {

  ll localWays = 1;
  fact[0] = 1;
  for (int i = 1; i < MAX; i++) {
    fact[i] = (fact[i - 1] * i) % MOD;
  }
  ll n;
  cin >> n;

  for (int i = 0; i < n / 3; i++) {
    ll w1, w2, w3;
    cin >> w1 >> w2 >> w3;

    ll minW = min({w1, w2, w3});

    ll countMin = 0;
    if (w1 == minW)
      countMin++;
    if (w2 == minW)
      countMin++;
    if (w3 == minW)
      countMin++;

    localWays = (localWays * countMin) % MOD;
  }
  int T = n / 3;
  int K = T / 2;

  ll globalWays = nCr(T, K);
  ll finalAnswer = localWays * globalWays % MOD;

  cout << finalAnswer << "\n";
}
