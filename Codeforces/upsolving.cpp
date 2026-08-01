#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
      cin >> a[i];

    vector<int> dp(n, -1);
    auto solve = [&](auto self, int i) -> int {
      if (i == n) {
        return 0;
      } else if (i > n) {
        return INT_MAX;
      }

      if (dp[i] != -1) {
        return dp[i];
      }

      int keep = self(self, i + a[i] + 1);
      int remove = 1 + self(self, i + 1);
      return dp[i] = min(keep, remove);
    };

    cout << solve(solve, 0) << "\n";
  }
}
