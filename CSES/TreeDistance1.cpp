#include <bits/stdc++.h>

using namespace std;

int main() {
  int n;
  cin >> n;

  vector<vector<int>> adj(n + 1);

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  auto bfsSearch = [&](int start) -> pair<int, vector<int>> {
    queue<int> q;
    q.push(start);
    vector<int> dist(n + 1, -1);
    dist[start] = 0;
    int maxDist = 0;
    int ourNode = start;
    while (!q.empty()) {
      int u = q.front();
      q.pop();

      for (int v : adj[u]) {
        if (dist[v] == -1) {
          q.push(v);
          dist[v] = dist[u] + 1;
          if (dist[v] > maxDist) {
            ourNode = v;
            maxDist = dist[v];
          }
        }
      }
    }

    return {ourNode, dist};
  };

  auto [A, unused] = bfsSearch(1);
  auto [B, distA] = bfsSearch(A);

  auto [_, distB] = bfsSearch(B);

  for (int i = 1; i <= n; i++) {
    cout << max(distA[i], distB[i]) << (i == n ? "" : " ");
  }

  cout << "\n";
}
