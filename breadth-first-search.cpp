#include <iostream>   // for input/output (cin, cout)
#include <vector>     // for vector (dynamic array)
#include <queue>

using namespace std;

struct Vertex {
    int id;
    int d;
    string color;
    int parent;

    Vertex(int id) {
        this->id = id;
        color = "WHITE";
        d = -1;
        parent = -1;
    }
};

class Graph {
public:
    int n;
    vector<Vertex> vertices;
    vector<vector<int>> adjList;

    Graph(int n) {
        this->n = n;
        adjList.resize(n);
        for (int i = 0; i < n; i++) {
            vertices.push_back(Vertex(i));
        }
    }

    void addEdge(int u, int v) {
        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }

    void BFS(int s) {
        for (int i = 0; i < n; i++) {
            vertices[i].color = "WHITE";
            vertices[i].d = -1;
            vertices[i].parent = -1;
        }

        vertices[s].color = "GRAY";
        vertices[s].d = 0;
        vertices[s].parent = 0;

        queue<int> Q;
        Q.push(s);

        while (!Q.empty()) {
            int u = Q.front(); Q.pop();
            cout << "Processing Vertex : " << u << " distance: " << vertices[u].d << " \n";

            // Corrected for loop
            for (int v : adjList[u]) {
                if (vertices[v].color == "WHITE") {
                    vertices[v].color = "GRAY";
                    vertices[v].d = vertices[u].d + 1;
                    vertices[v].parent = u;
                    Q.push(v);
                }
            }
            vertices[u].color = "BLACK";
        }
    }

    void printBFS() {
        for (int i = 0; i < n; i++) {
            cout << "Vertex: " << i << " Distance = " << vertices[i].d << " Parent = " << vertices[i].parent << "\n";
        }
    }
};

int main() {
    Graph g(5);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(3, 4);

    cout << "Starting from vertex 0 \n";

    g.BFS(0);

    cout << "\nBFS result: \n";
    g.printBFS();

    return 0;
}
