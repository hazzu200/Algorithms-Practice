#include <bits/stdc++.h>
using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t;
  cin >> t;
  while (t--) {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    vector<bool> present(n + 1, false);

    for (int i = 0; i < n; i++) {
      cin >> a[i];
      if (a[i] >= 1 && a[i] <= n) {
        present[a[i]] = true;
      }
    }

    bool isperm = true;
    for (int i = 1; i <= n; i++) {
      if (!present[i]) {
        isperm = false;
        break;
      }
    }

    int x = 0;
    int y = 0;
    int z = 0;

    if (isperm) {
      x = a[0];
      y = a[1];
      z = a[2];
    } else {
      x = 1;
      while (true) {
        bool found = false;
        for (int val : a) {
          if (val == x) {
            found = true;
            break;
          }
        }
        if (!found)
          break;
        x++;
      }

      z = a[n - 1];
      y = 1;
      while (y == x || y == z) {
        y++;
      }
    }

    int pattern[3] = {x, y, z};
    for (int i = 0; i < k; i++) {
      cout << pattern[i % 3] << (i == k - 1 ? "" : " ");
    }
    cout << "\n";
  }
  return 0;
}
