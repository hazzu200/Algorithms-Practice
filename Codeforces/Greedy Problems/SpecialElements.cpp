#include <bits/stdc++.h>
using namespace std;
void solve() {
  int n;
  cin >> n;
  vector<int> a(n, 0);
  vector<int> count(n + 1, 0);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
    count[a[i]]++;
  }

  vector<bool> is_special(n + 1, false);

  for (int i = 0; i < n; i++) {
    int currSum = a[i];
    for (int j = i + 1; j < n; j++) {
      currSum += a[j];
      if (currSum > n)
        break;
      if (count[currSum] > 0) {
        is_special[currSum] = true;
      }
    }
  }
  int ans = 0;
  for (int i = 1; i <= n; i++) {
    if (is_special[i])
      ans += count[i];
  }

  cout << ans << "\n";
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
