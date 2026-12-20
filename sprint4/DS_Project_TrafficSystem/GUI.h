#pragma once
#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <iostream>
#include "Graph.h"
#include "Simulation.h"

class GUI {
public:
    sf::RenderWindow window;
    sf::Clock deltaClock;
    sf::Font font;
    bool fontLoaded = false;
    sf::Texture roadTexture;
    bool roadLoaded = false;
    sf::Texture carTexture;
    sf::Texture redLightTex;
    sf::Texture greenLightTex;
    sf::Texture backgroundTexture;
    std::optional<sf::Sprite> backgroundSprite;
    bool backgroundLoaded = false;
    std::vector<sf::Vector2f> nodePositions;
    bool running = false;
    int stepsPerSecond = 2;
    float timer = 0.f;
    int greenDuration = 5;
    int spawnSrc = 0;
    int spawnDst = 0;
    int incidentEdgeIndex = 0;     // Sprint 4: road chosen for a manual incident
    int incidentDuration = 6;
    std::string statusMessage;     // Sprint 4: short feedback line in the panel
    // Sprint 4 bug fix: textures were only searched in the working directory,
    // so road.png and car1_spr.png (stored in assets/) were never found.
    static bool loadTex(sf::Texture& tex, const std::string& name) {
        const char* folders[] = { "assets/", "", "../assets/", "../", "../../assets/" };
        for (const char* folder : folders)
            if (tex.loadFromFile(std::string(folder) + name)) return true;
        return false;
    }

    GUI(int width = 1280, int height = 800)
        : window(sf::VideoMode({ (unsigned)width, (unsigned)height }), "Traffic Flow Simulation") {
        window.setFramerateLimit(60);
        if (!ImGui::SFML::Init(window)) {
            std::cerr << "ImGui-SFML initialization failed!\n";
        }
        roadLoaded = loadTex(roadTexture, "road.png");
        if (!loadTex(carTexture, "car1_spr.png")) {
            std::cerr << "Failed to load car1_spr.png\n";
        }
        if (!loadTex(redLightTex, "redLight.png")) {
            std::cerr << "Failed to load redLight.png\n";
        }
        if (!loadTex(greenLightTex, "greenLight.png")) {
            std::cerr << "Failed to load greenLight.png\n";
        }
        backgroundLoaded = loadTex(backgroundTexture, "background1.png");
        if (backgroundLoaded) {
            backgroundSprite.emplace(backgroundTexture);

            // Scale to fit window size
            sf::Vector2u texSize = backgroundTexture.getSize();
            sf::Vector2u winSize = window.getSize();
            float scaleX = static_cast<float>(winSize.x) / texSize.x;
            float scaleY = static_cast<float>(winSize.y) / texSize.y;
            backgroundSprite->setScale(sf::Vector2f(scaleX, scaleY));   // ✔ works

        }




        ImGuiIO& io = ImGui::GetIO();
        io.Fonts->AddFontDefault();

    }

    ~GUI() {
        ImGui::SFML::Shutdown();
    }

    bool loadFont(const std::string& path) {
        fontLoaded = font.openFromFile(path);
        return fontLoaded;
    }

    void layoutNodes(int numNodes) {
        nodePositions.resize(numNodes);
        float cx = 640.f;      // center X (half of 1280)
        float cy = 400.f;      // center Y (half of 800)
        float radius = 330.f;  // larger radius – almost reaches window edges
        for (int i = 0; i < numNodes; i++) {
            float angle = (2.f * 3.14159265f * i) / (float)numNodes - 3.14159265f / 2.f;
            nodePositions[i] = { cx + radius * cosf(angle), cy + radius * sinf(angle) };
        }
    }

