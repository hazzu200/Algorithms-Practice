#include <algorithm>
#include <bits/stdc++.h>
#include <cstdio>
#include <iostream>
using namespace std;

int main() {
  freopen("input.txt", "r", stdin);
  freopen("output.txt", "w", stdout);

  vector<int> a[5001];
  int n;
  cin >> n;

  for (int i = 1; i <= 2 * n; i++) {
    int x;
    cin >> x;
    a[x].push_back(i);
  }

  for (int i = 1; i <= 5000; i++) {
    if (a[i].size() % 2 != 0) {
      cout << -1 << endl;
      return 0;
    }
  }

  for (int i = 1; i <= 5000; i++) {
    for (int j = 0; j < a[i].size(); j += 2) {
      cout << a[i][j] << " " << a[i][j + 1] << "\n";
    }
  }

  return 0;
}
