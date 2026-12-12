#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n, m;
  cin >> n >> m;
  int half = 1 << (n - 1);

  vector<vector<int>> grid(m, vector<int>(n));
  vector<vector<int>> freq(n, vector<int>(n + 1, 0));

  for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
      cin >> grid[i][j];
            freqj[j]]++;
    }
  }

  vector<int> ans;
  vector<uint8_t> seen(m);

  for (int i = 0; i < m; i++) {
    bool suspect = true;
    for (int j = 0; j < n; j++) {
            if (freqj[j]] != half) {
              suspect = false;
              break;
            }
    }
    if (!suspect)
      continue;

    fill(seen.begin(), seen.end(), 0);
    bool valid = true;
    for (int r = 0; r < m; r++) {
      int mask = 0;
      for (int j = 0; j < n; j++) {
        if (grid[r][j] != grid[i][j]) {
          mask |= (1 << j);
        }
      }
      if (seen[mask]) {
        valid = false;
        break;
      }
      seen[mask] = 1;
    }

    if (valid) {
      ans.push_back(i);
    }
  }

  cout << ans.size() << '\n';
  for (int i = 0; i < (int)ans.size(); i++) {
    cout << ans[i] << (i + 1 == (int)ans.size() ? "" : " ");
  }
  cout << '\n';
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  if (cin >> t) {
    while (t--)
      solve();
  }
  return 0;
}
