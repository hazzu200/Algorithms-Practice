#include <iostream>

using namespace std;

int main() {
  long long n, k;
  if (!(cin >> n >> k))
    return 0;

  long long x, a, b, c;
  cin >> x >> a >> b >> c;

  long long xLeft = x;
  long long xRight = x;
  long long currentSum = 0;
  long long bitCount[32] = {};
  for (int i = 0; i < k; i++) {
    for (int j = 0; j < 32; j++) {
      if ((xRight >> j) & 1)
        bitCount[j]++;
    }

    if (i < k - 1) {
      xRight = (a * xRight + b) % c;
    }
  }

  for (int i = 0; i < 32; i++) {
    if (bitCount[i] > 0) {
      currentSum |= (1LL << i);
    }
  }

  long long xorSum = currentSum;

  for (int i = k; i < n; i++) {
    xRight = (a * xRight + b) % c;
    currentSum = 0;
    for (int j = 0; j < 32; j++) {
      if ((xLeft >> j) & 1LL)
        bitCount[j]--;
      if ((xRight >> j) & 1LL)
        bitCount[j]++;
      if (bitCount[j] > 0) {
        currentSum |= (1LL << j);
      }
    }

    xLeft = (a * xLeft + b) % c;
    xorSum ^= currentSum;
  }

  cout << xorSum << "\n";

  return 0;
}
