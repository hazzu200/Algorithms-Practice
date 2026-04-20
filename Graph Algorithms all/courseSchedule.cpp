// its a cses problem 


#include <bits/stdc++.h>

using namespace std;
int main(){

    int n , m;
    cin >> n >> m;
    vector<vector<int>> adjList(n+1);
    vector<int> inDegrees(n+1);

    for (int i = 0 ; i < m ; i++){
        int x, y;
        cin >> x >> y;
        adjList[x].push_back(y);
        inDegrees[y]++;
        
    }

    queue<int> q;
    vector<int> ans;
    for (int i = 1; i <=n ; i++){
        if (inDegrees[i] == 0){
            q.push(i);
        }
    }

    while (!q.empty()){
        int u  = q.front(); q.pop();
        ans.push_back(u);

        for (int& v: adjList[u]){
            inDegrees[v]--;
            if (inDegrees[v] == 0){
                q.push(v);
            }
        }
    }

    if ((int) ans.size() != n){
        cout << "IMPOSSIBLE" << endl;
    }else{
        for (int& x : ans){
            cout << x << " ";
        }
    }
    cout << endl;
    return 0;
}