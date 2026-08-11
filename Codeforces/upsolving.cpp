#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    cout << 1 << " " << 1 << "\n";
    cout << 1 << " " << 2 << "\n";

    for (int i = 3; i <= n; i++) {
      cout << i << " " << i << "\n";
    }

    cout << "\n";
  }
}
