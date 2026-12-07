#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <deque>
#include <string>
#include <iostream>
#include "Node.h"
#include "Edge.h"

class Graph {
public:
    int numNodes;
    std::vector<Node> nodes;
    // deque: adding edges never moves existing ones, so every Edge* stays valid (no fixed pool needed)
    std::deque<Edge> allEdges;
    std::vector<std::vector<Edge*>> adjList;

    // maxEdges is no longer used (edges grow on demand); kept so old calls still compile.
    explicit Graph(int n = 0, int maxEdges = 0);

    // Nodes and edges point into this graph's own storage, so a copy would point into the original
    // and dangle once it is destroyed. Copying is therefore forbidden; pass Graph by pointer/reference.
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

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