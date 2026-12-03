// Console baseline runner (no GUI). Runs one fixed scenario file for a fixed number of steps.
// Build (from DS_Project_TrafficSystem/):
//   g++ -std=c++17 -I. baseline/baseline_runner.cpp Graph.cpp Node.cpp Edge.cpp Simulation.cpp Metrics.cpp TrafficSignal.cpp Vehicle.cpp -o baseline_runner
// Run:   ./baseline_runner baseline/inputs/light.txt > baseline/scenario1_light.txt
#include <fstream>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include "Graph.h"
#include "Simulation.h"

static const int STEPS = 60;       // fixed so every run is repeatable
static const int GREEN_DURATION = 5;

static std::string nextLine(std::ifstream& f) {
    std::string l;
    while (std::getline(f, l)) {
        size_t s = l.find_first_not_of(" \t\r\n");
        if (s == std::string::npos) continue;
        return l.substr(s, l.find_last_not_of(" \t\r\n") - s + 1);
    }
    return "";
}

int main(int argc, char** argv) {
    if (argc < 2) { std::cerr << "usage: baseline_runner <input.txt>\n"; return 1; }
    std::ifstream f(argv[1]);
    if (!f) { std::cerr << "cannot open " << argv[1] << "\n"; return 1; }

    int n = std::stoi(nextLine(f));
    Graph g(n, n * 10);
    for (int i = 0; i < n; i++) g.addNode(nextLine(f));
    int m = std::stoi(nextLine(f));
    for (int i = 0; i < m; i++) {
        std::istringstream is(nextLine(f));
        int a, b, cap, dis; double len, spd;
        is >> a >> b >> len >> spd >> cap >> dis;
        g.addEdge(a, b, len, spd, cap, dis);
    }
    Simulation sim(&g, GREEN_DURATION);
    int v = std::stoi(nextLine(f));
    for (int i = 0; i < v; i++) {
        std::istringstream is(nextLine(f));
        int t, s, d; is >> t >> s >> d;
        sim.scheduleVehicle(t, s, d);
    }

    std::cout << "input=" << argv[1] << " steps=" << STEPS << " green=" << GREEN_DURATION << "\n";
    sim.run(STEPS, false);

    const Metrics& M = sim.metrics;
    double cong = 0, obj = 0;
    for (auto& s : M.history) { cong += s.avgCongestion; obj += s.objectiveFunctionValue; }
    if (!M.history.empty()) { cong /= M.history.size(); obj /= M.history.size(); }
    std::cout << std::fixed << std::setprecision(3)
              << "RESULT,avg_travel_time=" << M.getAverageTravelTime()
              << ",total_delay=" << M.getTotalDelay()
              << ",throughput=" << M.getThroughput(STEPS)
              << ",avg_congestion_pct=" << cong * 100.0
              << ",system_pressure=" << obj << "\n";
    return 0;
}
