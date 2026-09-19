#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
int min_total_edges;
long long target_k;

vector<vector<pair<int, int>>> adj;

map<long long, int> paths[200005];
long long dist_offset[200005];
int edge_offset[200005];

void dfs(int u, int p) {
  paths[u].clear();

  dist_offset[u] = 0;
  edge_offset[u] = 0;

  paths[u][0] = 0;

  for (auto edge : adj[u]) {
    int v = edge.first;
    int weight = edge.second;

    if (v == p)
      continue;

    dfs(v, u);

    dist_offset[v] += weight;
    edge_offset[v] += 1;

    if (paths[u].size() < paths[v].size()) {
      swap(paths[u], paths[v]);
      swap(dist_offset[u], dist_offset[v]);
      swap(edge_offset[u], edge_offset[v]);
    }

    for (auto const &[raw_dist, raw_edge] : paths[v]) {
      long long trueDist = raw_dist + dist_offset[v];
      int trueEdges = raw_edge + edge_offset[v];

      long long neededDist = target_k - trueDist;
      long long searchKey = neededDist - dist_offset[u];

      if (neededDist >= 0 && paths[u].count(searchKey)) {
        int big_map_true_edges = paths[u][searchKey] + edge_offset[u];
        min_total_edges = min(min_total_edges, trueEdges + big_map_true_edges);
      }
    }

    for (auto const &[raw_dist, raw_edge] : paths[v]) {
      long long trueDist = raw_dist + dist_offset[v];
      if (trueDist > target_k)
        continue;

      int trueEdges = raw_edge + edge_offset[v];

      long long insertKey = trueDist - dist_offset[u];
      int inserVal = trueEdges - edge_offset[u];
      if (!paths[u].count(insertKey)) {
        paths[u][insertKey] = inserVal;
      } else {
        paths[u][insertKey] = min(paths[u][insertKey], inserVal);
      }
    }
    paths[v].clear();
  }
}
int best_path(int N, int K, int H[][2], int L[]) {
  adj.assign(N, vector<pair<int, int>>());

  target_k = K;
  min_total_edges = INF;

  for (int i = 0; i < N - 1; i++) {
    int u = H[i][0];
    int v = H[i][1];

    int w = L[i];

    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
  }

  dfs(0, -1);

  if (min_total_edges == INF)
    return -1;
  return min_total_edges;
}
