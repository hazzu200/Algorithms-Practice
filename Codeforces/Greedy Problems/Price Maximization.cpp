#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main() {
  int t;
  cin >> t;
  while (t--) {
    int n, k;
    cin >> n >> k;
    vector<long long> rem(n);
    ll totalNormal = 0;
    for (int i = 0; i < n; i++) {
      ll a;
      cin >> a;
      totalNormal += a / k;
      rem[i] = a % k;
    }
    sort(rem.begin(), rem.end());
    int left = 0;
    int right = n - 1;
    while (left < right) {
      if (rem[left] + rem[right] >= k) {
        totalNormal++;
        left++;
        right--;
      } else {
        left++;
      }
    }

    cout << totalNormal << "\n";
  }
}
