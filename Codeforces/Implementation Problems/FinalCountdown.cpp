#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    string s;
    cin >> s;
    vector<long long> pref(n);
    long long currSum = 0;

    for (int i = 0; i < n; i++) {
      currSum += (s[i] - '0');
      pref[i] = currSum;
    }
    long long carry = 0;
    string result = "";
    for (int i = n - 1; i >= 0; i--) {
      long long total = pref[i] + carry;
      result += (char)((total % 10) + '0');
      carry = total / 10;
    }

    while (carry > 0) {
      result += (char)(carry % 10 + '0');
      carry = carry / 10;
    }

    while (!result.empty() && result.back() == '0') {
      result.pop_back();
    }

    reverse(result.begin(), result.end());
    cout << result << "\n";
  }
}
