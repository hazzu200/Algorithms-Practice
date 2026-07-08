#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    int lastMisplaced = -1;
    int firstMisplaced = -1;
    int misPlacedCount = 0;
    int segmentLength = 0;

    for (int i = 0; i < n; i++) {
      int x;
      cin >> x;
      if (x != i + 1) {
        if (firstMisplaced == -1) {
          firstMisplaced = i;
        }
        lastMisplaced = i;
        misPlacedCount++;
      }
    }

    if (misPlacedCount == 0) {
      cout << 0 << "\n";
      continue;
    }
    segmentLength = lastMisplaced - firstMisplaced + 1;
    if (misPlacedCount == segmentLength) {
      cout << 1 << "\n";
    } else {
      cout << 2 << "\n";
    }
  }
}
