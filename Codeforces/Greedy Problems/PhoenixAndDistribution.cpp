#include <bits/stdc++.h>

using namespace std;

void solve() {
  int n, k;
  cin >> n >> k;
  string s;
  cin >> s;

  sort(s.begin(), s.end());

  if (s[0] != s[k - 1]) {
    cout << s[k - 1] << "\n";
    return;
  }
  if (s[k] == s[n - 1]) {
    cout << s[0];
    int leftOver = n - k;
    int leftOverPer = (leftOver + k - 1) / k;
    for (int i = 0; i < leftOverPer; i++) {
      cout << s[k];
    }
    cout << "\n";
  } else {
    cout << s[0];
    for (int i = k; i < n; i++) {
      cout << s[i];
    }
    cout << "\n";
  }
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
