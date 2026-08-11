#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int h, w, xa, ya, xb, yb;
    cin >> h >> w >> xa >> ya >> xb >> yb;

    int gap = xb - xa;
    if (gap <= 0) {
      cout << "Draw" << "\n";
    } else {
      int aMoves = (gap + 1) / 2;
      int bMoves = (gap) / 2;

      int aRight = min(w, ya + aMoves);
      int aLeft = max(1, ya - aMoves);

      int bRight = min(w, yb + bMoves);
      int bLeft = max(1, yb - bMoves);

      if (gap % 2 == 1) {
        if (aLeft <= bLeft && aRight >= bRight) {
          cout << "Alice" << "\n";

        } else {
          cout << "Draw" << "\n";
        }
      } else {
        if (bLeft <= aLeft && bRight >= aRight) {
          cout << "Bob" << "\n";

        } else {
          cout << "Draw" << "\n";
        }
      }
    }
  }
}
