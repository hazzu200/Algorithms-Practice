#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    int q;

    cin >> n >> q;
    for (int i = 1; i < n - 1; i++) {
      cout << i << " " << i + 1 << "\n";
    }
    cout << n - 1 << " " << n << "\n";

    int currentParent = n - 1;
    while (q--) {
      int target;
      cin >> target;

      if (target == currentParent) {
        cout << -1 << " " << -1 << " " << -1 << "\n";

      } else {
        cout << n << " " << currentParent << " " << target << "\n";
      }

      currentParent = target;
    }
  }
}
