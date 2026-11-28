#pragma once

class Graph {
private:
    int adj[5][5];                 // adjacency matrix: adj[a][b] == 1 means a and b are connected
    bool isValidVertex(int v);     // helper: true if 0 <= v < 5

public:
    Graph();
    void addConnection(int a, int b);
    void display();
    void showRelated(int paper);
    void getAdjacencyMatrix(int matrix[5][5]);
};