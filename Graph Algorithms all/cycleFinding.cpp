#include <vector>
#include <queue>
#include <climits>
#include <iostream>
#include <algorithm>

using namespace std;

void checkCycle(vector<vector<pair<int, long long>>> &graph, vector<int> &parent, vector<long long> &dist, int &n, int &m)
{
    bool negativeCycle = false;
    int x = -1;

    // Relaxation steps
    for (int i = 1; i <= n - 1; i++)
    {
        for (int u = 1; u <= n; u++)
        {
            for (auto [v, w] : graph[u])
            {
                if (dist[v] > dist[u] + w) // made the change so that it doesnt find the negative cycle just from source 1 but from all the nodes 
                {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                }
            }
        }
    }
    

    // Check for negative cycle
    for (int u = 1; u <= n; u++)
    {
        for (auto [v, w] : graph[u])
        {
            if (dist[v] > dist[u] + w)
            {
                parent[v] = u;
                negativeCycle = true;
                x = v;
                break;
            }
        }
    }

    if (!negativeCycle)
    {
        cout << "NO" << endl;
    }
    else
    {
        // Walk back n steps to ensure we’re inside the cycle
        for (int i = 0; i < n; i++)
            x = parent[x];

        // Reconstruct the cycle
        vector<int> cycle;
        int y = x;
        do
        {
            cycle.push_back(y);
            y = parent[y];
        } while (y != x);
        cycle.push_back(x);
        reverse(cycle.begin(), cycle.end());

        cout << "YES" << endl;
        for (int v : cycle)
            cout << v << " ";
        cout << endl;
    }
}

int main()
{
    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, long long>>> graph(n + 1);
    vector<int> parent(n + 1);
    vector<long long> distance(n + 1, 0);

    for (int i = 0; i < m; i++)
    {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});
    }

    checkCycle(graph, parent, distance, n, m);

    return 0;
}
