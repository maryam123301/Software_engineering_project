#include "TrafficDemand.h"
#include <random>

std::vector<VehicleSpawnEvent> generateVariableDemand(
    int startStep, int endStep,
    const std::vector<std::pair<int, int>>& routes,
    int baseRate, int peakRate,
    int peakStart, int peakEnd,
    unsigned int seed) {

    std::vector<VehicleSpawnEvent> events;
    if (startStep < 0 || endStep < startStep || routes.empty() ||
        baseRate < 0 || peakRate < baseRate ||
        peakStart < startStep || peakEnd > endStep || peakEnd < peakStart)
        return events;

    std::mt19937 generator(seed);
    std::uniform_int_distribution<size_t> routeChoice(0, routes.size() - 1);

    for (int step = startStep; step <= endStep; ++step) {
        int count = (step >= peakStart && step <= peakEnd) ? peakRate : baseRate;
        for (int i = 0; i < count; ++i) {
            const std::pair<int, int>& route = routes[routeChoice(generator)];
            events.push_back({step, route.first, route.second});
        }
    }
    return events;
}

std::vector<RoadIncidentEvent> generateRandomIncidents(
    const Graph& graph, int incidentCount, int firstStep, int lastStep,
    unsigned int seed) {

    std::vector<RoadIncidentEvent> events;
    if (incidentCount <= 0 || graph.allEdges.empty() ||
        firstStep < 0 || lastStep < firstStep) return events;

    std::mt19937 generator(seed);
    std::uniform_int_distribution<size_t> edgeChoice(0, graph.allEdges.size() - 1);
    std::uniform_int_distribution<int> timeChoice(firstStep, lastStep);
    std::uniform_int_distribution<int> durationChoice(2, 5);

    for (int i = 0; i < incidentCount; ++i) {
        const Edge& edge = graph.allEdges[edgeChoice(generator)];
        events.push_back({timeChoice(generator), edge.from, edge.to,
            durationChoice(generator), 0.5, 0.6});
    }
    return events;
}

std::vector<VehicleSpawnEvent> generateEmergencyVehicles(
    int startStep, int endStep,
    const std::vector<std::pair<int, int>>& routes,
    int count, unsigned int seed) {

    std::vector<VehicleSpawnEvent> events;
    if (count <= 0 || routes.empty() || startStep < 0 || endStep < startStep)
        return events;

    std::mt19937 generator(seed);
    std::uniform_int_distribution<size_t> routeChoice(0, routes.size() - 1);
    std::uniform_int_distribution<int> timeChoice(startStep, endStep);

    for (int i = 0; i < count; ++i) {
        const std::pair<int, int>& route = routes[routeChoice(generator)];
        events.push_back({ timeChoice(generator), route.first, route.second, true });
    }
    return events;
}
