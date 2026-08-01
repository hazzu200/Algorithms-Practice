#include <bits/stdc++.h>
#include <climits>

using namespace std;
#define ll long long
int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<ll> pos;
    vector<ll> neg;
    ll maxNum = LLONG_MIN;
    ll minNum = LLONG_MAX;
    for (int i = 0; i < n; i++) {
      ll x;
      cin >> x;
      maxNum = max(x, maxNum);
      minNum = min(x, minNum);
      if (x >= 0) {
        pos.push_back(x);
      } else {
        neg.push_back(x);
      }
    }

    if (maxNum == minNum) {
      cout << "No" << "\n";
      continue;
    }

    ll currPref = 0;
    vector<ll> result;
    int pidx = 0;
    int nidx = 0;

    for (int i = 0; i < n; i++) {
      if (currPref > 0 && nidx < neg.size()) {
        result.push_back(neg[nidx]);
        currPref += neg[nidx];
        nidx++;
      } else {
        result.push_back(pos[pidx]);
        currPref += pos[pidx];
        pidx++;
      }
    }
    cout << "Yes" << "\n";
    for (ll &x : result) {
      cout << x << " ";
    }
    cout << "\n";
  }
}
