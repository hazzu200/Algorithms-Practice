#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  cin >> n;
  vector<int> a(n);
  for (int i = 0; i < n; i++)
    cin >> a[i];

  sort(a.begin(), a.end());

  int l = 0, h = n / 2, ans = 0;
  vector<int> res(n);

  while (l <= h) {
    int mid = l + (h - l) / 2;
    if (mid == 0) {
      l = mid + 1;
      continue;
    }

    vector<int> tmp(n);
    int cp = 0;
    int ep = n - (mid + 1);

    for (int i = 0; i < 2 * mid + 1; i++) {
      if (i % 2 == 0)
        tmp[i] = a[ep++];
      else
        tmp[i] = a[cp++];
    }

    int tp = 2 * mid + 1;
    while (ep < n)
      tmp[tp++] = a[ep++];
    while (cp < n - (mid + 1))
      tmp[tp++] = a[cp++];

    int v = 0;
    for (int i = 1; i < 2 * mid; i++) {
      if (tmp[i] < tmp[i - 1] && tmp[i] < tmp[i + 1])
        v++;
    }

    if (v == mid) {
      ans = mid;
      res = tmp;
      l = mid + 1;
    } else {
      h = mid - 1;
    }
  }

  if (ans == 0)
    res = a;

  cout << ans << "\n";
  for (int i = 0; i < n; i++) {
    cout << res[i] << (i == n - 1 ? "" : " ");
  }
  cout << "\n";

  return 0;
}
