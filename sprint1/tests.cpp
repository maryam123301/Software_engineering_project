// Starter unit tests (Sprint 1) - plain assert(), no framework needed.
//
// Build + run (from the code folder, i.e. the folder that contains Edge.h):
//   g++ -std=c++17 -I. sprint1/tests.cpp Edge.cpp Node.cpp Graph.cpp Simulation.cpp
//       Metrics.cpp TrafficSignal.cpp Vehicle.cpp -o sprint1/tests.exe
//   sprint1\tests.exe
#include <cassert>
#include <cmath>
#include <iostream>
#include <type_traits>
#include <vector>
#include "Graph.h"
#include "Simulation.h"

static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

// Small test network:  0 -> 1 -> 2   (and a slower direct road 0 -> 2)
static void buildTriangle(Graph& g) {
    for (int i = 0; i < 3; i++) g.addNode();
    g.addEdge(0, 1, 2.0, 1.0, 5, 2);   // free-flow time 2
    g.addEdge(1, 2, 2.0, 1.0, 5, 2);   // free-flow time 2  -> 0-1-2 costs 4
    g.addEdge(0, 2, 5.0, 1.0, 5, 2);   // free-flow time 5  -> direct costs 5
}

// ---------- Edge: travel time and congestion (BPR formula) ----------
void test_edge_free_flow_time() {
    Edge e(0, 1, 10.0, 5.0, 10, 2);
    assert(near(e.getFreeFlowTime(), 2.0));              // length / max speed
    assert(near(e.getTravelTime(), 2.0));                // flow 0 -> free-flow time
}
void test_edge_bpr_full_road() {
    Edge e(0, 1, 10.0, 5.0, 10, 2);                      // alpha 0.15, beta 4
    e.flow = 10;                                         // rho = 1
    assert(near(e.getTravelTime(), 2.0 * (1.0 + 0.15)));
    assert(near(e.getCongestion(), 1.0));
}
void test_edge_zero_capacity_is_safe() {
    Edge e(0, 1, 10.0, 5.0, 0, 1);
    e.flow = 5;
    assert(near(e.getCongestion(), 0.0));                // must not divide by zero
    assert(near(e.getTravelTime(), 2.0));
}
void test_edge_zero_speed_is_safe() {
    Edge e(0, 1, 10.0, 0.0, 10, 2);
    assert(near(e.getFreeFlowTime(), 1.0));              // falls back to 1, no divide by zero
}
void test_edge_flow_is_clamped() {
    Edge e(0, 1, 1.0, 1.0, 4, 1);
    e.arrivals = 10; e.departures = 0; e.updateFlow();
    assert(e.flow == 4);                                 // never above capacity
    e.arrivals = 0; e.departures = 10; e.updateFlow();
    assert(e.flow == 0);                                 // never below zero
}

// ---------- Graph: structure ----------
void test_graph_directed_edges() {
    Graph g;
    buildTriangle(g);
    assert(g.getNumNodes() == 3 && g.getNumEdges() == 3);
    assert(g.getEdge(0, 1) != nullptr);
    assert(g.getEdge(1, 0) == nullptr);                  // directed: no reverse road
    assert(g.nodes[1].incomingEdges.size() == 1 && g.nodes[1].outgoingEdges.size() == 1);
}
void test_graph_rejects_bad_node_ids() {
    Graph g;
    g.addNode(); g.addNode();
    assert(g.addEdge(0, 5, 1.0, 1.0, 5, 1) == nullptr);  // node 5 does not exist
    assert(g.addEdge(-1, 1, 1.0, 1.0, 5, 1) == nullptr);
    assert(g.getNumEdges() == 0);
}

