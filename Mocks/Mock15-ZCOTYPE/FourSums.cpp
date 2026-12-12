#include <bits/stdc++.h>

using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  cin >> n;
  int T;
  cin >> T;
  vector<long long> a(n);
  vector<vector<int>> freq(T + 1);
  for (int i = 0; i < n; i++)
    cin >> a[i];
  ;

  for (int k = 0; k < n; k++) {
    for (int l = k + 1; l < n; l++) {
      long long sum = a[k] + a[l];

      if (sum <= T) {
        freq[sum].push_back(k);
      }
    }
  }

  long long ans = 0;
  for (int j = 0; j < n; j++) {
    for (int i = 0; i < j; i++) {
      long long p = T - a[i] - a[j];
      if (p >= 0 && p <= T)
        ans += freq[p].end() - upper_bound(freq[p].begin(), freq[p].end(), j);
    }
  }
  cout << ans << "\n";
}
