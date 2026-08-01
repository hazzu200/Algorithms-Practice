#include <bits/stdc++.h>

using namespace std;

int main() {
  int n, k, q;
  cin >> n >> k >> q;

  vector<vector<int>> b(k + 1, vector<int>(n + 1, 0));
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= k; j++) {
      int val;
      cin >> val;
      b[j][i] = b[j][i - 1] | val;
    }
  }

  while (q--) {
    int m;
    cin >> m;

    int low = 1, high = n;

    for (int i = 0; i < m; i++) {
      int r, c;
      char o;
      cin >> r >> o >> c;
      if (o == '>') {
        auto it = upper_bound(b[r].begin() + 1, b[r].end(), c);
        int firstValid = distance(b[r].begin(), it);
        low = max(low, firstValid);
      } else {
        auto it = lower_bound(b[r].begin() + 1, b[r].end(), c);
        int lastValid = distance(b[r].begin(), it) - 1;
        high = min(high, lastValid);
      }
    }
    if (low <= high) {
      cout << low << "\n";
    } else {
      cout << -1 << "\n";
    }
  }
}
