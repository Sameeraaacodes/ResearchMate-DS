#include "graph.h"
#include <iostream>
using namespace std;

Graph::Graph() {
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            adj[i][j] = 0;
}

bool Graph::isValidVertex(int v) {
    return v >= 0 && v < 5;
}

void Graph::getAdjacencyMatrix(int matrix[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            matrix[i][j] = adj[i][j];
        }
    }
}

void Graph::addConnection(int a, int b) {
    if (!isValidVertex(a) || !isValidVertex(b)) {
        cout << "Invalid paper index. Use 0 to 4." << endl;
        return;
    }

    adj[a][b] = 1;
    adj[b][a] = 1;   // undirected: connection goes both ways
}

void Graph::display() {
    cout << "Research Paper Connections:\n";

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++)
            cout << adj[i][j] << " ";

        cout << endl;
    }
}

void Graph::showRelated(int paper) {
    if (!isValidVertex(paper)) {
        cout << "Invalid paper index. Use 0 to 4." << endl;
        return;
    }

    cout << "Related papers to Paper " << paper << ": ";

    for (int i = 0; i < 5; i++) {
        if (adj[paper][i] == 1)
            cout << i << " ";
    }

    cout << endl;
}