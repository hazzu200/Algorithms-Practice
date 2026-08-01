#include <bits/stdc++.h>

using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 300005;

long long dp[MAXN];

void precompute() {
  dp[0] = 1;
  dp[1] = 1;

  for (int i = 2; i < MAXN; i++) {
    long long t = (2LL * (i - 1) * dp[i - 2]) % MOD;
    dp[i] = (dp[i - 1] + t) % MOD;
  }
}

void solve() {
  int n, k;
  cin >> n >> k;
  int rem = n;
  for (int i = 0; i < k; i++) {
    int r, c;
    cin >> r >> c;
    if (r == c) {
      rem--;

    } else {
      rem -= 2;
    }
  }

  rem = max(0, rem);
  cout << dp[rem] << "\n";
}

int main() {

  precompute();
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
