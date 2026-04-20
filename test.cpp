#include <bits/stdc++.h>
using namespace std;

void recur(const vector<int> &a, int i, int &n) {
  if (i == n)
    return;
  if (i > 0)
    cout << " ";
  cout << a[i];
  recur(a, i + 1, n);
}

int main() {
  int n;
  cin >> n;
  vector<int> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  recur(a, 0, n);
  return 0;
}
