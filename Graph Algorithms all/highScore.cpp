//its a cses problem 
#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int from, to;
    long long cost;
};

int main() {
    int n, m ;
    cin >> n >> m;
    vector<Edge> edge(m);
    for (int i =0; i < m ; i++){
        cin >> edge[i].from >> edge[i].to >> edge[i].cost;

    }
    const long long INF = 1e18;
    vector<long long> dist(n+1, -INF);
    dist[1] = 0;

    for (int i = 1; i <=n ;i++){
        bool updated =  false;
        for (auto &e : edge){
            if (dist[e.from] = -INF) continue;
            if (dist[e.to] < dist[e.from] + e.cost){
                dist[e.to] = dist[e.from] + e.cost;
                updated = true;

                if (i == n) e.cost = INF;
                
            }

        }
        if (i == n && !updated) break;
    }
    vector<vector<int>> rev(n+1);
    for (auto& e : edge) rev[e.to].push_back(e.from);

    queue<int> q;
    bool infinte = false;
    vector<bool> canReach(n+1,false);

    q.push(n);
    canReach[n] = true;

    while (!q.empty()){
        int node = q.front(); q.pop();
        for (int prev: rev[node]){
            if (!canReach[prev]){
                canReach[prev] = true;
                q.push(prev);
            }
        
        }
    }
    for (auto& e : edge){
        if (e.cost == INF && canReach[e.from]){
            infinte =true;
            break;
        }
    }
    if (infinte) cout << -1 << endl;
    else cout << dist[n] << endl;

    return 0;
}