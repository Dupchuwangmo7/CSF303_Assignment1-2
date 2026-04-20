
#include <iostream>
#include <vector>
#include <climits>   
using namespace std;

struct Edge {
    int u, v, w;   
};

void bellmanFord(int V, int E, int src, vector<Edge>& edges) {
   
    vector<long long> dist(V, LLONG_MAX);
    dist[src] = 0;

    
    for (int i = 0; i < V - 1; i++) {
        for (auto& e : edges) {
            if (dist[e.u] != LLONG_MAX && dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
            }
        }
    }
    
    bool hasNegCycle = false;
    for (auto& e : edges) {
        if (dist[e.u] != LLONG_MAX && dist[e.u] + e.w < dist[e.v]) {
            hasNegCycle = true;
            break;
        }
    }
   
    if (hasNegCycle) {
        cout << "Negative weight cycle detected! Shortest paths undefined." << endl;
    } else {
        cout << "Shortest distances from source vertex " << src << ":" << endl;
        for (int i = 0; i < V; i++) {
            cout << "  Vertex " << i << " : ";
            if (dist[i] == LLONG_MAX) cout << "Unreachable";
            else cout << dist[i];
            cout << endl;
        }
    }
}

int main() {
    int V, E;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    vector<Edge> edges(E);
    cout << "Enter each edge as: u v w" << endl;
    for (int i = 0; i < E; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }

    int src;
    cout << "Enter source vertex: ";
    cin >> src;

    bellmanFord(V, E, src, edges);
    return 0;
}