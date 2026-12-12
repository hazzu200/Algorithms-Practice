#include <iostream>
#include <queue>
#include <vector>

using namespace std;

const int INF = 1e9;
int dist[2505][2505][2];
vector<int> adj[2505];

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, m, q;
  if (!(cin >> n >> m >> q))
    return 0;

  for (int i = 0; i < m; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      dist[i][j][0] = INF;
      dist[i][j][1] = INF;
    }
  }

  for (int src = 1; src <= n; src++) {
    dist[src][src][0] = 0;
    queue<pair<int, int>> Q;
    Q.push({src, 0});

    while (!Q.empty()) {
      auto [u, p] = Q.front();
      Q.pop();

      int d = dist[src][u][p];

      for (int v : adj[u]) {
        int np = p ^ 1;
        if (dist[src][v][np] > d + 1) {
          dist[src][v][np] = d + 1;
          Q.push({v, np});
        }
      }
    }
  }

  while (q--) {
    int a, b, x;
    cin >> a >> b >> x;
    int p = x % 2;
    if (dist[a][b][p] <= x) {
      cout << "YES\n";
    } else {
      cout << "NO\n";
    }
  }

  return 0;
}
