#include <bits/stdc++.h>

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int h, w, n;
  long long x;
  cin >> h >> w >> x >> n;

  vector<vector<long long>> grid(h + 1, vector<long long>(w + 1, 0));

  int minR = h + 1;
  int maxR = 0;
  int minC = w + 1;
  int maxC = 0;
  bool hasMud = false;

  for (int k = 0; k < n; k++) {
    int u, d, l, r;
    long long c;
    cin >> u >> d >> l >> r >> c;

    for (int i = u; i <= d; i++) {
      for (int j = l; j <= r; j++) {
        grid[i][j] += c;

        if (grid[i][j] >= x) {
          hasMud = true;

          minR = min(minR, i);
          maxR = max(maxR, i);
          minC = min(minC, j);
          maxC = max(maxC, j);
        }
      }
    }

    if (!hasMud) {
      cout << 0 << "\n";
    } else {
      long long area = 1LL * (maxR - minR + 1) * (maxC - minC + 1);
      cout << area << "\n";
    }
  }
}
