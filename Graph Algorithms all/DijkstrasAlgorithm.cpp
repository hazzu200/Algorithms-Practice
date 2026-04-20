// Dijkstras algo only works for cyclic acyclic weighted graph which have non negative cycles
#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

void dijkstrasAlgo(vector<vector<pair<int, int>>> &graph, int &n, int &src, vector<int> &dist)
{
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> Q;
    Q.push({0, src});
    while (!Q.empty())
    {
        /* code */
        auto [d, u] = Q.top();
        Q.pop();
        if (d > dist[u])
            continue;
        for (auto [v, w] : graph[u])
        {
            if (dist[u] + w < dist[v])
            {
                /* code */
                dist[v] = dist[u] + w;
                Q.push({dist[v], v});
            }
        }
    }
}

int main()
{
    int n;
    cin >> n;

    vector<vector<pair<int, int>>> graph(n + 1);
    vector<int> dist(n + 1, INT_MAX);

    graph[0].push_back({1, 4});
    graph[0].push_back({2, 1});
    graph[2].push_back({1, 2});
    graph[1].push_back({3, 1});
    graph[2].push_back({3, 5});
    graph[3].push_back({4, 3});

    int src = 0;
    dist[src] = 0;

    dijkstrasAlgo(graph, n, src, dist);

    for (int i = 0; i < n; i++)
    {
        /* code */
        cout << "Distance to node " << i << " is ";
        if (dist[i] == INT_MAX)
        {
            /* code */
            cout << "INF" << endl;
        }
        else
        {
            cout << dist[i] << endl;
        }
    }

    return 0;
}