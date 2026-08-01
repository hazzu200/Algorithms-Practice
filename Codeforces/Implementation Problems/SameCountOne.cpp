#include <bits/stdc++.h>

using namespace std;
void solve() {
  int n, m;
  cin >> n >> m;

  vector<vector<int>> a(n, vector<int>(m));
  vector<int> count(n, 0);
  int total = 0;

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      cin >> a[i][j];
      total += a[i][j];
      count[i] += a[i][j];
    }
  }

  if (total % n != 0) {
    cout << -1 << "\n";
    return;
  }

  int target = total / n;
  vector<vector<int>> ans;
  for (int j = 0; j < m; j++) {
    vector<int> give;
    vector<int> take;

    for (int i = 0; i < n; i++) {
      if (count[i] > target && a[i][j] == 1) {
        give.push_back(i);
      } else if (count[i] < target && a[i][j] == 0) {
        take.push_back(i);
      }
    }

    int swaps = min(give.size(), take.size());
    for (int k = 0; k < swaps; k++) {
      int x = give[k];
      int y = take[k];

      ans.push_back({x + 1, y + 1, j + 1});
      a[x][j] = 0;
      a[y][j] = 1;
      count[x]--;
      count[y]++;
    }
  }

  cout << ans.size() << "\n";
  for (const auto &op : ans) {
    cout << op[0] << " " << op[1] << " " << op[2] << "\n";
  }
}
int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
