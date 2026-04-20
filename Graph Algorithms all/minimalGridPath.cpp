#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<string> grid(n);
    for (int i = 0; i < n; i++) cin >> grid[i];

    string ans;
    ans.push_back(grid[0][0]);

    vector<pair<int,int>> curr;
    curr.push_back({0,0});
    vector<vector<bool>> vis(n, vector<bool>(n, false));
    vis[0][0] = true;

    while (!curr.empty()) {
        char smallest = 'Z'+1; // bigger than any grid char
        vector<pair<int,int>> nextLayer;

        for (auto [x,y] : curr) {
            // check right
            if (y+1 < n && !vis[x][y+1]) {
                smallest = min(smallest, grid[x][y+1]);
            }
            // check down
            if (x+1 < n && !vis[x+1][y]) {
                smallest = min(smallest, grid[x+1][y]);
            }
        }

        if (smallest == 'Z'+1) break; // reached end

        for (auto [x,y] : curr) {
            if (y+1 < n && !vis[x][y+1] && grid[x][y+1] == smallest) {
                vis[x][y+1] = true;
                nextLayer.push_back({x,y+1});
            }
            if (x+1 < n && !vis[x+1][y] && grid[x+1][y] == smallest) {
                vis[x+1][y] = true;
                nextLayer.push_back({x+1,y});
            }
        }

        ans.push_back(smallest);
        curr = move(nextLayer);
    }

    cout << ans << "\n";
    return 0;
}