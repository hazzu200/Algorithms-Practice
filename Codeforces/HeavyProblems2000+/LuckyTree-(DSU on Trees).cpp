#include <iostream>
#include <vector>

using namespace std;

bool isLucky(long long w) {
  while (w > 0) {
    int d = w % 10;
    if (d != 4 && d != 7) {
      return false;
    }
    w /= 10;
  }
  return true;
}

struct DSU {
  vector<int> parent;
  vector<long long> sz;

  DSU(int n) {
    parent.resize(n + 1);
    sz.assign(n + 1, 1);
    for (int i = 1; i <= n; i++) {
      parent[i] = i;
    }
  }

  int find(int v) {
    if (v == parent[v])
      return v;
    return parent[v] = find(parent[v]);
  }

  void unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a != b) {
      if (sz[a] < sz[b])
        swap(a, b);
      parent[b] = a;
      sz[a] += sz[b];
    }
  }
};

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  if (!(cin >> n))
    return 0;

  DSU dsu(n);

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    long long w;
    cin >> u >> v >> w;

    if (!isLucky(w)) {
      dsu.unite(u, v);
    }
  }

  long long ans = 0;
  long long N = n;

  for (int i = 1; i <= n; i++) {
    long long S = dsu.sz[dsu.find(i)];
    long long outside = N - S;

    ans += outside * (outside - 1);
  }

  cout << ans << "\n";

  return 0;
}
