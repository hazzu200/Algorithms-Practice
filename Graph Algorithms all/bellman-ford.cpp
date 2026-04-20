#include <iostream>
#include <vector>
#include <climits>

using namespace std;

struct Edge
{
    int u, v, w;
    Edge(int u, int v, int w) : u(u), v(v), w(w) {}
};
struct Vertex
{
    int id;
    int distance;
    int parent;

    Vertex(int i)
    {
        id = i;
        distance = INT_MAX;
        parent = -1;
    }
};

bool bellmanFord(vector<Edge> &edges, int &src, int &n, vector<Vertex> &nodes)
{
    nodes[src].distance = 0;
    for (int i = 0; i < n - 1; i++)
    {
        /* code */
        for (Edge &e : edges)
        {
            int u = e.u;
            int w = e.w;
            int v = e.v;
            if (nodes[u].distance != INT_MAX && nodes[u].distance + w < nodes[v].distance)
            {
                /* code */
                nodes[v].distance = nodes[u].distance + w;
                nodes[v].parent = u;
            }

            /* code */
        }
    }
    for (Edge &e : edges)
    {
        /* code */
        int u = e.u;
        int v = e.v;
        int w = e.w;

        if (nodes[u].distance != INT_MAX && nodes[u].distance + w < nodes[v].distance)
        {
            /* code */
            return false;
        }
    }
    return true;
}

int main()
{
    vector<Edge> edges;
    vector<Vertex> nodes;

    int n = 7;
    int src = 1;
    // Add edges
    for (int i = 0; i < n; i++)
    {
        /* code */
        nodes.push_back(Vertex(i));
    }

    edges.push_back(Edge(1, 2, 6));
    edges.push_back(Edge(1, 3, 5));
    edges.push_back(Edge(2, 3, -2));
    edges.push_back(Edge(2, 4, 1));
    edges.push_back(Edge(3, 5, 3));
    edges.push_back(Edge(4, 5, 2));

    // Optional: Print the edges
    cout << bellmanFord(edges, src, n, nodes) << endl;
    return 0;
}
