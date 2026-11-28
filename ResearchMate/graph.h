#pragma once
#include <string>
using namespace std;

class Graph {
private:
    int adj[5][5];
    string title[5];
    string tag[5][2];              // two tags per paper
    bool isValidVertex(int v);

public:
    Graph();
    void addConnection(int a, int b);
    void display();
    void showRelated(int paper);
    void getAdjacencyMatrix(int matrix[5][5]);

    void setPaper(int v, string t, string tag1, string tag2);
    string getTitle(int v);
    void showTags();
    void getTitles(string t[5]);
    bool isRelated(int a, int b);
};