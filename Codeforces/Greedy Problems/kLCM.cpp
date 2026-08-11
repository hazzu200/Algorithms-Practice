#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    long long n, k;
    cin >> n >> k;
    long long N = n - (k - 3);
    for (int i = 0; i < k - 3; i++) {
      cout << 1 << " ";
    }

    if (N % 2 != 0) {
      cout << 1 << " " << N / 2 << " " << N / 2 << "\n";
    } else if (N % 4 == 0) {
      cout << N / 4 << " " << N / 4 << " " << N / 2 << "\n";
    } else {
      cout << 2 << " " << (N - 2) / 2 << " " << (N - 2) / 2 << "\n";
    }
  }
}
