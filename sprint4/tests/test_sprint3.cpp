#include "../DS_Project_TrafficSystem/TrafficDemand.h"
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    Graph graph(2, 4);
    graph.addNode("A");
    graph.addNode("B");
    Edge* road = graph.addEdge(0, 1, 10.0, 10.0, 10, 2);

    std::vector<std::pair<int, int>> routes;
    routes.push_back({0, 1});
    std::vector<VehicleSpawnEvent> demand =
        generateVariableDemand(0, 3, routes, 1, 3, 1, 2, 42);
    assert(demand.size() == 8); // 1 + 3 + 3 + 1
    assert(demand[0].timeStep == 0);
    assert(demand[1].timeStep == 1);

    std::vector<VehicleSpawnEvent> repeat =
        generateVariableDemand(0, 3, routes, 1, 3, 1, 2, 42);
    assert(repeat.size() == demand.size());

    road->startIncident(2, 0.5, 0.6);
    assert(road->isIncidentActive());
    assert(road->getEffectiveCapacity() == 6);
    assert(road->getTravelTime() > road->getFreeFlowTime());
    road->updateIncident();
    assert(road->isIncidentActive());
    road->updateIncident();
    assert(!road->isIncidentActive());
    assert(road->getEffectiveCapacity() == 10);

    Simulation sim(&graph);
    sim.scheduleIncident({0, 0, 1, 3, 0.5, 0.6});
    sim.step();
    assert(road->isIncidentActive());

    // ---- Emergency vehicle priority (Sprint 3) ----
    {
        Graph g2(2, 4);
        g2.addNode("A");
        g2.addNode("B");
        g2.addEdge(0, 1, 10.0, 10.0, 10, 1); // releases 1 vehicle per step
        Simulation s2(&g2);
        int normalId = s2.spawnVehicle(0, 1, false);   // queued first
        int emergencyId = s2.spawnVehicle(0, 1, true); // queued second
        assert(s2.vehicles[emergencyId].isEmergency());
        assert(!s2.vehicles[normalId].isEmergency());
        assert(s2.metrics.emergencySpawned == 1);
        s2.step();
        // Emergency vehicle jumps the queue even though it arrived later.
        assert(s2.vehicles[emergencyId].isMoving());
        assert(s2.vehicles[normalId].isWaiting());
    }

    // Emergency vehicles pass a red signal; normal vehicles must wait.
    {
        Graph g3(3, 4);
        g3.addNode("A");
        g3.addNode("B");
        g3.addNode("C");
        Edge* ac = g3.addEdge(0, 2, 10.0, 10.0, 10, 2);
        Edge* bc = g3.addEdge(1, 2, 10.0, 10.0, 10, 2);
        Simulation s3(&g3);
        for (int i = 0; i < 3; ++i) s3.spawnVehicle(0, 2, false); // long queue gets green
        int waiting = s3.spawnVehicle(1, 2, false);               // shorter queue stays red
        int urgent = s3.spawnVehicle(1, 2, true);
        s3.step();
        assert(ac->signalState == 1 && bc->signalState == 0);
        assert(s3.vehicles[urgent].isMoving());   // emergency passed the red signal
        assert(s3.vehicles[waiting].isWaiting()); // normal vehicle respected it
    }

    // Emergency events are reproducible and flagged.
    {
        std::vector<VehicleSpawnEvent> e1 = generateEmergencyVehicles(0, 10, routes, 3, 7);
        std::vector<VehicleSpawnEvent> e2 = generateEmergencyVehicles(0, 10, routes, 3, 7);
        assert(e1.size() == 3 && e2.size() == 3);
        for (size_t i = 0; i < e1.size(); ++i) {
            assert(e1[i].emergency);
            assert(e1[i].timeStep == e2[i].timeStep);
        }
    }

    std::cout << "Sprint 3 tests passed.\n";
    return 0;
}
