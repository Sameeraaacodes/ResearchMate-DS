# ResearchMate – AI-Powered Research Paper Explorer

A C++ Data Structures and Algorithms project that organizes research papers and explores relationships between them using fundamental data structures and graph algorithms. ResearchMate provides an interactive desktop interface built with Dear ImGui, GLFW, and OpenGL.

---

## Overview

ResearchMate is designed to demonstrate how different data structures and algorithms can be applied to research paper management and exploration.

The application stores research paper information, represents relationships between papers, explores connected papers through graph traversal algorithms, searches papers efficiently, and prioritizes papers according to their relevance scores.

The project integrates six core data structures:

- Graph
- Breadth-First Search (BFS)
- Depth-First Search (DFS)
- Hash Table
- Binary Search Tree (BST)
- Max Heap

A graphical user interface allows users to interact with these implementations through separate sections without using a traditional console menu.

## Features

- Interactive desktop GUI with a dark theme and green accents.
- Dashboard displaying application information and paper statistics.
- Graph visualization showing relationships between research papers.
- Add connections between existing graph vertices.
- Explore connected papers using BFS and DFS.
- Search papers using a Hash Table with linear probing.
- Insert, search, and delete papers using a Binary Search Tree.
- Display BST traversals and find minimum and maximum paper IDs.
- Prioritize papers using a Max Heap.
- Insert papers and extract the highest-priority paper.
- Display papers in heap-array order and ranked order.
- Input validation for paper IDs, titles, and relevance scores.

---

## Data Structures and Algorithms

### 1. Graph

The Graph module represents relationships between research papers using an adjacency matrix.

**Implementation:**
- Uses a 5 × 5 adjacency matrix.
- Each vertex represents a research paper.
- An edge represents a connection between two papers.
- Stores the paper title and two tags for each vertex.
- Connections are undirected.

**Functionalities:**
- Add a connection between two papers.
- Display the adjacency matrix.
- Display papers directly related to a selected paper.
- Store and retrieve paper titles and tags.
- Check whether two papers are related through a direct connection or shared tags.

### 2. Breadth-First Search (BFS)

BFS explores connected research papers level by level, starting from a selected vertex.

**Implementation:**
- Uses a queue to manage vertices waiting to be explored.
- Uses a visited array to prevent repeated visits.
- Resets visited information before each traversal.

**Functionalities:**
- Select a starting vertex.
- Explore directly connected papers before moving to the next level.
- Display the traversal results.

### 3. Depth-First Search (DFS)

DFS explores a graph by following one path as deeply as possible before backtracking.

**Implementation:**
- Uses recursion.
- Maintains a visited array.
- Resets visited information before traversal.
- Uses `searchAll()` to ensure that disconnected components are also explored.

**Functionalities:**
- Explore research paper connections recursively.
- Display the DFS traversal.
- Visit all graph components, including disconnected vertices.

### 4. Hash Table

The Hash Table provides paper lookup using paper IDs as keys.

**Implementation:**
- Uses arrays of size 10.
- Uses the modulo hash function:

  `hashIndex = paperID % 10`

- Handles collisions using linear probing.
- Tracks the number of occupied positions.

**Functionalities:**
- Insert a paper.
- Search for a paper by ID.
- Check whether a paper ID already exists.
- Check whether the Hash Table is full.
- Handle duplicate IDs and full-table conditions.

### 5. Binary Search Tree (BST)

The Binary Search Tree organizes research papers according to their IDs.

Each node stores:
- Paper ID
- Paper title
- Pointer to the left child
- Pointer to the right child

**Implementation:**
- Smaller IDs are stored in the left subtree.
- Larger IDs are stored in the right subtree.
- Uses recursive insertion, searching, and deletion.
- Handles all three BST deletion cases:
  - Leaf node
  - Node with one child
  - Node with two children

