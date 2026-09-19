#include <bits/stdc++.h>

using namespace std;

int main() {
  int n;
  cin >> n;

  vector<int> a(n);

  for (int i = 0; i < n; i++)
    cin >> a[i];

  queue<int> q;
  vector<int> b(n, -1);

  for (int i = 0; i < n; i++) {
    int prev = (i == 0 ? 0 : a[i - 1]);
    if (a[i] == prev) {
      q.push(i);
    } else {
      b[i] = prev;

      for (int v = prev + 1; v < a[i]; v++) {
        if (q.empty()) {
          cout << -1 << "\n";
          return 0;
        }
        int slots = q.front();
        q.pop();
        b[slots] = v;
      }
    }
  }

  while (!q.empty()) {
    int slot = q.front();
    q.pop();
    b[slot] = 1e6;
  }

  for (int &x : b) {
    cout << x << " ";
  }
  cout << "\n";
}
