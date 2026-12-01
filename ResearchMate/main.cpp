
#include "graph.h"
#include "bfs.h"
#include "dfs.h"
#include "hashtable.h"
#include "BST.h"
#include "HEAP.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

#include <iostream>
#include <sstream>
#include <functional>
#include <string>
#include <cstring>

using namespace std;

string captureOutput(const function<void()>& operation) {
    ostringstream output;
    streambuf* oldBuffer = cout.rdbuf(output.rdbuf());
    operation();
    cout.rdbuf(oldBuffer);
    return output.str();
}

enum Page {
    Dashboard, GraphPage, BFSPage, DFSPage,
    HashPage, BSTPage, HeapPage
};

class ResearchMateApp {
public:
    Graph graph;
    BFS bfs;
    DFS dfs;
    HashTable hashTable;
    BST bst;
    Heap heap;

    Page page = Dashboard;
    string output = "Welcome to ResearchMate.";

    int selectedVertex = 0;
    int paperId = 106;
    int score = 75;
    int searchId = 101;
    int deleteId = 101;
    int firstVertex = 0;
    int secondVertex = 1;

    char titleInput[128] = "";

    ResearchMateApp() {
        graph.setPaper(0, "Machine Learning", "AI", "Learning");
        graph.setPaper(1, "Artificial Intelligence", "AI", "Reasoning");
        graph.setPaper(2, "Deep Learning", "Learning", "Vision");
        graph.setPaper(3, "Data Science", "Data", "Reasoning");
        graph.setPaper(4, "Neural Networks", "Learning", "Vision");

        graph.addConnection(0, 1);
        graph.addConnection(0, 2);
        graph.addConnection(1, 3);
        graph.addConnection(2, 4);

        int ids[5] = { 101, 102, 103, 104, 105 };

        string names[5] = {
            "Machine Learning",
            "Artificial Intelligence",
            "Deep Learning",
            "Data Science",
            "Neural Networks"
        };

        int scores[5] = { 95, 85, 70, 60, 80 };

        for (int i = 0; i < 5; i++) {
            hashTable.insert(ids[i], names[i]);
            bst.insert(ids[i], names[i]);
            heap.insert(scores[i], names[i], false);
        }
    }

    void addPaper() {
        string title = titleInput;

        if (title.empty()) {
            output = "Please enter a paper title.";
            return;
        }

        if (paperId < 0 || paperId > 9999) {
            output = "Invalid paper ID.";
            return;
        }

        if (score < 0 || score > 100) {
            output = "Score must be between 0 and 100.";
            return;
        }

        if (bst.contains(paperId) || hashTable.contains(paperId)) {
            output = "This paper ID already exists.";
            return;
        }

        if (hashTable.isFull() || heap.getSize() == 10) {
            output = "Storage is full.";
            return;
        }

        output = captureOutput([&]() {
            hashTable.insert(paperId, title);
            bst.insert(paperId, title);
            heap.insert(score, title);
            });

        titleInput[0] = '\0';
        paperId++;
    }
};


void setDarkStyle() {
    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();

    style.ScaleAllSizes(1.25f);

    style.WindowRounding = 10;
    style.FrameRounding = 7;
    style.ChildRounding = 10;

    style.WindowPadding = ImVec2(22, 20);
    style.FramePadding = ImVec2(14, 11);
    style.ItemSpacing = ImVec2(14, 14);
    style.ItemInnerSpacing = ImVec2(10, 8);

    ImVec4* colors = style.Colors;

    colors[ImGuiCol_WindowBg] =
        ImVec4(0.055f, 0.075f, 0.10f, 1);

    colors[ImGuiCol_ChildBg] =
        ImVec4(0.075f, 0.10f, 0.13f, 1);

    colors[ImGuiCol_FrameBg] =
        ImVec4(0.12f, 0.16f, 0.20f, 1);

    colors[ImGuiCol_Button] =
        ImVec4(0.07f, 0.42f, 0.34f, 1);

    colors[ImGuiCol_ButtonHovered] =
        ImVec4(0.09f, 0.53f, 0.42f, 1);

    colors[ImGuiCol_ButtonActive] =
        ImVec4(0.05f, 0.34f, 0.28f, 1);

    colors[ImGuiCol_CheckMark] =
        ImVec4(0.30f, 0.85f, 0.68f, 1);
}

