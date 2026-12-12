#include <bits/stdc++.h>

using namespace std;

int main() {
  int n, k;
  cin >> n >> k;

  vector<int> a(n);
  vector<int> b(n);
  for (int i = 0; i < n; i++)
    cin >> a[i];
  for (int i = 0; i < n; i++)
    cin >> b[i];

  auto solveOnce = [&](int bank, vector<int> dump, vector<int> target) {
    int n = (int)target.size();

    int l = 0;
    int r = n - 1;

    while (bank > 0 && l < n && r >= 0 && target[r] > dump[l]) {
      swap(target[r], dump[l]);
      l++;
      r--;
      bank--;
    }

    int maxDump = *max_element(dump.begin(), dump.end());
    int maxTarget = *max_element(target.begin(), target.end());

    return maxDump + maxTarget;
  };
  sort(a.begin(), a.end());
  sort(b.begin(), b.end());
  int ans = min(solveOnce(k, a, b), solveOnce(k, b, a));
  cout << ans << "\n";
}
