#include <bits/stdc++.h>

using namespace std;

int main() {
  int n, q;
  cin >> n >> q;

  vector<vector<int>> pref(n + 1, vector<int>(n + 1, 0));

  for (int i = 1; i <= n; i++) {
    string row;
    cin >> row;

    for (int j = 1; j <= n; j++) {
      int isTree = (row[j - 1] == '*') ? 1 : 0;

      pref[i][j] =
          isTree + pref[i - 1][j] + pref[i][j - 1] - pref[i - 1][j - 1];
    }
  }

  while (q--) {
    int a, b, c, d;
    cin >> a >> b >> c >> d;

    int ans = pref[c][d] - pref[a - 1][d] - pref[c][b - 1] + pref[a - 1][b - 1];

    cout << ans << "\n";
  }
}
