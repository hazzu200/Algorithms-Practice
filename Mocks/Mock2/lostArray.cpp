#include <bits/stdc++.h>

using namespace std;

int main() {
  int n, m;
  cin >> n >> m;

  vector<long long> x(n + 1, -1);

  while (m--) {
    int a, b;
    cin >> a >> b;
    long long c;
    cin >> c;

    x[a] = max(x[a], c);
    x[b] = max(x[b], c);
  }
  for (int i = 1; i <= n; i++) {
    if (x[i] == -1)
      x[i] = 1e9;

    cout << x[i] << " ";
  }
}
