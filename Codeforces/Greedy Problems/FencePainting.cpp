#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n, m;
  cin >> n >> m;

  vector<int> a(n), b(n), c(m);
  for (int i = 0; i < n; i++)
    cin >> a[i];
  for (int i = 0; i < n; i++)
    cin >> b[i];
  for (int i = 0; i < m; i++)
    cin >> c[i];

  vector<vector<int>> needed(n + 1);
  int trash = -1;
  for (int i = 0; i < n; i++) {
    if (a[i] != b[i]) {
      needed[b[i]].push_back(i);
    }

    if (b[i] == c[m - 1]) {
      trash = i;
    }
  }

  if (needed[c[m - 1]].size() > 0) {
    trash = needed[c[m - 1]].back();
  }
  if (trash == -1) {
    cout << "NO" << "\n";
    return;
  }

  vector<int> ans(m);
  ans[m - 1] = trash + 1;
  if (needed[c[m - 1]].size() > 0) {
    needed[c[m - 1]].pop_back();
  }

  for (int i = 0; i < m - 1; i++) {
    if (needed[c[i]].size() > 0) {
      ans[i] = needed[c[i]].back() + 1;
      needed[c[i]].pop_back();
    } else {
      ans[i] = trash + 1;
    }
  }

  for (int i = 1; i <= n; i++) {
    if (needed[i].size() > 0) {
      cout << "NO" << "\n";
      return;
    }
  }

  cout << "YES" << "\n";
  for (int &x : ans) {
    cout << x << " ";
  }
  cout << "\n";
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
