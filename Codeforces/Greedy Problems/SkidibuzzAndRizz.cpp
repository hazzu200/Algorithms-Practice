#include <bits/stdc++.h>

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t;
  cin >> t;
  while (t--) {
    int n, m, k;
    cin >> n >> m >> k;

    if (abs(n - m) > k || max(n, m) < k) {
      cout << -1 << "\n";
      continue;
    }
    string s = "";
    if (n >= m) {
      s += string(k, '0');
      n -= k;

      while (n > 0 || m > 0) {
        if (m > 0) {
          s += '1';
          m--;
        }
        if (n > 0) {
          s += '0';
          n--;
        }
      }

    } else {
      s += string(k, '1');
      m -= k;
      while (n > 0 || m > 0) {
        if (n > 0) {
          s += '0';
          n--;
        }
        if (m > 0) {
          s += '1';
          m--;
        }
      }
    }

    cout << s << "\n";
  }
}
