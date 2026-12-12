#include <bits/stdc++.h>

using namespace std;
#define ll long long

ll solve(vector<ll> &a) {
  int n = a.size();

  sort(a.begin(), a.end());
  vector<ll> pref(n + 1, 0);
  for (int i = 1; i <= n; i++) {
    pref[i] = pref[i - 1] + a[i - 1];
  }
  auto cost = [&](ll mid) -> ll {
    ll k = lower_bound(a.begin(), a.end(), mid) - a.begin();
    ll leftCost = k * mid - pref[k];
    ll rightCost = pref[n] - pref[k] - mid * (n - k);
    return leftCost + rightCost;
  };

  ll low = a[0];
  ll high = a[n - 1];
  while (low < high) {
    ll mid = low + (high - low) / 2;

    if (cost(mid) <= cost(mid + 1)) {
      high = mid;
    } else {
      low = mid + 1;
    }
  }

  return low;
}
int main() {
  int n;
  cin >> n;

  vector<ll> x(n), y(n);

  for (int i = 0; i < n; i++) {
    cin >> x[i] >> y[i];
  }

  cout << solve(x) << " " << solve(y) << "\n";
}
