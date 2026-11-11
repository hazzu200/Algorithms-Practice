#include <bits/stdc++.h>

using namespace std;
long long countValidNumbers(string limitString) {
  long long dp[20][2][11][11][2];
  memset(dp, -1, sizeof(dp));

  auto solve = [&](auto &&self, int idx, bool isBounded, int grandParentChar,
                   int prevChar, bool hasStarted) -> long long {
    if (idx == limitString.length()) {
      return 1;
    }

    if (dp[idx][isBounded][grandParentChar][prevChar][hasStarted] != -1) {
      return dp[idx][isBounded][grandParentChar][prevChar][hasStarted];
    }

    int limit = isBounded ? (limitString[idx] - '0') : 9;
    long long totalWays = 0;

    for (int d = 0; d <= limit; d++) {
      if (d == prevChar || d == grandParentChar) {
        continue;
      }

      bool nextBounded = isBounded && (d == limit);

      if (!hasStarted && d == 0) {
        totalWays += self(self, idx + 1, nextBounded, 10, 10, false);
      } else {
        totalWays += self(self, idx + 1, nextBounded, prevChar, d, true);
      }
    }

    return dp[idx][isBounded][grandParentChar][prevChar][hasStarted] =
               totalWays;
  };

  return solve(solve, 0, true, 10, 10, false);
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  long long a, b;
  if (cin >> a >> b) {
    long long ans =
        countValidNumbers(to_string(b)) - countValidNumbers(to_string(a - 1));
    cout << ans << "\n";
  }

  return 0;
}
