#include "Metrics.h"
#include "Vehicle.h"
#include "Graph.h"
#include <fstream>
#include <string>

Metrics::Metrics(double objAlpha, double objBeta)
    : totalVehiclesSpawned(0),
      totalVehiclesArrived(0),
      totalTravelTime(0.0),
      totalFreeFlowTime(0.0),
      totalDelay(0.0),
      objAlpha(objAlpha),
      objBeta(objBeta) {
}

void Metrics::update(
    int timeStep,
    const std::vector<Vehicle>& vehicles,
    const Graph& graph) {

    int arrivedThisStep = 0;

    for (const Vehicle& v : vehicles) {
        if (v.hasArrived() && v.arrivalTime == timeStep)
            arrivedThisStep++;
    }

    StepSnapshot snap;
    snap.timeStep = timeStep;
    snap.arrivedThisStep = arrivedThisStep;
    snap.avgCongestion = graph.getAverageCongestion();
    snap.objectiveFunctionValue = computeObjectiveFunction(graph);

    history.push_back(snap);
}

void Metrics::recordArrival(const Vehicle& v, double freeFlowTime) {
    totalVehiclesArrived++;

    double tt = static_cast<double>(v.getTotalTravelTime());
    totalTravelTime += tt;
    totalFreeFlowTime += freeFlowTime;

    double delay = tt - freeFlowTime;

    if (delay < 0.0)
        delay = 0.0;

    totalDelay += delay;
}

double Metrics::getAverageTravelTime() const {
    if (totalVehiclesArrived == 0)
        return 0.0;

    return totalTravelTime / totalVehiclesArrived;
}

double Metrics::getTotalDelay() const {
    return totalDelay;
}

double Metrics::getThroughput(int totalSteps) const {
    if (totalSteps <= 0)
        return 0.0;

    return static_cast<double>(totalVehiclesArrived) / totalSteps;
}

// Objective function
double Metrics::computeObjectiveFunction(const Graph& graph) const {
    double value = 0.0;

    for (const Edge& e : graph.allEdges) {
        double qTerm = objAlpha * e.getQueueLength();
        double cTerm = objBeta * e.getCongestion() * e.getCongestion();

        value += qTerm + cTerm;
    }

    return value;
}

// CSV EXPORT
bool Metrics::exportCSV(const std::string& filename) const {
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: Could not create CSV file: "
                  << filename << "\n";
        return false;
    }

    file << "TimeStep,Arrived,AverageCongestion,ObjectiveFunction\n";

    for (const auto& s : history) {
        file << s.timeStep << ","
             << s.arrivedThisStep << ","
             << s.avgCongestion << ","
             << s.objectiveFunctionValue << "\n";
    }

    file.close();

    std::cout << "CSV exported successfully: "
              << filename << "\n";

    return true;
}

// FINAL SUMMARY
void Metrics::printSummary() const {
    int totalSteps = static_cast<int>(history.size());

    double avgCong = 0.0;

    for (const auto& s : history)
        avgCong += s.avgCongestion;

    if (!history.empty())
        avgCong /= history.size();

    std::cout << "\n";
    std::cout << "-----------------------------------------------\n";
    std::cout << "         SIMULATION PERFORMANCE METRICS       \n";
    std::cout << "-----------------------------------------------\n";

    std::cout << std::fixed << std::setprecision(2);

    std::cout << " Vehicles Spawned : "
              << std::setw(6) << totalVehiclesSpawned << "\n";

    std::cout << " Vehicles Arrived : "
              << std::setw(6) << totalVehiclesArrived << "\n";

    std::cout << " Average Travel Time: "
              << std::setw(9) << getAverageTravelTime() << " steps\n";

    std::cout << " Total Delay        : "
              << std::setw(9) << getTotalDelay() << " steps\n";

    std::cout << " Throughput         : "
              << std::setw(9) << getThroughput(totalSteps)
              << " vehicles/step\n";

    std::cout << " Avg Network Cong.  : "
              << std::setw(9) << avgCong * 100.0 << " %\n";

    std::cout << "----------------------------------------------------\n\n";
}

// PER-STEP HISTORY
void Metrics::printStepHistory() const {
    std::cout << "\n--- Per-Step Metric Log ---\n";

    std::cout << std::left
              << std::setw(8) << "Step"
              << std::setw(12) << "Arrived"
              << std::setw(16) << "Avg Congestion"
              << std::setw(16) << "Objective Fn"
              << "\n"
              << std::string(52, '-') << "\n";

    for (const auto& s : history) {
        std::cout << std::fixed << std::setprecision(3)
                  << std::setw(8) << s.timeStep
                  << std::setw(12) << s.arrivedThisStep
                  << std::setw(16) << s.avgCongestion * 100.0
                  << std::setw(16) << s.objectiveFunctionValue
                  << "\n";
    }
}
