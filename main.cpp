#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <fstream>
#include <sstream>

#include "Graph.h"
#include "Simulation.h"
#include "GUI.h"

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


bool loadDemoNetwork(Graph*& outGraph,
    std::vector<VehicleSpawnEvent>& outEvents) {

    outGraph = nullptr;
    outEvents.clear();

    std::ifstream file("config/traffic_network.txt");

    if (!file.is_open()) {
        std::cerr << "Error: Could not open config/traffic_network.txt\n";
        return false;
    }

    std::string line;

    auto getNext = [&]() -> std::string {
        while (std::getline(file, line)) {
            size_t s = line.find_first_not_of(" \t\r\n");

            if (s == std::string::npos)
                continue;

            size_t e = line.find_last_not_of(" \t\r\n");
            return line.substr(s, e - s + 1);
        }

        return "";
    };

    auto parseInt = [](const std::string& value, int& result) {
        try {
            size_t pos;
            result = std::stoi(value, &pos);
            return pos == value.size();
        }
        catch (...) {
            return false;
        }
    };

    // Validate node count
    std::string token = getNext();
    int numNodes;

    if (token.empty() || !parseInt(token, numNodes) ||
        numNodes < 2 || numNodes > 100) {
        std::cerr << "Invalid node count.\n";
        return false;
    }

    Graph* g = new Graph(numNodes, numNodes * 10);

    // Load node names
    for (int i = 0; i < numNodes; i++) {
        std::string name = getNext();

        if (name.empty()) {
            std::cerr << "Invalid node name.\n";
            delete g;
            return false;
        }

        g->addNode(name);
    }

    // Validate road count
    token = getNext();
    int numEdges;

    if (token.empty() || !parseInt(token, numEdges) ||
        numEdges < 1 || numEdges > numNodes * 10) {
        std::cerr << "Invalid road count.\n";
        delete g;
        return false;
    }

    // Load and validate roads
    for (int i = 0; i < numEdges; i++) {
        std::string el = getNext();

        if (el.empty()) {
            std::cerr << "Missing road data.\n";
            delete g;
            return false;
        }

        std::istringstream iss(el);

        int from, to, cap, dis;
        double len, spd;
        std::string extra;

        if (!(iss >> from >> to >> len >> spd >> cap >> dis) ||
            (iss >> extra)) {
            std::cerr << "Invalid road format.\n";
            delete g;
            return false;
        }

        if (from < 0 || from >= numNodes ||
            to < 0 || to >= numNodes ||
            from == to ||
            !std::isfinite(len) || !std::isfinite(spd) ||
            len <= 0 || spd <= 0 ||
            cap <= 0 || dis <= 0 || dis > cap) {

            std::cerr << "Invalid road values or node IDs.\n";
            delete g;
            return false;
        }

        g->addEdge(from, to, len, spd, cap, dis);
    }

    // Validate vehicle count
    token = getNext();

    if (!token.empty()) {
        int numV;

        if (!parseInt(token, numV) || numV < 0 || numV > 10000) {
            std::cerr << "Invalid vehicle count.\n";
            delete g;
            return false;
        }

        // Load and validate vehicles
        for (int i = 0; i < numV; i++) {
            std::string vl = getNext();

            if (vl.empty()) {
                std::cerr << "Missing vehicle data.\n";
                delete g;
                return false;
            }

            std::istringstream iss(vl);

            int t, s, d;
            std::string extra;

            if (!(iss >> t >> s >> d) || (iss >> extra)) {
                std::cerr << "Invalid vehicle format.\n";
                delete g;
                return false;
            }

            if (t < 0 ||
                s < 0 || s >= numNodes ||
                d < 0 || d >= numNodes ||
                s == d) {

                std::cerr << "Invalid vehicle time or source/destination ID.\n";
                delete g;
                return false;
            }

            outEvents.push_back({t, s, d});
        }
    }

    // Reject unexpected extra data
    if (!getNext().empty()) {
        std::cerr << "Unexpected extra data in configuration file.\n";
        delete g;
        outEvents.clear();
        return false;
    }

    outGraph = g;

    std::cout << "Configuration loaded successfully.\n";
    std::cout << "Nodes: " << numNodes
              << ", Roads: " << numEdges
              << ", Vehicles: " << outEvents.size() << "\n";

    return true;
}


Graph* buildManualNetwork(std::vector<VehicleSpawnEvent>& spawnEvents) {
    std::cout << "\n=== Manual Network Builder ===\n";
    int numNodes = readInt("Enter number of intersections (at least 2): ", 2);
    Graph* g = new Graph(numNodes);
    for (int i = 0; i < numNodes; i++) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Name for intersection " << i << ": ";
        std::string name; std::getline(std::cin, name);
        if (name.empty()) name = "Node_" + std::to_string(i);
        g->addNode(name);
    }
    int numEdges = readInt("Enter number of roads (at least 1): ", 1);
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
        int nv = readInt("How many? ", 1);
        for (int i = 0; i < nv; i++) {
            int s = readInt("  Src: ", 0, numNodes - 1);
            int d = readInt("  Dst: ", 0, numNodes - 1);
            int t = readInt("  Time: ", 0);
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

    int modeChoice = readInt(
    "Select Signal Mode (1 = Adaptive, 2 = Fixed-Time): ", 1, 2);

SignalMode selectedMode =
    (modeChoice == 1) ? SignalMode::ADAPTIVE : SignalMode::FIXED_TIME;

Simulation sim(g, greenDuration, selectedMode);
    sim.scheduleVehicles(events);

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
            std::cout << "\nClose the window and rerun to reset.\n";
            shouldReset = false;
        }
    }
    std::string csvFile =
    (selectedMode == SignalMode::FIXED_TIME)
    ? "fixed_time_results.csv"
    : "adaptive_results.csv";

sim.metrics.exportCSV(csvFile);
    delete g;
    return 0;
}








