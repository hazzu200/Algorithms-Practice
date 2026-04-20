// used to find a eulerian circuit in a graph where we can visit each edge in a graph 
//hierHolzer only works when the graph is connected from 1 or whatever the source is     and there r no unconnected nodes 
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<multiset<int>> edges;
vector<int> cycle;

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
    edges.resize(n+1);

    for (int i = 0; i < m ;i++){
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u); //if two way paths;
        edges[v].insert(u);
        edges[u].insert(v);
    }

    for (int i = 0; i < n ;i++){
        if (adj[i].size() % 2 !=0){
            cout << "IMPOSSIBLE\n";
            return 0;
        }
 
    }

    hierHolzer(1);
    reverse(cycle.begin(), cycle.end());
    for (int v : cycle) cout << v << " " ;
    return 0;
}