#ifndef METRICS_H
#define METRICS_H

#include <vector>
#include <iostream>
#include <iomanip>

class Vehicle;
class Graph;

// ============================================================
// Metrics.h — Tracks and reports all four performance metrics
// defined in section 4.10 of the project specification:
//
//   1. Average Travel Time  = (1/N) * Σ T_sd
//   2. Total Delay          = Σ (T_sd - T_sd_free)
//   3. Throughput           = vehicles arriving per time unit
//   4. Average Congestion   = (1/|E|) * Σ (f_ij / c_ij)
//
// Also tracks the objective function from 4.9:
//   min Σ_t Σ_(i,j) [α*Q_ij(t) + β*(f_ij/c_ij)²]
// ============================================================

struct StepSnapshot {
    int    timeStep;
    int    arrivedThisStep;
    double avgCongestion;
    double objectiveFunctionValue;
};

class Metrics {
public:

    // ── Accumulators ──────────────────────────────────────────
    int    totalVehiclesSpawned;
    int    totalVehiclesArrived;
    double totalTravelTime;    // Sum of all individual travel times
    double totalFreeFlowTime;  // Sum of free-flow times for same routes
    double totalDelay;         // Σ (T_sd - T_sd_free)

    // Sprint 3: emergency vehicle statistics
    int    emergencySpawned;
    int    emergencyArrived;
    double emergencyTravelTime;

    // Time-series log for post-simulation analysis
    std::vector<StepSnapshot> history;

    // Objective function weights (α, β from section 4.9)
    double objAlpha; // weight for queue length term
    double objBeta;  // weight for congestion squared term

    // ── Constructor ───────────────────────────────────────────
    Metrics(double objAlpha = 1.0, double objBeta = 1.0);

    // ── Per-Step Update ───────────────────────────────────────
    // Called every simulation step to record current state.
    void update(int timeStep,
        const std::vector<Vehicle>& vehicles,
        const Graph& graph);

    // ── On Vehicle Arrival ────────────────────────────────────
    // Called when a specific vehicle arrives at its destination.
    // freeFlowTime = what the travel time would be with no congestion.
    void recordArrival(const Vehicle& v, double freeFlowTime);

    // ── Final Report ──────────────────────────────────────────
    void printSummary() const;
    void printStepHistory() const; // Print per-step log

    // ── Computed Metrics ──────────────────────────────────────
    double getAverageTravelTime()  const;
    double getTotalDelay()         const;
    double getAverageEmergencyTravelTime() const;
    double getThroughput(int totalSteps) const;

private:
    // Computes the objective function value:
    //   Σ_(i,j) [α*Q_ij(t) + β*(f_ij/c_ij)²]
    double computeObjectiveFunction(const Graph& graph) const;
};

#endif // METRICS_H