void navButton(const char* label, Page target, Page& current) {
    if (ImGui::Button(label, ImVec2(-1, 48))) {
        current = target;
    }
}

void outputPanel(const string& output) {
    ImGui::Spacing();
    ImGui::TextColored(
        ImVec4(0.35f, 0.85f, 0.68f, 1),
        "RESULT"
    );

    ImGui::BeginChild("ResultPanel", ImVec2(0, 150), true);
    ImGui::TextWrapped("%s", output.c_str());
    ImGui::EndChild();
}

void drawGraph(Graph& graph) {
    ImGui::Text("Five-paper connection map");

    ImGui::BeginChild("GraphCanvas", ImVec2(0, 310), true);

    ImDrawList* draw = ImGui::GetWindowDrawList();

    ImVec2 origin = ImGui::GetCursorScreenPos();
    ImVec2 size = ImGui::GetContentRegionAvail();

    ImVec2 points[5] = {
        ImVec2(origin.x + size.x * 0.50f, origin.y + size.y * 0.18f),
        ImVec2(origin.x + size.x * 0.22f, origin.y + size.y * 0.43f),
        ImVec2(origin.x + size.x * 0.78f, origin.y + size.y * 0.43f),
        ImVec2(origin.x + size.x * 0.30f, origin.y + size.y * 0.78f),
        ImVec2(origin.x + size.x * 0.70f, origin.y + size.y * 0.78f)
    };

    int adj[5][5];
    string names[5];

    graph.getAdjacencyMatrix(adj);
    graph.getTitles(names);

    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (adj[i][j] == 1) {
                draw->AddLine(
                    points[i], points[j],
                    IM_COL32(65, 180, 150, 255), 3
                );
            }
        }
    }

    for (int i = 0; i < 5; i++) {
        draw->AddCircleFilled(
            points[i], 27,
            IM_COL32(16, 112, 91, 255)
        );

        draw->AddCircle(
            points[i], 27,
            IM_COL32(100, 225, 190, 255), 0, 2
        );

        draw->AddText(
            ImVec2(points[i].x - 4, points[i].y - 8),
            IM_COL32(255, 255, 255, 255),
            to_string(i).c_str()
        );

        ImVec2 textSize = ImGui::CalcTextSize(names[i].c_str());

        draw->AddText(
            ImVec2(points[i].x - textSize.x / 2, points[i].y + 33),
            IM_COL32(225, 235, 240, 255),
            names[i].c_str()
        );
    }

    ImGui::Dummy(size);
    ImGui::EndChild();
}

