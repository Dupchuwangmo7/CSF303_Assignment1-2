
#include <iostream>
#include <vector>
#include <climits>

using namespace std;

const long long INF = 1e18;

void floydWarshall(int V, vector<vector<long long>>& dist) {
    // Core algorithm: try every intermediate vertex k
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }

    // Detect negative cycles: if dist[i][i] < 0, vertex i is on a negative cycle
    bool hasNegCycle = false;
    for (int i = 0; i < V; i++) {
        if (dist[i][i] < 0) {
            hasNegCycle = true;
            cout << "Negative cycle detected involving vertex " << i << "!" << endl;
        }
    }

    if (!hasNegCycle) {
        cout << "\nAll-Pairs Shortest Path Distance Matrix:" << endl;
        cout << "     ";
        for (int j = 0; j < V; j++) cout << "V" << j << "      ";
        cout << endl;

        for (int i = 0; i < V; i++) {
            cout << "V" << i << "  ";
            for (int j = 0; j < V; j++) {
                if (dist[i][j] == INF) cout << "INF     ";
                else cout << dist[i][j] << "       ";
            }
            cout << endl;
        }
    }
}

int main() {
    int V, E;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

   
    vector<vector<long long>> dist(V, vector<long long>(V, INF));
    for (int i = 0; i < V; i++) dist[i][i] = 0;  // distance to self = 0

    cout << "Enter each edge as: u v w" << endl;
    for (int i = 0; i < E; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        dist[u][v] = min(dist[u][v], w);
    }

    floydWarshall(V, dist);
    return 0;
}
