#include "hashtable.h"
#include <iostream>
using namespace std;

HashTable::HashTable() {
    count = 0;
    for (int i = 0; i < 10; i++) {
        id[i] = -1;
        title[i] = "";
    }
}

int HashTable::hashFunction(int key) {
    return key % 10;
}

void HashTable::insert(int key, string name) {
    if (key < 0) {
        cout << "Paper ID must be 0 or greater." << endl;
        return;
    }

    if (count == 10) {
        cout << "Hash table is full!" << endl;
        return;
    }

    int index = hashFunction(key);

    // linear probing; also detects duplicate IDs
    while (id[index] != -1) {
        if (id[index] == key) {
            cout << "Paper ID already exists!" << endl;
            return;
        }
        index = (index + 1) % 10;
    }

    id[index] = key;
    title[index] = name;
    count++;
    cout << "Paper inserted successfully." << endl;
}

void HashTable::search(int key) {
    int index = hashFunction(key);
    int start = index;

    while (id[index] != -1) {
        if (id[index] == key) {
            cout << "Paper Found: " << title[index] << endl;
            return;
        }

        index = (index + 1) % 10;

        if (index == start)
            break;
    }

    cout << "Paper Not Found" << endl;
}


bool HashTable::contains(int key) {
    for (int i = 0; i < 10; i++) {
        if (id[i] == key) {
            return true;
        }
    }
    return false;
}

bool HashTable::isFull() {
    return count == 10;
}
