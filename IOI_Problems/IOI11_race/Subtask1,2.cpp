#include <algorithm>
#include <map>
#include <vector>

using namespace std;

const int INF = 1e9;
int min_total_edges;
int target_K;
vector<vector<pair<int, int>>> adj;

map<long long, int> dfs(int u, int p) {
  map<long long, int> current_map;
  current_map[0] = 0;

  for (auto edge : adj[u]) {
    int v = edge.first;
    int weight = edge.second;

    if (v == p)
      continue;

    map<long long, int> child_map = dfs(v, u);

    for (auto const &[child_dist, child_edges] : child_map) {
      long long dist_from_u = child_dist + weight;
      long long needed = target_K - dist_from_u;

      if (needed >= 0 && current_map.count(needed)) {
        min_total_edges =
            min(min_total_edges, child_edges + 1 + current_map[needed]);
      }
    }

    for (auto const &[child_dist, child_edges] : child_map) {
      long long dist_from_u = child_dist + weight;

      if (dist_from_u > target_K)
        continue;

      if (!current_map.count(dist_from_u)) {
        current_map[dist_from_u] = child_edges + 1;
      } else {
        current_map[dist_from_u] =
            min(current_map[dist_from_u], child_edges + 1);
      }
    }
  }

  return current_map;
}

int best_path(int N, int K, int H[][2], int L[]) {
  adj.assign(N, vector<pair<int, int>>());
  target_K = K;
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
