#include "Simulation.h"
#include <algorithm>
#include <iomanip>
#include <stdexcept>
#include <cmath>

Simulation::Simulation(Graph* graph, int greenDuration)
    : graph(graph), metrics(1.0, 1.0), currentTime(0), nextVehicleId(0),
      greenDurationSetting(greenDuration), signalMode(TrafficSignal::Mode::ADAPTIVE) {
    if (!graph) throw std::invalid_argument("Null graph");
    vehicles.reserve(5000);
    for (int i = 0; i < graph->numNodes; i++)
        signals.emplace_back(i, greenDuration, 0);
}

Vehicle& Simulation::getVehicle(int id) {
    return vehicles[static_cast<size_t>(id)];
}

void Simulation::setSignalMode(TrafficSignal::Mode mode) {
    signalMode = mode;
    for (TrafficSignal& s : signals) {
        s.mode = mode;
        s.activeEdge = nullptr;   // start a fresh phase in the new mode
        s.timerCount = 0;
        s.fixedIndex = 0;
    }
}

void Simulation::setGreenDuration(int steps) {
    if (steps < 1) steps = 1;
    greenDurationSetting = steps;
    for (TrafficSignal& s : signals) s.greenDuration = steps;
}

int Simulation::countActiveIncidents() const {
    int n = 0;
    for (const Edge& e : graph->allEdges) if (e.isIncidentActive()) n++;
    return n;
}

int Simulation::countActiveEmergency() const {
    int n = 0;
    for (const Vehicle& v : vehicles) if (v.isEmergency() && !v.hasArrived()) n++;
    return n;
}

// Sprint 4: GUI "Reset Simulation". Clears all dynamic state; the scheduled
// vehicles and incidents are kept so the same scenario replays from step 0.
void Simulation::reset() {
    vehicles.clear();
    vehicles.reserve(5000);
    nextVehicleId = 0;
    currentTime = 0;
    metrics = Metrics(1.0, 1.0);
    for (Edge& e : graph->allEdges) e.resetDynamicState();
    signals.clear();
    for (int i = 0; i < graph->numNodes; i++) {
        signals.emplace_back(i, greenDurationSetting, 0);
        signals.back().mode = signalMode;
    }
}

void Simulation::scheduleVehicle(int t, int src, int dst) {
    spawnSchedule.push_back({ t, src, dst });
}

void Simulation::scheduleVehicles(const std::vector<VehicleSpawnEvent>& ev) {
    for (const auto& e : ev) spawnSchedule.push_back(e);
}

void Simulation::scheduleEmergencyVehicle(int t, int src, int dst) {
    spawnSchedule.push_back({ t, src, dst, true });
}

void Simulation::scheduleIncident(const RoadIncidentEvent& event) {
    if (event.timeStep < 0 || event.duration <= 0 ||
        event.speedFactor <= 0.0 || event.speedFactor > 1.0 ||
        event.capacityFactor <= 0.0 || event.capacityFactor > 1.0)
        return;
    if (!graph->getEdge(event.from, event.to)) return;
    incidentSchedule.push_back(event);
}

int Simulation::spawnVehicle(int source, int destination, bool emergency) {
    if (!graph->nodeExists(source) || !graph->nodeExists(destination)) {
        std::cerr << "spawnVehicle: bad node IDs\n"; return -1;
    }
    std::vector<Edge*> pathEdges = graph->dijkstra(source, destination);
    if (pathEdges.empty()) {
        std::cerr << "spawnVehicle: no path " << source << " -> " << destination << "\n";
        return -1;
    }

    int vid = nextVehicleId++;
    Vehicle v(vid, source, destination, currentTime,
              emergency ? Vehicle::Type::EMERGENCY : Vehicle::Type::NORMAL);
    v.setPath(pathEdges);
    metrics.totalVehiclesSpawned++;
    if (emergency) metrics.emergencySpawned++;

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
    for (Edge& edge : graph->allEdges) edge.updateIncident();
    processIncidentEvents();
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
        signals[static_cast<size_t>(i)].update(graph->nodes[i].incomingEdges);
}

void Simulation::dischargeQueues() {
    for (Edge& e : graph->allEdges) {
        if (e.waitingQueue.empty()) continue;

        // Sprint 3: emergency vehicles move to the front of the queue and
        // may pass a red signal; normal vehicles still need a green signal.
        prioritizeEmergencyInQueue(e);

        int released = 0;
        while (!e.waitingQueue.empty() && released < e.maxDischargeRate) {
            int vid = e.waitingQueue.front();
            Vehicle& v = getVehicle(vid);
            if (e.signalState == 0 && !v.isEmergency()) break;

            Edge* nextEdge = v.getNextEdge();
            if (!nextEdge) {
                e.waitingQueue.pop();
                continue;
            }

            if (!v.isEmergency() &&
                nextEdge->getEffectiveCapacity() - nextEdge->flow <= 0) break;

            double rawTime = nextEdge->getTravelTime();
            if (v.isEmergency()) rawTime *= 0.5;   // emergency vehicles travel faster
            int travelTime = static_cast<int>(std::ceil(rawTime));
            if (travelTime < 1) travelTime = 1;

            v.enterEdge(nextEdge, travelTime);
            nextEdge->arrivals++;
            e.waitingQueue.pop();
            released++;
        }
        e.discharged = released;
    }
}

// Stable reorder: emergency vehicle IDs first, normal vehicles keep their order.
void Simulation::prioritizeEmergencyInQueue(Edge& e) {
    std::vector<int> emergency, normal;
    std::queue<int> copy = e.waitingQueue;
    bool any = false;
    while (!copy.empty()) {
        int vid = copy.front();
        copy.pop();
        if (getVehicle(vid).isEmergency()) { emergency.push_back(vid); any = true; }
        else normal.push_back(vid);
    }
    if (!any) return;
    std::queue<int> reordered;
    for (int vid : emergency) reordered.push(vid);
    for (int vid : normal) reordered.push(vid);
    e.waitingQueue = reordered;
}

void Simulation::updateFlows() {
    for (Edge& e : graph->allEdges) e.updateFlow();
}

void Simulation::processIncidentEvents() {
    for (const RoadIncidentEvent& event : incidentSchedule) {
        if (event.timeStep != currentTime) continue;
        Edge* edge = graph->getEdge(event.from, event.to);
        if (edge)
            edge->startIncident(event.duration, event.speedFactor, event.capacityFactor);
    }
}

void Simulation::processSpawnEvents() {
    for (const VehicleSpawnEvent& ev : spawnSchedule)
        if (ev.timeStep == currentTime)
            spawnVehicle(ev.source, ev.destination, ev.emergency);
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
}