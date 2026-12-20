cmake_minimum_required(VERSION 3.26)

set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
    CACHE STRING "Vcpkg toolchain file")

project(TrafficSystem CXX)
set(CMAKE_CXX_STANDARD 17)

find_package(SFML COMPONENTS Graphics Window System REQUIRED)
find_package(imgui REQUIRED)
find_package(ImGui-SFML REQUIRED)

add_executable(TrafficSystem
    main.cpp
    Graph.cpp
    Node.cpp
    Edge.cpp
    Simulation.cpp
    Metrics.cpp
    TrafficSignal.cpp
    Vehicle.cpp
    TrafficDemand.cpp
 "GUI.h")

target_link_libraries(TrafficSystem PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    imgui::imgui
    ImGui-SFML::ImGui-SFML
)