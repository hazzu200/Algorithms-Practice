#include <bits/stdc++.h>

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  cin >> n;
  vector<int> c(n);
  for (int i = 0; i < n; i++) {
    cin >> c[i];
  }

  vector<int> track(n);
  for (int i = 0; i < n; i++) {
    track[i] = i + 1;
  }

  vector<pair<int, int>> ans;

  for (int i = n - 1; i >= 0; i--) {
    int target = c[i];
    int pos = -1;

    for (int j = 0; j < n; j++) {
      if (track[j] == target) {
        pos = j;
        break;
      }
    }

    while (pos > 0) {
      int carAhead = track[pos - 1];
      ans.push_back({target, carAhead});
      swap(track[pos], track[pos - 1]);
      pos--;
    }

    for (int j = 0; j < i; j++) {
      int aheadCar = track[pos + 1];
      ans.push_back({aheadCar, target});
      swap(track[pos], track[pos + 1]);
      pos++;
    }
  }

  cout << ans.size() << "\n";
  for (const auto &event : ans) {
    cout << event.first << " " << event.second << "\n";
  }
  return 0;
}
