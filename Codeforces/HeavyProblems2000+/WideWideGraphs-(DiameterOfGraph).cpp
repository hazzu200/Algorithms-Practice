#include <bits/stdc++.h>

using namespace std;

const int MAXN = 200005;

int distA[MAXN];
int distB[MAXN];
int distTemp[MAXN];
int maxDist[MAXN];
vector<int> adj[MAXN];

int farthestNode, maxD;

void dfs(int u, int p, int d) {
  distTemp[u] = d;

  if (d > maxD) {
    farthestNode = u;
    maxD = d;
  }
  for (int v : adj[u]) {
    if (v != p) {
      dfs(v, u, d + 1);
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

  maxD = -1;

  dfs(1, 0, 0);
  int A = farthestNode;
  maxD = -1;
  dfs(A, 0, 0);

  for (int i = 1; i <= n; i++)
    distA[i] = distTemp[i];

  int B = farthestNode;
  dfs(B, 0, 0);

  for (int i = 1; i <= n; i++)
    distB[i] = distTemp[i];

  for (int i = 1; i <= n; i++) {
    maxDist[i] = max(distA[i], distB[i]);
  }
  sort(maxDist + 1, maxDist + n + 1);
  for (int i = 1; i <= n; i++) {
    int dead = lower_bound(maxDist + 1, maxDist + n + 1, i) - (maxDist + 1);

    int survived = n - dead;
    int components = dead + (survived > 0 ? 1 : 0);

    cout << components << (i == n ? "" : " ");
  }
  cout << "\n";
}
