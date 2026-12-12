#include <bits/stdc++.h>

using namespace std;

struct Fruit {
  multiset<int> d1, d2;

  void insert(int r, int c) {
    d1.insert(r + c);
    d2.insert(r - c);
  }
  void remove(int r, int c) {
    d1.erase(d1.find(r + c));
    d2.erase(d2.find(r - c));
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m, k;
  cin >> n >> m >> k;

  vector<vector<int>> grid(n + 1, vector<int>(m + 1, -1));
  vector<Fruit> fruits(k + 1);
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      int type;
      cin >> type;
      grid[i][j] = type;
      fruits[type].insert(i, j);
    }
  }
  int q;
  cin >> q;

  while (q--) {
    int type;
    cin >> type;

    if (type == 1) {
      int i, j, x;
      cin >> i >> j >> x;
      int original = grid[i][j];
      fruits[original].remove(i, j);
      grid[i][j] = x;
      fruits[x].insert(i, j);
    } else {
      int u, v;
      cin >> u >> v;
      cout << max({*fruits[u].d1.rbegin() - *fruits[v].d1.begin(),
                   *fruits[v].d1.rbegin() - *fruits[u].d1.begin(),
                   *fruits[u].d2.rbegin() - *fruits[v].d2.begin(),
                   *fruits[v].d2.rbegin() - *fruits[u].d2.begin()})
           << "\n";
    }
  }
}
