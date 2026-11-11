#include <bits/stdc++.h>

using namespace std;

int main() {
  int n, m, q;
  cin >> n >> m >> q;

  int total = 2 * n;

  vector<pair<int, int>> friends(m);

  for (int i = 0; i < m; i++) {
    int k;
    cin >> k;

    friends[i] = {k, (k + n) % total};
  }

  auto perim = [&](int a, int b) -> int {
    int d = abs(a - b);

    return min(d, total - d);
  };

  while (q--) {
    int x, y;
    cin >> x >> y;

    int ans = perim(x, y);

    for (int i = 0; i < m; i++) {
      int u = friends[i].first;
      int v = friends[i].second;

      ans = min(ans, perim(x, u) + 1 + perim(v, y));
      ans = min(ans, perim(x, v) + 1 + perim(u, y));
    }

    cout << ans << "\n";
  }
}
