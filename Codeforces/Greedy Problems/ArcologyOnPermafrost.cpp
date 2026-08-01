

#include <iostream>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n, m, k;
    cin >> n >> m >> k;
    int repeater = max(k, n / (m + 1));
    for (int i = 0; i < n; i++) {
      cout << (i % repeater) << (i == n - 1 ? "" : " ");
    }
    cout << "\n";
  }
  return 0;
}
