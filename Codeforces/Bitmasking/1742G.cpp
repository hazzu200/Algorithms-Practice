#include <bits/stdc++.h>

using namespace std;
#define ll long long
int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<ll> a(n);
    for (int i = 0; i < n; i++)
      cin >> a[i];

    vector<bool> visited(n, false);

    ll currentOr = 0;
    for (int i = 0; i < 30; i++) {
      int bestIDX = -1;
      int maxORValue = currentOr;

      for (int i = 0; i < n; i++) {
        if (!visited[i]) {
          int potentialOR = currentOr | a[i];
          if (potentialOR > maxORValue) {
            maxORValue = potentialOR;
            bestIDX = i;
          }
        }
      }
      if (bestIDX == -1) {
        break;
      }
      currentOr = maxORValue;
      visited[bestIDX] = true;
      cout << a[bestIDX] << " ";
    }
    for (int i = 0; i < n; i++) {
      if (visited[i] == false) {
        cout << a[i] << " ";
      }
    }
    cout << "\n";
  }
}
