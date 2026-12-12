 #ifndef SIMULATION_H
#define SIMULATION_H

#include <vector>
#include <iostream>
#include "Graph.h"
#include "Vehicle.h"
#include "TrafficSignal.h"
#include "Metrics.h"

struct VehicleSpawnEvent {
    int timeStep;
    int source;
    int destination;
};

class Simulation {
public:
    Graph* graph;
    std::vector<Vehicle> vehicles;
    std::vector<TrafficSignal> signals;
    Metrics metrics;

    int currentTime;
    int nextVehicleId;
    SignalMode signalMode;

    std::vector<VehicleSpawnEvent> spawnSchedule;

    explicit Simulation(Graph* graph, int greenDuration = 5,
                    SignalMode mode = SignalMode::ADAPTIVE);

    void scheduleVehicle(int timeStep, int source, int destination);
    void scheduleVehicles(const std::vector<VehicleSpawnEvent>& events);
    int  spawnVehicle(int source, int destination);

    void run(int totalSteps, bool verbose = true);
    void step();

    void printCurrentState() const;
    void printFinalReport() const;

private:
    Vehicle& getVehicle(int id);

    void resetEdgeCounters();
    void tickVehicles();
    void updateSignals();
    void dischargeQueues();
    void updateFlows();
    void processSpawnEvents();

    double computeFreeFlowTime(const std::vector<Edge*>& path) const;
    TrafficSignal* getSignal(int nodeId);
};

#endif  