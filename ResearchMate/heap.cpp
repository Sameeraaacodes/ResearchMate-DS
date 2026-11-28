#include "Heap.h"
#include <iostream>
#include <utility>
using namespace std;

Heap::Heap() {
    size = 0;
}

void Heap::heapifyUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (score[index] > score[parent]) {
            swap(score[index], score[parent]);
            swap(title[index], title[parent]);
            index = parent;
        }
        else {
            break;
        }
    }
}

void Heap::heapifyDown(int index) {
    while (true) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < size && score[left] > score[largest]) {
            largest = left;
        }

        if (right < size && score[right] > score[largest]) {
            largest = right;
        }

        if (largest != index) {
            swap(score[index], score[largest]);
            swap(title[index], title[largest]);
            index = largest;
        }
        else {
            break;
        }
    }
}

void Heap::insert(int paperScore, string paperTitle, bool show) {
    if (size == 10) {
        cout << "Heap is full!" << endl;
        return;
    }

    score[size] = paperScore;
    title[size] = paperTitle;

    heapifyUp(size);
    size++;

    if (show)
        cout << "Paper inserted successfully." << endl;
}

void Heap::displayTopPaper() {
    if (size == 0) {
        cout << "Heap is empty." << endl;
        return;
    }

    cout << "Highest Priority Paper: "
        << title[0] << " (Score: " << score[0] << ")" << endl;
}

void Heap::extractMax() {
    if (size == 0) {
        cout << "Heap is empty." << endl;
        return;
    }

    cout << "Removed Paper: " << title[0]
        << " (Score: " << score[0] << ")" << endl;

    score[0] = score[size - 1];
    title[0] = title[size - 1];

    size--;

    if (size > 0) {
        heapifyDown(0);
    }
}

void Heap::display() {
    if (size == 0) {
        cout << "Heap is empty." << endl;
        return;
    }

    cout << "\nResearch Papers by Heap Array:\n";

    for (int i = 0; i < size; i++) {
        cout << title[i] << " - Score: " << score[i] << endl;
    }
}

int Heap::getSize() {
    return size;
}

bool Heap::isEmpty() {
    return size == 0;
}

void Heap::displayRanked() {
    Heap copy = *this;      // work on a copy so this heap is untouched
    int rank = 1;

    while (copy.size > 0) {
        cout << rank++ << ". " << copy.title[0]
            << " (Score: " << copy.score[0] << ")" << endl;

        copy.score[0] = copy.score[copy.size - 1];   // same steps as extractMax
        copy.title[0] = copy.title[copy.size - 1];
        copy.size--;

        if (copy.size > 0)
            copy.heapifyDown(0);
    }
}