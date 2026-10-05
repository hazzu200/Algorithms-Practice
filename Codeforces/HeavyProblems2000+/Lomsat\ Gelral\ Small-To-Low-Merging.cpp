#include <bits/stdc++.h>

using namespace std;

const int MAXN = 100005;

vector<int> adj[MAXN];

int col[MAXN];
int sz[MAXN];
int heavy[MAXN];

long long ans[MAXN];

int cnt[MAXN];
long long sum_freq[MAXN];
int maxF = 0;
bool big[MAXN];

void dfs_sz(int u, int p) {
  sz[u] = 1;
  int maxSub = 0;
  heavy[u] = 0;

  for (int v : adj[u]) {
    if (v != p) {
      dfs_sz(v, u);
      sz[u] += sz[v];
      if (sz[v] > maxSub) {
        maxSub = sz[v];
        heavy[u] = v;
      }
    }
  }
}

void addSub(int u, int p, int delta) {
  int c = col[u];
  sum_freq[cnt[c]] -= c;
  cnt[c] += delta;
  sum_freq[cnt[c]] += c;

  if (delta == 1 && cnt[c] > maxF) {
    maxF = cnt[c];
  }

  for (int v : adj[u]) {
    if (v != p && !big[v]) {
      addSub(v, u, delta);
    }
  }
}

void dfs(int u, int p, int keep) {
  for (int v : adj[u]) {
    if (v != p && v != heavy[u]) {
      dfs(v, u, false);
    }
  }

  if (heavy[u] != 0) {
    dfs(heavy[u], u, true);
    big[heavy[u]] = true;
  }

  addSub(u, p, 1);
  ans[u] = sum_freq[maxF];

  if (heavy[u] != 0) {
    big[heavy[u]] = false;
  }
  if (!keep) {
    addSub(u, p, -1);
    maxF = 0;
  }
}
int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  if (!(cin >> n))
    return 0;

  for (int i = 1; i <= n; i++) {
    cin >> col[i];
  }

  for (int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  dfs_sz(1, 0);
  dfs(1, 0, true);

  for (int i = 1; i <= n; i++) {
    cout << ans[i] << " ";
  }
  cout << "\n";

  return 0;
}
