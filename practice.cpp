#include <bits/stdc++.h>

using namespace std;

vector<bool> sieve(int n) {
  vector<bool> p(n + 1, false);
  p[0] = p[1] = false;
  for (int i = 2; i * i <= n; i++) {
    if (p[i]) {
      for (int j = i * i; j <= n; j += i)
        p[j] = false;
    }
  }

  return p;
}