**Functionalities:**
- Insert a paper.
- Search for a paper by ID.
- Delete a paper.
- Display Inorder traversal.
- Display Preorder traversal.
- Display Postorder traversal.
- Find the minimum paper ID.
- Find the maximum paper ID.
- Check whether an ID exists.

### 6. Max Heap

The Max Heap prioritizes research papers according to their relevance scores.

Each heap entry stores:
- Paper title
- Relevance score

**Implementation:**
- Uses arrays with a maximum capacity of 10.
- Maintains the Max Heap property.
- Uses `heapifyUp()` after insertion.
- Uses `heapifyDown()` after extracting the maximum.
- The paper with the highest score remains at the root.

**Functionalities:**
- Insert a paper with a relevance score.
- Display the highest-priority paper.
- Extract the maximum-priority paper.
- Display the heap array.
- Display papers in ranked order without modifying the original heap.
- Check whether the heap is empty.
- Retrieve the current heap size.

---

## Graphical User Interface

ResearchMate uses Dear ImGui to provide an interactive desktop application.

The interface includes a sidebar with seven sections:

| Section | Purpose |
|---|---|
| Dashboard | Application overview and paper statistics |
| Graph Explorer | Visualize paper connections and manage graph edges |
| BFS | Run Breadth-First Search |
| DFS | Run Depth-First Search |
| Hash Table | Search and insert research papers |
| Binary Search Tree | Search, delete, and perform BST traversals |
| Max Heap | Insert, prioritize, and extract papers |

### GUI Design

- Dark interface with emerald-green accents.
- Sidebar-based navigation.
- Interactive buttons, sliders, and input fields.
- Graph visualization using nodes and connecting lines.
- Dedicated result panels for displaying operation output.
- Resizable desktop window.

### GUI Technologies

- Dear ImGui – Immediate-mode graphical user interface.
- GLFW – Window creation and input handling.
- OpenGL 3 – Graphics rendering.

---

## Sample Data

The application initializes with five sample research papers.

| Paper ID | Research Paper | Relevance Score |
|---|---|---:|
| 101 | Machine Learning | 95 |
| 102 | Artificial Intelligence | 85 |
| 103 | Deep Learning | 70 |
| 104 | Data Science | 60 |
| 105 | Neural Networks | 80 |

### Initial Graph Connections

The graph is initialized with the following connections:

- Machine Learning ↔ Artificial Intelligence
- Machine Learning ↔ Deep Learning
- Artificial Intelligence ↔ Data Science
- Deep Learning ↔ Neural Networks

### Paper Tags

| Research Paper | Tag 1 | Tag 2 |
|---|---|---|
| Machine Learning | AI | Learning |
| Artificial Intelligence | AI | Reasoning |
| Deep Learning | Learning | Vision |
| Data Science | Data | Reasoning |
| Neural Networks | Learning | Vision |

---

## Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core programming language |
| C++20 | Language standard |
| Dear ImGui | GUI development |
| GLFW 3.4 | Window and input management |
| OpenGL 3 | Graphics rendering |
| CMake | Project configuration and build system |
| Git & GitHub | Version control and collaboration |
| Visual Studio | Development environment |

---

## Project Structure

```text
ResearchMate-DS/
│
├── ResearchMate/
│   │
│   ├── main.cpp
│   │
│   ├── graph.h
│   ├── graph.cpp
│   │
│   ├── bfs.h
│   ├── bfs.cpp
│   │
│   ├── dfs.h
│   ├── dfs.cpp
│   │
│   ├── hashtable.h
│   ├── hashtable.cpp
│   │
│   ├── BST.h
│   ├── bst.cpp
│   │
│   ├── HEAP.h
│   ├── heap.cpp
│   │
│   ├── CMakeLists.txt
│   └── ...
│
└── README.md
```

Dear ImGui and GLFW are fetched automatically by CMake during project configuration. They do not need to be manually added to the source directory.

---

## Installation and Setup

### Prerequisites

Install the following tools before building the project:

