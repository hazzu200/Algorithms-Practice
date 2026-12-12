#include <bits/stdc++.h>

using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  long long n, m;
  cin >> n >> m;

  int w, b;
  cin >> w >> b;

  vector<vector<pair<int, char>>> rows(n + 1);
  auto nSum = [&](long long x) -> long long {
    if (x <= 0)
      return 0;
    return x * (x + 1) / 2;
  };
  auto sumDist = [&](long long L, long long R, long long stopage) -> long long {
    if (L > R)
      return 0;
    int a = stopage - L + 1;
    int b = stopage - R + 1;

    return nSum(a) - nSum(b - 1);
  };
  for (int i = 0; i < w; i++) {
    int r, c;
    cin >> r >> c;
    rows[r].push_back({c, 'W'});
  }
  for (int i = 0; i < b; i++) {
    int r, c;
    cin >> r >> c;
    rows[r].push_back({c, 'B'});
  }
  long long ans = 0;
  int activeRows = 0;
  for (int r = 1; r <= n; r++) {
    if (rows[r].empty())
      continue;
    activeRows++;
    sort(rows[r].begin(), rows[r].end());

    long long R = m;
    long long stopage = m;
    int WCount = 0;
    long long lastW = 0;

    for (int i = (int)rows[r].size() - 1; i >= 0; i--) {
      long long pos = rows[r][i].first;
      char type = rows[r][i].second;

      long long L = pos + 1;
      ans += sumDist(L, R, stopage);
      if (type == 'B') {
        stopage = pos;
        WCount = 0;
        lastW = 0;
      } else {
        WCount++;
        if (WCount == 2) {
          stopage = min(stopage, lastW);
          WCount = 1;
        }
        lastW = pos;
      }
      R = pos - 1;
    }
    ans += sumDist(1, R, stopage);
  }
  ans += (n - activeRows) * nSum(m);
  cout << ans << "\n";
}