// ---------- Graph: Dijkstra with congestion-aware weights ----------
void test_dijkstra_shortest_path() {
    Graph g;
    buildTriangle(g);
    std::vector<Edge*> p = g.dijkstra(0, 2);
    assert(p.size() == 2);                               // 0->1->2 (cost 4) beats 0->2 (cost 5)
    assert(p[0]->from == 0 && p[0]->to == 1 && p[1]->to == 2);
}
void test_dijkstra_avoids_congestion() {
    Graph g;
    buildTriangle(g);
    // Both short roads full: each costs 2 * 1.15 = 2.3, so 0-1-2 costs 4.6, still below the direct road (5)
    g.getEdge(0, 1)->flow = 5;
    g.getEdge(1, 2)->flow = 5;
    assert(g.dijkstra(0, 2).size() == 2);
    // Make road 0->1 very congestion-sensitive: cost becomes 2 * (1 + 2.0) = 6, so the direct road wins
    g.getEdge(0, 1)->alpha = 2.0;
    std::vector<Edge*> p = g.dijkstra(0, 2);
    assert(p.size() == 1 && p[0]->to == 2);              // now the direct road is cheaper
}
void test_dijkstra_no_path_and_same_node() {
    Graph g;
    buildTriangle(g);
    assert(g.dijkstra(2, 0).empty());                    // no road back to 0
    assert(g.dijkstra(1, 1).empty());                    // source == destination
    assert(g.dijkstra(0, 9).empty());                    // unknown node
}

// ---------- TrafficSignal: adaptive max-queue rule ----------
void test_signal_gives_green_to_longest_queue() {
    Graph g;
    for (int i = 0; i < 3; i++) g.addNode();
    Edge* a = g.addEdge(0, 2, 1.0, 1.0, 5, 2);           // two roads into node 2
    Edge* b = g.addEdge(1, 2, 1.0, 1.0, 5, 2);
    a->waitingQueue.push(0);
    b->waitingQueue.push(1); b->waitingQueue.push(2);    // b has the longer queue
    TrafficSignal s(2, 5, 0);
    s.update(g.nodes[2].incomingEdges);
    assert(s.isGreen(b) && !s.isGreen(a));
    assert(a->signalState == 0 && b->signalState == 1);  // only ONE green at a time
}
void test_signal_all_red_when_no_queue() {
    Graph g;
    for (int i = 0; i < 3; i++) g.addNode();
    Edge* a = g.addEdge(0, 2, 1.0, 1.0, 5, 2);
    TrafficSignal s(2, 5, 0);
    s.update(g.nodes[2].incomingEdges);
    assert(s.getActiveEdge() == nullptr && a->signalState == 0);
}

// ---------- Simulation + Metrics ----------
void test_simulation_spawn_validation() {
    Graph g;
    buildTriangle(g);
    Simulation sim(&g, 5);
    assert(sim.spawnVehicle(0, 9) == -1);                // bad node id
    assert(sim.spawnVehicle(2, 0) == -1);                // no path
    int id = sim.spawnVehicle(0, 2);
    assert(id == 0 && sim.metrics.totalVehiclesSpawned == 1);
    assert(g.getEdge(0, 1)->getQueueLength() == 1);      // waits at the start of its path
}
void test_simulation_vehicle_arrives() {
    Graph g;
    buildTriangle(g);
    Simulation sim(&g, 5);
    sim.scheduleVehicle(0, 0, 2);
    for (int t = 0; t < 30; t++) sim.step();
    assert(sim.metrics.totalVehiclesArrived == 1);
    assert(sim.metrics.getAverageTravelTime() > 0.0);
    assert(sim.metrics.getTotalDelay() >= 0.0);          // delay is never negative
}
void test_metrics_with_no_arrivals() {
    Metrics m;
    assert(near(m.getAverageTravelTime(), 0.0));         // no divide by zero
    assert(near(m.getThroughput(0), 0.0));
}

// ---------- Sprint 2: dynamic, memory-safe network structures ----------
// Graph must not be copyable: its nodes/edges point into its own storage, a copy would dangle.
static_assert(!std::is_copy_constructible<Graph>::value, "Graph must not be copy-constructible");
static_assert(!std::is_copy_assignable<Graph>::value, "Graph must not be copy-assignable");

