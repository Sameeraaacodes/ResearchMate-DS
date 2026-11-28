#include "dfs.h"
#include <iostream>
using namespace std;

DFS::DFS() {
    resetVisited();
}

void DFS::resetVisited() {
    for (int i = 0; i < 5; i++)
        visited[i] = false;
}

void DFS::search(int adj[5][5], int node) {
    visited[node] = true;
    cout << node << " ";

    // explore every unvisited neighbor of the current node
    for (int i = 0; i < 5; i++) {
        if (adj[node][i] == 1 && visited[i] == false) {
            search(adj, i);
        }
    }
}

void DFS::searchAll(int adj[5][5]) {
    resetVisited();

    cout << "DFS Research Paper Exploration: ";

    // start DFS from every unvisited vertex (handles disconnected graphs)
    for (int i = 0; i < 5; i++) {
        if (visited[i] == false) {
            search(adj, i);
        }
    }

    cout << endl;
}