    void drawEdges(const Graph& g) {
        for (const Edge& e : g.allEdges) {
            sf::Vector2f p1 = nodePositions[e.from];
            sf::Vector2f p2 = nodePositions[e.to];

            if (roadLoaded) {
                sf::Vector2f dir = p2 - p1;
                float length = std::sqrt(dir.x * dir.x + dir.y * dir.y);
                float angle = std::atan2(dir.y, dir.x) * 180.f / 3.14159f;

                sf::RectangleShape road(sf::Vector2f(length, 20.f)); // width = 20px
                road.setTexture(&roadTexture);
                road.setPosition(p1);
                road.setRotation(sf::degrees(angle)); // ✅ SFML 3.x
                if (e.isIncidentActive()) road.setFillColor(sf::Color(255, 70, 70));  // Sprint 4
                window.draw(road);
            }
            else {
                // fallback: original line drawing
                sf::Color lineColor = e.isIncidentActive() ? sf::Color(255, 70, 70) : sf::Color::White;  // Sprint 4
                sf::Vertex line[2] = { {p1, lineColor}, {p2, lineColor} };
                window.draw(line, 2, sf::PrimitiveType::Lines); // ✅ SFML 3.x
            }

            // Sprint 4: warning marker at the middle of a road with an active incident
            if (e.isIncidentActive()) {
                sf::CircleShape marker(9.f);
                marker.setOrigin(sf::Vector2f(9.f, 9.f));
                marker.setFillColor(sf::Color(255, 40, 40));
                marker.setOutlineThickness(2.f);
                marker.setOutlineColor(sf::Color::White);
                marker.setPosition((p1 + p2) * 0.5f);
                window.draw(marker);
            }
        }
    }


    void drawNodes(const Simulation& sim, const Graph& g) {
        for (int i = 0; i < g.numNodes; i++) {
            const TrafficSignal& sig = sim.signals[i];

            //  Check each incoming edge individually
            bool isGreen = false;
            for (Edge* e : g.nodes[i].incomingEdges) {
                if (sig.isGreen(e)) {   // TrafficSignal::isGreen expects a single Edge*
                    isGreen = true;
                    break;
                }
            }

            // Draw the correct sprite
            sf::Sprite light(isGreen ? greenLightTex : redLightTex);
            light.setScale(sf::Vector2f(0.1f, 0.1f));   // adjust size
            light.setPosition(nodePositions[i] - sf::Vector2f(8.f, 8.f)); // center on intersection
            window.draw(light);
        }
    }





    void drawVehicles(const Simulation& sim, const Graph& g) {
        for (const Vehicle& v : sim.vehicles) {
            if (v.hasArrived()) continue;

            int from = v.currentEdgeFrom;
            int to = v.currentEdgeTo;
            if (from == -1 || to == -1) continue;

            sf::Vector2f p1 = nodePositions[from];
            sf::Vector2f p2 = nodePositions[to];

            // Compute progress along the edge
            // Sprint 4 bug fix: use the travel time fixed when the vehicle entered
            // the road. Recomputing it every frame made cars jump as flow changed.
            float totalTime = static_cast<float>(v.edgeTravelTime);
            if (totalTime < 1.0f) totalTime = 1.0f;
            float progress = 1.0f - (v.remainingTime / totalTime);
            progress = std::clamp(progress, 0.0f, 1.0f);

            sf::Vector2f carPos = p1 + (p2 - p1) * progress;

            // Car sprite (SFML 3.x)
            sf::Sprite car(carTexture);                        // must pass texture
            car.setScale(v.isEmergency() ? sf::Vector2f(0.7f, 0.7f) : sf::Vector2f(0.5f, 0.5f));
            if (v.isEmergency()) car.setColor(sf::Color(255, 60, 60));   // Sprint 4: emergency vehicles are red
            car.setPosition(carPos);                           // place at computed position

            // Optional: rotate car to face direction of travel
            sf::Vector2f dir = p2 - p1;
            float angleDeg = std::atan2(dir.y, dir.x) * 180.f / 3.14159f;
            car.setRotation(sf::degrees(angleDeg));            // SFML 3.x requires sf::degrees

            window.draw(car);

            if (v.isEmergency()) {   // Sprint 4: blue beacon on emergency vehicles
                sf::CircleShape beacon(5.f);
                beacon.setOrigin(sf::Vector2f(5.f, 5.f));
                beacon.setFillColor(sf::Color(60, 120, 255));
                beacon.setPosition(carPos);
                window.draw(beacon);
            }
        }
    }


