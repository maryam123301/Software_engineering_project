// Sprint 1 starter tests (assert). Build & run from DS_Project_TrafficSystem/:
//   g++ -std=c++17 -I. tests.cpp Graph.cpp Node.cpp Edge.cpp -o tests && ./tests
#include <cassert>
#include <cmath>
#include <iostream>
#include "Graph.h"

static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

// ---- US-01: network representation ----
void test_us01_directed_edge_stores_data() {
    Graph g(2);
    g.addNode("A"); g.addNode("B");
    Edge* e = g.addEdge(0, 1, 2.5, 1.0, 7, 2);
    assert(e != nullptr);
    assert(g.getNumNodes() == 2 && g.getNumEdges() == 1);
    assert(e->from == 0 && e->to == 1);
    assert(near(e->length, 2.5) && near(e->maxSpeed, 1.0) && e->capacity == 7);
    assert(g.adjList[0].size() == 1 && g.adjList[1].empty());   // directed: no 1->0 edge
}

// ---- US-02: shortest path ----
static Graph makeChain() {                 // 0->1->2->3 and a slow shortcut 0->3
    Graph g(4);
    for (int i = 0; i < 4; i++) g.addNode();
    g.addEdge(0, 1, 1.0, 1.0, 5, 2);
    g.addEdge(1, 2, 1.0, 1.0, 5, 2);
    g.addEdge(2, 3, 1.0, 1.0, 5, 2);
    g.addEdge(0, 3, 10.0, 1.0, 5, 2);
    return g;
}
void test_us02_valid_path() {
    Graph g = makeChain();
    std::vector<Edge*> p = g.dijkstra(0, 3);
    assert(p.size() == 3);                                   // 0->1->2->3 (cost 3) beats shortcut (cost 10)
    assert(p.front()->from == 0 && p.back()->to == 3);
    for (size_t i = 0; i + 1 < p.size(); i++) assert(p[i]->to == p[i + 1]->from);  // connected roads
}
void test_us02_no_path() {
    Graph g = makeChain();
    assert(g.dijkstra(3, 0).empty());                        // directed: no way back
    assert(g.dijkstra(0, 99).empty());                       // invalid node
}

// ---- US-03: congestion ----
void test_congestion_zero_capacity() {
    Edge e(0, 1, 1.0, 1.0, 0, 1);
    e.flow = 5;
    assert(near(e.getCongestion(), 0.0));                    // no divide by zero
}
void test_congestion_normal() {
    Edge e(0, 1, 1.0, 1.0, 10, 1);
    e.flow = 5;
    assert(near(e.getCongestion(), 0.5));
}
void test_traveltime_zero_flow() {
    Edge e(0, 1, 10.0, 5.0, 10, 1);                          // free flow = 10/5 = 2
    assert(near(e.getTravelTime(), 2.0));
}

int main() {
    test_us01_directed_edge_stores_data();
    test_us02_valid_path();
    test_us02_no_path();
    test_congestion_zero_capacity();
    test_congestion_normal();
    test_traveltime_zero_flow();
    std::cout << "All tests passed\n";
    return 0;
}
