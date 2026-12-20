#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <fstream>
#include <sstream>

#include "Graph.h"
#include "Simulation.h"
#include "GUI.h"
#include "TrafficDemand.h"

// Input helpers (same as before)
int readInt(const std::string& prompt,
    int minVal = std::numeric_limits<int>::min(),
    int maxVal = std::numeric_limits<int>::max()) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minVal && value <= maxVal)
            return value;
        std::cout << "  [!] Invalid input.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double readDouble(const std::string& prompt, double minVal = 0.001) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minVal) return value;
        std::cout << "  [!] Invalid input.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

bool readYesNo(const std::string& prompt) {
    char ch;
    while (true) {
        std::cout << prompt << " (y/n): ";
        std::cin >> ch;
        if (ch == 'y' || ch == 'Y') return true;
        if (ch == 'n' || ch == 'N') return false;
        std::cout << "  [!] Please enter y or n.\n";
    }
}

bool loadDemoNetwork(Graph*& outGraph, std::vector<VehicleSpawnEvent>& outEvents) {
    std::ifstream file("Custom Network Input.txt");
    if (!file.is_open()) {
        std::cerr << "Error: Could not open Custom Network Input.txt\n";
        return false;
    }
    std::string line;
    int lineNum = 0;
    auto getNext = [&]() -> std::string {
        while (std::getline(file, line)) {
            lineNum++;
            size_t s = line.find_first_not_of(" \t\r\n");
            if (s == std::string::npos) continue;
            size_t e = line.find_last_not_of(" \t\r\n");
            return line.substr(s, e - s + 1);
        }
        return "";
        };

    std::string token = getNext();
    if (token.empty()) return false;
    int numNodes = std::stoi(token);
    if (numNodes < 2 || numNodes > 100) return false;

    Graph* g = new Graph(numNodes, numNodes * 10);
    outGraph = g;

    for (int i = 0; i < numNodes; i++) {
        std::string name = getNext();
        if (name.empty()) { delete g; return false; }
        g->addNode(name);
    }

    token = getNext();
    if (token.empty()) { delete g; return false; }
    int numEdges = std::stoi(token);

    for (int i = 0; i < numEdges; i++) {
        std::string el = getNext();
        if (el.empty()) { delete g; return false; }
        std::istringstream iss(el);
        int from, to, cap, dis;
        double len, spd;
        if (!(iss >> from >> to >> len >> spd >> cap >> dis)) {
            delete g; return false;
        }
        g->addEdge(from, to, len, spd, cap, dis);
    }

    token = getNext();
    if (token.empty()) return true;
    int numV = std::stoi(token);
    for (int i = 0; i < numV; i++) {
        std::string vl = getNext();
        if (vl.empty()) { delete g; return false; }
        std::istringstream iss(vl);
        int t, s, d;
        if (!(iss >> t >> s >> d)) { delete g; return false; }
        outEvents.push_back({ t, s, d });
    }
    return true;
}

Graph* buildManualNetwork(std::vector<VehicleSpawnEvent>& spawnEvents) {
    std::cout << "\n=== Manual Network Builder ===\n";
    int numNodes = readInt("Enter number of intersections (2-20): ", 2, 20);
    Graph* g = new Graph(numNodes, 200);
    for (int i = 0; i < numNodes; i++) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Name for intersection " << i << ": ";
        std::string name; std::getline(std::cin, name);
        if (name.empty()) name = "Node_" + std::to_string(i);
        g->addNode(name);
    }
    int numEdges = readInt("Enter number of roads: ", 1, 200);
    for (int i = 0; i < numEdges; i++) {
        std::cout << "\n-- Road " << (i + 1) << " --\n";
        int from = readInt("  From: ", 0, numNodes - 1);
        int to = readInt("  To  : ", 0, numNodes - 1);
        if (from == to) { std::cout << "Self-loop not allowed.\n"; i--; continue; }
        double len = readDouble("  Length: ");
        double spd = readDouble("  Max speed: ");
        int cap = readInt("  Capacity: ", 1, 1000);
        int dis = readInt("  Discharge rate: ", 1, cap);
        g->addEdge(from, to, len, spd, cap, dis);
    }
    if (readYesNo("\nAdd vehicles now?")) {
        int nv = readInt("How many? ", 1, 500);
        for (int i = 0; i < nv; i++) {
            int s = readInt("  Src: ", 0, numNodes - 1);
            int d = readInt("  Dst: ", 0, numNodes - 1);
            int t = readInt("  Time: ", 0, 9999);
            spawnEvents.push_back({ t, s, d });
        }
    }
    return g;
}

