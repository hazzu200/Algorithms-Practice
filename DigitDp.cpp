#include <cstring>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

long long countValidNumbers(string limitString, int targetSum) {
  long long dp[20][2][200];
  memset(dp, -1, sizeof(dp));

  auto solve = [&](auto &&self, int idx, bool isBounded,
                   int currentSum) -> long long {
    if (currentSum > targetSum) {
      return 0;
    }

    if (idx == limitString.length()) {
      return currentSum == targetSum ? 1 : 0;
    }

    if (dp[idx][isBounded][currentSum] != -1) {
      return dp[idx][isBounded][currentSum];
    }

    int limit = isBounded ? (limitString[idx] - '0') : 9;
    long long totalWays = 0;

    for (int d = 0; d <= limit; d++) {
      bool nextBounded = isBounded && (d == limit);
      totalWays += self(self, idx + 1, nextBounded, currentSum + d);
    }

    return dp[idx][isBounded][currentSum] = totalWays;
  };

  return solve(solve, 0, true, 0);
}
