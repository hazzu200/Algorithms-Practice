//its a cses problem

//direct application of hierholzers algorithm // used to find a eulerian circuit in a graph where we can visit each edge in a graph 

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<multiset<int>> edges;
vector<int> cycle;
vector<bool> visited;

void dfs(int u){
    visited[u] = true;
    for (int v : adj[u]){
        if (!visited[v]) dfs(v);
    }
}

void hierHolzer(int u){
    while (!edges[u].empty()){
        int v = *edges[u].begin();
        edges[u].erase(edges[u].begin());
        edges[v].erase(edges[v].find(u));
        hierHolzer(v);
    }
    cycle.push_back(u);
}

int main(){

    int n, m;
    cin >> n >> m;
    adj.resize(n+1);
    visited.resize(n+1);
    edges.resize(n+1);

    for (int i = 0; i < m ;i++){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u); //if two way paths;
        edges[v].insert(u);
        edges[u].insert(v);
    }
    dfs(1);
  
    for (int i = 0; i < n ;i++){
        if (adj[i].size() % 2 !=0){
            cout << "IMPOSSIBLE\n";
            return 0;
        }
        if (adj[i].size() > 0 && !visited[i]){
            cout << "IMPOSSIBLE\n";
            return 0;
        }
 
    }

    hierHolzer(1);
    reverse(cycle.begin(), cycle.end());
    for (int v : cycle) cout << v << " " ;
    return 0;
}