#include <iostream>
using namespace std;

#define MAX_VERTICES 5

int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES];

void initializeGraph() {
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            adjacencyMatrix[i][j] = 0;
        }
    }
}

void addEdge(int start, int end) {
    adjacencyMatrix[start][end] = 1;
    adjacencyMatrix[end][start] = 1;
}

void displayMatrix() {
    for (int i = 0; i < MAX_VERTICES; i++) {
        for (int j = 0; j < MAX_VERTICES; j++) {
            cout << adjacencyMatrix[i][j] << " ";
        }
        cout << endl;
    }
}

int main() {
    initializeGraph();
    addEdge(0, 1);
    addEdge(0, 3);
    addEdge(1, 3);
    addEdge(2, 4);

    cout << "Adjacency Matrix:" << endl;
    displayMatrix();

    return 0;
}

