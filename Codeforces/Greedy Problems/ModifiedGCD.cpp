#include <bits/stdc++.h>
#include <numeric>

using namespace std;

int main() {
  int a, b;
  cin >> a >> b;

  int g = gcd(a, b);

  vector<int> factors;
  for (int i = 1; i * i <= g; i++) {
    if (g % i == 0) {
      factors.push_back(i);
      if (i != g / i)
        factors.push_back(g / i);
    }
  }

  sort(factors.begin(), factors.end());

  int n;
  cin >> n;

  for (int i = 0; i < n; i++) {
    long long l, h;
    cin >> l >> h;
    int lower = 0;
    int higher = factors.size() - 1;
    int maxFactor = -1;

    while (lower <= higher) {
      int mid = lower + (higher - lower) / 2;
      int currentFactor = factors[mid];

      if (currentFactor > h) {
        higher = mid - 1;
      } else if (currentFactor < l) {
        lower = mid + 1;
      } else {
        maxFactor = max(currentFactor, maxFactor);
        lower = mid + 1;
      }
    }

    cout << maxFactor << "\n";
  }
}
