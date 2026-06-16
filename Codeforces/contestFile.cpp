#include <bits/stdc++.h>
using namespace std;
struct Op {
  int r1, c1, r2, c2, r3, c3;
};

void solve() {
  int n, m;
  cin >> n >> m;
  vector<string> grid(n);
  for (int i = 0; i < n; i++)
    cin >> grid[i];
  vector<Op> ans;
  auto flip = [&](int r1, int c1, int r2, int c2, int r3, int c3) {
    ans.push_back({r1 + 1, c1 + 1, r2 + 1, c2 + 1, r3 + 1, c3 + 1});
    grid[r1][c1] = (grid[r1][c1] == '0' ? '1' : '0');
    grid[r2][c2] = (grid[r2][c2] == '0' ? '1' : '0');
    grid[r3][c3] = (grid[r3][c3] == '0' ? '1' : '0');
  };
  for (int i = 0; i < n - 2; i++) {
    for (int j = 0; j < m; j++) {
      if (grid[i][j] == '1') {
        int nextJ = (j == m - 1) ? j - 1 : j + 1;

        flip(i, j, i + 1, j, i + 1, nextJ);
      }
    }
  }

  for (int j = 0; j < m - 2; j++) {
    if (grid[n - 2][j] == '1' && grid[n - 1][j] == '1') {
      flip(n - 2, j, n - 1, j, n - 2, j + 1);
    } else if (grid[n - 2][j] == '1') {
      flip(n - 2, j, n - 2, j + 1, n - 1, j + 1);
    } else if (grid[n - 1][j] == '1') {
      flip(n - 1, j, n - 2, j + 1, n - 1, j + 1);
    }
  }

  while (true) {
    vector<pair<int, int>> zeros, ones;
    for (int r = n - 2; r < n; r++) {
      for (int c = m - 2; c < m; c++) {
        if (grid[r][c] == '1')
          ones.push_back({r, c});
        else
          zeros.push_back({r, c});
      }
    }
    if (ones.empty())
      break;
    if (ones.size() == 3) {
      flip(ones[0].first, ones[0].second, ones[1].first, ones[1].second,
           ones[2].first, ones[2].second);
    } else if (ones.size() == 1 || ones.size() == 2) {
      flip(ones[0].first, ones[0].second, zeros[0].first, zeros[0].second,
           zeros[1].first, zeros[1].second);
    } else if (ones.size() == 4) {
      flip(ones[0].first, ones[0].second, ones[1].first, ones[1].second,
           ones[2].first, ones[2].second);
    }
  }
  cout << ans.size() << "\n";
  for (const auto &op : ans) {
    cout << op.r1 << " " << op.c1 << " " << op.r2 << " " << op.c2 << " "
         << op.r3 << " " << op.c3 << "\n"; // Fixed!
  }
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
