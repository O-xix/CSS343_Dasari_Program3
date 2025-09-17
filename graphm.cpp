//
// Created by tdasari on 2/12/25.
//

#include "graphm.h"
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

/**
 * @brief Constructor for the GraphM class.
 * Initializes the graph with size 0 and sets all costs to INFINITY.
 */
GraphM::GraphM() {
    size = 0;
    for (int i = 0; i < MAXNODES; ++i) {
        for (int j = 0; j < MAXNODES; ++j) {
            C[i][j] = INFINITY;
        }
    }
}

/**
 * @brief Builds the graph from an input file.
 * 
 * @param file The input file stream containing the graph data.
 * @return int Returns 1 if the graph is built successfully, -1 otherwise.
 */
int GraphM::buildGraph(ifstream& file) {
    string line;

    if (file.is_open()) {
        // Read the first line and set it to an int variable
        if (getline(file, line)) {
            size = stoi(line);
            // Set the size of the graph
            //cout << "First line value: " << size << endl;
        }

        // Read the next 'size' lines into the data array
        for (int i = 0; i < size; ++i) {
            if (getline(file, line)) {
                data[i] = line;
                //cout << "Data[" << i << "]: " << data[i] << endl;
            }
        }

        // Read the remaining lines until a line with no spaces is found
        while (getline(file, line)) {
            stringstream ss(line);
            int from_id, to_id, cost;
            ss >> from_id >> to_id >> cost;
            if (from_id == 0 && to_id == 0 && cost == 0) {
                break;
            }
            C[from_id][to_id] = cost;
            T[from_id][to_id].dist = cost;
            //cout << "C[" << from_id << "][" << to_id << "] = " << cost << endl;
        }
        //This is the current error. #19945
        if (file.peek() == EOF) {
            file.close();
        }
    } else {
        cerr << "Unable to open file" << endl;
        return -1;
    }
    for (int i = 1; i <= size; i++) {
        for (int j = 1; j <= size; j++) {
            if (i == j) {
                C[i][j] = 0;
                T[i][j].dist = 0;
            }
        }
    }
    return 1;
}

/**
 * @brief Inserts an edge into the graph.
 * 
 * @param fromNode The starting node of the edge.
 * @param toNode The ending node of the edge.
 * @param cost The cost of the edge.
 * @return int Returns 1 if the edge is inserted successfully, -1 otherwise.
 */
int GraphM::insertEdge(int fromNode, int toNode, int cost) {
    if (fromNode <= 0 || fromNode > size || toNode <= 0 || toNode > size || cost < 0) {
        return -1;  // Invalid node index or weight
    }
    C[fromNode][toNode] = cost;
    findShortestPath();
    return 1;
}

/**
 * @brief Removes an edge from the graph.
 * 
 * @param fromNode The starting node of the edge.
 * @param toNode The ending node of the edge.
 * @return int Returns 1 if the edge is removed successfully, -1 otherwise.
 */
int GraphM::removeEdge(int fromNode, int toNode) {
    if (fromNode <= 0 || fromNode > size || toNode <= 0 || toNode > size) {
        return -1;  // Invalid node index or weight
    }
    C[fromNode][toNode] = INFINITY;
    findShortestPath();
    return 1;
}

/**
 * @brief Finds the shortest path between all pairs of nodes using Dijkstra's algorithm.
 */
void GraphM::findShortestPath() {
    for (int source = 1; source <= size; ++source) {
        //Initialize distances and visited status
        for (int i = 1; i <= size; ++i) {
            T[source][i].dist = INFINITY;
            T[source][i].visited = false;
            T[source][i].path = 0;
        }
        T[source][source].dist = 0;

        for (int count = 1; count <= size; ++count) {
            //Find the unvisited node with the smallest distance
            int v = -1;
            int minDist = INFINITY;
            for (int i = 1; i <= size; ++i) {
                if (!T[source][i].visited && T[source][i].dist < minDist) {
                    v = i;
                    minDist = T[source][i].dist;
                }
            }

            if (v == -1) break; //All reachable nodes are visited

            T[source][v].visited = true;

            //Update distances to adjacent nodes
            for (int w = 1; w <= size; ++w) {
                if (C[v][w] != INFINITY && !T[source][w].visited) {
                    int newDist = T[source][v].dist + C[v][w];
                    if (newDist < T[source][w].dist) {
                        T[source][w].dist = newDist;
                        T[source][w].path = v;
                    }
                }
            }
        }
    }
}

/**
 * @brief Displays all shortest paths in the graph.
 */
void GraphM::displayAll() {
    cout << "Description           From node   To node       Distance      Path" << endl;
    for (int i = 1; i <= size; i++) {
        cout << data[i - 1] << endl;
        for (int j = 1; j <= size; j++) {
            if (i != j) {
                cout << "                  ";
                display(i, j, false);
            }
        }
    }
    cout << endl;
}

/**
 * @brief Prints the path from one node to another.
 * 
 * @param from The starting node.
 * @param to The ending node.
 */
void GraphM::printPath(int from, int to) {
    if (from == to) {
        cout << from << " ";
        return;
    }
    printPath(from, T[from][to].path);
    cout << to << " ";
}

/**
 * @brief Prints the names of the nodes in the path from one node to another.
 * 
 * @param from The starting node.
 * @param to The ending node.
 */
void GraphM::printPathNames(int from, int to) {
    if (from == to) {
        cout << data[from - 1] << endl;
        return;
    }
    printPathNames(from, T[from][to].path);
    cout << data[to - 1] << endl;
}

/**
 * @brief Displays the shortest path from one node to another.
 * 
 * @param from The starting node.
 * @param to The ending node.
 */
void GraphM::display(int from, int to) {
    display(from, to, true);
}

/**
 * @brief Displays the shortest path from one node to another with an option to show names.
 * 
 * @param from The starting node.
 * @param to The ending node.
 * @param showName Boolean flag to indicate whether to show names.
 */
void GraphM::display(int from, int to, bool showName) {
    // Printing out just path
    cout << "         " << from << "        " << to << "            ";
    if (T[from][to].dist == INFINITY) {
        cout << "---" << endl;
    } else {
        cout << T[from][to].dist << "         ";
        if (T[from][to].dist != INFINITY) {
            printPath(from, to);
        }
        if (T[from][to].dist != INFINITY && showName) {
            cout << endl;
            printPathNames(from, to);
            cout << endl;
        }
    }
    cout << endl;
}

/**
 * @brief Resets the visited status of all nodes in the graph.
 */
void GraphM::resetNodeVisited() {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            T[i][j].visited = false;
        }
    }
}