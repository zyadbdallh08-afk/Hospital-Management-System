#ifndef HOSPITAL_MAP_H
#define HOSPITAL_MAP_H

// Owner: Ibrahim Ahmed Mohamed - hospital map (Graph, Lec 10)
// Departments are vertices and corridors are undirected edges.
// Stored as adjacency lists; BFS uses linkedQueueType (part A) and the route
// is reversed with linkedStackType (part D).

#include "Models.h"
#include <string>

class hospitalMap {
public:
    hospitalMap(int maxDepartments = 20);
    ~hospitalMap();

    int addDepartment(const std::string& name);     // returns its vertex number
    bool addCorridor(int from, int to);             // undirected edge
    bool isEmpty() const { return gSize == 0; }
    int findDepartment(const std::string& name) const;

    void printGraph(std::ostream& out) const;            // adjacency lists
    void printAdjacencyMatrix(std::ostream& out) const;  // built as a dynamic 2D array
    void depthFirstTraversal(int start, std::ostream& out) const;
    void breadthFirstTraversal(int start, std::ostream& out) const;
    int shortestRoute(int from, int to, std::ostream& out) const;   // fewest corridors, -1 if none

private:
    int maxSize;
    int gSize;
    std::string* names;
    nodeType<int>** graph;  // graph[v] = first node of v's adjacency list

    void dft(int v, bool visited[], std::ostream& out) const;

    hospitalMap(const hospitalMap&);
    hospitalMap& operator=(const hospitalMap&);
};

#endif
