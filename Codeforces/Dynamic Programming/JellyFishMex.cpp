#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<int> cnt(n + 1);
    for (int i = 0; i < n; i++) {
      int x;
      cin >> x;
      if (x < n) {
        cnt[x]++;
      }
    }

    int initial = 0;
    while (initial <= n && cnt[initial] > 0) {
      initial++;
    }

    vector<int> dp(initial + 1, INT_MAX);
    dp[initial] = 0;
    for (int i = initial; i >= 0; i--) {
      for (int j = 0; j < i; j++) {
        dp[j] = min(dp[j], dp[i] + (cnt[j] - 1) * i + j);
      }
    }
    cout << dp[0] << "\n";
  }
}
