#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n , m , k;
    cin >> n >> m >> k;
    vector<vector<pair<int,int>>> adj(n+1);
    for (int i = 0; i < m ; i++){
        int x , y , w;
        cin >> x >> y >> w;
        adj[x].push_back({y,w});

    }

    vector<vector<ll>> dist(n+1);
    priority_queue<pair<ll,int> , vector<pair<ll,int>> , greater<pair<ll,int>>> Q; 
    Q.push({0,1});
    while(!Q.empty()){
        auto[w,u] = Q.top(); Q.pop();

        if(dist[u].size() >= k) continue;
        dist[u].push_back(w);
        for (auto[v, w2] : adj[u]){
            ll newDist = w+w2;
            if (dist[v].size() < k ){
                Q.push({newDist, v});
            }
        }
    }
    sort(dist[n].begin(), dist[n].end());
    for (int i = 0; i < k ; i++){
        cout << dist[n][i] << " ";
    }
    cout << endl;
    return 0;
}