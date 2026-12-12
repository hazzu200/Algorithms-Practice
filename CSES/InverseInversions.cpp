#include <iostream>

using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  long long k;
  cin >> n >> k;

  int smallest = 1;
  int largest = n;

  for (int i = 0; i < n; i++) {
    long long gain = largest - smallest;

    if (k >= gain) {
      cout << largest << (i + 1 < n ? ' ' : '\n');
      k -= gain;
      largest--;
    } else {
      cout << smallest << (i + 1 < n ? ' ' : '\n');
      smallest++;
    }
  }

  return 0;
}
