#include <bits/stdc++.h>

using namespace std;

#define ll long long
int main() {
  int n;
  ll k;
  cin >> n >> k;
  vector<ll> a(n);

  for (int i = 0; i < n; i++)
    cin >> a[i];

  sort(a.begin(), a.end());

  vector<ll> pref(n + 1, 0);

  for (int i = 0; i < n; i++) {
    pref[i + 1] = pref[i] + a[i];
  }
  ll maxFreq = 0;
  ll bestVal = 0;

  auto getSum = [&](int l, int r) { return pref[r] - pref[l - 1]; };

  for (int i = 0; i < n; i++) {
    int low = 1, high = i + 1;

    int bestLen = 1;

    while (low <= high) {
      int len = low + (high - low) / 2;

      int j = i - len + 1;

      ll cost = a[i] * len - getSum(j + 1, i + 1);
      if (cost <= k) {
        bestLen = len;
        low = len + 1;
      } else {
        high = len - 1;
      }
    }

    if (bestLen > maxFreq) {
      maxFreq = bestLen;
      bestVal = a[i];
    }
  }
  cout << maxFreq << " " << bestVal << "\n";
}
