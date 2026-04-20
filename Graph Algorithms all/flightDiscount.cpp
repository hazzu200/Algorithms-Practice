#include <iostream>
#include <vector>
#include <climits>
#include <tuple>
#include <queue>

using namespace std;

long long minPrice(vector<vector<pair<int, long long>>>& graph, int n) {
    // dist[node][0] -> min cost to reach node WITHOUT using discount
    // dist[node][1] -> min cost to reach node AFTER using discount
    vector<vector<long long>> dist(n + 1, vector<long long>(2, LLONG_MAX));
    dist[1][0] = 0;

    priority_queue<tuple<long long, int, int>, vector<tuple<long long, int, int>>, greater<>> pq;
    pq.push({0, 1, 0}); // {cost, node, discount_used (0 or 1)}

    while (!pq.empty()) {
        auto [cost, u, used] = pq.top(); pq.pop();

        if (cost > dist[u][used]) continue;

        for (auto [v, w] : graph[u]) {
            // Case 1: move without discount
            if (dist[v][used] > cost + w) {
                dist[v][used] = cost + w;
                pq.push({dist[v][used], v, used});
            }

            // Case 2: move using discount (only if not already used)
            if (used == 0) {
                long long discounted = w / 2;
                if (dist[v][1] > cost + discounted) {
                    dist[v][1] = cost + discounted;
                    pq.push({dist[v][1], v, 1});
                }
            }
        }
    }

    return min(dist[n][0], dist[n][1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, long long>>> graph(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        graph[u].emplace_back(v, w);
    }

    cout << minPrice(graph, n) << '\n';
}