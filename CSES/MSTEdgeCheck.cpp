#include <bits/stdc++.h>

using namespace std;

struct Edge {
  int u, v, index;
  long long w;
};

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
    if (parent[v] == v)
      return v;
    return parent[v] = find(parent[v]);
  }

  bool unite(int a, int b) {
    int rootA = find(a);
    int rootB = find(b);

    if (rootA == rootB)
      return false;

    if (sz[rootA] < sz[rootB])
      swap(rootA, rootB);

    parent[rootB] = rootA;
    sz[rootA] += sz[rootB];
    return true;
  };
};
int main() {
  int n;
  cin >> n;
  int m;
  cin >> m;

  vector<Edge> edges(m);

  for (int i = 0; i < m; i++) {
    cin >> edges[i].u >> edges[i].v >> edges[i].w;
    edges[i].index = i;
  }
  DSU dsu(n);
  sort(edges.begin(), edges.end(),
       [&](const Edge &a, const Edge &b) { return a.w < b.w; });

  vector<bool> ans(m);
  int i = 0;
  while (i < m) {
    int j = i;

    while (j < m && edges[j].w == edges[i].w) {
      j++;
    }

    for (int k = i; k < j; k++) {
      if (dsu.find(edges[k].u) != dsu.find(edges[k].v)) {
        ans[edges[k].index] = true;
      }
    }

    for (int k = i; k < j; k++) {
      dsu.unite(edges[k].u, edges[k].v);
    }
    i = j;
  }

  for (int i = 0; i < m; i++) {
    cout << (ans[i] ? "YES" : "NO") << "\n";
  }
}
