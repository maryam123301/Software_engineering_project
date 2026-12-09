
#include <cassert>
#include <cmath>
#include <iostream>
#include "Graph.h"
#include "Edge.h"
#include "TrafficSignal.h"

static bool near(double a, double b) {
    return std::fabs(a - b) < 1e-9;
}

// US-01: Directed network representation
void test_directed_edge_stores_data() {
    Graph g(2);
    g.addNode("A");
    g.addNode("B");

    Edge* e = g.addEdge(0, 1, 2.5, 1.0, 7, 2);

    assert(e != nullptr);
    assert(g.getNumNodes() == 2);
    assert(g.getNumEdges() == 1);
    assert(e->from == 0 && e->to == 1);
    assert(near(e->length, 2.5));
    assert(near(e->maxSpeed, 1.0));
    assert(e->capacity == 7);
    assert(g.adjList[0].size() == 1);
    assert(g.adjList[1].empty());
}

void test_dijkstra_valid_path() {
    Graph g(4);

    for (int i = 0; i < 4; i++)
        g.addNode();

    g.addEdge(0, 1, 1.0, 1.0, 5, 2);
    g.addEdge(1, 2, 1.0, 1.0, 5, 2);
    g.addEdge(2, 3, 1.0, 1.0, 5, 2);
    g.addEdge(0, 3, 10.0, 1.0, 5, 2);

    std::vector<Edge*> path = g.dijkstra(0, 3);

    assert(path.size() == 3);
    assert(path.front()->from == 0);
    assert(path.back()->to == 3);
}

void test_dijkstra_no_path() {
    Graph g(4);

    for (int i = 0; i < 4; i++)
        g.addNode();

    g.addEdge(0, 1, 1.0, 1.0, 5, 2);
    g.addEdge(1, 2, 1.0, 1.0, 5, 2);
    g.addEdge(2, 3, 1.0, 1.0, 5, 2);

    assert(g.dijkstra(3, 0).empty());
    assert(g.dijkstra(0, 99).empty());
}

// US-03: BPR and congestion
void test_congestion_zero_capacity() {
    Edge e(0, 1, 1.0, 1.0, 0, 1);
    e.flow = 5;

    assert(near(e.getCongestion(), 0.0));
}

void test_congestion_normal() {
    Edge e(0, 1, 1.0, 1.0, 10, 1);
    e.flow = 5;

    assert(near(e.getCongestion(), 0.5));
}

void test_bpr_travel_time() {
    Edge e(0, 1, 10.0, 5.0, 10, 1);
    e.flow = 5;

    // Free flow = 10/5 = 2
    // BPR = 2 * (1 + 0.15 * (0.5)^4)
    assert(near(e.getFreeFlowTime(), 2.0));
    std::cout << "Actual travel time: " << e.getTravelTime() << std::endl;
    assert(near(e.getTravelTime(), 2.01875));
}

void test_travel_time_zero_flow() {
    Edge e(0, 1, 10.0, 5.0, 10, 1);

    assert(near(e.getTravelTime(), 2.0));
}

// US-04: Traffic signal selects longest queue
void test_signal_selects_longest_queue() {
    Edge e1(0, 2, 1.0, 1.0, 10, 2);
    Edge e2(1, 2, 1.0, 1.0, 10, 2);

    e1.waitingQueue.push(1);
    e2.waitingQueue.push(2);
    e2.waitingQueue.push(3);
    e2.waitingQueue.push(4);

    std::vector<Edge*> incoming = { &e1, &e2 };

    TrafficSignal signal(2, 5);
    signal.update(incoming);

    assert(signal.getActiveEdge() == &e2);
    assert(signal.isGreen(&e2));
    assert(!signal.isGreen(&e1));
}

// US-04: Only one incoming edge can be green
void test_signal_single_green_constraint() {
    Edge e1(0, 2, 1.0, 1.0, 10, 2);
    Edge e2(1, 2, 1.0, 1.0, 10, 2);
    Edge e3(3, 2, 1.0, 1.0, 10, 2);

    e1.waitingQueue.push(1);
    e2.waitingQueue.push(2);
    e3.waitingQueue.push(3);

    std::vector<Edge*> incoming = { &e1, &e2, &e3 };

    TrafficSignal signal(2, 2);

    for (int i = 0; i < 5; i++) {
        signal.update(incoming);

        int greenCount = 0;

        for (Edge* edge : incoming) {
            if (signal.isGreen(edge))
                greenCount++;
        }

        assert(greenCount <= 1);
    }
}

int main() {
    test_directed_edge_stores_data();

    test_dijkstra_valid_path();
    test_dijkstra_no_path();

    test_congestion_zero_capacity();
    test_congestion_normal();
    test_bpr_travel_time();
    test_travel_time_zero_flow();

    test_signal_selects_longest_queue();
    test_signal_single_green_constraint();

    std::cout << "All tests passed!\n";

    return 0;
}