void test_graph_beyond_old_limits() {
    Graph g;                                             // default constructor, no size given
    for (int i = 0; i < 150; i++) g.addNode();           // more than the old 20 / 100 nodes
    Edge* first = g.addEdge(0, 1, 1.0, 1.0, 5, 1);
    for (int i = 0; i < 150; i++)                        // 750 more roads (old pools: 100 / 200 / 500)
        for (int k = 1; k <= 5; k++)
            assert(g.addEdge(i, (i + k) % 150, 1.0, 1.0, 5, 1) != nullptr);
    assert(g.getNumNodes() == 150 && g.getNumEdges() == 751);
    assert(first->from == 0 && first->to == 1);          // pointer taken before growth is still valid
    assert(g.getEdge(0, 1) != nullptr);
    assert(!g.dijkstra(0, 149).empty());                 // routing still works on the big network
}
void test_graph_edge_pointers_stay_valid_while_growing() {
    Graph g;
    for (int i = 0; i < 3; i++) g.addNode();
    Edge* a = g.addEdge(0, 1, 2.0, 1.0, 5, 1);
    for (int i = 0; i < 5000; i++) g.addEdge(1, 2, 1.0, 1.0, 5, 1);
    assert(a == g.getEdge(0, 1));                        // same address, nothing was moved
    assert(g.nodes[1].incomingEdges[0] == a);            // node still points at the same edge
    assert(near(a->length, 2.0));
}
void test_graph_nodes_added_after_edges() {
    Graph g;
    g.addNode(); g.addNode();
    Edge* e = g.addEdge(0, 1, 1.0, 1.0, 5, 1);
    for (int i = 0; i < 500; i++) g.addNode();           // node storage grows and may move
    assert(g.getEdge(0, 1) == e && e->to == 1);
    assert(g.nodes[1].incomingEdges.size() == 1 && g.nodes[1].incomingEdges[0] == e);
    assert(g.addEdge(1, 500, 1.0, 1.0, 5, 1) != nullptr);
}
void test_repeated_build_and_destroy() {                 // run under AddressSanitizer to prove no leaks
    for (int round = 0; round < 50; round++) {
        Graph g;
        for (int i = 0; i < 100; i++) g.addNode();
        for (int i = 0; i < 99; i++) g.addEdge(i, i + 1, 1.0, 1.0, 5, 1);
        Simulation sim(&g, 5);
        sim.scheduleVehicle(0, 0, 99);
        for (int t = 0; t < 20; t++) sim.step();
    }
}
void test_simulation_has_one_signal_per_node() {
    Graph g;
    for (int i = 0; i < 150; i++) g.addNode();
    for (int i = 0; i < 149; i++) g.addEdge(i, i + 1, 1.0, 1.0, 5, 1);
    Simulation sim(&g, 5);
    assert(sim.signals.size() == 150);
    sim.scheduleVehicle(0, 0, 149);
    for (int t = 0; t < 600; t++) sim.step();
    assert(sim.metrics.totalVehiclesArrived == 1);
}
void test_many_vehicles_beyond_initial_reserve() {       // Simulation reserves room for 5000; use 6000
    Graph g;
    for (int i = 0; i < 4; i++) g.addNode();
    for (int i = 0; i < 4; i++) { g.addEdge(i, (i + 1) % 4, 1.0, 1.0, 50, 10); g.addEdge((i + 1) % 4, i, 1.0, 1.0, 50, 10); }
    Simulation sim(&g, 3);
    for (int i = 0; i < 6000; i++) sim.scheduleVehicle(i / 20, i % 4, (i + 2) % 4);
    for (int t = 0; t < 400; t++) sim.step();
    assert(sim.metrics.totalVehiclesSpawned == 6000);    // vehicle list grew past 5000 without problems
    assert(sim.vehicles.size() == 6000);
    assert(sim.metrics.totalVehiclesArrived > 0);
}

int main() {
    test_edge_free_flow_time();
    test_edge_bpr_full_road();
    test_edge_zero_capacity_is_safe();
    test_edge_zero_speed_is_safe();
    test_edge_flow_is_clamped();
    test_graph_directed_edges();
    test_graph_rejects_bad_node_ids();
    test_dijkstra_shortest_path();
    test_dijkstra_avoids_congestion();
    test_dijkstra_no_path_and_same_node();
    test_signal_gives_green_to_longest_queue();
    test_signal_all_red_when_no_queue();
    test_simulation_spawn_validation();
    test_simulation_vehicle_arrives();
    test_metrics_with_no_arrivals();
    test_graph_beyond_old_limits();
    test_graph_edge_pointers_stay_valid_while_growing();
    test_graph_nodes_added_after_edges();
    test_repeated_build_and_destroy();
    test_simulation_has_one_signal_per_node();
    test_many_vehicles_beyond_initial_reserve();
    std::cout << "All 21 tests passed\n";
    return 0;
}
