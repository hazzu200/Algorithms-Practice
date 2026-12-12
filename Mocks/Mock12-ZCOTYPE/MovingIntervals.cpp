// Problem 1 Moving intervals
#include <bits/stdc++.h>
using namespace std;

void solve() {
  int c, n, k;
  cin >> c >> n >> k;

  vector<pair<int, int>> a(n);
  for (int i = 0; i < n; i++)
    cin >> a[i].first >> a[i].second;

  sort(a.begin(), a.end());

  int idx = -1;
  for (int i = 1; i < n; i++) {
    if (a[i].first <= a[i - 1].second) {
      idx = i;
      break;
    }
  }

  if (idx == -1) {
    cout << "Good" << "\n";
    return;
  }
  if (k == 0) {
    cout << "Bad" << "\n";
    return;
  }

  auto okay = [&](int rem) -> bool {
    vector<pair<int, int>> b;
    b.reserve(n - 1);
    for (int i = 0; i < n; i++) {
      if (i != rem)
        b.push_back({a[i].first, a[i].second});
    }

    for (int i = 1; i < (int)b.size(); i++) {
      if (b[i].first <= b[i - 1].second)
        return false;
    }

    int len = a[rem].second - a[rem].first + 1;
    int mx = max(b[0].first - 1, c - b.back().second);
    for (int i = 1; i < (int)b.size(); i++) {
      mx = max(mx, b[i].first - b[i - 1].second - 1);
    }
    return mx >= len;
  };

  if (okay(idx - 1) || okay(idx))
    cout << "Good \n";
  else
    cout << "Bad \n";
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
