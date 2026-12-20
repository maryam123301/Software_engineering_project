#include "Edge.h"
#include <cmath>
#include <iomanip>

Edge::Edge(int from, int to, double length, double maxSpeed,
    int capacity, int maxDischargeRate,
    double alpha, double beta)
    : from(from), to(to),
    length(length), maxSpeed(maxSpeed),
    capacity(capacity),
    alpha(alpha), beta(beta),
    flow(0), arrivals(0), departures(0), discharged(0),
    signalState(0),
    maxDischargeRate(maxDischargeRate),
    incidentStepsRemaining(0), incidentSpeedFactor(1.0), incidentCapacityFactor(1.0)
{
}

// w_free = l / v_max
double Edge::getFreeFlowTime() const {
    if (maxSpeed <= 0.0) return 1.0;
    return length / maxSpeed;
}

// BPR: w_ij(t) = w_free * (1 + alpha * (f/c)^beta)
double Edge::getTravelTime() const {
    double effectiveSpeed = maxSpeed * incidentSpeedFactor;
    double wFree = (effectiveSpeed <= 0.0) ? getFreeFlowTime() : length / effectiveSpeed;
    int effectiveCapacity = getEffectiveCapacity();
    if (effectiveCapacity <= 0) return wFree;
    double rho = static_cast<double>(flow) / effectiveCapacity;
    return wFree * (1.0 + alpha * std::pow(rho, beta));
}

// rho = f / c
double Edge::getCongestion() const {
    int effectiveCapacity = getEffectiveCapacity();
    if (effectiveCapacity <= 0) return 0.0;
    return static_cast<double>(flow) / effectiveCapacity;
}

int Edge::getEffectiveCapacity() const {
    int result = static_cast<int>(capacity * incidentCapacityFactor);
    return (result < 1) ? 1 : result;
}

bool Edge::isIncidentActive() const {
    return incidentStepsRemaining > 0;
}

void Edge::startIncident(int duration, double speedFactor, double capacityFactor) {
    if (duration <= 0) return;
    if (speedFactor <= 0.0 || speedFactor > 1.0 ||
        capacityFactor <= 0.0 || capacityFactor > 1.0) return;
    incidentStepsRemaining = duration;
    incidentSpeedFactor = speedFactor;
    incidentCapacityFactor = capacityFactor;
}

void Edge::updateIncident() {
    if (incidentStepsRemaining <= 0) return;
    incidentStepsRemaining--;
    if (incidentStepsRemaining == 0) {
        incidentSpeedFactor = 1.0;
        incidentCapacityFactor = 1.0;
    }
}

int Edge::getQueueLength() const {
    return static_cast<int>(waitingQueue.size());
}

// f(t+1) = f(t) + arrivals - departures
void Edge::updateFlow() {
    flow = flow + arrivals - departures;
    if (flow < 0)        flow = 0;
    if (flow > getEffectiveCapacity()) flow = getEffectiveCapacity();
}

void Edge::resetStepCounters() {
    arrivals = 0;
    departures = 0;
    discharged = 0;
}

void Edge::printState() const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Edge [" << from << " -> " << to << "]"
        << "  Flow: " << flow << "/" << capacity
        << "  Queue: " << getQueueLength()
        << "  Cong: " << getCongestion() * 100.0 << "%"
        << "  Time: " << getTravelTime()
        << "  Sig: " << (signalState ? "GREEN" : "RED  ")
        << "\n";
}

// Sprint 4: return the road to its initial empty state (used by Reset in the GUI).
void Edge::resetDynamicState() {
    flow = 0;
    arrivals = 0;
    departures = 0;
    discharged = 0;
    signalState = 0;
    incidentStepsRemaining = 0;
    incidentSpeedFactor = 1.0;
    incidentCapacityFactor = 1.0;
    waitingQueue = std::queue<int>();
}
