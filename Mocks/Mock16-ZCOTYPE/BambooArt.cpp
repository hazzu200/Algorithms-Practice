#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  cin >> n;
  vector<int> a(n);

  for (int i = 0; i < n; i++)
    cin >> a[i];
  sort(a.begin(), a.end());
  int ans = 0;
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      int diff = a[j] - a[i];
      if (binary_search(a.begin(), a.begin() + i, a[j] - diff)) {
        continue;
      }
      int length = 2;
      int nextVal = a[j] + diff;

      while (binary_search(a.begin() + j + 1, a.end(), nextVal)) {
        length++;
        nextVal += diff;
      }

      ans = max(length, ans);
    }
  }
  cout << ans << "\n";
}
