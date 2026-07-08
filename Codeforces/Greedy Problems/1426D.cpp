#include <bits/stdc++.h>

using namespace std;
#define ll long long
int main() {
  int n;
  cin >> n;
  vector<ll> pref(n + 1, 0);
  set<ll> seen;
  seen.insert(0);
  int ans = 0;
  for (int i = 1; i <= n; i++) {
    ll x;
    cin >> x;
    pref[i] = pref[i - 1] + x;
    if (seen.find(pref[i]) != seen.end()) {
      ans++;
      seen.clear();
      pref[i] = x;
      seen.insert(0);
    }
    seen.insert(pref[i]);
  }
  cout << ans << "\n";
}
