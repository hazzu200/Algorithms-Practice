#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n, k;
  cin >> n >> k;
  string s, t;
  cin >> s >> t;

  vector<int> cnt(26, 0);
  bool ok = true;

  for (int i = 0; i < n; i++) {
    bool L = (i >= k);
    bool R = (i + k < n);

    if (L || R) {
      cnt[s[i] - 'a']++;
      cnt[t[i] - 'a']--;
    } else {
      if (s[i] != t[i]) {
        ok = false;
      }
    }
  }

  for (int i = 0; i < 26; i++) {
    if (cnt[i] != 0) {
      ok = false;
    }
  }

  if (ok) {
    cout << "YES\n";
  } else {
    cout << "NO\n";
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
