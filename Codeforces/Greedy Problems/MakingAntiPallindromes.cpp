#include <bits/stdc++.h>

using namespace std;

void solve() {
  int n;
  cin >> n;
  string s;
  cin >> s;
  if (n % 2 != 0) {
    cout << -1 << "\n";
    return;
  }
  vector<int> freq(26, 0);
  for (char c : s) {
    freq[c - 'a']++;
    if (freq[c - 'a'] > n / 2) {
      cout << -1 << "\n";
      return;
    }
  }

  int k = 0;
  vector<int> badpairsfreq(26, 0);
  for (int i = 0; i < n / 2; i++) {
    if (s[i] == s[n - i - 1]) {
      k++;
      badpairsfreq[s[i] - 'a']++;
    }
  }

  int m = 0;
  for (int i = 0; i < 26; i++) {
    m = max(badpairsfreq[i], m);
  }
  cout << max((k + 1) / 2, m) << "\n";
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
