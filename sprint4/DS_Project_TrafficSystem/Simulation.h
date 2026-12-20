 #ifndef SIMULATION_H
#define SIMULATION_H

#include <vector>
#include <iostream>
#include "Graph.h"
#include "Vehicle.h"
#include "TrafficSignal.h"
#include "Metrics.h"

struct RoadIncidentEvent {
    int timeStep;
    int from;
    int to;
    int duration;
    double speedFactor;
    double capacityFactor;
};

struct VehicleSpawnEvent {
    int timeStep;
    int source;
    int destination;
    bool emergency = false;   // Sprint 3: emergency vehicle spawn
};

class Simulation {
public:
    Graph* graph;
    std::vector<Vehicle> vehicles;
    std::vector<TrafficSignal> signals;
    Metrics metrics;

    int currentTime;
    int nextVehicleId;
    int greenDurationSetting;
    TrafficSignal::Mode signalMode;

    std::vector<VehicleSpawnEvent> spawnSchedule;
    std::vector<RoadIncidentEvent> incidentSchedule;

    explicit Simulation(Graph* graph, int greenDuration = 5);

    void scheduleVehicle(int timeStep, int source, int destination);
    void scheduleVehicles(const std::vector<VehicleSpawnEvent>& events);
    void scheduleIncident(const RoadIncidentEvent& event);
    void scheduleEmergencyVehicle(int timeStep, int source, int destination);
    int  spawnVehicle(int source, int destination, bool emergency = false);

    // Sprint 4: controls used by the GUI
    void setSignalMode(TrafficSignal::Mode mode);
    void setGreenDuration(int steps);
    int  countActiveIncidents() const;
    int  countActiveEmergency() const;
    void reset();   // replay the scenario from step 0 (schedules are kept)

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
    void processIncidentEvents();
    void prioritizeEmergencyInQueue(Edge& e);

    double computeFreeFlowTime(const std::vector<Edge*>& path) const;
    TrafficSignal* getSignal(int nodeId);
};

#endif  