#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main() {
  int n;
  cin >> n;

  ll sum = 0;
  ll maxVal = 0;

  for (int i = 0; i < n; i++) {
    ll x;
    cin >> x;
    sum += x;
    maxVal = max(maxVal, x);
  }

  ll low = maxVal;
  ll high = sum;
  ll ans = 0;
  while (low <= high) {
    ll mid = low + (high - low) / 2;
    if (mid * (n - 1LL) >= sum) {
      high = mid - 1;
      ans = mid;
    } else {
      low = mid + 1;
    }
  }

  cout << ans << "\n";
}