    void drawControlPanel(Simulation& sim, Graph& g, bool& shouldStep, bool& shouldReset) {
        ImGui::SetNextWindowPos({ 5.f, 5.f }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ 400.f, 790.f }, ImGuiCond_Always);
        ImGui::Begin("Control Panel", nullptr,
            ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);

        ImGui::TextColored({ 0.4f, 0.9f, 0.4f, 1.f }, "SIMULATION");
        ImGui::Separator();
        ImGui::Text("Time step : %d", sim.currentTime);
        ImGui::Text("Spawned: %d", sim.metrics.totalVehiclesSpawned);
        ImGui::Text("Arrived: %d", sim.metrics.totalVehiclesArrived);
        ImGui::Text("Active : %d", sim.metrics.totalVehiclesSpawned - sim.metrics.totalVehiclesArrived);
        ImGui::Text("Avg cong: %.1f%%", g.getAverageCongestion() * 100.0);
        ImGui::Text("Active incidents: %d", sim.countActiveIncidents());
        if (sim.metrics.emergencySpawned > 0)
            ImGui::Text("Emergency: %d/%d arrived (active %d)", sim.metrics.emergencyArrived,
                sim.metrics.emergencySpawned, sim.countActiveEmergency());
        if (sim.metrics.totalVehiclesArrived > 0)
            ImGui::Text("Avg travel: %.1f steps", sim.metrics.getAverageTravelTime());

        ImGui::Spacing();
        ImGui::TextColored({ 0.4f, 0.7f, 1.f, 1.f }, "PLAYBACK");
        ImGui::Separator();
        if (ImGui::Button(running ? "  Pause  " : "   Play  ")) running = !running;
        ImGui::SameLine();
        if (ImGui::Button("  Step  ")) shouldStep = true;
        ImGui::SliderInt("Speed (steps/s)", &stepsPerSecond, 1, 15);
        ImGui::SliderInt("Green duration", &greenDuration, 1, 20);

        // Sprint 4: signal mode selector (adaptive baseline vs fixed-time)
        ImGui::Spacing();
        ImGui::TextColored({ 0.9f, 0.5f, 1.f, 1.f }, "SIGNAL MODE");
        ImGui::Separator();
        const char* modeNames[] = { "Adaptive (longest queue)", "Fixed-time (round robin)" };
        int modeIndex = (sim.signalMode == TrafficSignal::Mode::FIXED_TIME) ? 1 : 0;
        if (ImGui::Combo("Mode", &modeIndex, modeNames, 2))
            sim.setSignalMode(modeIndex == 1 ? TrafficSignal::Mode::FIXED_TIME
                                             : TrafficSignal::Mode::ADAPTIVE);

        ImGui::Spacing();
        ImGui::TextColored({ 1.f, 0.8f, 0.3f, 1.f }, "SPAWN VEHICLE");
        ImGui::Separator();
        ImGui::SliderInt("From##src", &spawnSrc, 0, g.numNodes - 1);
        ImGui::SliderInt("To##dst", &spawnDst, 0, g.numNodes - 1);
        ImGui::Text("From: %s", g.nodes[spawnSrc].name.c_str());
        ImGui::Text("To  : %s", g.nodes[spawnDst].name.c_str());
        if (ImGui::Button("Spawn Now")) {
            if (spawnSrc == spawnDst) statusMessage = "Pick different From and To nodes.";
            else if (sim.spawnVehicle(spawnSrc, spawnDst) < 0) statusMessage = "No route between those nodes.";
            else statusMessage.clear();
        }
        ImGui::SameLine();
        // Sprint 4: spawn an emergency vehicle from the GUI
        if (ImGui::Button("Spawn Emergency")) {
            if (spawnSrc == spawnDst) statusMessage = "Pick different From and To nodes.";
            else if (sim.spawnVehicle(spawnSrc, spawnDst, true) < 0) statusMessage = "No route between those nodes.";
            else statusMessage.clear();
        }
        if (!statusMessage.empty())
            ImGui::TextColored({ 1.f, 0.6f, 0.3f, 1.f }, "%s", statusMessage.c_str());

