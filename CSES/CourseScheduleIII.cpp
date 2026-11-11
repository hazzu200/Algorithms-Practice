#include <bits/stdc++.h>
#include <queue>

using namespace std;

int main() {
  int n;
  cin >> n;

  int m;
  cin >> m;
  vector<vector<int>> revAdj(n + 1);
  vector<int> inDegrees(n + 1, 0);
  for (int i = 0; i < m; i++) {
    int u, v;
    cin >> u >> v;

    revAdj[v].push_back(u);
    inDegrees[u]++;
  }

  priority_queue<int> pq;
  for (int i = 1; i <= n; i++)
    if (inDegrees[i] == 0)
      pq.push(i);

  vector<int> ans;

  while (!pq.empty()) {
    int u = pq.top();
    pq.pop();

    ans.push_back(u);

    for (int v : revAdj[u]) {
      inDegrees[v]--;
      if (inDegrees[v] == 0)
        pq.push(v);
    }
  }

  if ((int)ans.size() < n) {
    cout << "IMPOSSIBLE" << "\n";
  } else {
    reverse(ans.begin(), ans.end());
    for (int i = 0; i < n; i++)
      cout << ans[i] << "\n";
  }
}
