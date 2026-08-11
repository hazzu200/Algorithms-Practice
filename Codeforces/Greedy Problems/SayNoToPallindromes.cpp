#include <bits/stdc++.h>
using namespace std;
string p[6] = {"abc", "acb", "bac", "bca", "cab", "cba"};
int main() {
  int n;
  cin >> n;
  int m;
  cin >> m;
  string s;
  cin >> s;

  vector<vector<int>> dp(6, vector<int>(n + 1, 0));

  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < n; j++) {
      int cost = (s[j] == p[i][j % 3]) ? 0 : 1;
      dp[j][i + 1] = dp[j][i] + cost;
    }
  }

  while (m--) {
    int l, r;
    cin >> l >> r;
    int minC = n;

    for (int i = 0; i < 6; i++) {
      int currCost = dp[i][r] - dp[i][l - 1];
      minC = min(currCost, minC);
    }

    cout << minC << "\n";
  }
}
