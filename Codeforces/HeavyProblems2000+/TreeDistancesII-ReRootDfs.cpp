#include <bits/stdc++.h>
#include <unistd.h>

using namespace std;
const int MAXN = 200005;

vector<int> adj[MAXN];
long long subtreeAns[MAXN];
long long finalAns[MAXN];
long long sz[MAXN];
int n;

void dfsSetup(int u, int p) {
  sz[u] = 1;

  subtreeAns[u] = 0;

  for (int v : adj[u]) {
    if (v != p) {
      dfsSetup(v, u);

      sz[u] += sz[v];

      subtreeAns[u] += subtreeAns[v] + sz[v];
    }
  }
}
void dfsRoot(int u, int p) {
  for (int v : adj[u]) {
    if (v != p) {
      finalAns[v] = finalAns[u] - sz[v] + (n - sz[v]);

      dfsRoot(v, u);
    }
  }
}
int main() {
  int n;
  cin >> n;
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;

    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  dfsSetup(1, 0);
  finalAns[1] = subtreeAns[1];

  dfsRoot(1, 0);
  for (int i = 1; i <= n; i++) {
    cout << finalAns[i] << (i == n ? "" : " ");
  }
  cout << "\n";

  return 0;
}
