#include <bits/stdc++.h>

using namespace std;
#define ll long long
int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    ll k;
    cin >> k;

    if (n - 1 <= 40 && (1LL << (n - 1)) < k) {
      cout << -1 << "\n";
      continue;
    }
    vector<int> ans(n);

    int left = 0;
    int right = n - 1;

    for (int i = 1; i < n; i++) {
      int remaining = n - i - 1;
      ll leftGroup;

      if (remaining >= 40) {
        leftGroup = k + 1;
      } else {
        leftGroup = 1LL << remaining;
      }

      if (k <= leftGroup) {
        ans[left] = i;
        left++;
      } else {
        ans[right] = i;
        right--;
        k -= leftGroup;
      }
    }
    ans[left] = n;
    for (int &x : ans) {
      cout << x << " ";
    }
  }
}
