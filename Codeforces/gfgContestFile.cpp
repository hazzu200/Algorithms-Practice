#include <bits/stdc++.h>

const int MOD = 1000000007;
const int MAXN = 100001;

using namespace std;

int main() {
  int t, k;
  cin >> t >> k;
  vector<long long> dp(MAXN + 1, 0);
  vector<long long> pref(MAXN + 1, 0);

  dp[0] = 1;
  for (int i = 1; i <= MAXN; i++) {
    dp[i] = dp[i - 1];
    if (i >= k) {
      dp[i] = (dp[i] + dp[i - k]) % MOD;
    }
  }
  pref[0] = dp[0];

  for (int i = 1; i <= MAXN; i++) {
    pref[i] = (pref[i - 1] + dp[i]) % MOD;
  }

  while (t--) {
    int a, b;
    cin >> a >> b;
    long long ans = pref[b];
    if (a > 1) {
      ans = (ans - pref[a - 1] + MOD) % MOD;
    }

    cout << ans << "\n";
  }
}
