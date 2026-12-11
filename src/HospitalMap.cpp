#include "HospitalMap.h"
#include "PatientQueue.h"
#include "MedicalStack.h"
#include <iomanip>

// Owner: Ibrahim Ahmed Mohamed

hospitalMap::hospitalMap(int maxDepartments) {
    maxSize = maxDepartments > 0 ? maxDepartments : 20;
    gSize = 0;
    names = new std::string[maxSize];
    graph = new nodeType<int>*[maxSize];
    for (int i = 0; i < maxSize; i++)
        graph[i] = nullptr;
}

hospitalMap::~hospitalMap() {
    for (int v = 0; v < gSize; v++) {
        while (graph[v] != nullptr) {
            nodeType<int>* temp = graph[v];
            graph[v] = graph[v]->link;
            delete temp;
        }
    }
    delete[] graph;
    delete[] names;
}

int hospitalMap::addDepartment(const std::string& name) {
    if (gSize == maxSize) return -1;
    names[gSize] = name;
    return gSize++;
}

int hospitalMap::findDepartment(const std::string& name) const {
    for (int v = 0; v < gSize; v++)
        if (names[v] == name) return v;
    return -1;
}

// Adds w at the end of v's list, so neighbors are visited in the order they were added.
static void addToList(nodeType<int>*& first, int w) {
    nodeType<int>* newNode = new nodeType<int>;
    newNode->info = w;
    newNode->link = nullptr;
    if (first == nullptr) {
        first = newNode;
        return;
    }
    nodeType<int>* current = first;
    while (current->link != nullptr) current = current->link;
    current->link = newNode;
}

bool hospitalMap::addCorridor(int from, int to) {
    if (from < 0 || to < 0 || from >= gSize || to >= gSize || from == to) return false;
    for (nodeType<int>* p = graph[from]; p != nullptr; p = p->link)
        if (p->info == to) return false;       // corridor already exists
    addToList(graph[from], to);
    addToList(graph[to], from);                 // undirected: both directions
    return true;
}

void hospitalMap::printGraph(std::ostream& out) const {
    for (int v = 0; v < gSize; v++) {
        out << "  " << std::left << std::setw(12) << names[v] << ":";
        for (nodeType<int>* p = graph[v]; p != nullptr; p = p->link)
            out << " " << names[p->info];
        out << '\n';
    }
}

void hospitalMap::printAdjacencyMatrix(std::ostream& out) const {
    int** matrix = new int*[gSize];             // rows and columns chosen at run time
    for (int r = 0; r < gSize; r++) {
        matrix[r] = new int[gSize];
        for (int c = 0; c < gSize; c++) matrix[r][c] = 0;
        for (nodeType<int>* p = graph[r]; p != nullptr; p = p->link) matrix[r][p->info] = 1;
    }
    for (int r = 0; r < gSize; r++) {
        out << "  ";
        for (int c = 0; c < gSize; c++) out << matrix[r][c] << ' ';
        out << '\n';
        delete[] matrix[r];
    }
    delete[] matrix;
}

void hospitalMap::dft(int v, bool visited[], std::ostream& out) const {
    visited[v] = true;
    out << names[v] << ' ';
    for (nodeType<int>* p = graph[v]; p != nullptr; p = p->link)
        if (!visited[p->info]) dft(p->info, visited, out);
}

void hospitalMap::depthFirstTraversal(int start, std::ostream& out) const {
    if (start < 0 || start >= gSize) return;
    bool* visited = new bool[gSize]();
    dft(start, visited, out);
    delete[] visited;
}

void hospitalMap::breadthFirstTraversal(int start, std::ostream& out) const {
    if (start < 0 || start >= gSize) return;
    bool* visited = new bool[gSize]();
    linkedQueueType<int> queue;
    queue.enqueue(start);
    visited[start] = true;
    int u;
    while (queue.dequeue(u)) {
        out << names[u] << ' ';
        for (nodeType<int>* p = graph[u]; p != nullptr; p = p->link) {
            if (!visited[p->info]) {
                visited[p->info] = true;
                queue.enqueue(p->info);
            }
        }
    }
    delete[] visited;
}

// BFS reaches every department in the fewest corridors, so remembering who
// discovered each vertex gives the shortest route. The stack prints it in order.
int hospitalMap::shortestRoute(int from, int to, std::ostream& out) const {
    if (from < 0 || to < 0 || from >= gSize || to >= gSize) return -1;
    int* parent = new int[gSize];
    for (int v = 0; v < gSize; v++) parent[v] = -1;
    parent[from] = from;

    linkedQueueType<int> queue;
    queue.enqueue(from);
    int u;
    while (queue.dequeue(u) && u != to) {
        for (nodeType<int>* p = graph[u]; p != nullptr; p = p->link) {
            if (parent[p->info] == -1) {
                parent[p->info] = u;
                queue.enqueue(p->info);
            }
        }
    }

    int corridors = -1;
    if (parent[to] != -1) {
        linkedStackType<int> route;
        for (int v = to; v != from; v = parent[v]) route.push(v);
        route.push(from);
        corridors = route.size() - 1;
        while (!route.isEmptyStack()) {
            out << names[route.top()] << (route.size() > 1 ? " -> " : "");
            route.pop();
        }
    }
    delete[] parent;
    return corridors;
}
