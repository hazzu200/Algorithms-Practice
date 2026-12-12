#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int n;
ll x;
vector<ll> w;
vector<pair<int, ll>> dp;

pair<int, ll> solve(int mask) {
  if (mask == (1 << n) - 1)
    return {1, 0};
  if (dp[mask].first != -1)
    return dp[mask];

  pair<int, ll> best = {n + 1, 0};

  for (int i = 0; i < n; ++i) {
    if (!(mask & (1 << i))) {
      auto [rides, first_w] = solve(mask | (1 << i));

      pair<int, ll> candidate;
      if (first_w + w[i] <= x) {
        candidate = {rides, first_w + w[i]};
      } else {
        candidate = {rides + 1, w[i]};
      }

      best = min(best, candidate);
    }
  }

  return dp[mask] = best;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> n >> x;
  w.resize(n);
  for (int i = 0; i < n; ++i)
    cin >> w[i];

  dp.assign(1 << n, {-1, -1});

  cout << solve(0).first << '\n';
  return 0;
}
