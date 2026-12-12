#include <bits/stdc++.h>
#define ll long long
using namespace std;
struct Project {
  int a, b;
  ll p;
};
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  cin >> n;
  vector<Project> p(n);
  vector<int> starts(n);
  vector<ll> dp(n, -1);
  for (int i = 0; i < n; i++) {
    cin >> p[i].a >> p[i].b >> p[i].p;
  }

  sort(p.begin(), p.end(),
       [&](const Project &x, const Project &y) { return x.a < y.a; });

  for (int i = 0; i < n; i++) {
    starts[i] = p[i].a;
  }

  auto solve = [&](auto &self, int idx) -> ll {
    if (idx >= n)
      return 0;

    if (dp[idx] != -1)
      return dp[idx];
    int nextIdx = upper_bound(starts.begin(), starts.end(), p[idx].b) -

                  starts.begin();
    ll take = p[idx].p + self(self, nextIdx);
    ll dontTake = self(self, idx + 1);

    return dp[idx] = max(take, dontTake);
  };

  cout << solve(solve, 0) << "\n";
}
