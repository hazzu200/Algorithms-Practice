#include <bits/stdc++.h>
using namespace std;
void solve() {
  int n;
  cin >> n;
  vector<int> a(n);

  for (int i = 0; i < n; i++)
    cin >> a[i];

  vector<vector<int>> portals(n);

  for (int i = 0; i < n; i++) {
    if (i + a[i] + 1 <= n) {
      portals[i].push_back(i + a[i] + 1);
    }
    if (i - a[i] >= 0) {
      portals[i - a[i]].push_back(i + 1);
    }
  }

  vector<int> memo(n + 1, -1);

  auto dp = [&](auto self, int i) -> bool {
    if (i == n)
      return true;
    if (memo[i] != -1)
      return memo[i];

    for (int &next : portals[i]) {
      if (self(self, next)) {
        return memo[i] = 1;
      }
    }

    return memo[i] = 0;
  };
  if (dp(dp, 0)) {
    cout << "YES" << "\n";
  } else {
    cout << "NO" << "\n";
  }
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
