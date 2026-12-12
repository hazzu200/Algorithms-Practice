#include <bits/stdc++.h>

using namespace std;

struct Edge {
  int u, v;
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

  vector<Edge> edges(n);

  for (int i = 0; i < n - 1; i++) {
    cin >> edges[i].u >> edges[i].v >> edges[i].w;
  }
  DSU dsu(n);
  sort(edges.begin(), edges.end(),
       [&](const Edge &a, const Edge &b) { return a.w > b.w; });
  long long totalSum = 0;
  for (const auto &e : edges) {
    int rootU = dsu.find(e.u);
    int rootV = dsu.find(e.v);

    if (rootU != rootV) {
      totalSum += dsu.sz[rootU] * dsu.sz[rootV] * e.w;
      dsu.unite(rootU, rootV);
    }
  }

  cout << totalSum << "\n";
}
