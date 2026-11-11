#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

const int inf = 1e9;
const int maxval = 10000005;

int minreach[maxval];
int dp[maxval];

int solve(int n) {
  if (n == 0)
    return 0;
  if (minreach[n] == n)
    return inf;
  if (dp[n] != -1)
    return dp[n];

  return dp[n] = 1 + solve(minreach[n]);
}

int main() {
  cin.tie(NULL);

  int m, q;
  if (!(cin >> m >> q))
    return 0;

  vector<int> primes(m);
  for (int i = 0; i < m; i++) {
    cin >> primes[i];
  }

  vector<int> queries(q);
  int maxq = 0;
  for (int i = 0; i < q; i++) {
    cin >> queries[i];
    maxq = max(maxq, queries[i]);
  }

  for (int i = 0; i <= maxq; i++) {
    minreach[i] = i;
    dp[i] = -1;
  }

  for (int p : primes) {
    for (int i = p - 1; i <= maxq; i += p) {
      minreach[i] = min(minreach[i], i - p + 1);
    }
  }

  for (int i = maxq - 1; i >= 1; i--) {
    minreach[i] = min(minreach[i], minreach[i + 1]);
  }

  for (int i = 0; i < q; i++) {
    int n = queries[i];
    int ans = solve(n);
    if (ans >= inf) {
      cout << "oo\n";
    } else {
      cout << ans << "\n";
    }
  }

  return 0;
}
