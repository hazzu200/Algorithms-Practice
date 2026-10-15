#include <bits/stdc++.h>
#include <cinttypes>
#include <queue>

using namespace std;

struct Edge {
  int type, u, v;
};

void solve() {
  int n, m;
  cin >> n >> m;

  vector<vector<int>> adj(n + 1);

  vector<int> inDegree(n + 1);
  vector<int> rank(n + 1);

  vector<Edge> edges(m);

  for (int i = 0; i < m; i++) {
    cin >> edges[i].type >> edges[i].u >> edges[i].v;

    if (edges[i].type == 1) {
      adj[edges[i].u].push_back(edges[i].v);
      inDegree[edges[i].v]++;
    }
  }

  queue<int> q;
  for (int i = 1; i <= n; i++) {
    if (inDegree[i] == 0) {
      q.push(i);
    }
  }
  int rankCounter = 1;
  while (!q.empty()) {
    int u = q.front();
    q.pop();
    rank[u] = rankCounter++;
    for (int v : adj[u]) {
      inDegree[v]--;
      if (inDegree[v] == 0) {
        q.push(v);
      }
    }
  }

  if (rankCounter - 1 != n) {
    cout << "NO" << "\n";
    return;
  }

  cout << "YES" << "\n";

  for (int i = 0; i < m; i++) {
    int u = edges[i].u;
    int v = edges[i].v;

    if (rank[u] < rank[v]) {
      cout << u << " " << v << "\n";
    } else {
      cout << v << " " << u << "\n";
    }
  }
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
