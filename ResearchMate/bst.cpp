#include "BST.h"
#include <iostream>
using namespace std;

// Note: the return type is written BST::Node* because Node is nested inside BST.

BST::Node* BST::insertNode(Node* p, int id, string title) {
    if (p == NULL) {
        return new Node(id, title);
    }

    if (id < p->id) {
        p->left = insertNode(p->left, id, title);
    }
    else if (id > p->id) {
        p->right = insertNode(p->right, id, title);
    }

    return p;
}

BST::Node* BST::searchNode(Node* p, int id) {
    if (p == NULL || p->id == id) {
        return p;
    }

    if (id < p->id) {
        return searchNode(p->left, id);
    }

    return searchNode(p->right, id);
}

BST::Node* BST::findMin(Node* p) {
    while (p != NULL && p->left != NULL) {
        p = p->left;
    }
    return p;
}

BST::Node* BST::findMax(Node* p) {
    while (p != NULL && p->right != NULL) {
        p = p->right;
    }
    return p;
}

BST::Node* BST::deleteNode(Node* p, int id) {
    if (p == NULL) {
        return NULL;
    }

    if (id < p->id) {
        p->left = deleteNode(p->left, id);
    }
    else if (id > p->id) {
        p->right = deleteNode(p->right, id);
    }
    else {
        // Case 1: leaf
        if (p->left == NULL && p->right == NULL) {
            delete p;
            return NULL;
        }
        // Case 2: one child
        else if (p->left == NULL) {
            Node* temp = p->right;
            delete p;
            return temp;
        }
        else if (p->right == NULL) {
            Node* temp = p->left;
            delete p;
            return temp;
        }

        // Case 3: two children - replace with inorder successor
        Node* temp = findMin(p->right);

        p->id = temp->id;
        p->title = temp->title;

        p->right = deleteNode(p->right, temp->id);
    }

    return p;
}

void BST::inorder(Node* p) {
    if (p == NULL) {
        return;
    }

    inorder(p->left);
    cout << p->id << " - " << p->title << endl;
    inorder(p->right);
}

void BST::preorder(Node* p) {
    if (p == NULL) {
        return;
    }

    cout << p->id << " - " << p->title << endl;
    preorder(p->left);
    preorder(p->right);
}

void BST::postorder(Node* p) {
    if (p == NULL) {
        return;
    }

    postorder(p->left);
    postorder(p->right);
    cout << p->id << " - " << p->title << endl;
}

void BST::clearTree(Node* p) {
    if (p == NULL) {
        return;
    }

    clearTree(p->left);
    clearTree(p->right);
    delete p;
}

BST::BST() {
    root = NULL;
}

BST::~BST() {
    clearTree(root);
}

void BST::insert(int id, string title) {
    if (searchNode(root, id) != NULL) {
        cout << "Paper ID already exists!" << endl;
        return;
    }

    root = insertNode(root, id, title);
    cout << "Paper inserted successfully." << endl;
}

void BST::search(int id) {
    Node* result = searchNode(root, id);

    if (result == NULL) {
        cout << "Paper Not Found." << endl;
    }
    else {
        cout << "Paper Found: " << result->title << endl;
    }
}

void BST::deletePaper(int id) {
    if (searchNode(root, id) == NULL) {
        cout << "Paper Not Found." << endl;
        return;
    }

    root = deleteNode(root, id);
    cout << "Paper deleted successfully." << endl;
}

void BST::displayInorder() {
    cout << "\nPapers in Sorted Order:\n";
    inorder(root);
}

void BST::displayPreorder() {
    cout << "\nPreorder Traversal:\n";
    preorder(root);
}

void BST::displayPostorder() {
    cout << "\nPostorder Traversal:\n";
    postorder(root);
}

void BST::displayMin() {
    Node* p = findMin(root);

    if (p == NULL) {
        cout << "Tree is empty." << endl;
    }
    else {
        cout << "Smallest Paper ID: " << p->id << " - " << p->title << endl;
    }
}

void BST::displayMax() {
    Node* p = findMax(root);

    if (p == NULL) {
        cout << "Tree is empty." << endl;
    }
    else {
        cout << "Largest Paper ID: " << p->id << " - " << p->title << endl;
    }
}
bool BST::contains(int id) {
    return searchNode(root, id) != NULL;
}