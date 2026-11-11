#include <bits/stdc++.h>

using namespace std;
const int INF = 1e9;
int main() {
  int R, C;
  cin >> R >> C;

  vector<string> grid(R);

  for (int i = 0; i < R; i++)
    cin >> grid[i];

  vector<vector<int>> dist(R, vector<int>(C, INF));
  priority_queue<vector<int>, vector<vector<int>>, greater<vector<int>>> pq;

  dist[0][0] = 0;
  pq.push({0, 0, 0});
  int dr[4] = {-1, 0, 1, 0};
  int dc[4] = {0, 1, 0, -1};
  auto getDir = [&](char ch) {
    if (ch == 'N')
      return 0;
    if (ch == 'E')
      return 1;
    if (ch == 'S')
      return 2;
    if (ch == 'W')
      return 3;

    return -1;
  };
  while (!pq.empty()) {
    auto top = pq.top();
    pq.pop();

    int d = top[0];
    int r = top[1];
    int c = top[2];

    if (d > dist[r][c])
      continue;
    if (r == R - 1 && c == C - 1)
      break;

    char ch = grid[r][c];
    if (ch == 'X')
      continue;

    int initDir = getDir(ch);

    for (int k = 0; k < 4; k++) {
      int nr = r + dr[k];
      int nc = c + dc[k];

      if (nr >= 0 && nc >= 0 && nr < R && nc < C) {
        int cost = (k - initDir + 4) % 4;
        if (d + cost < dist[nr][nc]) {
          dist[nr][nc] = d + cost;
          pq.push({dist[nr][nc], nr, nc});
        }
      }
    }
  }

  if (dist[R - 1][C - 1] == INF) {
    cout << -1 << "\n";
  } else {
    cout << dist[R - 1][C - 1] << "\n";
  }
}
