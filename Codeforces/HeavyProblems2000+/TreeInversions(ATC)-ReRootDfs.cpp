#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 200005;
vector<int> adj[MAXN];

long long bit[MAXN];
int n;

void update(int idx, int val) {
  for (; idx <= n; idx += idx & -idx) {
    bit[idx] += val;
  }
}

long long query(int idx) {
  long long sum = 0;
  for (; idx > 0; idx -= idx & -idx) {
    sum += bit[idx];
  }
  return sum;
}

long long f1 = 0;

void dfs_calculate_f1(int u, int p) {
  long long greater_guys = query(n) - query(u);
  f1 += greater_guys;

  update(u, 1);
  for (int v : adj[u]) {
    if (v != p) {
      dfs_calculate_f1(v, u);
    }
  }
  update(u, -1);
}

struct EdgeData {
  int v;
  long long less_u;
  long long less_v;
};

vector<EdgeData> edge_data[MAXN];

void dfs_collect_subtree_data(int u, int p) {
  for (int v : adj[u]) {
    if (v != p) {
      long long before_u = query(u - 1);
      long long before_v = query(v - 1);

      dfs_collect_subtree_data(v, u);

      long long after_u = query(u - 1);
      long long after_v = query(v - 1);

      long long less_u = after_u - before_u;
      long long less_v = after_v - before_v;

      edge_data[u].push_back({v, less_u, less_v});
    }
  }
  update(u, 1);
}

long long ans[MAXN];

void dfs_reroot(int u, int p) {
  for (auto &e : edge_data[u]) {
    int v = e.v;
    long long less_u = e.less_u;
    long long less_v = e.less_v;

    long long nodes_outside_less_v = (v - 1) - less_v;
    ans[v] = ans[u] - less_u + nodes_outside_less_v;

    dfs_reroot(v, u);
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  if (!(cin >> n))
    return 0;

  for (int i = 0; i < n - 1; i++) {
    int u, v;
    if (!(cin >> u >> v))
      break;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  f1 = 0;
  fill(bit, bit + n + 2, 0);
  dfs_calculate_f1(1, 0);
  ans[1] = f1;

  dfs_collect_subtree_data(1, 0);

  dfs_reroot(1, 0);

  for (int i = 1; i <= n; i++) {
    cout << ans[i] << (i == n ? "" : " ");
  }
  cout << "\n";

  return 0;
}
