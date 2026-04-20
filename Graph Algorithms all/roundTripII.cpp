#include <bits/stdc++.h>
using namespace std;


vector<vector<int>> adj;
vector<int> parent;
vector<bool> visited;
vector<int> inStack;
int n;
int m;
int cycleStart = -1;
int cycleEnd = -1;

bool dfs(int u){
    inStack[u] = 1;
    for (int& v : adj[u]){
        
        if (!visited[v]){
            parent[v] = u;
            visited[u] = true;
            if (dfs(v)){
                return true;
            }
        }else if (inStack[v]){
            cycleStart = v;
            cycleEnd = u;
            return true;
        }
        
        
    }
    inStack[u] = 0;
    return false;
}
int main(){
    bool found = false;
    cin >> n;
    cin >> m;
    adj.resize(n+1);
    parent.resize(n+1);
    visited.assign(n+1, false);
    inStack.resize(n+1);
    for (int i = 0; i <m; i++){
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
    }
    for (int i = 1; i <= n ;i++){
        if (!visited[i]){
            if (dfs(i)){
                found = true;
                break;
            }
        }
    }

    if (!found){
        cout << "IMPOSSIBLE" <<endl;
    }else{
        vector<int> cycle;
        cycle.push_back(cycleStart);
        int curr = cycleEnd;
        while (curr != cycleStart){
            cycle.push_back(curr);
            curr = parent[curr];
        }
        cycle.push_back(cycleStart);
        reverse(cycle.begin(), cycle.end());
        int cycleSize = cycle.size();
        cout << cycleSize << endl;
        for (int j = 0; j < cycleSize ; j++){
            cout << cycle[j] << " " ;
        }
        cout << endl;
    }
    return 0;
}