int main() {
    std::cout << "\nWelcome to the Traffic Flow Optimization System\n";

    Graph* g = nullptr;
    std::vector<VehicleSpawnEvent> events;
    int choice = 0;

    while (choice == 0) {
        std::cout << "\n--------------------------------------------\n";
        std::cout << "   1. Run Demo Simulation (file)\n";
        std::cout << "   2. Build Custom Network (manual)\n";
        std::cout << "   3. Exit\n";
        std::cout << "--------------------------------------------\n";
        choice = readInt("Select option: ", 1, 3);

        if (choice == 1) {
            if (!loadDemoNetwork(g, events)) {
                std::cout << "Failed to load. Check Custom Network Input.txt exists.\n";
                choice = 0;
            }
        }
        else if (choice == 2) {
            g = buildManualNetwork(events);
        }
        else if (choice == 3) {
            return 0;
        }
    }

    if (g == nullptr) {
        std::cerr << "Error: No graph loaded. Exiting.\n";
        return -1;
    }

    int greenDuration = readInt("Green phase duration T_g (1-20): ", 1, 20);

    Simulation sim(g, greenDuration);
    sim.scheduleVehicles(events);

    // Sprint 3: optional variable traffic demand generation.
    if (readYesNo("Enable variable traffic demand?")) {
        int baseRate = readInt("Vehicles per normal step (0-20): ", 0, 20);
        int peakRate = readInt("Vehicles per peak step (base to 30): ", baseRate, 30);
        int peakStart = readInt("Peak start step: ", 0, 9999);
        int peakEnd = readInt("Peak end step: ", peakStart, 9999);

        std::vector<std::pair<int, int>> routes;
        for (int from = 0; from < g->numNodes; ++from)
            for (int to = 0; to < g->numNodes; ++to)
                if (from != to && !g->dijkstra(from, to).empty())
                    routes.push_back({ from, to });

        std::vector<VehicleSpawnEvent> demand = generateVariableDemand(
            0, peakEnd + 10, routes, baseRate, peakRate,
            peakStart, peakEnd, 2026);
        sim.scheduleVehicles(demand);
        std::cout << "Generated " << demand.size()
                  << " variable-demand vehicle events.\n";
    }

    // Sprint 3: optional reproducible random road incidents.
    if (readYesNo("Enable random road incidents?")) {
        int count = readInt("Number of incidents (1-20): ", 1, 20);
        int lastStep = readInt("Last possible incident start step: ", 0, 9999);
        std::vector<RoadIncidentEvent> incidents =
            generateRandomIncidents(*g, count, 0, lastStep, 303);
        for (const RoadIncidentEvent& incident : incidents)
            sim.scheduleIncident(incident);
        std::cout << "Scheduled " << incidents.size()
                  << " random road incidents.\n";
    }

    // Sprint 3: optional emergency vehicles (priority over normal traffic).
    if (readYesNo("Enable emergency vehicles?")) {
        int count = readInt("Number of emergency vehicles (1-10): ", 1, 10);
        int lastStep = readInt("Last possible spawn step: ", 0, 9999);

        std::vector<std::pair<int, int>> routes;
        for (int from = 0; from < g->numNodes; ++from)
            for (int to = 0; to < g->numNodes; ++to)
                if (from != to && !g->dijkstra(from, to).empty())
                    routes.push_back({ from, to });

        std::vector<VehicleSpawnEvent> emergency =
            generateEmergencyVehicles(0, lastStep, routes, count, 404);
        sim.scheduleVehicles(emergency);
        std::cout << "Scheduled " << emergency.size()
                  << " emergency vehicles.\n";
    }

    // Sprint 4: choose the starting signal mode (can also be changed in the GUI).
    if (readYesNo("Use fixed-time signals instead of adaptive?"))
        sim.setSignalMode(TrafficSignal::Mode::FIXED_TIME);

    GUI gui(1280, 800);
    gui.greenDuration = greenDuration;
    gui.layoutNodes(g->numNodes);

    // Optional font
    if (!gui.loadFont("RobotoCondensed-VariableFont_wght.ttf"))
        gui.loadFont("C:/Windows/Fonts/arial.ttf");

    bool shouldStep = false;
    bool shouldReset = false;

    while (gui.window.isOpen()) {
        while (const auto event = gui.window.pollEvent()) {
            ImGui::SFML::ProcessEvent(gui.window, *event);
            if (event->is<sf::Event::Closed>())
                gui.window.close();
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Space)
                    gui.running = !gui.running;
                if (key->code == sf::Keyboard::Key::Right)
                    shouldStep = true;
            }
        }

        sf::Time dt = gui.deltaClock.restart();
        ImGui::SFML::Update(gui.window, dt);

        if (gui.running) {
            gui.timer += dt.asSeconds();
            if (gui.timer >= 1.f / (float)gui.stepsPerSecond) {
                gui.timer = 0.f;
                shouldStep = true;
            }
        }

        sim.setGreenDuration(gui.greenDuration);   // Sprint 4: slider now takes effect

        if (shouldStep) {
            sim.step();
            shouldStep = false;
        }

        gui.drawControlPanel(sim, *g, shouldStep, shouldReset);
        gui.drawTopBar(sim, *g);

        gui.window.clear(sf::Color(18, 18, 28));
        if (gui.backgroundLoaded && gui.backgroundSprite.has_value())
            gui.window.draw(*gui.backgroundSprite);
        gui.drawEdges(*g);
        gui.drawNodes(sim, *g);

        gui.drawVehicles(sim, *g);
        ImGui::SFML::Render(gui.window);
        gui.window.display();

        if (shouldReset) {
            sim.reset();          // Sprint 4: real reset instead of "rerun the program"
            gui.running = false;
            shouldReset = false;
        }
    }

    delete g;
    return 0;
}








