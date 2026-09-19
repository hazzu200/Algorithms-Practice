#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
  int n, k, d;
  cin >> n >> k >> d;

  vector<vector<long long>> dp(n + 1, vector<long long>(2, 0));

  dp[0][0] = 1;
  dp[0][1] = 0;

  for (int i = 1; i <= n; i++) {
    for (int weight = 1; weight <= k; weight++) {
      if (i - weight >= 0) {
        if (weight >= d) {
          dp[i][1] = (dp[i][1] + dp[i - weight][0] + dp[i - weight][1]) % MOD;
        } else {
          dp[i][0] = (dp[i][0] + dp[i - weight][0]) % MOD;
          dp[i][1] = (dp[i][1] + dp[i - weight][1]) % MOD;
        }
      }
    }
  }

  cout << dp[n][1] << "\n";

  return 0;
}
