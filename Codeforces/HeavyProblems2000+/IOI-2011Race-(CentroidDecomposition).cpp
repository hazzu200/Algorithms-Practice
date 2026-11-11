#include <algorithm>
#include <vector>

using namespace std;

const int maxn = 200005;
const int maxk = 1000005;
const int inf = 1e9;

vector<pair<int, int>> adj[maxn];
bool isdeleted[maxn];
int subtreesize[maxn];
int minedges[maxk];

struct pathdata {
  long long dist;
  int edges;
};

int bestpath(int n, int k, int h[][2], int l[]) {
  int targetk = k;
  int globalans = inf;

  for (int i = 0; i <= k; i++) {
    minedges[i] = inf;
  }

  for (int i = 0; i < n; i++) {
    adj[i].clear();
    isdeleted[i] = false;
  }

  for (int i = 0; i < n - 1; i++) {
    int u = h[i][0];
    int v = h[i][1];
    int w = l[i];
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
  }

  auto getsizes = [&](auto &self, int node, int parent) -> void {
    subtreesize[node] = 1;
    for (auto edge : adj[node]) {
      int neighbor = edge.first;
      if (neighbor != parent && !isdeleted[neighbor]) {
        self(self, neighbor, node);
        subtreesize[node] += subtreesize[neighbor];
      }
    }
  };

  auto getcentroid = [&](auto &self, int node, int parent,
                         int totalnodes) -> int {
    for (auto edge : adj[node]) {
      int neighbor = edge.first;
      if (neighbor != parent && !isdeleted[neighbor]) {
        if (subtreesize[neighbor] > totalnodes / 2) {
          return self(self, neighbor, node, totalnodes);
        }
      }
    }
    return node;
  };

  auto getdistances = [&](auto &self, int node, int parent, long long curdist,
                          int curedges, vector<pathdata> &templist) -> void {
    if (curdist > targetk)
      return;

    templist.push_back({curdist, curedges});

    for (auto edge : adj[node]) {
      int neighbor = edge.first;
      int weight = edge.second;
      if (neighbor != parent && !isdeleted[neighbor]) {
        self(self, neighbor, node, curdist + weight, curedges + 1, templist);
      }
    }
  };

  auto decompose = [&](auto &self, int node) -> void {
    getsizes(getsizes, node, -1);
    int centroid = getcentroid(getcentroid, node, -1, subtreesize[node]);

    isdeleted[centroid] = true;

    vector<long long> visiteddists;
    minedges[0] = 0;

    for (auto edge : adj[centroid]) {
      int neighbor = edge.first;
      int weight = edge.second;

      if (!isdeleted[neighbor]) {
        vector<pathdata> templist;
        getdistances(getdistances, neighbor, centroid, weight, 1, templist);

        for (auto p : templist) {
          long long needed = targetk - p.dist;
          if (needed >= 0 && needed <= targetk) {
            globalans = min(globalans, p.edges + minedges[needed]);
          }
        }

        for (auto p : templist) {
          if (p.dist <= targetk) {
            minedges[p.dist] = min(minedges[p.dist], p.edges);
            visiteddists.push_back(p.dist);
          }
        }
      }
    }

    for (long long d : visiteddists) {
      minedges[d] = inf;
    }

    for (auto edge : adj[centroid]) {
      int neighbor = edge.first;
      if (!isdeleted[neighbor]) {
        self(self, neighbor);
      }
    }
  };

  decompose(decompose, 0);

  if (globalans == inf)
    return -1;
  return globalans;
}
