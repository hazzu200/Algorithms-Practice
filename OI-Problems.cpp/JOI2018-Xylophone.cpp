#include "xylophone.h"
#include <bits/stdc++.h>

using namespace std;

void solve(int N) {
  vector<int> d(N);
  for (int i = 1; i <= N - 1; i++) {
    d[i] = query(i, i + 1);
  }

  vector<int> b(N + 1);
  int sign = 1;
  b[1] = 0;
  b[2] = d[1];

  for (int i = 2; i <= N - 1; i++) {
    if (query(i - 1, i + 1) != d[i - 1] + d[i]) {
      sign = -sign;
    }
    b[i + 1] = b[i] + sign * d[i];
  }

  int minVal = *min_element(b.begin() + 1, b.end());
  int pos1 = 0, posN = 0;

  for (int i = 1; i <= N; i++) {
    b[i] += 1 - minVal;
    if (b[i] == 1)
      pos1 = i;
    if (b[i] == N)
      posN = i;
  }

  if (pos1 > posN) {
    for (int i = 1; i <= N; i++) {
      b[i] = N + 1 - b[i];
    }
  }

  for (int i = 1; i <= N; i++) {
    answer(i, b[i]);
  }
}
