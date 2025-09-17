//
// Created by tdasari on 2/12/25.
//

#ifndef GRAPHL_H
#define GRAPHL_H

#include <string>
using namespace std;

struct EdgeNode; // forward reference for the compiler

struct GraphNode {
    // structs used for simplicity, use classes if desired
    EdgeNode *edgeHead = nullptr; // head of the list of edges
    string data = ""; // data information about each node
    bool visited = false; // whether the node has been visited
};


struct EdgeNode {
    int adjGraphNode = -1; // subscript of the adjacent graph node
    EdgeNode *nextEdge = nullptr; // next node
};

class GraphL {
public:
    GraphL();
    ~GraphL();

    int buildGraph(ifstream& file);
    void displayGraph() const;
    void depthFirstSearch();
private:
    GraphNode *nodeArray;
    void dfsHelper(int v);
    void clearGraph();
    int size;
};

#include "graphl.cpp"

#endif //GRAPHL_H
