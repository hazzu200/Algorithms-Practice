#include <bits/stdc++.h>

using namespace std;
#define ll long long
void solve() {
  ll r;
  cin >> r;
  long long totalPoints = 0;
  for (ll i = 1; i <= r; i++) {
    ll high = r + 1;
    ll low = 1;
    ll minY = -1;
    ll maxY = -1;

    while (low <= high) {
      ll mid = low + (high - low) / 2;

      if (i * i + mid * mid >= r * r) {
        minY = mid;
        high = mid - 1;
      } else {
        low = mid + 1;
      }
    }
    high = r + 1;
    low = 1;
    while (low <= high) {
      ll mid = low + (high - low) / 2;

      if (i * i + mid * mid < (r + 1) * (r + 1)) {
        maxY = mid;
        low = mid + 1;
      } else {
        high = mid - 1;
      }
    }
    if (minY != -1 && maxY != -1 && minY <= maxY) {
      totalPoints += (maxY - minY + 1);
    }
  }

  long long ans = (totalPoints * 4) + 4;
  cout << ans << "\n";
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
