#include "../DS_Project_TrafficSystem/TrafficDemand.h"
#include <cassert>
#include <iostream>

// Builds A->C and B->C so node C has two incoming roads.
static void buildJunction(Graph& g, Edge*& ac, Edge*& bc) {
    g.addNode("A");
    g.addNode("B");
    g.addNode("C");
    ac = g.addEdge(0, 2, 10.0, 10.0, 10, 2);
    bc = g.addEdge(1, 2, 10.0, 10.0, 10, 2);
}

int main() {
    // 1. Fixed-time mode rotates green between roads even when one queue is empty.
    {
        Graph g(3, 4);
        Edge *ac, *bc;
        buildJunction(g, ac, bc);
        Simulation sim(&g, 2);
        sim.setSignalMode(TrafficSignal::Mode::FIXED_TIME);
        sim.spawnVehicle(0, 2); // queue only on A->C
        bool acGreen = false, bcGreen = false;
        for (int i = 0; i < 8; ++i) {
            sim.step();
            if (ac->signalState == 1) acGreen = true;
            if (bc->signalState == 1) bcGreen = true;
        }
        assert(acGreen && bcGreen);
    }

    // 2. Adaptive mode (default) never gives green to an empty road.
    {
        Graph g(3, 4);
        Edge *ac, *bc;
        buildJunction(g, ac, bc);
        Simulation sim(&g, 2);
        assert(sim.signalMode == TrafficSignal::Mode::ADAPTIVE);
        sim.spawnVehicle(0, 2);
        bool bcGreen = false;
        for (int i = 0; i < 8; ++i) {
            sim.step();
            if (bc->signalState == 1) bcGreen = true;
        }
        assert(!bcGreen);
    }

    // 3. Green duration can be changed at run time (GUI slider).
    {
        Graph g(3, 4);
        Edge *ac, *bc;
        buildJunction(g, ac, bc);
        Simulation sim(&g, 5);
        sim.setGreenDuration(3);
        for (const TrafficSignal& s : sim.signals) assert(s.greenDuration == 3);
    }

    // 4. A vehicle remembers the travel time of its current road (smooth GUI animation).
    {
        Graph g(2, 4);
        g.addNode("A");
        g.addNode("B");
        g.addEdge(0, 1, 10.0, 5.0, 10, 2);
        Simulation sim(&g);
        int id = sim.spawnVehicle(0, 1);
        sim.step();
        assert(sim.vehicles[id].isMoving());
        assert(sim.vehicles[id].edgeTravelTime >= 1);
        assert(sim.vehicles[id].edgeTravelTime == sim.vehicles[id].remainingTime);
    }

    // 5. Reset restores the simulation to step 0 and keeps the schedule.
    {
        Graph g(2, 4);
        g.addNode("A");
        g.addNode("B");
        Edge* road = g.addEdge(0, 1, 10.0, 10.0, 10, 2);
        Simulation sim(&g);
        sim.scheduleVehicle(0, 0, 1);
        sim.scheduleEmergencyVehicle(1, 0, 1);
        sim.scheduleIncident({ 1, 0, 1, 5, 0.5, 0.6 });
        for (int i = 0; i < 4; ++i) sim.step();
        assert(sim.currentTime == 4);
        assert(sim.metrics.totalVehiclesSpawned == 2);
        assert(sim.countActiveIncidents() == 1);

        sim.reset();
        assert(sim.currentTime == 0);
        assert(sim.vehicles.empty());
        assert(sim.metrics.totalVehiclesSpawned == 0);
        assert(sim.metrics.emergencySpawned == 0);
        assert(sim.countActiveIncidents() == 0);
        assert(road->flow == 0 && road->getQueueLength() == 0);
        assert(sim.spawnSchedule.size() == 2 && sim.incidentSchedule.size() == 1);

        for (int i = 0; i < 4; ++i) sim.step();      // same scenario replays
        assert(sim.metrics.totalVehiclesSpawned == 2);
        assert(sim.metrics.emergencySpawned == 1);
    }

    std::cout << "Sprint 4 tests passed.\n";
    return 0;
}
