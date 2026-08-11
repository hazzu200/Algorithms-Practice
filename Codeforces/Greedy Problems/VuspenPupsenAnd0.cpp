#include <bits/stdc++.h>

using namespace std;

void solve() {
  int n;
  cin >> n;
  vector<int> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  if (n % 2 == 0) {
    for (int i = 0; i < n; i += 2) {
      int x = a[i];
      int y = a[i + 1];
      cout << -y << " " << x << " ";
    }
    cout << "\n";
  } else {
    int x = a[0];
    int y = a[1];
    int z = a[2];

    if (x + y != 0) {
      cout << -z << " " << -z << " " << x + y << " ";
    } else if (y + z != 0) {
      cout << y + z << " " << -x << " " << -x << " ";
    } else {
      cout << -y << " " << x + z << " " << -y << " ";
    }
    for (int i = 3; i < n; i += 2) {
      int x1 = a[i];
      int y1 = a[i + 1];
      cout << -y1 << " " << x1 << " ";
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
