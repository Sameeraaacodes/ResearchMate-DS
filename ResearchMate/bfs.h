#pragma once
#include <string>
using namespace std;

class BFS {
private:
    bool visited[5];

public:
    BFS();
    void resetVisited();
    void search(int adj[5][5], string names[5], int start);
};