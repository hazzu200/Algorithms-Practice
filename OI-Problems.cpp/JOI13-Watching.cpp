#include <bits/stdc++.h>

using namespace std;

int dp[2005][2005];
int nextSmall[2005];
int nextBig[2005];

int solve(int idx, int smallLeft, int n) {
  if (idx >= n)
    return 0;
  if (dp[idx][smallLeft] != -1)
    return dp[idx][smallLeft];

  int ans = 1e9;

  if (smallLeft > 0) {
    ans = solve(nextSmall[idx], smallLeft - 1, n);
  }

  ans = min(ans, 1 + solve(nextBig[idx], smallLeft, n));

  return dp[idx][smallLeft] = ans;
}

bool check(long long w, int n, int p, int q, vector<long long> &a) {
  int ptr = 0;
  for (int i = 0; i < n; i++) {
    while (ptr < n && a[ptr] < a[i] + w)
      ptr++;
    nextSmall[i] = ptr;
  }

  ptr = 0;
  for (int i = 0; i < n; i++) {
    while (ptr < n && a[ptr] < a[i] + 2LL * w)
      ptr++;
    nextBig[i] = ptr;
  }

  for (int i = 0; i <= n; i++) {
    for (int j = 0; j <= p; j++) {
      dp[i][j] = -1;
    }
  }

  return solve(0, p, n) <= q;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, p, q;
  cin >> n >> p >> q;

  p = min(p, n);
  q = min(q, n);

  vector<long long> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  sort(a.begin(), a.end());

  long long low = 1, high = 1e9;
  long long finalAns = 1e9;

  while (low <= high) {
    long long mid = low + (high - low) / 2;
    if (check(mid, n, p, q, a)) {
      finalAns = mid;
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }

  cout << finalAns << "\n";
  return 0;
}
