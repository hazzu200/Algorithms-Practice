#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<string> s(n);
    for (int i = 0; i < n; i++)
      cin >> s[i];
    int ones = 0;
    vector<int> diag(n, 0);

    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) {
        if (s[i][j] == '1') {
          ones++;
          int label = (i - j + n) % n;
          diag[label]++;
        }
      }
    }
    int maxD = 0;
    for (int i = 0; i < n; i++) {
      maxD = max(maxD, diag[i]);
    }

    cout << (n + ones) - (2 * maxD) << "\n";
  }
}
