#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll inf = 1e18;
const ll unvis = -4e18;

int n, k, fullMask;
vector<ll> a;
vector<vector<ll>> b;
vector<vector<ll>> memo;

ll solve(int row, int mask) {
  if (mask == fullMask)
    return 0;
  if (row == n)
    return -inf;
  if (memo[row][mask] != unvis)
    return memo[row][mask];

  ll ans = solve(row + 1, mask);

  int rem = fullMask ^ mask;
  for (int sub = rem; sub > 0; sub = (sub - 1) & rem) {
    ll gain = -a[row];
    for (int j = 0; j < k; j++) {
      if (sub & (1 << j))
        gain += b[row][j];
    }
    ll nxt = solve(row + 1, mask | sub);
    if (nxt > -inf) {
      ans = max(ans, gain + nxt);
    }
  }

  return memo[row][mask] = ans;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  if (!(cin >> n >> k))
    return 0;

  a.resize(n);
  b.assign(n, vector<ll>(k));
  for (int i = 0; i < n; i++) {
    cin >> a[i];
    for (int j = 0; j < k; j++) {
      cin >> b[i][j];
    }
  }

  fullMask = (1 << k) - 1;
  memo.assign(n, vector<ll>(1 << k, unvis));

  cout << solve(0, 0) << "\n";

  return 0;
}
