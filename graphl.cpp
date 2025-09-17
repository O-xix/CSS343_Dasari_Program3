//
// Created by tdasari on 2/12/25.
//

#include "graphl.h"
#include <sstream>
#include <fstream>
#include <iostream>
using namespace std;

/**
 * @brief Constructor for the GraphL class.
 * Initializes the graph with a null node array.
 */
GraphL::GraphL() {
    nodeArray = nullptr;
}

/**
 * @brief Destructor for the GraphL class.
 * Clears the graph and deallocates memory.
 */
GraphL::~GraphL() {
    clearGraph();
}

/**
 * @brief Builds the graph from an input file.
 * 
 * @param file The input file stream containing the graph data.
 * @return int Returns 1 if the graph is built successfully, -1 otherwise.
 */
int GraphL::buildGraph(ifstream& file) {
    string line;
    size = 0;

    if (file.is_open()) {
        // Read the first line and set it to an int variable
        if (getline(file, line)) {
            size = stoi(line);
            // Set the size of the graph
            nodeArray = new GraphNode[size]; // Allocate memory for nodeArray
        }

        // Read the next 'size' lines into the data array
        for (int i = 0; i < size; ++i) {
            if (getline(file, line)) {
                nodeArray[i].data = line;
                nodeArray[i].edgeHead = nullptr;
                nodeArray[i].visited = false;
            }
        }

        // Read the remaining lines until a line with "0 0" is found
        while (getline(file, line)) {
            stringstream ss(line);
            int from_id, to_id;
            ss >> from_id >> to_id;
            if (from_id == 0 && to_id == 0) {
                break;
            }

            // Create a new edge node and insert it at the head of the adjacency list
            EdgeNode* newEdge = new EdgeNode;
            newEdge->adjGraphNode = to_id - 1;
            newEdge->nextEdge = nodeArray[from_id - 1].edgeHead;
            nodeArray[from_id - 1].edgeHead = newEdge;
        }

        if (file.peek() == EOF) {
            file.close();
        }
    } else {
        cerr << "Unable to open file" << endl;
        return -1;
    }
    return 1;
}

/**
 * @brief Displays the graph.
 * Prints the graph's nodes and their edges.
 */
void GraphL::displayGraph() const {
    cout << "Graph:" << endl;
    for (int i = 0; i < size; ++i) {
        cout << "Node " << i + 1 << "       " << nodeArray[i].data << endl;
        EdgeNode* current = nodeArray[i].edgeHead;
        while (current != nullptr) {
            cout << " edge\t" << i + 1 << "\t" << current->adjGraphNode + 1 << endl;
            current = current->nextEdge;
        }
    }
}

/**
 * @brief Performs a depth-first search on the graph.
 * Prints the depth-first ordering of the nodes.
 */
void GraphL::depthFirstSearch() {
    for (int i = 0; i < sizeof(*nodeArray); ++i) {
        nodeArray[i].visited = false;
    }
    cout << "Depth-first ordering: ";
    for (int i = 0; i < size; ++i) {
        if (!nodeArray[i].visited) {
            dfsHelper(i);
        }
    }
    cout << endl;
}

/**
 * @brief Helper function for depth-first search.
 * 
 * @param v The current node index.
 */
void GraphL::dfsHelper(int v) {
    nodeArray[v].visited = true;
    cout << v + 1 << " ";
    EdgeNode* current = nodeArray[v].edgeHead;
    while (current != nullptr) {
        if (!nodeArray[current->adjGraphNode].visited) {
            dfsHelper(current->adjGraphNode);
        }
        current = current->nextEdge;
    }
}

/**
 * @brief Clears the graph.
 * Deallocates memory for the graph's nodes and edges.
 */
void GraphL::clearGraph() {
    if (nodeArray == nullptr) {
        return;
    }
    // Iterate through each index of the nodeArray
    for (int i = 0; i < size; ++i) {
        // Delete all EdgeNodes in the linked list at this index
        EdgeNode* current = nodeArray[i].edgeHead;
        while (current != nullptr) {
            EdgeNode* temp = current;
            current = current->nextEdge;
            delete temp;
        }
        nodeArray[i].edgeHead = nullptr;
    }
    // Delete the nodeArray itself
    delete[] nodeArray;
    nodeArray = nullptr;
}