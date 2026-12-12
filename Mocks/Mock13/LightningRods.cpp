#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;
  vector<pair<long long, long long>> p(n);
  for (int i = 0; i < n; i++) {
    cin >> p[i].first >> p[i].second;
  }

  sort(p.begin(), p.end());
  p.erase(unique(p.begin(), p.end()), p.end());

  int m = p.size();
  vector<long long> a(m), b(m);
  for (int i = 0; i < m; i++) {
    a[i] = p[i].first + p[i].second;
    b[i] = p[i].first - p[i].second;
  }

  vector<bool> cov(m, false);

  long long mx = -4e18;
  for (int i = 0; i < m; i++) {
    if (mx >= a[i])
      cov[i] = true;
    else
      mx = a[i];
  }

  long long mn = 4e18;
  for (int i = m - 1; i >= 0; i--) {
    if (mn <= b[i])
      cov[i] = true;
    else
      mn = b[i];
  }

  int ans = 0;
  for (int i = 0; i < m; i++) {
    if (!cov[i])
      ans++;
  }

  cout << ans << '\n';
  return 0;
}
