#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m;
  if (!(cin >> n >> m))
    return 0;

  vector<vector<int>> pref(n + 1, vector<int>(m + 1, 0));
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      int x;
      cin >> x;
      pref[i][j] =
          (x == 0) + pref[i - 1][j] + pref[i][j - 1] - pref[i - 1][j - 1];
    }
  }

  int q;
  cin >> q;
  while (q--) {
    int r1, c1, r2, c2;
    cin >> r1 >> c1 >> r2 >> c2;
    int zeros = pref[r2][c2] - pref[r1 - 1][c2] - pref[r2][c1 - 1] +
                pref[r1 - 1][c1 - 1];
    cout << (zeros == 0 ? 1 : 0) << '\n';
  }

  return 0;
}
