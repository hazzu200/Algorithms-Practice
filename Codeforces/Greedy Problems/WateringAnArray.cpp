#include <bits/stdc++.h>

using namespace std;
#define ll long long
int main() {
  int t;
  cin >> t;
  while (t--) {
    int n, k, d;
    cin >> n >> k >> d;

    vector<ll> a(n);
    for (int i = 0; i < n; i++)
      cin >> a[i];

    vector<ll> v(k);
    for (int i = 0; i < k; i++)
      cin >> v[i];

    ll maxScore = 0;
    ll limit = min(2 * n, d);

    for (ll day = 1; day <= limit; day++) {
      ll matching = 0;
      for (int j = 0; j < n; j++) {
        if (a[j] == j + 1)
          matching++;
      }

      ll remainingDays = d - day;
      ll totalScore = matching + (remainingDays / 2);

      maxScore = max(totalScore, maxScore);

      long long bi = min((long long)n, v[(day - 1) % k]);
      for (int m = 0; m < bi; m++) {
        a[m]++;
      }
    }

    cout << maxScore << "\n";
  }
}
