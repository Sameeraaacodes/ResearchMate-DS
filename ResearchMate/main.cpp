#include <iostream>
#include <string>
#include <cstdlib>
#include <limits>
#include "graph.h"
#include "bfs.h"
#include "dfs.h"
#include "hashtable.h"
#include "BST.h"
#include "heap.h"
using namespace std;

// Reads an integer in [low, high]; re-asks until valid.
int readInt(string prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();                                              // clear error flag
        cin.ignore(numeric_limits<streamsize>::max(), '\n');      // discard bad input
        cout << "Invalid input. Enter a number from " << low << " to " << high << "." << endl;
    }
}

string readTitle() {
    string t;
    do {
        cout << "Enter paper title: ";
        getline(cin, t);
    } while (t.empty());
    return t;
}

void recommend(Graph& graph, int scores[], int v) {
    Heap temp;

    for (int i = 0; i < 5; i++)
        if (graph.isRelated(v, i))
            temp.insert(scores[i], graph.getTitle(i), false);

    if (temp.isEmpty()) {
        cout << "No recommendations found." << endl;
        return;
    }

    cout << "Recommended papers for " << graph.getTitle(v) << ":\n";
    temp.displayRanked();
}

void addPaper(HashTable& table, BST& tree, Heap& heap) {
    if (heap.getSize() == 10) {
        cout << "Storage is full (10 papers)." << endl;
        return;
    }

    int id = readInt("Enter paper ID (0-9999): ", 0, 9999);

    if (tree.contains(id)) {
        cout << "Paper ID already exists!" << endl;
        return;
    }

    string t = readTitle();
    int s = readInt("Enter relevance score (0-100): ", 0, 100);

    table.insert(id, t);
    tree.insert(id, t);
    heap.insert(s, t);
}

void connectPapers(Graph& graph) {
    int a = readInt("Enter first paper vertex (0-4): ", 0, 4);
    int b = readInt("Enter second paper vertex (0-4): ", 0, 4);

    if (a == b) {
        cout << "A paper cannot be connected to itself." << endl;
        return;
    }

    graph.addConnection(a, b);
    cout << graph.getTitle(a) << " is now connected to " << graph.getTitle(b) << "." << endl;
}

void showMenu() {
    cout << "\n========================================\n";
    cout << "           RESEARCHMATE\n";
    cout << "  AI-Powered Research Paper Explorer\n";
    cout << "========================================\n\n";
    cout << " 1. Display Research Paper Connections\n";
    cout << " 2. Show Directly Related Papers\n";
    cout << " 3. Explore Papers using BFS\n";
    cout << " 4. Explore Papers using DFS\n";
    cout << " 5. Insert Research Paper into Hash Table\n";
    cout << " 6. Search Research Paper using Hash Table\n";
    cout << " 7. Insert Research Paper into BST\n";
    cout << " 8. Search Research Paper using BST\n";
    cout << " 9. Delete Research Paper from BST\n";
    cout << "10. Display BST Inorder\n";
    cout << "11. Display BST Preorder\n";
    cout << "12. Display BST Postorder\n";
    cout << "13. Display Minimum Paper ID\n";
    cout << "14. Display Maximum Paper ID\n";
    cout << "15. Insert Paper into Max Heap\n";
    cout << "16. Display Highest Priority Paper\n";
    cout << "17. Extract Highest Priority Paper\n";
    cout << "18. Display Heap\n";
    cout << "19. Display Paper Tags\n";
    cout << "20. Recommend Related Papers\n";
    cout << "21. Add New Paper (Hash Table + BST + Heap)\n";
    cout << "22. Connect Two Papers\n";
    cout << " 0. Exit\n";
}

int main() {
    Graph graph;
    BFS bfs;
    DFS dfs;
    HashTable table;
    BST tree;
    Heap heap;

    // ---- Sample data (same five papers in every structure) ----
    // Vertex 0..4 = ML, AI, DL, DS, NN  ->  IDs 101..105
    graph.addConnection(0, 1);
    graph.addConnection(0, 2);
    graph.addConnection(1, 3);
    graph.addConnection(2, 4);

    graph.setPaper(0, "Machine Learning", "AI", "Learning");
    graph.setPaper(1, "Artificial Intelligence", "AI", "Reasoning");
    graph.setPaper(2, "Deep Learning", "Learning", "Vision");
    graph.setPaper(3, "Data Science", "Data", "Reasoning");
    graph.setPaper(4, "Neural Networks", "Learning", "Vision");

    int ids[5] = { 101, 102, 103, 104, 105 };
    string titles[5] = { "Machine Learning", "Artificial Intelligence",
                         "Deep Learning", "Data Science", "Neural Networks" };
    int scores[5] = { 95, 85, 70, 60, 80 };

    cout << "Loading sample data...\n";
    for (int i = 0; i < 5; i++) {
        table.insert(ids[i], titles[i]);
        tree.insert(ids[i], titles[i]);
        heap.insert(scores[i], titles[i]);
    }

    int adj[5][5];
    int choice;
    string names[5];
    system("cls");
    do {
        system("cls");
        showMenu();
        choice = readInt("\nEnter your choice: ", 0, 22);
        cout << endl;

        switch (choice) {
        case 1:
            graph.display();
            break;

        case 2:
            graph.showRelated(readInt("Enter paper vertex (0-4): ", 0, 4));
            break;

        case 3:
            graph.getAdjacencyMatrix(adj);
            graph.getTitles(names);
            bfs.search(adj, names, readInt("Enter start vertex (0-4): ", 0, 4));
            break;

        case 4:
            graph.getAdjacencyMatrix(adj);
            graph.getTitles(names);
            dfs.searchAll(adj, names);
            break;

        case 5: {
            int id = readInt("Enter paper ID (0-9999): ", 0, 9999);
            table.insert(id, readTitle());
            break;
        }

        case 6:
            table.search(readInt("Enter paper ID to search: ", 0, 9999));
            break;

        case 7: {
            int id = readInt("Enter paper ID (0-9999): ", 0, 9999);
            tree.insert(id, readTitle());
            break;
        }

        case 8:
            tree.search(readInt("Enter paper ID to search: ", 0, 9999));
            break;

        case 9:
            tree.deletePaper(readInt("Enter paper ID to delete: ", 0, 9999));
            break;

        case 10: tree.displayInorder();   break;
        case 11: tree.displayPreorder();  break;
        case 12: tree.displayPostorder(); break;
        case 13: tree.displayMin();       break;
        case 14: tree.displayMax();       break;

        case 15: {
            if (heap.getSize() == 10) {
                cout << "Heap is full!" << endl;
                break;
            }
            int s = readInt("Enter relevance score (0-100): ", 0, 100);
            heap.insert(s, readTitle());
            break;
        }

        case 16: heap.displayTopPaper(); break;
        case 17: heap.extractMax();      break;
        case 18: heap.display();         break;
        case 19: graph.showTags(); break;
        case 20:
            recommend(graph, scores, readInt("Enter paper vertex (0-4): ", 0, 4));
            break;
        case 21:
            addPaper(table, tree, heap);
            break;
        case 22:
            connectPapers(graph);
            break;

        case 0:
            cout << "Goodbye!" << endl;
            break;
        }
        if (choice != 0) {
            cout << "\nPress Enter to continue...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    } while (choice != 0);

    return 0;
}