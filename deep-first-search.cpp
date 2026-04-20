#include <iostream>
#include <vector>

using namespace std;

struct Vertex {
    int id;
    string color;
    int parent;
    int d;
    int f;

    Vertex(int i) {
        this->id = i;
        color = "WHITE";
        
        parent = -1;
        d = -1;
        f = -1;
        
    }
};



    class Graph {
    public:
        vector<Vertex> vertices;
        vector<vector<int>> adjList;
        
        int n;
        int time = 0;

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

        void DFS_VISIT(Vertex& u) {
            time = time + 1;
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
            time = time + 1;
            u.f = time;
        }

        void DFS() {
            for (Vertex& u : vertices) {
                if (u.color == "WHITE") {
                    DFS_VISIT(u);
                }
            }
        }
    };

    int main() {
        Graph g(6);
        g.addEdge(0, 1);
        g.addEdge(0, 2);
        g.addEdge(1, 3);
        g.addEdge(2, 4);
        g.addEdge(2, 5);

        g.DFS();

        for (const Vertex& v : g.vertices) {
            cout << "Vertex =  " << v.id << " ";
            cout << "Discovery Time = " << v.d << " ";
            cout << "Found Time = " << v.f << " ";
            cout << "Parent = " << v.parent << endl;
        }

        return 0;
    }