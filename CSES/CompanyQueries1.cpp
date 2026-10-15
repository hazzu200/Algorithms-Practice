#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200005;

const int LOG = 20;

vector<int> adj[MAXN];
int up[MAXN][LOG];
void dfs(int u, int p) {
  up[u][0] = p;

  for (int i = 1; i < LOG; i++) {
    up[u][i] = up[up[u][i - 1]][i - 1];
  }

  for (int v : adj[u]) {
    if (v != p) {
      dfs(v, u);
    }
  }
}

int getKth(int u, int k) {
  for (int i = 0; i < LOG; i++) {
    if ((k >> i) & 1)
      u = up[u][i];
  }

  return (u == 0) ? -1 : u;
}
int main() {
  int n, q;
  cin >> n >> q;

  for (int i = 2; i <= n; i++) {
    int x;
    cin >> x;
    adj[x].push_back(i);
  }

  dfs(1, 0);

  while (q--) {
    int x, k;
    cin >> x >> k;
    cout << getKth(x, k) << "\n";
  }
}
