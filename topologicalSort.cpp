#include <iostream>
using namespace std;
#include <vector>
#include <queue>
string tasks[] = {"Shirt" , "Underwear", "Comb", "WearingCap", "Pant"};
struct Vertex {
    string task;
    int id;
    int inDegrees;
    Vertex(int id, string task) {
        this->id = id;
        this->task = task;
        this->inDegrees = 0;
    }
};

class Graph {
    vector<Vertex> vertices;
    vector<vector<int>> adjacencyList;
    int n;

public:
    Graph(int n) {
        this->n = n;
        adjacencyList.resize(n);
        for (int i = 0; i < n; i++) {
            vertices.push_back(Vertex(i, tasks[i]));
        }
    }

    void addEdge(int u, int v) {
        adjacencyList[u].push_back(v);
        vertices[v].inDegrees++;
    }

    void topologicalSorting() {
        queue<int> Q;
        vector<int> topoOrder;

        // Add all vertices with inDegree 0 to the queue
        for (int i = 0; i < n; i++) {
            if (vertices[i].inDegrees == 0) {
                Q.push(i);
            }
        }

        // Perform topological sort
        while (!Q.empty()) {
            int u = Q.front();
            Q.pop();
            topoOrder.push_back(u);

            // Decrease inDegrees of neighbors and add them to the queue if their inDegree becomes 0
            for (int v : adjacencyList[u]) {
                vertices[v].inDegrees--;
                if (vertices[v].inDegrees == 0) {
                    Q.push(v);
                }
            }
        }

        // Check if the topological sort was successful
        if (topoOrder.size() == n) {
            cout << "Topologically sorted: ";
            for (int v : topoOrder) {
                cout << vertices[v].task << " ";
            }
            cout << endl;
        } else {
            cout << "Cycle detected, topological sorting not possible" << endl;
        }
    }
};

int main() {
    Graph g(5);
    g.addEdge(0,1);
    g.addEdge(2,3);
    g.addEdge(0,4);
    g.addEdge(1,4);;
    g.topologicalSorting();
    return 0;
}
