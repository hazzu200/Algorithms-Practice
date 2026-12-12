#include <bits/stdc++.h>
using namespace std;

int main() {
  int r, c;
  cin >> r >> c;

  vector<string> grid(r);
  for (int i = 0; i < r; i++)
    cin >> grid[i];
  vector<vector<pair<int, int>>> diag(r + c - 1);
  for (int i = 0; i < r; i++) {
    for (int j = 0; j < c; j++) {
      diag[i + j].push_back({i, j});
    }
  }

  auto canH = [&](int x, int y) {
    return y > 0 && y + 1 < c && grid[x][y - 1] == 'R' && grid[x][y] == 'G' &&
           grid[x][y + 1] == 'W';
  };

  auto canV = [&](int x, int y) {
    return x > 0 && x + 1 < r && grid[x - 1][y] == 'R' && grid[x][y] == 'G' &&
           grid[x + 1][y] == 'W';
  };
  int d = 0;
  int memo[3005][3];
  auto solve = [&](auto &self, int idx, int prev) -> int {
    if (idx == (int)diag[d].size())
      return 0;
    int &res = memo[idx][prev];

    if (res != -1)
      return res;

    auto [x, y] = diag[d][idx];

    res = self(self, idx + 1, 0);

    if (prev != 2 && canH(x, y))
      res = max(res, 1 + self(self, idx + 1, 1));
    if (prev != 1 && canV(x, y))
      res = max(res, 1 + self(self, idx + 1, 2));
    return res;
  };

  int ans = 0;

  for (int i = 0; i < r + c - 1; i++) {
    memset(memo, -1, sizeof(memo));
    ans += solve(solve, i, 0);
  }
  cout << ans << "\n";
}
