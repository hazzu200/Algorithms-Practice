
#include <algorithm>
#include <bits/stdc++.h>
#include <cstdio>
#include <iostream>
using namespace std;

int main() {
  int n, k;
  cin >> n >> k;

  vector<int> a(n);
  for (int i = 0; i < n; i++)
    cin >> a[i];
  vector<bool> dp(k + 1, false);
  dp[0] = true;
  for (int i = 0; i < n; i++) {
    for (int j = k; j >= a[i]; j--) {
      dp[j] = dp[j] || dp[j - a[i]];
    }
  }
  vector<int> ans;
  int count = 0;
  for (int i = 0; i <= k; i++) {
    if (dp[i] == true) {
      ans.push_back(i);
      count++;
    }
  }
  cout << ans.size() << "\n";
  for (int &i : ans)
    cout << i << " ";
  cout << "\n";
}
