// shortest path from cses

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

void shortestPath(int& n , int&m , vector<vector<pair<int,int>>>& graph, vector<long long>& dist, int&src){
    priority_queue<pair<long long,int> , vector<pair<long long,int>> , greater<pair<long long,int>>> Q;
    Q.push({0,src});

    while (!Q.empty())
    {
        /* code */
        auto[d,u] = Q.top(); Q.pop();
        if (d > dist[u]) continue;

        for(auto[v,w] : graph[u]){
            if(dist[u] + w < dist[v]){
                dist[v] = dist[u] + w;
                Q.push({dist[v], v});
            }
        }
    }
    for (int i = 1; i <= n; i++)
    {
        /* code */
        cout << dist[i] << " ";
    }
    cout << endl;
    

}


int main(){

    int n , m;

    cin >> n >> m ;
    vector<vector<pair<int,int>>> graph (n+1);
    vector<long long> dist(n+1, LLONG_MAX);

    for (int i = 0; i < m; i++)
    {
        /* code */
        int u , v, w;

        cin >> u >> v >> w;
        graph[u].push_back({v,w});
        
    }
    int src = 1;
    dist[src] = 0;

    shortestPath(n , m , graph,dist, src);

    return 0;
}