#include <bits/stdc++.h>

using namespace std;

int main() {
  int n;
  cin >> n;
  vector<double> a(n), b(n);
  for (int i = 0; i < n; i++)
    cin >> a[i] >> b[i];
  sort(a.begin(), a.end(), greater<>());
  sort(b.begin(), b.end(), greater<>());

  double sumA = 0, sumB = 0;
  int x = 0, y = 0;
  double ans = 0;
  while (true) {
    if (sumA < sumB) {
      if (x == n)
        break;
      sumA += a[x];
      x++;
    } else {
      if (y == n)
        break;
      sumB += b[y];
      y++;
    }

    ans = max(ans, min(sumA - (x + y), sumB - (x + y)));
  }

  cout << fixed << setprecision(4) << ans << "\n";
}
