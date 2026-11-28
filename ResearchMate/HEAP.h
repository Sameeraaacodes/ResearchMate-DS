#pragma once
#include <string>
using namespace std;

class Heap {
private:
    int score[10];
    string title[10];
    int size;

    void heapifyUp(int index);
    void heapifyDown(int index);

public:
    Heap();
    void insert(int paperScore, string paperTitle, bool show = true);
    void displayTopPaper();
    void extractMax();
    void display();
    int getSize();
    bool isEmpty();
    void displayRanked();
};