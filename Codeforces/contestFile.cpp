#include <bits/stdc++.h>
using namespace std;

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int T;
  cin >> T;

  while (T--) {
    int n;
    cin >> n;
    long long sum = 0;
    vector<long long> a(n);
    for (auto &x : a) {
      cin >> x;
      sum += x;
    }
    sort(a.begin(), a.end());
    int noOfHordesWeUsedToBuildCombo = 0;
    long long comboTillNow = 0;
    for (int i = 0; i < n; i++) {
      comboTillNow += a[i];
      if (comboTillNow > (sum + 1) / 2) {
        break;
      }
      noOfHordesWeUsedToBuildCombo++;
    }
    cout << (sum + 1) / 2 + n - noOfHordesWeUsedToBuildCombo << "\n";
  }
}
