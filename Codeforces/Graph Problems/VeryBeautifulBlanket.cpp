#include <bits/stdc++.h>

using namespace std;

void solve() {
  int n, m;
  cin >> n >> m;

  cout << n * m << "\n";

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      int cell = (i << 8) | j;
      cout << cell << (j == m - 1 ? "" : " ");
    }
    cout << "\n";
  }
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
