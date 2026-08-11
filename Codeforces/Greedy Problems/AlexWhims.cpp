#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n, q;
    cin >> n >> q;
    for (int i = 1; i < n; i++) {
      cout << i << " " << i + 1 << "\n";
    }

    int currPos = n - 1;
    while (q--) {
      int d;
      cin >> d;
      if (currPos == d) {
        cout << "-1 -1 -1" << "\n";
      } else {
        int u = n;
        int v1 = currPos;
        int v2 = d;
        cout << u << " " << v1 << " " << v2 << "\n";
        currPos = d;
      }
    }
  }
}
