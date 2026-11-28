#pragma once
#include <string>
using namespace std;

class DFS {
private:
    bool visited[5];
    void search(int adj[5][5], string names[5], int node);

public:
    DFS();
    void resetVisited();
    void searchAll(int adj[5][5], string names[5]);
};