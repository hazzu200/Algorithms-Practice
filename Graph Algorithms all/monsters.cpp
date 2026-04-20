#include <bits/stdc++.h>
using namespace std;

struct Cell {
    int x, y;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<string> grid(n);
    for (int i = 0; i < n; i++) cin >> grid[i];

    vector<vector<int>> monster_time(n, vector<int>(m, 1e9));
    vector<vector<int>> player_time(n, vector<int>(m, 1e9));
    vector<vector<pair<int,int>>> parent(n, vector<pair<int,int>>(m, {-1, -1}));

    queue<Cell> mq, pq;
    Cell start;

    // collect monster positions
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 'M') {
                mq.push({i, j});
                monster_time[i][j] = 0;
            }
            if (grid[i][j] == 'A') {
                start = {i, j};
            }
        }
    }

    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};
    char dir[4] = {'D', 'U', 'R', 'L'};

    // 1️⃣ BFS for monsters
    while (!mq.empty()) {
        auto [x, y] = mq.front();
        mq.pop();
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (grid[nx][ny] == '#') continue;
            if (monster_time[nx][ny] > monster_time[x][y] + 1) {
                monster_time[nx][ny] = monster_time[x][y] + 1;
                mq.push({nx, ny});
            }
        }
    }

    // 2️⃣ BFS for player
    pq.push(start);
    player_time[start.x][start.y] = 0;

    while (!pq.empty()) {
        auto [x, y] = pq.front();
        pq.pop();

        // Check if we're at border — escape found!
        if (x == 0 || x == n - 1 || y == 0 || y == m - 1) {
            cout << "YES\n";
            string path = "";
            while (!(x == start.x && y == start.y)) {
                auto [px, py] = parent[x][y];
                if (px == x - 1) path += 'D';
                else if (px == x + 1) path += 'U';
                else if (py == y - 1) path += 'R';
                else if (py == y + 1) path += 'L';
                x = px; y = py;
            }
            reverse(path.begin(), path.end());
            cout << path.size() << "\n" << path << "\n";
            return 0;
        }

        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (grid[nx][ny] == '#') continue;

            // We can only go if monster comes later
            if (player_time[nx][ny] == 1e9 && player_time[x][y] + 1 < monster_time[nx][ny]) {
                player_time[nx][ny] = player_time[x][y] + 1;
                parent[nx][ny] = {x, y};
                pq.push({nx, ny});
            }
        }
    }

    cout << "NO\n";
}