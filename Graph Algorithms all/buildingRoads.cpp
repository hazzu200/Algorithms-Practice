#include <iostream>
#include <vector>
using namespace std;

int n, m;
vector<vector<int>> graph;
vector<bool> visited;
vector<int> reps;

void dfs(int node) {
    visited[node] = true;
    for (int v : graph[node]) {
        if (!visited[v]) {
            dfs(v);
        }
    }
}

int main() {
    cin >> n >> m;
    
    graph.resize(n + 1);         // 1-based indexing
    visited.assign(n + 1, false);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            reps.push_back(i);
            dfs(i);
        }
    }

    cout << reps.size() - 1 << endl;
    for (int i = 1; i < reps.size(); i++) {
        cout << reps[i - 1] << " " << reps[i] << endl;
    }

    return 0;
}