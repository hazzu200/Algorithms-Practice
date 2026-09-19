#include <bits/stdc++.h>

using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<long long> a(n), b(n);

    for (int i = 0; i < n; i++) {
      cin >> a[i] >> b[i];
    }

    vector<long long> c(n);

    long long totalBaseCost = 0;

    for (int i = 0; i < n; i++) {
      int prev = (i == 0) ? n - 1 : i - 1;
      c[i] = max(0LL, a[i] - b[prev]);

      totalBaseCost += c[i];
    }
    long long ans = -1;
    for (int i = 0; i < n; i++) {
      long long curr = totalBaseCost - c[i] + a[i];
      if (ans == -1 || curr < ans) {
        ans = curr;
      }
    }

    cout << ans << "\n";
  }
}
