#include <bits/stdc++.h>

using namespace std;
#define ll long long
bool check(ll n, ll k, ll x, ll m) {
  ll paid = 0;
  ll daysRemaing = k;
  while (daysRemaing > 0) {
    ll remaining = n - paid;
    ll payment = remaining / x;
    if (payment < m) {
      paid += daysRemaing * m;
      return paid >= n;
    }

    ll streakD = (((remaining) - (payment * x)) / payment) + 1;

    ll daysLeftAfterStreak = min(streakD, daysRemaing);
    paid += daysLeftAfterStreak * payment;
    daysRemaing -= daysLeftAfterStreak;
    if (paid >= n)
      return true;
  }
  return paid >= n;
}

int main() {
  ll n, k, m;
  cin >> n >> k >> m;
  ll high = n;
  ll result = 0;
  ll low = 1;

  while (low <= high) {
    ll mid = low + (high - low) / 2;
    if (check(n, k, mid, m)) {
      result = mid;
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  cout << result << "\n";
}
