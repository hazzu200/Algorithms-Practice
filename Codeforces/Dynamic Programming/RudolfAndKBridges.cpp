#include <bits/stdc++.h>

using namespace std;

#define ll long long
void solve() {
  int n, m, k, d;
  cin >> n >> m >> k >> d;
  vector<ll> rowCost(n);
  for (int i = 0; i < n; i++) {
    vector<ll> a(n);
    for (int j = 0; j < m; j++) {
      cin >> a[i];
    }

    vector<ll> dp(m);

    dp[0] = 1;
    deque<int> dq;
    dq.push_back(0);

    for (int j = 1; j < m; j++) {
      while (!dq.empty() && dq.front() < j - d - 1) {
        dq.pop_front();
      }
      dp[j] = (a[j] + 1) + dp[dq.front()];
      while (!dq.empty() && dp[dq.back()] >= dp[j]) {
        dq.pop_back();
      }

      dq.push_back(j);
    }

    rowCost[i] = dp[m - 1];
  }

  ll currentSum = 0;
  for (int i = 0; i < k; i++) {
    currentSum += rowCost[i];
  }
  ll minSum = currentSum;

  for (int i = k; i < n; i++) {
    currentSum += rowCost[i] - rowCost[i - k];
    minSum = min(currentSum, minSum);
  }

  cout << minSum << "\n";
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
