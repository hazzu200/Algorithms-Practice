#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    int maxSum = 0;
    for (int i = 1; i <= n; i++) {
      int count = (2 * i) - 1;
      maxSum += i * count;
    }

    cout << maxSum << " " << 2 * n << "\n";

    for (int i = 1; i <= n; i++) {
      cout << "1" << " ";
      cout << i << " ";
      for (int j = n; j >= 1; j--) {
        cout << j << ((j == 1) ? "" : " ");
      }
      cout << "\n";
      cout << "2" << " ";
      cout << i << " ";
      for (int j = n; j >= 1; j--) {
        cout << j << ((j == 1) ? "" : " ");
      }
      cout << "\n";
    }
  }
}