void renderPage(ResearchMateApp& app) {

    if (app.page == Dashboard) {
        ImGui::Text("Welcome to ResearchMate");
        ImGui::TextDisabled(
            "Explore and manage your research papers."
        );

        ImGui::Spacing();

        ImGui::BeginChild("Stat1", ImVec2(0, 78), true);
        ImGui::TextColored(
            ImVec4(0.35f, 0.85f, 0.68f, 1), "5"
        );
        ImGui::SameLine();
        ImGui::Text("Connected graph papers");
        ImGui::EndChild();

        ImGui::BeginChild("Stat2", ImVec2(0, 78), true);
        ImGui::TextColored(
            ImVec4(0.35f, 0.85f, 0.68f, 1),
            "%d", app.heap.getSize()
        );
        ImGui::SameLine();
        ImGui::Text("Papers in Max Heap");
        ImGui::EndChild();

        ImGui::BeginChild("QuickStart", ImVec2(0, 150), true);
        ImGui::Text("Quick Start");
        ImGui::BulletText("Explore paper relationships using Graph.");
        ImGui::BulletText("Run BFS and DFS traversals.");
        ImGui::BulletText("Search papers using Hash Table and BST.");
        ImGui::BulletText("Prioritize papers using Max Heap.");
        ImGui::EndChild();

        outputPanel(app.output);
    }

    else if (app.page == GraphPage) {
        ImGui::Text("Graph Explorer");

        drawGraph(app.graph);

        ImGui::SliderInt(
            "Paper vertex", &app.selectedVertex, 0, 4
        );

        if (ImGui::Button("Show related papers")) {
            app.output = captureOutput([&]() {
                app.graph.showRelated(app.selectedVertex);
                });
        }

        ImGui::SameLine();

        if (ImGui::Button("Show adjacency matrix")) {
            app.output = captureOutput([&]() {
                app.graph.display();
                });
        }

        ImGui::Separator();
        ImGui::Text("Add a connection");

        ImGui::SliderInt(
            "First vertex", &app.firstVertex, 0, 4
        );

        ImGui::SliderInt(
            "Second vertex", &app.secondVertex, 0, 4
        );

        if (ImGui::Button("Connect papers")) {
            if (app.firstVertex == app.secondVertex) {
                app.output = "Choose two different vertices.";
            }
            else {
                app.graph.addConnection(
                    app.firstVertex, app.secondVertex
                );

                app.output = "Connection added successfully.";
            }
        }

        outputPanel(app.output);
    }

    else if (app.page == BFSPage || app.page == DFSPage) {
        ImGui::Text(
            app.page == BFSPage ?
            "Breadth-First Search" :
            "Depth-First Search"
        );

        ImGui::SliderInt(
            "Starting vertex", &app.selectedVertex, 0, 4
        );

        if (ImGui::Button("Run traversal", ImVec2(170, 38))) {
            int adj[5][5];
            string names[5];

            app.graph.getAdjacencyMatrix(adj);
            app.graph.getTitles(names);

            if (app.page == BFSPage) {
                app.output = captureOutput([&]() {
                    app.bfs.search(adj, names, app.selectedVertex);
                    });
            }
            else {
                app.output = captureOutput([&]() {
                    app.dfs.searchAll(adj, names);
                    });
            }
        }

        outputPanel(app.output);
    }

    else if (app.page == HashPage) {
        ImGui::Text("Hash Table");
        ImGui::TextDisabled(
            "Search papers using linear probing."
        );

        ImGui::InputInt("Paper ID to search", &app.searchId);

        if (ImGui::Button("Search paper")) {
            app.output = captureOutput([&]() {
                app.hashTable.search(app.searchId);
                });
        }

        ImGui::Separator();

        ImGui::Text("Add a new paper");

        ImGui::InputInt("New paper ID", &app.paperId);

        ImGui::InputText(
            "Paper title", app.titleInput,
            IM_ARRAYSIZE(app.titleInput)
        );

        ImGui::InputInt(
            "Relevance score (0-100)", &app.score
        );

        if (ImGui::Button("Add paper to all records")) {
            app.addPaper();
        }

        outputPanel(app.output);
    }

    else if (app.page == BSTPage) {
        ImGui::Text("Binary Search Tree");

        ImGui::InputInt("Paper ID to search", &app.searchId);

        if (ImGui::Button("Search")) {
            app.output = captureOutput([&]() {
                app.bst.search(app.searchId);
                });
        }

        ImGui::SameLine();

        ImGui::InputInt("Paper ID to delete", &app.deleteId);

        if (ImGui::Button("Delete paper")) {
            app.output = captureOutput([&]() {
                app.bst.deletePaper(app.deleteId);
                });
        }

        ImGui::Separator();

        if (ImGui::Button("Inorder")) {
            app.output = captureOutput([&]() {
                app.bst.displayInorder();
                });
        }

        ImGui::SameLine();

        if (ImGui::Button("Preorder")) {
            app.output = captureOutput([&]() {
                app.bst.displayPreorder();
                });
        }

        ImGui::SameLine();

        if (ImGui::Button("Postorder")) {
            app.output = captureOutput([&]() {
                app.bst.displayPostorder();
                });
        }

        ImGui::SameLine();

        if (ImGui::Button("Minimum")) {
            app.output = captureOutput([&]() {
                app.bst.displayMin();
                });
        }

        ImGui::SameLine();

        if (ImGui::Button("Maximum")) {
            app.output = captureOutput([&]() {
                app.bst.displayMax();
                });
        }

        outputPanel(app.output);
    }

    else if (app.page == HeapPage) {
        ImGui::Text("Max Heap");

        ImGui::InputInt(
            "New paper score (0-100)", &app.score
        );

        ImGui::InputText(
            "New paper title", app.titleInput,
            IM_ARRAYSIZE(app.titleInput)
        );

        if (ImGui::Button("Insert into Heap")) {
            if (app.score < 0 || app.score > 100) {
                app.output = "Score must be between 0 and 100.";
            }
            else if (strlen(app.titleInput) == 0) {
                app.output = "Enter a paper title.";
            }
            else {
                app.output = captureOutput([&]() {
                    app.heap.insert(app.score, app.titleInput);
                    });
            }
        }

        ImGui::SameLine();

        if (ImGui::Button("Show highest priority")) {
            app.output = captureOutput([&]() {
                app.heap.displayTopPaper();
                });
        }

        ImGui::SameLine();

        if (ImGui::Button("Extract maximum")) {
            app.output = captureOutput([&]() {
                app.heap.extractMax();
                });
        }

        if (ImGui::Button("Display heap array")) {
            app.output = captureOutput([&]() {
                app.heap.display();
                });
        }

        ImGui::SameLine();

        if (ImGui::Button("Show ranked papers")) {
            app.output = captureOutput([&]() {
                app.heap.displayRanked();
                });
        }

        outputPanel(app.output);
    }
}

