#pragma once
#include <string>
using namespace std;

class HashTable {
private:
    int id[10];
    string title[10];
    int count;                 // how many slots are used

public:
    HashTable();
    int hashFunction(int key);
    void insert(int key, string name);
    bool contains(int key);
    bool isFull();
    void search(int key);
};