#include <bits/stdc++.h>

using namespace std;

int main() {
  int n;
  cin >> n;
  vector<int> degrees(n + 1, 0);
  vector<pair<int, int>> edges(n - 1);

  for (int i = 0; i < n - 1; i++) {
    cin >> edges[i].first >> edges[i].second;
    degrees[edges[i].first]++;
    degrees[edges[i].second]++;
  }

  int specialnode = -1;

  for (int i = 0; i < n; i++) {
    if (degrees[i] >= 3) {
      specialnode = i;
      break;
    }
  }

  if (specialnode == -1) {
    for (int i = 0; i < n - 1; i++) {
      cout << i << "\n";
    }
  } else {
    int smallLabel = 0;
    int bigLabel = 3;
    for (int i = 0; i < n - 1; i++) {
      int u = edges[i].first;
      int v = edges[i].second;

      if ((u == specialnode || v == specialnode) && smallLabel < 3) {
        cout << smallLabel << "\n";
        smallLabel++;
      } else {
        cout << bigLabel << "\n";
        bigLabel++;
      }
    }
  }
}
