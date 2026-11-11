#include <bits/stdc++.h>

using namespace std;

int main() {
  int n, q;
  cin >> n >> q;
  int root = -1;
  vector<vector<int>> adj(n + 1);
  vector<int> parent(n + 1);
  for (int i = 1; i <= n; i++) {
    int x;
    cin >> x;
    if (x == 0)
      root = i;

    adj[x].push_back(i);
    parent[i] = x;
  }
  vector<int> minId(n + 1, 0);
  auto dfsMin = [&](auto self, int u, int p) -> void {
    minId[u] = u;

    for (int v : adj[u]) {
      if (v != p) {
        self(self, v, u);

        minId[u] = min(minId[v], minId[u]);
      }
    }
  };

  dfsMin(dfsMin, root, 0);
  for (int i = 1; i <= n; i++) {
    sort(adj[i].begin(), adj[i].end(),
         [&](int a, int b) { return minId[a] < minId[b]; });
  }

  vector<int> nodeAtpos(n + 1);
  vector<int> pos(n + 1);
  int timer = 0;
  auto dfsPos = [&](auto self, int u) -> void {
    for (int v : adj[u]) {
      self(self, v);
    };

    timer++;

    pos[u] = timer;
    nodeAtpos[timer] = u;
  };
  dfsPos(dfsPos, root);

  set<int> emptySpace;
  for (int i = 1; i <= n; i++)
    emptySpace.insert(i);
  vector<bool> hasBall(n + 1, false);
  int LOG = 20;

  vector<vector<int>> up(n + 1, vector<int>(LOG, 0));
  vector<int> depth(n + 1, 0);

  auto dfsUp = [&](auto self, int u, int p, int d) -> void {
    up[u][0] = p;
    depth[u] = d;
    for (int i = 1; i < LOG; i++) {
      up[u][i] = up[up[u][i - 1]][i - 1];
    }

    for (int v : adj[u]) {
      self(self, v, u, d + 1);
    }
  };

  dfsUp(dfsUp, root, 0, 0);
  while (q--) {
    int type;
    cin >> type;
    if (type == 1) {
      int lastNode = -1;

      int k;
      cin >> k;
      for (int i = 0; i < k; i++) {
        int empty = *emptySpace.begin();
        emptySpace.erase(emptySpace.begin());

        lastNode = nodeAtpos[empty];

        hasBall[lastNode] = true;
      }

      cout << lastNode << "\n";
    } else {
      int x;
      cin >> x;

      int y = x;
      for (int i = LOG - 1; i >= 0; i--) {
        int ancestor = up[y][i];

        if (ancestor != 0 && hasBall[ancestor]) {
          y = ancestor;
        }
      }

      hasBall[y] = false;
      emptySpace.insert(pos[y]);

      cout << depth[x] - depth[y] << "\n";
    }
  }
}
