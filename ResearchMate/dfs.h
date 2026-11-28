#pragma once

class DFS {
private:
    bool visited[5];
    void search(int adj[5][5], int node);   // recursive helper

public:
    DFS();
    void resetVisited();
    void searchAll(int adj[5][5]);
};