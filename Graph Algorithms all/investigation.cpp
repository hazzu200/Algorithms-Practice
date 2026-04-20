#include <bits/stdc++.h>
using namespace std;
const long long INF = 1e18;
const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int,long long>>> adj(n+1);

    for (int i = 0; i < m; i++) {
        int x, y;
        long long c;
        cin >> x >> y >> c;
        adj[x].push_back({y,c});
    }

    vector<long long> dist(n+1, INF);
    vector<long long> ways(n+1,0);
    vector<int> mn(n+1, INT_MAX);
    vector<int> mx(n+1,0);

    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> Q;

    dist[1] = 0;
    ways[1] = 1;
    mn[1] = 0;
    mx[1] = 0;
    Q.push({0,1}); // distance, node

    while (!Q.empty()) {
        auto [d, u] = Q.top(); Q.pop();
        if (d > dist[u]) continue;

        for (auto [v, c] : adj[u]) {
            if (dist[u] + c < dist[v]) {
                dist[v] = dist[u] + c;
                ways[v] = ways[u];
                mn[v] = mn[u] + 1;
                mx[v] = mx[u] + 1;
                Q.push({dist[v], v});
            } else if (dist[u] + c == dist[v]) {
                ways[v] = (ways[v] + ways[u]) % MOD;
                mn[v] = min(mn[v], mn[u] + 1);
                mx[v] = max(mx[v], mx[u] + 1);
            }
        }
    }

    cout << dist[n] << " " << ways[n] << " " << mn[n] << " " << mx[n] << "\n";
}