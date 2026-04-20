// KOSARAJUS ALGORITH

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Vertex {
    int id;
    int parent;
    int d;
    int f;
    string color;
    Vertex(int i) {
        color = "WHITE";
        f = -1;
        parent = -1;
        d = -1;
        this->id = i;
    }
};

class Graph {
public:
    vector<Vertex> vertices;
    vector<vector<int>> adjList;
    vector<vector<int>> tGraph;
    vector<int> finishOrder;
    int n;
    int time = 0;

    Graph(int n) {
        this->n = n;
        adjList.resize(n);
        tGraph.resize(n);
        for (int i = 0; i < n; i++) {
            vertices.push_back(Vertex(i));
        }
    }

    void addEdge(int u, int v) {
        adjList[u].push_back(v);
    }

    void DFS_VISIT(Vertex& u) {
        time++;
        u.d = time;
        u.color = "GRAY";
        for (int vIndex : adjList[u.id]) {
            Vertex& v = vertices[vIndex];
            if (v.color == "WHITE") {
                v.parent = u.id;
                DFS_VISIT(v);
            }
        }
        u.color = "BLACK";
        time++;
        u.f = time;
        finishOrder.push_back(u.id);
    }

    void DFS() {
        for (Vertex& u : vertices) {
            if (u.color == "WHITE") {
                DFS_VISIT(u);
            }
        }
    }

    void resetVertices() {
        for (Vertex& v : vertices) {
            v.color = "WHITE";
            v.parent = -1;
            v.d = -1;
            v.f = -1;
        }
        time = 0;
    }

    void transpose() {
        tGraph.clear();
        tGraph.resize(n);
        for (int u = 0; u < n; u++) {
            for (int v : adjList[u]) {
                tGraph[v].push_back(u);
            }
        }
    }

    void DFS_VISIT_Transpose(int u_id) {
        Vertex& u = vertices[u_id];
        u.color = "GRAY";
        cout << u.id << " ";
        for (int v_id : tGraph[u.id]) {
            Vertex& v = vertices[v_id];
            if (v.color == "WHITE") {
                v.parent = u.id;
                DFS_VISIT_Transpose(v.id);
            }
        }
        u.color = "BLACK";
    }

    void DFS_Transpose() {
        resetVertices();
        reverse(finishOrder.begin(), finishOrder.end());
        for (int id : finishOrder) {
            if (vertices[id].color == "WHITE") {
                cout << "SCC: ";
                DFS_VISIT_Transpose(id);
                cout << endl;
            }
        }
    }
};

int main() {
    Graph g(5);

    g.addEdge(0, 2);
    g.addEdge(2, 1);
    g.addEdge(1, 0);
    g.addEdge(0, 3);
    g.addEdge(3, 4);

    g.DFS();
    g.transpose();
    g.DFS_Transpose();

    return 0;
}
