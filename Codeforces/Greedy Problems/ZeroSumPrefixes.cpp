#include <bits/stdc++.h>

using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
      cin >> a[i];
    long long pref = 0;
    long long ans = 0;

    bool firstZero = false;

    map<long long, int> freq;
    int maxFreq = 0;

    for (int i = 0; i < n; i++) {
      if (a[i] == 0) {
        if (firstZero) {
          ans += maxFreq;
          freq.clear();
          maxFreq = 0;
        }
        firstZero = true;
      }

      pref += a[i];

      if (!firstZero) {
        if (pref == 0) {
          ans++;
        }
      } else {
        freq[pref]++;
        maxFreq = max(freq[pref], maxFreq);
      }
    }
    if (firstZero) {
      ans += maxFreq;
    }
    cout << ans << "\n";
  }
}
