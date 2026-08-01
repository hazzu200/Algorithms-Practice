#include <bits/stdc++.h>

using namespace std;

void solve() {
  string s;
  cin >> s;
  int curr = 0;
  int maxS = 1;
  int minU = 1e9;

  for (char c : s) {
    if (c == '+') {
      curr++;
    } else if (c == '-') {
      curr--;
      maxS = min(maxS, curr);

      if (curr < minU) {
        minU = 1e9;
      }
    } else if (c == '1') {
      if (curr >= minU) {
        cout << "NO" << "\n";
        return;
      }
      maxS = max(maxS, curr);
    } else if (c == '0') {
      if (curr < 2) {
        cout << "NO" << "\n";
        return;
      }
      if (curr <= maxS) {
        cout << "NO" << "\n";
        return;
      }

      minU = min(minU, curr);
    }
  }

  cout << "YES" << "\n";
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
