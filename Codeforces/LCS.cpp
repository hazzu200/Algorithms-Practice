
#include <bits/stdc++.h>
#include <cmath>
#include <csignal>
const long long mod = 1e9 + 7;
using namespace std;

int lcs(string &s, string &t) {
  int n = s.size();
  int m = t.size();

  vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

  for (int i = 0; i <= n; i++) {
    for (int j = 0; j <= m; j++) {

      if (i == 0 || j == 0) {
        dp[i][j] = 0;
      } else if (s[i - 1] == t[j - 1]) {
        dp[i][j] = 1 + dp[i - 1][j - 1];

      } else {
        dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
      }
    }
  }

  return dp[n][m];
}

int main() {
  string s, t;
  cin >> s >> t;
  cout << lcs(s, t) << "\n";
}
