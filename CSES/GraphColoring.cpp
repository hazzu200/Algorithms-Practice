#include <iostream>
#include <vector>

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, m;
  if (!(cin >> n >> m))
    return 0;

  vector<int> adj(n, 0);
  for (int i = 0; i < m; i++) {
    int u, v;
    cin >> u >> v;
    u--;
    v--;
    adj[u] |= (1 << v);
    adj[v] |= (1 << u);
  }

  int max_mask = 1 << n;
  vector<bool> is_indep(max_mask, true);

  for (int mask = 1; mask < max_mask; mask++) {
    for (int i = 0; i < n; i++) {
      if (mask & (1 << i)) {
        if ((mask & adj[i]) > 0) {
          is_indep[mask] = false;
          break;
        }
      }
    }
  }

  vector<int> dp(max_mask, 1e9);
  vector<int> choice(max_mask, 0);
  dp[0] = 0;

  for (int mask = 1; mask < max_mask; mask++) {
    for (int sub = mask; sub > 0; sub = (sub - 1) & mask) {
      if (is_indep[sub]) {
        if (dp[mask ^ sub] + 1 < dp[mask]) {
          dp[mask] = dp[mask ^ sub] + 1;
          choice[mask] = sub;
        }
      }
    }
  }

  cout << dp[max_mask - 1] << "\n";

  vector<int> color(n);
  int curr = max_mask - 1;
  int current_color = 1;

  while (curr > 0) {
    int sub = choice[curr];
    for (int i = 0; i < n; i++) {
      if (sub & (1 << i)) {
        color[i] = current_color;
      }
    }
    current_color++;
    curr ^= sub;
  }

  for (int i = 0; i < n; i++) {
    cout << color[i] << (i == n - 1 ? "" : " ");
  }
  cout << "\n";

  return 0;
}
