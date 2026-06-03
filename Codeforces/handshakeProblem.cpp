#include <bits/stdc++.h>

using namespace std;
#define ll long long

int handshake(int x, vector<int> &ends) {
  int i = 0;
  int j = ends.size() - 1;
  int ans = ends.size();
  while (i <= j) {
    int m = i + (j - i) / 2;
    if (ends[m] >= x) {
      ans = m;
      j = m - 1;
    } else {
      i = m + 1;
    }
  }
  return ans;
}
int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<pair<int, int>> connections(n);
    for (int i = 0; i < n; i++) {
      int a, b;
      cin >> a >> b;
      connections[i].first = a;
      connections[i].second = b;
    }
    ll ans = 0;
    sort(connections.begin(), connections.end());
    vector<int> ends;
    for (int i = n - 1; i >= 0; i--) {
      int endTime = connections[i].second;
      ans += handshake(endTime, ends);
      ends.push_back(endTime);
    }

    cout << ans << "\n";
  }
}
