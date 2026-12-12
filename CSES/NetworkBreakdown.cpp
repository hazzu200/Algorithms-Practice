#include <bits/stdc++.h>
using namespace std;

struct DSU {
  vector<int> p, sz;
  int comp;
  DSU(int n) : p(n + 1), sz(n + 1, 1), comp(n) { iota(p.begin(), p.end(), 0); }
  int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
  void unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b)
      return;
    if (sz[a] < sz[b])
      swap(a, b);
    p[b] = a;
    sz[a] += sz[b];
    comp--;
  }
};

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n, m, k;
  cin >> n >> m >> k;

  vector<pair<int, int>> edges(m);
  for (int i = 0; i < m; i++) {
    int a, b;
    cin >> a >> b;
    if (a > b)
      swap(a, b);
    edges[i] = {a, b};
  }

  vector<pair<int, int>> brk(k);
  set<pair<int, int>> dead;
  for (int i = 0; i < k; i++) {
    int a, b;
    cin >> a >> b;
    if (a > b)
      swap(a, b);
    brk[i] = {a, b};
    dead.insert({a, b});
  }

  DSU dsu(n);
  for (auto [a, b] : edges) {
    if (!dead.count({a, b})) {
      dsu.unite(a, b);
    }
  }

  vector<int> ans(k);
  for (int i = k - 1; i >= 0; i--) {
    ans[i] = dsu.comp;
    dsu.unite(brk[i].first, brk[i].second);
  }

  for (int i = 0; i < k; i++) {
    cout << ans[i] << " \n"[i == k - 1];
  }
}