        // Sprint 4: manual road incident
        ImGui::Spacing();
        ImGui::TextColored({ 1.f, 0.4f, 0.4f, 1.f }, "ROAD INCIDENT");
        ImGui::Separator();
        if (!g.allEdges.empty()) {
            ImGui::SliderInt("Road##inc", &incidentEdgeIndex, 0, static_cast<int>(g.allEdges.size()) - 1);
            incidentEdgeIndex = std::clamp(incidentEdgeIndex, 0, static_cast<int>(g.allEdges.size()) - 1);
            const Edge& chosen = g.allEdges[static_cast<size_t>(incidentEdgeIndex)];
            ImGui::Text("Road: %d -> %d", chosen.from, chosen.to);
            ImGui::SliderInt("Duration##inc", &incidentDuration, 2, 30);
            if (ImGui::Button("Trigger Incident")) {
                Edge* target = g.getEdge(chosen.from, chosen.to);
                if (target) target->startIncident(incidentDuration, 0.5, 0.6);
            }
        }

        ImGui::Spacing();
        ImGui::TextColored({ 0.8f, 0.8f, 0.8f, 1.f }, "LEGEND");
        ImGui::Separator();
        ImGui::TextColored({ 0.2f, 0.8f, 0.3f, 1.f }, "  Green  = signal green");
        ImGui::TextColored({ 0.2f, 0.5f, 0.9f, 1.f }, "  Blue   = low queue");
        ImGui::TextColored({ 0.9f, 0.6f, 0.1f, 1.f }, "  Orange = medium queue");
        ImGui::TextColored({ 0.9f, 0.2f, 0.2f, 1.f }, "  Red    = heavy queue");
        ImGui::TextColored({ 1.f, 0.3f, 0.3f, 1.f }, "  Red road + dot = incident");
        ImGui::TextColored({ 1.f, 0.4f, 0.4f, 1.f }, "  Red car + blue dot = emergency");

        ImGui::Spacing();
        ImGui::TextColored({ 0.4f, 0.9f, 0.9f, 1.f }, "EDGE STATES");
        ImGui::Separator();
        ImGui::BeginChild("EdgeList", { 0, 120 }, true);
        for (const Edge& e : g.allEdges) {
            float c = (float)e.getCongestion();
            ImVec4 col = { 0.2f + c * 0.8f, 0.8f - c * 0.7f, 0.1f, 1.f };
            ImGui::TextColored(col, "%d->%d f:%d q:%d %.0f%%%s", e.from, e.to, e.flow, e.getQueueLength(), c * 100.f,
                e.isIncidentActive() ? " [INCIDENT]" : "");
        }
        ImGui::EndChild();

        ImGui::Spacing();
        if (ImGui::Button("Reset Simulation", { -1, 0 }))
            shouldReset = true;

        ImGui::End();
    }

    void drawTopBar(const Simulation& sim, const Graph& g) {
        ImGui::SetNextWindowPos({ 410.f, 5.f }, ImGuiCond_Always);
        ImGui::SetNextWindowSize({ 860.f, 35.f }, ImGuiCond_Always);
        ImGui::Begin("##topbar", nullptr,
            ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoScrollbar);
        ImGui::Text("T=%d", sim.currentTime);
        ImGui::SameLine(80);
        ImGui::Text("Spawned=%d", sim.metrics.totalVehiclesSpawned);
        ImGui::SameLine(190);
        ImGui::Text("Arrived=%d", sim.metrics.totalVehiclesArrived);
        ImGui::SameLine(300);
        ImGui::Text("Congestion=%.1f%%", g.getAverageCongestion() * 100.0);
        ImGui::SameLine(450);
        if (sim.metrics.totalVehiclesArrived > 0)
            ImGui::Text("AvgTravel=%.1f", sim.metrics.getAverageTravelTime());
        ImGui::SameLine(600);
        ImGui::TextColored({ 0.4f, 1.f, 0.4f, 1.f }, running ? "[ RUNNING ]" : "[ PAUSED  ]");
        ImGui::SameLine(720);
        ImGui::Text("Incidents=%d", sim.countActiveIncidents());
        ImGui::End();
    }
};