#include <bits/stdc++.h>

using namespace std;
// hell no
long long dp[2024][2024];
long long ans[1000005];

void precompute() {
  long long currCan = 1;

  for (int i = 1; i <= 2023; i++) {
    for (int j = 1; j <= i; j++) {
      long long current = currCan * currCan;
      dp[i][j] = current + dp[i - 1][j - 1] + dp[i - 1][j] -
                 (i >= 2 && j >= 1 ? dp[i - 2][j - 1] : 0);
      if (currCan <= 1000000) {
        ans[currCan] = dp[i][j];
      }

      currCan++;
    }
  }
}

int main() {
  precompute();

  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    cout << ans[n] << "\n";
  }
}
