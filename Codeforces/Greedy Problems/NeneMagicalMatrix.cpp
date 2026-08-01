#include <bits/stdc++.h>

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;

    long long totalSum = 0;
    for (int i = 1; i <= n; ++i) {
      for (int j = 1; j <= n; ++j) {
        totalSum += max(i, j);
      }
    }

    vector<int> perm(n);
    for (int i = 0; i < n; ++i) {
      perm[i] = i + 1;
    }
    int m = 2 * n;
    cout << totalSum << " " << m << "\n";

    for (int i = n; i >= 1; --i) {
      cout << 1 << " " << i << " ";
      for (int j = 1; j <= n; ++j)
        cout << j << (j == n ? "" : " ");
      cout << "\n";

      cout << 2 << " " << i << " ";
      for (int j = 1; j <= n; ++j)
        cout << j << (j == n ? "" : " ");
      cout << "\n";
    }
  }
  return 0;
}
