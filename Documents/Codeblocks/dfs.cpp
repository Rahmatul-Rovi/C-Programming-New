#include <iostream>
#include <vector>
using namespace std;

void dfs(int node, vector<vector<int>> &adj, vector<bool> &visited) {
    visited[node] = true;
    cout << node << " ";

    for (int neighbor : adj[node]) {
        if (!visited[neighbor]) {
            dfs(neighbor, adj, visited);
        }
    }
}

int main() {
    int V, E;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    vector<vector<int>> adj(V);
    cout << "Enter edges (u v):" << endl;
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<bool> visited(V, false);
    int start;
    cout << "Enter starting node for DFS: ";
    cin >> start;

    cout << "DFS traversal: ";
    dfs(start, adj, visited);
    cout << endl;

    return 0;
}

/*Enter number of vertices and edges: 6 5
Enter edges (u v):
0 1
0 2
1 3
1 4
2 5
Enter starting node for DFS: 0
*/
