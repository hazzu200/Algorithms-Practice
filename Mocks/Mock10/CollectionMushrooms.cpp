#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int r, c, d, k;
  if (!(cin >> r >> c >> d >> k))
    return 0;

  vector<string> grid(r);
  for (int i = 0; i < r; i++) {
    cin >> grid[i];
  }

  vector<vector<int>> diff(r + 1, vector<int>(c + 1, 0));

  for (int i = 0; i < r; i++) {
    for (int j = 0; j < c; j++) {
      if (grid[i][j] == 'S') {
        int r1 = max(0, i - d);
        int c1 = max(0, j - d);
        int r2 = min(r - 1, i + d);
        int c2 = min(c - 1, j + d);

        diff[r1][c1]++;
        diff[r1][c2 + 1]--;
        diff[r2 + 1][c1]--;
        diff[r2 + 1][c2 + 1]++;
      }
    }
  }

  for (int i = 0; i < r; i++) {
    for (int j = 1; j < c; j++) {
      diff[i][j] += diff[i][j - 1];
    }
  }

  for (int j = 0; j < c; j++) {
    for (int i = 1; i < r; i++) {
      diff[i][j] += diff[i - 1][j];
    }
  }

  int ans = 0;
  for (int i = 0; i < r; i++) {
    for (int j = 0; j < c; j++) {
      if (grid[i][j] == 'M' && diff[i][j] >= k) {
        ans++;
      }
    }
  }

  cout << ans << "\n";
  return 0;
}
