#include <bits/stdc++.h>
#include <pthread.h>
using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    long long n, x;
    cin >> n >> x;

    if (n == x) {
      cout << n << "\n";
      continue;
    }
    if ((n & x) != x) {
      cout << -1 << "\n";
      continue;
    }

    int p = -1;

    for (int i = 61; i >= 0; i--) {
      if (((n >> i) & 1) == 1 && ((x >> i) & 1) == 0) {
        p = i;
        break;
      }
    }
    long long m = ((n >> (p + 1)) + 1) << (p + 1);
    long long range = 0;
    for (int i = 61; i >= 0; i--) {
      if (((n >> i) & 1) == ((m >> i) & 1)) {
        if ((n >> i) & 1) {
          range |= 1LL << i;
        }
      } else {
        break;
      }
    }

    if (range == x) {
      cout << m << "\n";
    } else {
      cout << -1 << "\n";
    }
  }
}
