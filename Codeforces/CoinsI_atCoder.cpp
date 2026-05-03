#include <bits/stdc++.h>
#include <iomanip>
const long long mod = 1e9 + 7;
using namespace std;

int main() {
  int n;
  cin >> n;
  vector<double> a(n + 1);
  for (int i = 1; i <= n; i++)
    cin >> a[i];

  vector<vector<double>> dp(n + 1, vector<double>(n + 1, 0));
  dp[0][0] = 1;

  for (int i = 1; i <= n; i++) {
    for (int j = 0; j <= i; j++) {
      if (j == 0) {
        dp[i][j] = dp[i - 1][j] * (1 - a[i]);
      } else {
        dp[i][j] = dp[i - 1][j - 1] * a[i] + dp[i - 1][j] * (1 - a[i]);
      }
    }
  }
  double total = 0;

  for (int j = 1; j <= n; j++) {
    if (j * 2 > n) {
      total += dp[n][j];
    }
  }

  cout << fixed << setprecision(9) << total << "\n";
}
