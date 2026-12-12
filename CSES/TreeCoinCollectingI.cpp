#include <bits/stdc++.h>

using namespace std;
const int MAXN = 200005;
const int LOG = 19;
const int INF = 1e9;

vector<int> adj[MAXN];
int coin[MAXN], nearCoin[MAXN], depth[MAXN];
int up[MAXN][LOG], mn[MAXN][LOG];

void dfs(int u, int p, int d) {
  depth[u] = d;

  up[u][0] = p;
  mn[u][0] = nearCoin[u];

  for (int i = 1; i < LOG; i++) {
    up[u][i] = up[up[u][i - 1]][i - 1];
    mn[u][i] = min(mn[u][i - 1], mn[up[u][i - 1]][i - 1]);
  }

  for (int v : adj[u]) {
    if (v == p)
      continue;
    dfs(v, u, d + 1);
  }
}

pair<int, int> query(int u, int v) {
  int origU = u;
  int origV = v;

  int best = INF;

  if (depth[u] < depth[v])
    swap(u, v);
  int diff = depth[u] - depth[v];

  for (int i = 0; i < LOG; i++) {
    if (diff & (1 << i)) {
      best = min(best, mn[u][i]);
      u = up[u][i];
    }
  }

  if (u == v) {
    best = min(best, nearCoin[u]);
    int dist = depth[origU] + depth[origV] - 2 * depth[u];
    return {dist, best};
  }
  for (int k = LOG - 1; k >= 0; k--) {
    if (up[u][k] != up[v][k]) {
      best = min({best, mn[u][k], mn[v][k]});
      u = up[u][k];
      v = up[v][k];
    }
  }

  best = min({best, mn[u][0], mn[v][0], nearCoin[up[u][0]]});
  int lca = up[u][0];
  int dist = depth[origV] + depth[origU] - 2 * depth[lca];
  return {dist, best};
}
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, q;
  cin >> n >> q;
  queue<int> pq;

  for (int i = 1; i <= n; i++) {
    cin >> coin[i];

    if (coin[i] == 1) {
      nearCoin[i] = 0;
      pq.push(i);
    } else {
      nearCoin[i] = INF;
    }
  }
  for (int i = 0; i < n - 1; i++) {
    int a, b;
    cin >> a >> b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }

  while (!pq.empty()) {
    int u = pq.front();
    pq.pop();

    for (int v : adj[u]) {
      if (nearCoin[v] > nearCoin[u] + 1) {
        nearCoin[v] = nearCoin[u] + 1;
        pq.push(v);
      }
    }
  }

  dfs(1, 1, 0);

  while (q--) {
    int a, b;
    cin >> a >> b;
    auto [dist, detour] = query(a, b);
    cout << dist + 2 * detour << "\n";
  }
}
