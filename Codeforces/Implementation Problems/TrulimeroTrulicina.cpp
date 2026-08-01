#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n, m, k;
    cin >> n >> m >> k;

    for (int i = 0; i < n; i++) {
      for (int j = 0; j < m; j++) {
        int val = 0;
        if (m % k != 0) {
          int pos = (i * m) + j;
          val = (pos % k) + 1;

        } else {
          int pos = j + i;
          val = (pos % k) + 1;
        }
        cout << val << (j == m - 1 ? "" : " ");
      }
      cout << "\n";
    }
  }
}
