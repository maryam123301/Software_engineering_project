cmake_minimum_required(VERSION 3.26)

project(TrafficSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)
set(SFML_STATIC_LIBRARIES OFF)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.9b
)

FetchContent_MakeAvailable(imgui)

FetchContent_Declare(
    ImGui-SFML
    GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
    GIT_TAG v3.0
)

FetchContent_MakeAvailable(ImGui-SFML)

add_executable(TrafficSystem
    main.cpp
    Graph.cpp
    Node.cpp
    Edge.cpp
    Simulation.cpp
    Metrics.cpp
    TrafficSignal.cpp
    Vehicle.cpp
    GUI.h
)

target_link_libraries(TrafficSystem PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    ImGui-SFML::ImGui-SFML
)