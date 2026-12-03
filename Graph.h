#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <string>
#include <iostream>
#include "Node.h"
#include "Edge.h"

class Graph {
public:
    int numNodes;
    std::vector<Node> nodes;
    std::vector<Edge> allEdges;
    std::vector<std::vector<Edge*>> adjList;

    explicit Graph(int n = 0, int maxEdges = 500);

    int   addNode(const std::string& name = "");
    Edge* addEdge(int from, int to,
        double length, double maxSpeed,
        int capacity, int maxDischargeRate,
        double alpha = 0.15, double beta = 4.0);

    Edge* getEdge(int from, int to);
    const Edge* getEdge(int from, int to) const;

    bool   nodeExists(int id)      const;
    int    getNumNodes()           const;
    int    getNumEdges()           const;
    double getAverageCongestion()  const;

    // Returns the sequence of EDGES for the shortest path using current travel times (congestion‑aware)
    std::vector<Edge*> dijkstra(int source, int destination) const;

    void printNetwork()    const;
    void printEdgeStates() const;
};

#endif