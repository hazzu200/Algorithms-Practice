#include <bits/stdc++.h>

using namespace std;

int main() {
  int n, m;
  cin >> n >> m;
  long long a;
  cin >> a;

  vector<int> b(n);
  for (int i = 0; i < n; i++)
    cin >> b[i];
  vector<int> p(m);
  for (int i = 0; i < m; i++)
    cin >> p[i];

  auto check = [&](int mid) -> bool {
    long long totalShare = 0;

    for (int i = 0; i < mid; i++) {
      long long wallet = b[mid - i - 1];
      long long bike = p[i];

      if (wallet < bike) {
        totalShare += (bike - wallet);
      }

      if (totalShare > a) {
        return false;
      }
    }

    return true;
  };
  sort(b.begin(), b.end(), greater<>());
  sort(p.begin(), p.end());
  int high = min(n, m);
  int low = 0;
  int ans = 0;
  while (low <= high) {
    int mid = low + (high - low) / 2;

    if (check(mid)) {
      ans = mid;
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  long long totalCost = 0;
  for (int i = 0; i < ans; i++)
    totalCost += p[i];

  cout << ans << " " << max(0LL, totalCost - a) << "\n";
}
