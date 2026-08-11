#include <bits/stdc++.h>
#include <pthread.h>

using namespace std;

void solve() {
  int n;
  cin >> n;

  string s;
  cin >> s;

  int countZero = 0;

  for (int i = 0; i < n; i++) {
    if (s[i] == '0') {
      countZero++;
    }
  }

  int countOne = n - countZero;

  if (countZero % 2 != 0 || s[0] == '0' | s[n - 1] == '0') {
    cout << "NO" << "\n";
    return;
  }
  cout << "YES" << "\n";
  bool turn = true;
  int oneSeen = 0;
  string a = "";
  string b = "";
  for (int i = 0; i < n; i++) {
    if (s[i] == '1') {
      if (oneSeen < countOne / 2) {
        a += '(';
        b += '(';
      } else {
        a += ')';
        b += ')';
      }
      oneSeen++;
    } else if (s[i] == '0') {
      if (turn) {
        a += '(';
        b += ')';
      } else {
        a += ')';
        b += '(';
      }

      turn = !turn;
    }
  }

  cout << a << "\n";
  cout << b << "\n";
}
int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