1. Visual Studio 2022 or newer.
2. Desktop development with C++ workload.
3. CMake 3.20 or newer.
4. Git installed and available in PATH.
5. Internet connection for downloading the required libraries during the first configuration.

### 1. Clone the Repository

Open a terminal and run:

```bash
git clone https://github.com/Sameeraaacodes/ResearchMate-DS.git
```

Navigate to the project directory:

```bash
cd ResearchMate-DS/ResearchMate
```

### 2. Open the Project

1. Launch Visual Studio.
2. Select **File → Open → Folder**.
3. Select the `ResearchMate` directory containing `CMakeLists.txt`.
4. Allow Visual Studio to configure the CMake project.

### 3. Configure Dependencies

CMake automatically downloads:

- GLFW 3.4
- Dear ImGui v1.91.9b

The first configuration requires an internet connection and Git.

### 4. Build the Application

After configuration completes:

1. Select the `ResearchMate` executable target.
2. Select the Debug or Release configuration.
3. Choose **Build → Build All**.
4. Wait for compilation to complete.

### 5. Run the Application

Press **F5** or select **Debug → Start Debugging** to launch ResearchMate.

---

## How to Use ResearchMate

1. Launch the application to open the Dashboard.
2. Use the sidebar to navigate between the six data-structure modules.
3. Open Graph Explorer to view connections, inspect related papers, or add a connection.
4. Use BFS and DFS to explore the graph.
5. Open Hash Table to search for existing paper IDs or add a new paper.
6. Use the BST section to search, delete, and perform tree traversals.
7. Open Max Heap to insert papers, view the highest-priority paper, extract the maximum, or display ranked papers.

### Adding a New Paper

From the Hash Table section:

1. Enter a new paper ID.
2. Enter the paper title.
3. Enter a relevance score between 0 and 100.
4. Select **Add paper to all records**.

The application inserts the paper into the Hash Table, BST, and Max Heap after checking for duplicate IDs and available capacity.

---

## Project Limitations

- The graph currently supports five vertices.
- The Hash Table has a maximum capacity of ten entries.
- The Max Heap has a maximum capacity of ten entries.
- Paper relationships in the graph are initialized separately from papers added through the Hash Table interface.
- Deletion from the BST and extraction from the Heap operate on their respective data structures; they do not automatically synchronize changes across all structures.
- The application uses predefined sample data and does not currently include persistent database storage.
- Changes made during an application session are not saved permanently after closing the application.

---

## Team Contributions

ResearchMate was developed as a collaborative Data Structures and Algorithms project.

The implementation was divided among team members:

**Member 1**
- Graph
- Breadth-First Search (BFS)
- Hash Table

**Member 2**
- Depth-First Search (DFS)
- Binary Search Tree (BST)
- Max Heap

**Team Integration**
- Integration of all data structures.
- Graphical user interface development.
- Application testing and project documentation.

---

## Learning Objectives

This project demonstrates practical applications of fundamental Data Structures and Algorithms concepts:

- Graph representation using adjacency matrices.
- Graph traversal using BFS and DFS.
- Collision handling using linear probing.
- Binary Search Tree operations and deletion cases.
- Max Heap insertion, extraction, and heapify operations.
- Integration of multiple data structures in a single C++ application.
- Development of a graphical interface for a data-structure-based application.

---

## Future Improvements

- Support for dynamically adding and removing graph vertices.
- Synchronization of paper records across all data structures.
- Persistent storage using files or a database.
- Advanced paper recommendation and filtering.
- Improved graph visualization and interaction.
- Importing and managing actual research paper metadata.
- More detailed search and sorting functionality.

---

## Repository

**GitHub:** https://github.com/Sameeraaacodes/ResearchMate-DS

---

## Acknowledgements

Developed as a university Data Structures and Algorithms project to demonstrate the practical use of fundamental data structures and algorithms in a research paper exploration system.

**ResearchMate – Explore. Connect. Discover.**