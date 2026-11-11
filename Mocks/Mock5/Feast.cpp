#include <bits/stdc++.h>

using namespace std;
const long long INF = 1e18;
int main() {
  int n, k;
  cin >> n >> k;

  vector<long long> a(n);

  for (int i = 0; i < n; i++)
    cin >> a[i];

  vector<vector<vector<long long>>> memo(
      n + 1, vector<vector<long long>>(k + 1, vector<long long>(2, -INF)));

  auto solve = [&](auto self, int i, int usedK, bool isOpen) -> long long {
    if (i == n)
      return 0;

    if (memo[i][usedK][isOpen] != -INF)
      return memo[i][usedK][isOpen];
    long long res = -INF;

    if (isOpen == 0) {
      res = max(res, self(self, i + 1, usedK, 0));
      if (usedK < k)
        res = max(res, a[i] + self(self, i + 1, usedK + 1, 1));
    } else {
      res = max(res, a[i] + self(self, i + 1, usedK, 1));
      res = max(res, self(self, i, usedK, 0));
    }
    return memo[i][usedK][isOpen] = res;
  };

  cout << solve(solve, 0, 0, 0) << "\n";
}
