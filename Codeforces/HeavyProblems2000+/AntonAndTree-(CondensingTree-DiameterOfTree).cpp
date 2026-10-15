#include <bits/stdc++.h>

using namespace std;

int main() {
  int n;
  cin >> n;
  vector<int> color(n + 1);

  for (int i = 1; i <= n; i++)
    cin >> color[i];
  vector<vector<int>> adj(n + 1);
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  vector<int> id(n + 1, 0);
  int groupCurr = 0;

  for (int i = 1; i <= n; i++) {
    if (id[i] == 0) {
      groupCurr++;

      id[i] = groupCurr;
      queue<int> q;
      q.push(i);
      while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
          if (id[v] == 0 && color[v] == color[u]) {
            id[v] = id[u];
            q.push(v);
          }
        }
      }
    }
  }
  vector<vector<int>> adj2(groupCurr + 1);
  for (int i = 1; i <= n; i++) {
    for (int v : adj[i]) {
      if (id[i] != id[v]) {
        adj2[id[i]].push_back(id[v]);
      }
    }
  }

  auto bfs = [&](int start) -> pair<int, int> {
    vector<int> dist(groupCurr + 1, -1);
    dist[start] = 0;
    queue<int> q;
    int maxDist = 0;
    int farthestNode = start;
    q.push(start);
    while (!q.empty()) {
      int u = q.front();
      q.pop();

      for (int v : adj2[u]) {
        if (dist[v] == -1) {
          dist[v] = dist[u] + 1;
          q.push(v);
          if (dist[v] > maxDist) {
            farthestNode = v;
            maxDist = dist[v];
          }
        }
      }
    }

    return {farthestNode, maxDist};
  };

  pair<int, int> A = bfs(1);
  pair<int, int> B = bfs(A.first);

  int diameter = B.second;

  cout << (diameter + 1) / 2 << "\n";
}
