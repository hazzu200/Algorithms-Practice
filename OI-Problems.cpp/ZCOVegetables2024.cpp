#include <bits/stdc++.h>

using namespace std;
int main() {
  int n, q;
  cin >> n >> q;
  long long baseSum = 0;
  vector<int> a(n + 1, 0);
  vector<int> b(n + 1, 0);
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  for (int i = 1; i <= n; i++)
    cin >> b[i];

  vector<pair<long long, long long>> towns(n + 1);

  for (int i = 1; i <= n; i++) {
    long long v = max(a[i], b[i]);
    long long moves = min(a[i], b[i]);
    towns[i] = {v, moves};
    baseSum += v * moves;
  }

  sort(towns.begin() + 1, towns.end(),
       [&](const pair<long long, long long> &a,
           const pair<long long, long long> &b) { return a.first > b.first; });
  vector<long long> prefC(n + 1, 0);

  vector<long long> prefW(n + 1, 0);

  for (int i = 1; i <= n; i++) {
    prefC[i] = prefC[i - 1] + towns[i].second;
    prefW[i] = prefW[i - 1] + (1LL * towns[i].first * towns[i].second);
  }
  while (q--) {
    long long x;
    cin >> x;

    if (x >= prefC[n]) {
      cout << 0 << "\n";
      continue;
    }

    int idx = lower_bound(prefC.begin(), prefC.end(), x) - prefC.begin();

    long long remMoves = x - prefC[idx - 1];
    long long ans = baseSum - prefW[idx - 1] - towns[idx].first * remMoves;

    cout << ans << "\n";
  }
}
