#ifndef TRAFFIC_DEMAND_H
#define TRAFFIC_DEMAND_H

#include "Simulation.h"
#include "Graph.h"
#include <utility>
#include <vector>

// Creates reproducible demand events. During [peakStart, peakEnd], peakRate
// vehicles are generated per step; otherwise baseRate are generated.
std::vector<VehicleSpawnEvent> generateVariableDemand(
    int startStep, int endStep,
    const std::vector<std::pair<int, int>>& routes,
    int baseRate, int peakRate,
    int peakStart, int peakEnd,
    unsigned int seed);

std::vector<RoadIncidentEvent> generateRandomIncidents(
    const Graph& graph, int incidentCount, int firstStep, int lastStep,
    unsigned int seed);

// Sprint 3: reproducible emergency vehicle spawn events (event.emergency = true).
std::vector<VehicleSpawnEvent> generateEmergencyVehicles(
    int startStep, int endStep,
    const std::vector<std::pair<int, int>>& routes,
    int count, unsigned int seed);

#endif
