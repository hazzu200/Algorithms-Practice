#include <bits/stdc++.h>
#include <iomanip>
const long long mod = 1e9 + 7;
using namespace std;
#define ll long long
int main() {
  int n, m;
  cin >> n >> m;
  vector<int> a(n);
  for (int i = 0; i < n; i++)
    cin >> a[i];

  vector<vector<ll>> dp(n, vector<ll>(m + 1, 0));

  for (int i = 0; i < n; i++) {
    if (i == 0) {
      if (a[i] == 0) {
        for (int j = 1; j <= m; j++) {
          dp[i][j] = 1;
        }
      } else {
        dp[i][a[i]] = 1;
      }
    } else {
      if (a[i] == 0) {
        for (int j = 1; j <= m; j++) {
          dp[i][j] = (dp[i - 1][j - 1] + dp[i - 1][j] + dp[i - 1][j + 1]) % mod;
        }
      } else {
        dp[i][a[i]] =
            (dp[i - 1][a[i] - 1] + dp[i - 1][a[i] + 1] + dp[i - 1][a[i]]) % mod;
      }
    }
  }
  ll ans = 0;

  for (int i = 1; i <= m; i++) {
    ans = (ans + dp[n - 1][i]) % mod;
  }
  cout << ans << "\n";
}
