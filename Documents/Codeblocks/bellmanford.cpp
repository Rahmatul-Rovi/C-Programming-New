#include <iostream>
#include <vector>
using namespace std;

const int INF = 1e9; // A large number to represent infinity

int main() {
    int V, E;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    // Store edges as (u, v, weight)
    vector<tuple<int, int, int>> edges;

    cout << "Enter edges in format (u v weight):" << endl;
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        edges.push_back({u, v, w});
    }

    int start;
    cout << "Enter starting node: ";
    cin >> start;

    vector<int> dist(V, INF);
    dist[start] = 0;

    // Relax all edges V-1 times
    for (int i = 1; i < V; i++) {
        for (auto [u, v, w] : edges) {
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }

    // Check for negative weight cycles
    bool hasNegativeCycle = false;
    for (auto [u, v, w] : edges) {
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            hasNegativeCycle = true;
            break;
        }
    }

    if (hasNegativeCycle) {
        cout << "Graph contains a negative weight cycle." << endl;
    } else {
        cout << "Shortest distances from node " << start << ":\n";
        for (int i = 0; i < V; i++) {
            if (dist[i] == INF)
                cout << "Node " << i << ": Unreachable\n";
            else
                cout << "Node " << i << ": " << dist[i] << endl;
        }
    }

    return 0;
}
