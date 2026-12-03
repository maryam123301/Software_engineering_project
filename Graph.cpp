#include "Graph.h"
#include <queue>
#include <limits>
#include <algorithm>
#include <iomanip>
#include <stdexcept>

Graph::Graph(int n, int maxEdges) : numNodes(0) {
    if (n > 0) {
        nodes.reserve(n);
        adjList.reserve(n);
    }
    allEdges.reserve(maxEdges);
}

int Graph::addNode(const std::string& name) {
    int id = numNodes++;
    std::string n = name.empty() ? ("Node_" + std::to_string(id)) : name;
    nodes.emplace_back(id, n);
    adjList.emplace_back();
    return id;
}

Edge* Graph::addEdge(int from, int to,
    double length, double maxSpeed,
    int capacity, int maxDischargeRate,
    double alpha, double beta) {
    if (!nodeExists(from) || !nodeExists(to)) {
        std::cerr << "addEdge: invalid node IDs " << from << " " << to << "\n";
        return nullptr;
    }
    if (allEdges.size() >= allEdges.capacity()) {
        std::cerr << "addEdge: edge pool full! Increase maxEdges in Graph constructor.\n";
        return nullptr;
    }
    allEdges.emplace_back(from, to, length, maxSpeed,
        capacity, maxDischargeRate,
        alpha, beta);
    Edge* edgePtr = &allEdges.back();
    adjList[from].push_back(edgePtr);
    nodes[from].addOutgoingEdge(edgePtr);
    nodes[to].addIncomingEdge(edgePtr);
    return edgePtr;
}

Edge* Graph::getEdge(int from, int to) {
    if (!nodeExists(from)) return nullptr;
    for (Edge* e : adjList[from])
        if (e->to == to) return e;
    return nullptr;
}

const Edge* Graph::getEdge(int from, int to) const {
    if (!nodeExists(from)) return nullptr;
    for (const Edge* e : adjList[from])
        if (e->to == to) return e;
    return nullptr;
}

bool Graph::nodeExists(int id) const { return id >= 0 && id < numNodes; }
int  Graph::getNumNodes()      const { return numNodes; }
int  Graph::getNumEdges()      const { return static_cast<int>(allEdges.size()); }

double Graph::getAverageCongestion() const {
    if (allEdges.empty()) return 0.0;
    double sum = 0.0;
    for (const Edge& e : allEdges) sum += e.getCongestion();
    return sum / allEdges.size();
}

// Dijkstra using current travel times (congestion‑aware)
std::vector<Edge*> Graph::dijkstra(int source, int destination) const {
    if (!nodeExists(source) || !nodeExists(destination)) return {};
    if (source == destination) return {};

    const double INF = std::numeric_limits<double>::infinity();
    std::vector<double> dist(numNodes, INF);
    std::vector<Edge*> prevEdge(numNodes, nullptr);
    dist[source] = 0.0;

    using PQ = std::pair<double, int>;
    std::priority_queue<PQ, std::vector<PQ>, std::greater<PQ>> pq;
    pq.push({ 0.0, source });

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        if (u == destination) break;

        for (Edge* e : adjList[u]) {
            double cost = e->getTravelTime();  // always dynamic
            double nd = dist[u] + cost;
            if (nd < dist[e->to]) {
                dist[e->to] = nd;
                prevEdge[e->to] = e;
                pq.push({ nd, e->to });
            }
        }
    }

    if (dist[destination] == INF) return {};

    std::vector<Edge*> path;
    int cur = destination;
    while (cur != source) {
        Edge* e = prevEdge[cur];
        if (!e) return {};
        path.push_back(e);
        cur = e->from;
    }
    std::reverse(path.begin(), path.end());
    return path;
}

void Graph::printNetwork() const {
    std::cout << "\n=== Road Network: "
        << numNodes << " nodes, "
        << getNumEdges() << " edges ===\n";
    for (int i = 0; i < numNodes; i++) {
        std::cout << "Node [" << i << "] " << nodes[i].name << "\n";
        for (const Edge* e : adjList[i]) {
            std::cout << "  -> Node [" << e->to << "]"
                << "  Length: " << e->length
                << "  Speed: " << e->maxSpeed
                << "  Capacity: " << e->capacity
                << "  FreeTime: " << std::fixed
                << std::setprecision(2) << e->getFreeFlowTime()
                << "\n";
        }
    }
    std::cout << "\n";
}

void Graph::printEdgeStates() const {
    std::cout << "\n--- Edge States ---\n";
    for (const Edge& e : allEdges) e.printState();
}