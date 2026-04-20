#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Vertex {
    int id;
    int d;         // discovery time (or distance for BFS)
    string color;  // "WHITE", "GRAY", "BLACK"
    int parent;

    Vertex(int id) {
        this->id = id;
        this->d = -1;
        this->color = "WHITE";
        this->parent = -1;  // fixed: set member variable, not a local one
    }
};

class Graph {
public:
    vector<Vertex> vertices;
    vector<vector<int>> adjacencyList;
    int n;

    Graph(int n) {
        this->n = n;
        adjacencyList.resize(n);
        for (int i = 0; i < n; i++) {
            vertices.push_back(Vertex(i));
        }
    }

    void addEdge(int u, int v) {
        adjacencyList[u].push_back(v);
        adjacencyList[v].push_back(u); // if undirected
    }

    void printGraph() {
        for (int i = 0; i < n; i++) {
            cout << "Vertex " << i << " is connected to: ";
            for (int j : adjacencyList[i]) {
                cout << j << " ";
            }
            cout << endl;
        }
    }
};

int main() {
    Graph g(5);

    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(3, 4);

    g.printGraph(); // See the graph structure

    return 0;
}
