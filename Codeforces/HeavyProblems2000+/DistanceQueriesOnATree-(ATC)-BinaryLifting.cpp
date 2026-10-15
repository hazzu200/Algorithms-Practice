#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200005;
const int LOG = 20;

struct Edge {
  int to;
  int id;
  long long weight;
};

vector<Edge> adj[MAXN];

int in[MAXN];
int out[MAXN];
int timer = 1;
int depth[MAXN], up[MAXN][LOG];

int edge_to_path[MAXN];
long long edgeWeight[MAXN];

long long bit[MAXN];
int n;

void update(int idx, long long val) {
  for (; idx <= n; idx += idx & -idx) {
    bit[idx] += val;
  }
}

long long bitQuery(int idx) {
  long long sum = 0;
  for (; idx > 0; idx -= idx & -idx) {
    sum += bit[idx];
  }
  return sum;
}

void dfs(int u, int p, int d) {
  in[u] = timer++;
  depth[u] = d;
  up[u][0] = p;

  for (int j = 1; j < LOG; j++) {
    up[u][j] = up[up[u][j - 1]][j - 1];
  }

  for (auto edge : adj[u]) {
    int v = edge.to;
    if (v != p) {
      edge_to_path[edge.id] = v;
      edgeWeight[edge.id] = edge.weight;
      dfs(v, u, d + 1);
    }
  }

  out[u] = timer - 1;
}

int getLCA(int u, int v) {
  if (depth[u] < depth[v]) {
    swap(u, v);
  }

  int diff = depth[u] - depth[v];

  for (int j = 0; j < LOG; j++) {
    if ((diff >> j) & 1) {
      u = up[u][j];
    }
  }

  if (u == v)
    return u;

  for (int j = LOG - 1; j >= 0; j--) {
    if (up[u][j] != up[v][j]) {
      u = up[u][j];
      v = up[v][j];
    }
  }

  return up[u][0];
}

void solve() {
  cin >> n;

  for (int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    long long w;
    cin >> w;

    adj[u].push_back({v, i, w});
    adj[v].push_back({u, i, w});
  }

  dfs(1, 1, 0);

  for (int i = 1; i < n; i++) {
    int childNode = edge_to_path[i];
    long long w = edgeWeight[i];
    update(in[childNode], w);
    update(out[childNode] + 1, -w);
  }

  int q;
  cin >> q;
  while (q--) {
    int type;
    cin >> type;

    if (type == 1) {
      int edge_id;
      long long newW;
      cin >> edge_id >> newW;

      int childNode = edge_to_path[edge_id];
      long long currentW = edgeWeight[edge_id];

      long long delta = newW - currentW;
      update(in[childNode], delta);
      update(out[childNode] + 1, -delta);

      edgeWeight[edge_id] = newW;
    } else if (type == 2) {
      int u, v;
      cin >> u >> v;

      int lca = getLCA(u, v);
      long long distV = bitQuery(in[v]);
      long long distU = bitQuery(in[u]);
      long long distLCA = bitQuery(in[lca]);

      cout << distU + distV - 2 * distLCA << "\n";
    }
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  solve();
  return 0;
}
