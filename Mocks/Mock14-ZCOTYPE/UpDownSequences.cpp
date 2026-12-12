#include <bits/stdc++.h>
using namespace std;
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t;
  cin >> t;
  const int MAXN = 1000005;
  int memo[MAXN][2][2];

  while (t--) {
    int n;
    cin >> n;

    vector<int> a(n);
    memset(memo, -1, sizeof(memo));

    for (int i = 0; i < n; i++)
      cin >> a[i];
    auto solve = [&](auto &self, int i, int whatToDo, int used) -> int {
      int &ans = memo[i][whatToDo][used];
      if (ans != -1)
        return memo[i][whatToDo][used];

      ans = used ? 0 : 1;
      if (i + 1 < n) {
        bool ok = (whatToDo == 1) ? a[i] >= a[i + 1] : a[i] <= a[i + 1];
        if (ok) {
          ans = max(ans, 1 + self(self, i + 1, !whatToDo, used));
        } else if (!used) {
          ans = max(ans, 2 + self(self, i + 1, whatToDo, ans));
        }
      }
      return ans;
    };
    int realAns = 0;
    for (int i = 0; i < n; i++) {
      realAns = max(realAns, 1 + solve(solve, i, 0, 0));
    }

    cout << realAns << "\n";
  }
}