int main() {
    if (!glfwInit()) {
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    GLFWwindow* window = glfwCreateWindow(
        1280, 820,
        "ResearchMate | Research Paper Explorer",
        nullptr, nullptr
    );

    if (!window) {
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();


    ImGuiIO& io = ImGui::GetIO();

    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImFont* customFont = io.Fonts->AddFontFromFileTTF(
        "C:\\Windows\\Fonts\\segoeui.ttf",
        19.0f
    );

    if (customFont == nullptr) {
        io.Fonts->AddFontDefault();
    }

    setDarkStyle();


    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    ResearchMateApp app;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(io.DisplaySize);

        ImGui::Begin(
            "ResearchMateRoot", nullptr,
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoCollapse
        );

        ImGui::BeginChild("Sidebar", ImVec2(260, 0), true);

        ImGui::TextColored(
            ImVec4(0.35f, 0.85f, 0.68f, 1),
            "RESEARCHMATE"
        );

        ImGui::TextDisabled("Research Paper Explorer");
        ImGui::Spacing();
        ImGui::Separator();

        navButton("Dashboard", Dashboard, app.page);
        navButton("Graph Explorer", GraphPage, app.page);
        navButton("BFS", BFSPage, app.page);
        navButton("DFS", DFSPage, app.page);
        navButton("Hash Table", HashPage, app.page);
        navButton("Binary Search Tree", BSTPage, app.page);
        navButton("Max Heap", HeapPage, app.page);

        ImGui::EndChild();

        ImGui::SameLine();

        ImGui::BeginChild("MainContent", ImVec2(0, 0), false);

        ImGui::Text("ResearchMate");
        ImGui::SameLine();

        ImGui::TextDisabled("DESKTOP APPLICATION");

        ImGui::Separator();

        renderPage(app);

        ImGui::EndChild();
        ImGui::End();

        ImGui::Render();

        int displayW, displayH;

        glfwGetFramebufferSize(
            window, &displayW, &displayH
        );

        glViewport(0, 0, displayW, displayH);
        glClearColor(0.035f, 0.05f, 0.07f, 1);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(
            ImGui::GetDrawData()
        );

        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();

    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
