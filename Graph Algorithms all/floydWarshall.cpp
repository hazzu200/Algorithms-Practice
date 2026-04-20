//Floyd warshall is an algoruthm to find min distances from each node to each node its complexity is O(n^2)

#include <bits/stdc++.h>

using namespace std;
const long long INF = 1e18;
int main(){
    int n;
    cin >> n;
    vector<vector<long long>> dist( n + 1, vector<long long> (n+1, INF));
    for (int i = 1 ; i<=n;i++) dist[i][i] = 0;
    int m;
    cin >> m;
    for (int i = 0; i < m;i++){
        int x , y ;
        long long w;
        cin >> x >> y >> w;
        dist[x][y] = min(dist[x][y], w);
    }

    for (int k = 1; k <=n ; k++){
        for (int i = 1; i <= n;i++){
            for (int j = 1; j<=n ; j++){
                if (dist[i][k] < INF && dist[j][k] < INF){
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[i][k]);
                }
            }
        }
    }

    //distances at i and j would have the distance between each and i and j or the two vertex
}