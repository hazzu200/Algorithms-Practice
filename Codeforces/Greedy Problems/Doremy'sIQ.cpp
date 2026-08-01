#include <bits/stdc++.h>

using namespace std;

void solve() {
  int n, q;
  cin >> n >> q;
  vector<int> a(n);

  for (int i = 0; i < n; i++)
    cin >> a[i];

  int low = 0;
  int high = n;
  int start = n;

  while (low <= high) {
    int mid = low + (high - low) / 2;

    int current = q;
    bool possible = true;

    for (int i = mid; i < n; i++) {
      if (a[i] > current) {
        current--;
      }

      if (current < 0) {
        possible = false;
        break;
      }
    }

    if (possible) {
      start = mid;
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }

  string s = "";

  for (int i = 0; i < n; i++) {
    if (i >= start) {
      s += '1';
    } else {
      if (a[i] <= q) {
        s += '1';
      } else {
        s += '0';
      }
    }
  }
  cout << s << "\n";
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
