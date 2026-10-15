#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200005;

const int LOG = 20;

vector<int> adj[MAXN];
int dist[MAXN];
int up[MAXN][LOG];
void dfs(int u, int p, int d) {
  up[u][0] = p;
  dist[u] = d;
  for (int i = 1; i < LOG; i++) {
    up[u][i] = up[up[u][i - 1]][i - 1];
  }

  for (int v : adj[u]) {
    if (v != p) {
      dfs(v, u, d + 1);
    }
  }
}

int getKth(int u, int v) {
  if (dist[u] < dist[v])
    swap(v, u);

  int diff = dist[u] - dist[v];

  for (int i = 0; i < LOG; i++) {
    if ((diff >> i) & 1)
      u = up[u][i];
  }
  if (u == v)
    return u;
  for (int i = LOG - 1; i >= 0; i--) {
    if (up[u][i] != up[v][i]) {
      u = up[u][i];
      v = up[v][i];
    }
  }
  return up[u][0];
}
int main() {
  int n, q;
  cin >> n >> q;

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  dfs(1, 0, 0);

  while (q--) {
    int x, k;
    cin >> x >> k;
    cout << dist[x] + dist[k] - 2 * (dist[getKth(x, k)]) << "\n";
  }
}
