#include <bits/stdc++.h>
using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n, m;
    cin >> n >> m;
    string s;
    cin >> s;

    vector<int> nextOne(n + 2, n + 1);
    vector<int> previousZero(n + 2, 0);

    int lastZero = 0;
    for (int i = 1; i <= n; i++) {
      if (s[i - 1] == '0')
        lastZero = i;
      previousZero[i] = lastZero;
    }
    int One = n + 1;
    for (int i = n; i > 0; i--) {
      if (s[i - 1] == '1')
        One = i;
      nextOne[i] = One;
    }

    set<pair<int, int>> uniquebaby;

    for (int i = 0; i < m; i++) {
      int l, r;
      cin >> l >> r;

      int rL = nextOne[l];
      int rR = previousZero[r];

      if (rL > rR) {
        uniquebaby.insert({-1, -1});
      } else {
        uniquebaby.insert({rL, rR});
      }
    }

    cout << uniquebaby.size() << "\n";
  }
}
