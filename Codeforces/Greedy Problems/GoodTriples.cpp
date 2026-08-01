#include <bits/stdc++.h>

using namespace std;

#define ll long long

ll getWays(int x) {
  ll ways = 0;
  for (int i = 0; i <= 9; i++) {
    for (int j = 0; j <= 9; j++) {
      int c = x - i - j;
      if (c >= 0 && c <= 9) {
        ways++;
      }
    }
  }

  return ways;
}

int main() {
  int t;
  cin >> t;
  ll ways[10];

  for (int i = 0; i <= 9; i++) {
    ways[i] = getWays(i);
  }

  while (t--) {
    ll n;
    cin >> n;

    if (n == 0) {
      cout << ways[0] << "\n";
      continue;
    }
    ll ans = 1;
    while (n > 0) {
      int dig = n % 10;
      ans *= ways[dig];
      n /= 10;
    }

    cout << ans << "\n";
  }
}
