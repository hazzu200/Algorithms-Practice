#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int n;
vector<int> a;
vector<vector<int>> dp;

int solve(int index, int turn) {
  if (index >= n) {
    return 0;
  }

  if (dp[index][turn] != -1) {
    return dp[index][turn];
  }

  int ans = 1e9;

  if (turn == 0) {
    int cost1 = a[index] + solve(index + 1, 1);
    ans = min(ans, cost1);

    if (index + 1 < n) {
      int cost2 = a[index] + a[index + 1] + solve(index + 2, 1);
      ans = min(ans, cost2);
    }
  } else {
    int cost1 = 0 + solve(index + 1, 0);
    ans = min(ans, cost1);

    if (index + 1 < n) {
      int cost2 = 0 + solve(index + 2, 0);
      ans = min(ans, cost2);
    }
  }

  return dp[index][turn] = ans;
}

void run_test_case() {
  cin >> n;
  a.resize(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  dp.assign(n, vector<int>(2, -1));
  cout << solve(0, 0) << "\n";
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t;
  cin >> t;
  while (t--) {
    run_test_case();
  }

  return 0;
}
