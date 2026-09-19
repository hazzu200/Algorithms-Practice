#include <bits/stdc++.h>

using namespace std;

void sovle() {
  int n;
  cin >> n;
  vector<int> freq(n + 1, 0);
  vector<vector<int>> adj(n + 1);
  bool ok = true;
  ;
  for (int i = 0; i < n; i++) {
    int u, v;
    cin >> u >> v;

    adj[u].push_back(v);
    adj[v].push_back(u);

    freq[u]++;
    freq[v]++;
    if (u == v || freq[u] >= 3 || freq[v] >= 3) {
      ok = false;
    }
  }
  if (!ok) {
    cout << "NO" << "\n";
    return;
  }

  vector<int> color(n + 1, -1);
  for (int i = 1; i <= n; i++) {
    if (color[i] == -1) {
      queue<int> q;
      q.push(i);
      color[i] = 0;

      while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
          if (color[v] == -1) {
            color[v] = 1 - color[u];
            q.push(v);
          } else if (color[v] == color[u]) {
            ok = false;
          }
        }
      }
    }
  }

  if (!ok) {
    cout << "NO" << "\n";
  } else {
    cout << "YES" << "\n";
  }
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    sovle();
  }
}
