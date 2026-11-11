#include <bits/stdc++.h>

using namespace std;

int main() {
  int n;
  cin >> n;

  int q;
  cin >> q;
  int count = 0;
  vector<bool> lastOverTake(n + 1, true);

  while (q--) {
    int x;
    cin >> x;
    if (x > 0) {
      if (lastOverTake[abs(x)] == false) {
        count++;
        fill(lastOverTake.begin(), lastOverTake.end(), true);
      }
      lastOverTake[abs(x)] = false;
    } else {
      lastOverTake[abs(x)] = true;
    }
  }

  cout << count << "\n";
}
