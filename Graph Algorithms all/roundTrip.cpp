// round trip problem from cses

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
int n, m;
vector<vector<int>> graph;
vector<int> parent;
vector<bool> visited;
int cycleStart = -1;
int cycleEnd = -1;

bool dfs(int node, int p)
{
    visited[node] = true;
    for (int v : graph[node]) {
        if (v == p) continue;

        if (visited[v]) {
            cycleStart = v;
            cycleEnd = node;
            return true;
        }

        parent[v] = node;
        if (dfs(v, node))
            return true;
    }
    return false;  // <-- This was missing in your code!
}

int main()
{

    cin >> n >> m;
    graph.resize(n + 1);
    parent.resize(n + 1, -1);
    visited.resize(n + 1);
    bool found = false;

    for (int i = 0; i < m; i++)
    {
        /* code */
        int u;
        int v;
        cin >> u;
        cin >> v;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }
    for (int i = 1; i <= n; i++)
    {
        /* code */
        if (!visited[i])
        {
            /* code */
            if (dfs(i, -1))
            {
                /* code */
                found = true;
                break;
            }
        }
    }
    if(!found){
        cout << "IMPOSSIBLE" <<endl;
    
    }
    if(found){
        vector<int> cycle;
        int curr = cycleEnd;

        cycle.push_back(curr);
        while (curr != cycleStart)
        {
            /* code */
            curr = parent[curr];
            cycle.push_back(curr);
        }
      
        reverse(cycle.begin(), cycle.end());
        cycle.push_back(cycleStart);
        int cycleSize = cycle.size();
        cout << cycleSize  << endl;
        for (int i = 0; i < cycleSize ; i++)
        {
            /* code */
            cout << cycle[i] << " " ;
        }
        cout << endl;
        
    }

    return 0;
}