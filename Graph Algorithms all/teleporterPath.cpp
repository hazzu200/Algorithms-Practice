//its a cses problem 


#include <bits/stdc++.h>
using namespace std;

vector<multiset<int>> adj;
vector<int> inDeg, outDeg;
vector<int> path;


void hierholzers(int u){
    while (!adj[u].empty()){
        int v = *adj[u].begin();
        adj[u].erase(adj[u].begin());
        hierholzers(v);
    }
    path.push_back(u);
}

int main(){

    int n, m;
    cin >> n >> m;
    adj.resize(n+1);
    inDeg.resize(n+1);
    outDeg.resize(n+1);

    for (int i = 0; i < m ;i++){
        int u , v;
        cin >> u >> v;
        adj[u].insert(v);
        outDeg[u]++;
        inDeg[v]++;
    }

    for (int i = 1 ; i <=n;i++){
        if (i==1){
            if (outDeg[i] != inDeg[i]+1){
                cout << "IMPOSSIBLE\n";
                return 0;
            }
        }else if (i == n){
            if (inDeg[i] != outDeg[i]+1){
                cout << "IMPOSSIBLE\n";
                return 0;
            }
        }else{
            if (inDeg[i] != outDeg[i]){
                cout << "IMPOSSIBLE\n";
                return 0;
            }
        }
    }
    hierholzers(1);
    reverse(path.begin(), path.end());
    if (path.size() != m+1){
        cout << "IMPOSSIBLE\n";
        return 0;
    }else{
        for (int v : path){
            cout << v  << " ";

        }
    }
    return 0;

}