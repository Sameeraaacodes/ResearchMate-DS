#include "bfs.h"
#include <iostream>
#include <queue>
using namespace std;

BFS::BFS() {
    resetVisited();
}

void BFS::resetVisited() {
    for (int i = 0; i < 5; i++)
        visited[i] = false;
}

void BFS::search(int adj[5][5], string names[5], int start) {
    if (start < 0 || start >= 5) {
        cout << "Invalid paper index. Use 0 to 4." << endl;
        return;
    }

    resetVisited();

    queue<int> q;
    visited[start] = true;
    q.push(start);

    cout << "BFS Research Paper Exploration:\n";

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        cout << "  - " << names[current] << endl;

        for (int i = 0; i < 5; i++) {
            if (adj[current][i] == 1 && visited[i] == false) {
                visited[i] = true;
                q.push(i);
            }
        }
    }
}