#include <vector>
#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

void bfs(int& src, vector<vector<int>>& graph, int& dest, vector<int>& parent, vector<bool>& visited, vector<int>& distance , bool& found){
    visited[src] = true;
    parent[src] = -1;
    distance[src] = 1;

    queue<int> Q;
    Q.push(src);

    while(!Q.empty()){
        int u = Q.front() ; Q.pop();
        for (int v: graph[u])
        {
            /* code */
            if (!visited[v])
            {
                /* code */
                visited[v] = true;
                distance[v] = distance[u] +1;
                parent[v] = u;
                distance[v] = distance[u] +1;
                parent[v] = u;
                Q.push(v);
                
                if (v == dest)
                {
                    /* code */
                    found = true;
                    return;
                }
                

            }
               
                
            
            
        }

    }
    
}
void solution(vector<int>& parent , vector<int>& distance, bool& found, int& dest){
    if (!found)
    {
        /* code */
        cout << "IMPOSSIBLE" << endl;
        return;
    }

    cout << distance[dest] << endl;
    vector<int> ans ;
    int i = dest;
    while (i != -1)
    {
        /* code */
        ans.push_back(i);
        i = parent[i];
    }
    reverse(ans.begin(), ans.end());

    for (int x : ans){
        cout << x << " ";
    }
    cout <<endl;
    
    
    
}

int main(){
    int n ; 
    int m ;
    cin >> n >> m ;
    int source = 1;
    bool found = false;
    vector<vector<int>> graph(n+1);
    vector<bool> visited (n+1);
    vector<int> parent (n+1, -1);
    vector<int> distance(n+1, -1);

    for (int i = 0; i < m; i++)
    {
        /* code */
        int u ; 
        int v ; 
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }
    bfs(source, graph , n, parent, visited, distance , found);
    solution(parent, distance, found, n);
    
    
    return 0;
}