#include <vector>
#include <queue>
#include <iostream>
#include <algorithm>
using namespace std;

vector<string> grid;
vector<vector<bool>> visited; 
vector<vector<char>> directions;
vector<vector<pair<int, int>>> parent;

int dx[4] = {-1,1,0,0};
int dy[4] = {0,0,-1,1};
char dir[4] = {'U' , 'D', 'L', 'R'};

int n , m;
pair<int, int> start, endPoint;
bool found = false;

void bfs(int sx, int sy) {
    queue<pair<int, int>> q;
    visited[sx][sy] = true;
    q.push({sx, sy});

    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            // valid cell check
            if (nx >= 0 && ny >= 0 && nx < n && ny < m &&
                !visited[nx][ny] && grid[nx][ny] != '#') {

                visited[nx][ny] = true;
                directions[nx][ny] = dir[i]; // store direction we came from
                parent[nx][ny] = {x, y};     // store parent
                q.push({nx, ny});

                if (grid[nx][ny] == 'B') {
                    found = true;
                    endPoint = {nx, ny};
                    return; // stop BFS when we find B
                }
            }
        }
    }
}

int main() {
    cin >> n >> m;
    grid.resize(n);
    visited.assign(n, vector<bool>(m, false));
    directions.assign(n, vector<char>(m));
    parent.assign(n, vector<pair<int, int>>(m));

    for (int i = 0; i < n; i++) {
        cin >> grid[i];
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 'A') {
                start = {i, j};
            }
        }
    }

    bfs(start.first, start.second);

    if (!found) {
        cout << "NO\n";
    } else {
        cout << "YES\n";

        string path;
        pair<int, int> curr = endPoint;
        while (curr != start) {
            char d = directions[curr.first][curr.second];
            path += d;
            curr = parent[curr.first][curr.second];
        }

        reverse(path.begin(), path.end());
        cout << path.size() << "\n";
        cout << path << "\n";
    }
}