#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9;

int n;
vector<vector<int>> adj;
vector<int> initState;
int memo[100005][2][2];

int solve(int u, int p, int pPressed, int uPressed) {
  int &res = memo[u][pPressed][uPressed];
  if (res != -1)
    return res;

  int currentU = initState[u] ^ pPressed ^ uPressed;
  int reqParity = currentU;

  int baseCost = uPressed;
  int pressedChildren = 0;
  int minPenalty = INF;
  bool possible = true;

  for (int v : adj[u]) {
    if (v == p)
      continue;

    int cost0 = solve(v, u, uPressed, 0);
    int cost1 = solve(v, u, uPressed, 1);

    if (cost0 >= INF && cost1 >= INF) {
      possible = false;
      break;
    }

    if (cost1 < cost0) {
      baseCost += cost1;
      pressedChildren++;
      if (cost0 < INF) {
        minPenalty = min(minPenalty, cost0 - cost1);
      }
    } else {
      baseCost += cost0;
      if (cost1 < INF) {
        minPenalty = min(minPenalty, cost1 - cost0);
      }
    }
  }

  if (!possible)
    return res = INF;

  if (pressedChildren % 2 != reqParity) {
    if (minPenalty >= INF)
      return res = INF;
    baseCost += minPenalty;
  }

  return res = baseCost;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  cin >> n;
  adj.resize(n + 1);
  for (int i = 0; i < n - 1; ++i) {
    int a, b;
    cin >> a >> b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }

  initState.resize(n + 1);
  for (int i = 1; i <= n; ++i) {
    cin >> initState[i];
  }

  for (int i = 1; i <= n; ++i) {
    for (int j = 0; j < 2; ++j) {
      for (int k = 0; k < 2; ++k) {
        memo[i][j][k] = -1;
      }
    }
  }

  int ans = min(solve(1, 0, 0, 0), solve(1, 0, 0, 1));

  if (ans >= INF) {
    cout << "impossible\n";
  } else {
    cout << ans << "\n";
  }

  return 0;
}
