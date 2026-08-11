#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int x, y;
    cin >> x >> y;
    if (x > y) {
      cout << x + y << "\n";
    } else {
      long long leftover = y % x;
      long long M = y - leftover;
      long long n = (M + y) / 2;

      cout << n << "\n";
    }
  }
}
