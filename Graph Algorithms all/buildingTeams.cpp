#include <iostream>
#include <vector>

using namespace std;

int n, m;
vector<vector<int>> friendShips;
vector<int> team;

bool dfs(int node, int currentTeam) {
    team[node] = currentTeam;

    for (int v : friendShips[node]) {
        if (team[v] == 0) {
            if (!dfs(v, 3 - currentTeam)) return false;
        }
        else if (team[v] == team[node]) {
            // Same team as neighbor — not bipartite
            return false;
        }
    }
    return true;
}

int main() {
    cin >> n >> m;

    friendShips.resize(n + 1);
    team.resize(n + 1, 0); // 0 = unvisited, 1 or 2 = team number

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        friendShips[u].push_back(v);
        friendShips[v].push_back(u);
    }

    for (int i = 1; i <= n; i++) {
        if (team[i] == 0) {
            if (!dfs(i, 1)) {
                cout << "IMPOSSIBLE" << endl;
                return 0;
            }
        }
    }

    // Output teams
    for (int i = 1; i <= n; i++) {
        cout << team[i] << " ";
    }
    cout << endl;

    return 0;
}