#include <bits/stdc++.h>

using namespace std;

int main() {
  long long s, e;
  cin >> s >> e;

  auto checkPallindrome = [&](long long x) -> bool {
    string h = to_string(x);
    int n = h.size();

    int l = 0;
    int r = n - 1;

    while (l <= r) {
      if (h[l] != h[r]) {
        return false;
      }
      l++;
      r--;
    }

    return true;
  };

  for (long long i = s; i <= e; i++) {
    if (checkPallindrome(i)) {
      cout << "Palindrome!" << "\n";
    } else {
      cout << i << "\n";
    }
  }
}
