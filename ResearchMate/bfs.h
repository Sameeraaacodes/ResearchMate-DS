#pragma once

class BFS {
private:
    bool visited[5];

public:
    BFS();
    void resetVisited();
    void search(int adj[5][5], int start);
};