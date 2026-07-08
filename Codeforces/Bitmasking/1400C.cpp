#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    string s;
    cin >> s;
    int x;
    cin >> x;

    int n = s.size();
    string w(n, '1');

    for (int i = 0; i < n; i++) {
      if (s[i] == '0') {
        if (i + x < n)
          w[i + x] = '0';
        if (i - x >= 0)
          w[i - x] = '0';
      }
    }
    bool possible = true;
    for (int i = 0; i < n; i++) {
      bool foundAOne = false;
      if (s[i] == '1') {
        if (i + x < n && w[i + x] != '0')
          foundAOne = true;
        if (i - x >= 0 && w[i - x] != '0')
          foundAOne = true;
        if (!foundAOne) {
          possible = false;
          break;
        }
      }
    }

    if (possible) {
      cout << w << "\n";
    } else {
      cout << -1 << "\n";
    }
  }
}
