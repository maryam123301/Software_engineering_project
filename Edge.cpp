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
    maxDischargeRate(maxDischargeRate)
{
}

// w_free = l / v_max
double Edge::getFreeFlowTime() const {
    if (maxSpeed <= 0.0) return 1.0;
    return length / maxSpeed;
}

// BPR: w_ij(t) = w_free * (1 + alpha * (f/c)^beta)
double Edge::getTravelTime() const {
    double wFree = getFreeFlowTime();
    if (capacity <= 0) return wFree;
    double rho = static_cast<double>(flow) / capacity;
    return wFree * (1.0 + alpha * std::pow(rho, beta));
}

// rho = f / c
double Edge::getCongestion() const {
    if (capacity <= 0) return 0.0;
    return static_cast<double>(flow) / capacity;
}

int Edge::getQueueLength() const {
    return static_cast<int>(waitingQueue.size());
}

// f(t+1) = f(t) + arrivals - departures
void Edge::updateFlow() {
    flow = flow + arrivals - departures;
    if (flow < 0)        flow = 0;
    if (flow > capacity) flow = capacity;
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
