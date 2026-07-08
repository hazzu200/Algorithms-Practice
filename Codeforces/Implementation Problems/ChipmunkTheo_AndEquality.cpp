#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int T;
  cin >> T;

  while (T--) {
    int n;
    cin >> n;

    vector<int> a(n);
    for (int &x : a)
      cin >> x;

    unordered_map<int, int> cnt;
    unordered_map<int, long long> cost;

    for (int start : a) {
      unordered_set<int> vis;

      int x = start;
      long long dist = 0;

      while (!vis.count(x)) {
        vis.insert(x);

        cnt[x]++;
        cost[x] += dist;

        if (x & 1)
          x++;
        else
          x /= 2;

        dist++;
      }
    }

    long long ans = LLONG_MAX;

    for (auto &[val, c] : cnt) {
      if (c == n) {
        ans = min(ans, cost[val]);
      }
    }

    cout << ans << '\n';
  }

  return 0;
}
