#include <bits/stdc++.h>
using namespace std;

bool check(int k, int n, const vector<int> &queries,
           const vector<pair<int, int>> &segments) {
  vector<int> a(n + 1, 0);
  for (int i = 0; i < k; i++) {
    a[queries[i]] = 1;
  }

  vector<int> pref(n + 1, 0);
  for (int i = 1; i <= n; i++) {
    pref[i] = pref[i - 1] + a[i];
  }

  for (const auto &seg : segments) {
    int l = seg.first;
    int r = seg.second;
    int len = r - l + 1;

    int ones = pref[r] - pref[l - 1];

    if (ones > len / 2) {
      return true;
    }
  }

  return false;
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n, m;
    cin >> n >> m;

    vector<pair<int, int>> segments(m);
    for (int i = 0; i < m; i++) {
      cin >> segments[i].first >> segments[i].second;
    }

    int q;
    cin >> q;
    vector<int> queries(q);
    for (int i = 0; i < q; i++) {
      cin >> queries[i];
    }

    int low = 1;
    int high = q;
    int ans = -1;

    while (low <= high) {
      int mid = low + (high - low) / 2;
      if (check(mid, n, queries, segments)) {
        ans = mid;
        high = mid - 1;
      } else {
        low = mid + 1;
      }
    }
    cout << ans << "\n";
  }
}
