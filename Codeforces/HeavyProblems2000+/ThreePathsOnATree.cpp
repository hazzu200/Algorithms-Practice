#include <bits/stdc++.h>
#include <queue>

using namespace std;

const int MAXN = 200005;

vector<int> adj[MAXN];

int distNode[MAXN];
int parentNode[MAXN];

void dfs(int u, int p, int d) {
  distNode[u] = d;
  parentNode[u] = p;

  for (int v : adj[u]) {
    if (v != p) {
      dfs(v, u, d + 1);
    }
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  int n;
  cin >> n;
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;

    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  dfs(1, 0, 0);
  int A = 1;
  for (int i = 1; i <= n; i++) {
    if (distNode[i] > distNode[A]) {
      A = i;
    }
  }

  dfs(A, 0, 0);

  int B = A;

  for (int i = 1; i <= n; i++) {
    if (distNode[i] > distNode[B]) {
      B = i;
    }
  }

  vector<int> path;
  int curr = B;

  while (curr != 0) {
    path.push_back(curr);
    curr = parentNode[curr];
  }

  vector<int> bfs_dist(n + 1, -1);
  queue<int> q;

  for (int node : path) {
    bfs_dist[node] = 0;
    q.push(node);
  }

  while (!q.empty()) {
    int u = q.front();
    q.pop();

    for (int v : adj[u]) {
      if (bfs_dist[v] == -1) {
        bfs_dist[v] = bfs_dist[u] + 1;
        q.push(v);
      }
    }
  }

  int C = -1;
  int maxD = -1;

  for (int i = 1; i <= n; i++) {
    if (i == A || i == B)
      continue;
    if (bfs_dist[i] > maxD) {
      maxD = bfs_dist[i];
      C = i;
    }
  }

  int pathEdge = path.size() - 1;
  int ans = pathEdge + bfs_dist[C];

  cout << ans << "\n";

  cout << A << " " << B << " " << C << "\n";
}
