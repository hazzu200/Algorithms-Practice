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

  for (int i = 0; i < k; i++) {
    currentSum += xRight;
    if (i < k - 1) {
      xRight = (a * xRight + b) % c;
    }
  }

  long long xorSum = currentSum;

  for (int i = k; i < n; i++) {
    xRight = (a * xRight + b) % c;
    currentSum += xRight - xLeft;
    xLeft = (a * xLeft + b) % c;
    xorSum ^= currentSum;
  }

  cout << xorSum << "\n";

  return 0;
}
