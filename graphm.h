//
// Created by tdasari on 2/12/25.
//

#ifndef GRAPHM_H
#define GRAPHM_H

#include <string>
using namespace std;

const int MAXNODES = 100;
const int INFINITY = 9999;

struct TableType {
    bool visited = false;          // whether node has been visited
    int dist = INFINITY;              // shortest distance from source known so far
    int path = 0;              // previous node in path of min dist
};

class GraphM {
    public:
        GraphM();
        int buildGraph(ifstream& file);
        int insertEdge(int fromNode, int toNode, int cost);
        int removeEdge(int node1, int node2);
        void findShortestPath();
        void displayAll();

        void display(int from, int to);
    private:
        string data[MAXNODES];              // data for graph nodes
        int C[MAXNODES][MAXNODES];            // Cost array, the adjacency matrix
        int size;                             // number of nodes in the graph
        TableType T[MAXNODES][MAXNODES];      // stores visited, distance, path

        void resetNodeVisited();
        void printPath(int from, int to);
        void printPathNames(int from, int to);
        void display(int from, int to, bool showName);
};

#include "graphm.cpp"

#endif //GRAPHM_H
