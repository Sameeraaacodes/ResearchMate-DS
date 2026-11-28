#include "Graph.h"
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
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            matrix[i][j] = adj[i][j];
}

void Graph::addConnection(int a, int b) {
    if (!isValidVertex(a) || !isValidVertex(b)) {
        cout << "Invalid paper index. Use 0 to 4." << endl;
        return;
    }
    adj[a][b] = 1;
    adj[b][a] = 1;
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
    cout << "Papers related to " << title[paper] << ":\n";
    for (int i = 0; i < 5; i++)
        if (adj[paper][i] == 1)
            cout << "  - " << title[i] << endl;
}

void Graph::getTitles(string t[5]) {
    for (int i = 0; i < 5; i++)
        t[i] = title[i];
}

void Graph::setPaper(int v, string t, string tag1, string tag2) {
    if (!isValidVertex(v)) return;
    title[v] = t;
    tag[v][0] = tag1;
    tag[v][1] = tag2;
}

string Graph::getTitle(int v) {
    if (!isValidVertex(v)) return "";
    return title[v];
}

void Graph::showTags() {
    cout << "Paper Tags:\n";
    for (int i = 0; i < 5; i++)
        cout << i << " " << title[i] << " [" << tag[i][0] << ", " << tag[i][1] << "]" << endl;
}
bool Graph::isRelated(int a, int b) {
    if (!isValidVertex(a) || !isValidVertex(b) || a == b)
        return false;

    if (adj[a][b] == 1)            // directly connected
        return true;

    for (int i = 0; i < 2; i++)    // shares a tag
        for (int j = 0; j < 2; j++)
            if (tag[a][i] == tag[b][j])
                return true;

    return false;
}