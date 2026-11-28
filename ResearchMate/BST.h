#pragma once
#include <string>
using namespace std;

class BST {
private:
    class Node {
    public:
        int id;
        string title;
        Node* left;
        Node* right;

        Node(int paperID, string paperTitle) {
            id = paperID;
            title = paperTitle;
            left = NULL;
            right = NULL;
        }
    };

    Node* root;

    Node* insertNode(Node* p, int id, string title);
    Node* searchNode(Node* p, int id);
    Node* findMin(Node* p);
    Node* findMax(Node* p);
    Node* deleteNode(Node* p, int id);
    void inorder(Node* p);
    void preorder(Node* p);
    void postorder(Node* p);
    void clearTree(Node* p);

public:
    BST();
    ~BST();
    void insert(int id, string title);
    void search(int id);
    void deletePaper(int id);
    void displayInorder();
    void displayPreorder();
    bool contains(int id);
    void displayPostorder();
    void displayMin();
    void displayMax();
};