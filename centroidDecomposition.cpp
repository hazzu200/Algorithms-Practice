#include <iostream>
#include <vector>

using namespace std;

const int maxn = 100005;
vector<int> adj[maxn];
bool isdeleted[maxn];
int subtreesize[maxn];
char ans[maxn];

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n;
  if (!(cin >> n))
    return 0;

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  auto getsizes = [&](auto &self, int node, int parent) -> void {
    subtreesize[node] = 1;
    for (int neighbor : adj[node]) {
      if (neighbor != parent && !isdeleted[neighbor]) {
        self(self, neighbor, node);
        subtreesize[node] += subtreesize[neighbor];
      }
    }
  };

  auto getcentroid = [&](auto &self, int node, int parent,
                         int totalnodes) -> int {
    for (int neighbor : adj[node]) {
      if (neighbor != parent && !isdeleted[neighbor]) {
        if (subtreesize[neighbor] > totalnodes / 2) {
          return self(self, neighbor, node, totalnodes);
        }
      }
    }
    return node;
  };

  auto decompose = [&](auto &self, int node, char rank) -> void {
    getsizes(getsizes, node, 0);
    int centroid = getcentroid(getcentroid, node, 0, subtreesize[node]);

    ans[centroid] = rank;
    isdeleted[centroid] = true;

    for (int neighbor : adj[centroid]) {
      if (!isdeleted[neighbor]) {
        self(self, neighbor, rank + 1);
      }
    }
  };

  decompose(decompose, 1, 'A');

  for (int i = 1; i <= n; i++) {
    cout << ans[i] << " ";
  }
  cout << "\n";

  return 0;
}
