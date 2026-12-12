#include "Simulation.h"
#include <algorithm>
#include <iomanip>
#include <stdexcept>
#include <cmath>
#include <string>

Simulation::Simulation(Graph* graph, int greenDuration, SignalMode mode)
    : graph(graph), metrics(1.0, 1.0),
      currentTime(0), nextVehicleId(0), signalMode(mode) {
    if (!graph) throw std::invalid_argument("Null graph");
    vehicles.reserve(5000);
    for (int i = 0; i < graph->numNodes; i++)
        signals.emplace_back(i, greenDuration, 0);
}

Vehicle& Simulation::getVehicle(int id) {
    return vehicles[static_cast<size_t>(id)];
}

void Simulation::scheduleVehicle(int t, int src, int dst) {
    spawnSchedule.push_back({ t, src, dst });
}

void Simulation::scheduleVehicles(const std::vector<VehicleSpawnEvent>& ev) {
    for (const auto& e : ev) spawnSchedule.push_back(e);
}

int Simulation::spawnVehicle(int source, int destination) {
    if (!graph->nodeExists(source) || !graph->nodeExists(destination)) {
        std::cerr << "spawnVehicle: bad node IDs\n"; return -1;
    }
    std::vector<Edge*> pathEdges = graph->dijkstra(source, destination);
    if (pathEdges.empty()) {
        std::cerr << "spawnVehicle: no path " << source << " -> " << destination << "\n";
        return -1;
    }

    int vid = nextVehicleId++;
    Vehicle v(vid, source, destination, currentTime);
    v.setPath(pathEdges);
    metrics.totalVehiclesSpawned++;

    if (source == destination) {
        v.arrive(currentTime);
        vehicles.push_back(v);
        metrics.recordArrival(v, 0.0);
        return vid;
    }

    v.status = Vehicle::Status::WAITING;
    vehicles.push_back(v);
    Edge* firstEdge = pathEdges[0];
    firstEdge->waitingQueue.push(vid);
    return vid;
}

void Simulation::run(int totalSteps, bool verbose) {
    std::cout << "\n=== SIMULATION START ===\n"
        << "Graph: " << graph->numNodes << " nodes, "
        << graph->getNumEdges() << " edges\n"
        << "Vehicles scheduled: " << spawnSchedule.size() << "\n"
        << "Steps: " << totalSteps << "\n\n";

    for (int t = 0; t < totalSteps; t++) {
        step();
        if (verbose) printCurrentState();
    }
    printFinalReport();
}

void Simulation::step() {
    resetEdgeCounters();
    tickVehicles();
    processSpawnEvents();
    updateSignals();
    dischargeQueues();
    updateFlows();
    metrics.update(currentTime, vehicles, *graph);
    currentTime++;
}

void Simulation::resetEdgeCounters() {
    for (Edge& e : graph->allEdges) e.resetStepCounters();
}

void Simulation::tickVehicles() {
    for (Vehicle& v : vehicles) {
        if (v.hasArrived() || !v.isMoving()) continue;

        bool finished = v.tick();
        if (!finished) continue;

        Edge* justDone = graph->getEdge(v.currentEdgeFrom, v.currentEdgeTo);
        if (justDone) justDone->departures++;

        v.pathIndex++;

        if (!v.hasNextEdge()) {
            double fft = computeFreeFlowTime(v.pathEdges);
            v.arrive(currentTime);
            metrics.recordArrival(v, fft);
        }
        else {
            v.startWaiting();
            Edge* nextEdge = v.getNextEdge();
            if (nextEdge) {
                nextEdge->waitingQueue.push(v.id);
            }
        }
    }
}

void Simulation::updateSignals() {
    for (int i = 0; i < graph->numNodes; i++)
        signals[static_cast<size_t>(i)].update(
            graph->nodes[i].incomingEdges, signalMode);
}

void Simulation::dischargeQueues() {
    for (Edge& e : graph->allEdges) {
        if (e.signalState == 0) continue;
        if (e.waitingQueue.empty()) continue;

        int released = 0;
        while (!e.waitingQueue.empty() && released < e.maxDischargeRate) {
            int vid = e.waitingQueue.front();
            Vehicle& v = getVehicle(vid);

            Edge* nextEdge = v.getNextEdge();
            if (!nextEdge) {
                e.waitingQueue.pop();
                continue;
            }

            if (nextEdge->capacity - nextEdge->flow <= 0) break;

            int travelTime = static_cast<int>(std::ceil(nextEdge->getTravelTime()));
            if (travelTime < 1) travelTime = 1;

            v.enterEdge(nextEdge, travelTime);
            nextEdge->arrivals++;
            e.waitingQueue.pop();
            released++;
        }
        e.discharged = released;
    }
}

void Simulation::updateFlows() {
    for (Edge& e : graph->allEdges) e.updateFlow();
}

void Simulation::processSpawnEvents() {
    for (const VehicleSpawnEvent& ev : spawnSchedule)
        if (ev.timeStep == currentTime)
            spawnVehicle(ev.source, ev.destination);
}

double Simulation::computeFreeFlowTime(const std::vector<Edge*>& path) const {
    double total = 0.0;
    for (Edge* e : path) total += e->getFreeFlowTime();
    return total;
}

TrafficSignal* Simulation::getSignal(int nodeId) {
    if (nodeId < 0 || nodeId >= static_cast<int>(signals.size())) return nullptr;
    return &signals[static_cast<size_t>(nodeId)];
}

void Simulation::printCurrentState() const {
    std::cout << "\n----------------------------------------------\n"
        << "  Time Step : " << std::setw(4) << (currentTime - 1)
        << "   Spawned: " << metrics.totalVehiclesSpawned
        << "   Arrived: " << metrics.totalVehiclesArrived
        << "  \n"
        << "--------------------------------------------------------\n";
    std::cout << "Edges:\n";
    for (const Edge& e : graph->allEdges) e.printState();
    std::cout << "Signals:\n";
    for (const TrafficSignal& s : signals) s.printState();
    std::cout << "Active Vehicles:\n";
    int shown = 0;
    for (const Vehicle& v : vehicles)
        if (!v.hasArrived()) { v.printState(); shown++; }
    if (!shown) std::cout << "  (all arrived)\n";
}

void Simulation::printFinalReport() const {
    std::cout << "\n=== SIMULATION COMPLETE after " << currentTime << " steps ===\n";
    metrics.printSummary();
    metrics.printStepHistory();
    const std::string csvFile =
    (signalMode == SignalMode::FIXED_TIME)
    ? "fixed_time_results.csv"
    : "adaptive_results.csv";

metrics.exportCSV(csvFile);
}