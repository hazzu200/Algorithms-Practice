#include <bits/stdc++.h>

using namespace std;

const long long INF = 1e18;

struct Person {
  long long a;
  vector<long long> s;
};

int n, p, k;
vector<Person> people;
vector<vector<long long>> dp;

long long solve(int i, int mask) {
  if (i == n) {
    return (mask == (1 << p) - 1) ? 0 : -INF;
  }
  if (dp[i][mask] != -1) {
    return dp[i][mask];
  }

  int cnt = __builtin_popcount(mask);
  long long audience_gain = (i - cnt < k) ? people[i].a : 0;
  long long best = audience_gain + solve(i + 1, mask);

  for (int j = 0; j < p; j++) {
    if (!(mask & (1 << j))) {
      best = max(best, people[i].s[j] + solve(i + 1, mask | (1 << j)));
    }
  }

  return dp[i][mask] = best;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  cin >> n >> p >> k;
  people.resize(n);
  for (int i = 0; i < n; i++) {
    cin >> people[i].a;
    people[i].s.resize(p);
  }
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < p; j++) {
      cin >> people[i].s[j];
    }
  }

  sort(people.begin(), people.end(),
       [](const Person &x, const Person &y) { return x.a > y.a; });

  dp.assign(n, vector<long long>(1 << p, -1));
  cout << solve(0, 0) << '\n';

  return 0;
}
