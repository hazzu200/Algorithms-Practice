#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n, k;
    cin >> n >> k;

    vector<char> s(n);
    for (int i = 0; i < n; i++)
      cin >> s[i];

    vector<array<long long, 3>> pref(n, {0, 0, 0});
    vector<array<long long, 3>> suff(n + 1, {0, 0, 0});
    for (int i = 0; i < n; i++) {
      if (i > 0)
        pref[i] = pref[i - 1];
      if (s[i] == 'X')
        pref[i][i % 3]++;
    }

    for (int i = n - 1; i >= 0; i--) {
      suff[i] = suff[i + 1];
      if (s[i] == 'Z')
        suff[i][(i + 1) % 3]++;
    }

    long long curr = 0;
    for (int i = 0; i < k; i++) {

      if (s[i] == 'X')
        curr += suff[i][i % 3];
    }
    long long ans = curr;

    for (int l = 0; l + k < n; l++) {
      int r = l + k;
      if (s[l] == 'Z')
        curr -= pref[l][(l + 1) % 3];
      if (s[r] == 'X')
        curr += suff[r][r % 3];
      ans = min(ans, curr);
    }

    cout << ans << "\n";
  }
}
