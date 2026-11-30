# Software_engineering_project
# Traffic Flow Optimization System

## About the Project

The Traffic Flow Optimization System is a C++ project that simulates traffic movement across a road network. The roads are represented as a directed graph, and vehicles are assigned routes based on current traffic conditions.

The main idea is to make vehicle routing more realistic by considering road congestion instead of relying only on fixed distances. The system uses Dijkstra's algorithm along with the BPR (Bureau of Public Roads) function to calculate travel times. Traffic signals also adjust their green time according to the number of vehicles waiting in each queue.

This project was originally developed for the Data Structures and Algorithms course in May 2026. We are now improving the existing implementation as part of EC-360 Software Engineering (CEP) at NUST EME. Our focus is on improving the code, adding new features, and following Agile Scrum throughout development.

## Features

The current simulator includes:

- A directed road network represented using adjacency lists and linked lists.
- Dijkstra's algorithm for finding routes between locations.
- Congestion-aware travel time calculations using the BPR function.
- Adaptive traffic signals that give green priority to the longest queue.
- Performance metrics such as average travel time, total delay, throughput, congestion, and system pressure.
- A GUI dashboard for displaying traffic information.

## Planned Improvements

We will be working on the following improvements during the project:

- Improving the existing code structure and making it easier to maintain.
- Setting up a proper build system and adding unit tests.
- Loading road networks and vehicle source-destination pairs from configuration files.
- Adding random road incidents and variable traffic demand.
- Introducing priority handling for emergency vehicles.
- Implementing fixed-time traffic signals to compare their performance with adaptive signals.
- Running experiments to evaluate different traffic management approaches.
- Updating the GUI dashboard to support the new features and display results.

## Team and Sprint Plan

We are following Agile Scrum, with each sprint lasting one week. The Scrum Master and Product Owner roles rotate among team members after every sprint.

| Sprint | Dates     | Scrum Master | Product Owner | Developers               |
|--------|----------------|--------------|---------------|---------------------|
| 1      | 26 Nov – 2 Dec | Maryam Zafar | Eman          | Anousha, Fatima     |
| 2      | 3 – 9 Dec      | Eman         | Anousha       | Fatima, Maryam Zafar|
| 3      | 10 – 16 Dec    | Anousha      |Fatima         | Maryam Zafar, Eman  |
| 4      | 17 – 23 Dec    | Fatima       | Maryam Zafar  | Eman, Anousha       |

## Tools and Technologies

- **C++** – Main programming language.
- **Makefile / CMake** – Project build system.
- **GitHub** – Version control and collaboration.
- **ClickUp** – Task management, sprint planning, and progress tracking.

**ClickUp Project:** https://app.clickup.com/1100380000037301/v/l/li/1100380000231949

## GitHub Workflow

We are using separate branches to keep development organized and avoid directly modifying the stable version of the project.

- `main` – Contains stable and final versions of the project.
- `develop` – Used to combine and test completed features.
- `feature/CU-<task-id>-<short-name>` – A separate branch is created for each task.

After completing a task, the developer opens a Pull Request into `develop`. At least one teammate reviews the changes before they are merged.

We also include ClickUp task IDs in branch names and commit messages to make it easier to track which task each change belongs to.

## Definition of Done

A task is considered complete when:

- The code has been merged into develop through a reviewed Pull Request.
- The project builds and runs without errors.
- All relevant tests pass.
- Tests are added for new functionality wherever possible.
- The corresponding ClickUp task is moved to Done.

## Project Structure

The project files are organized into separate folders to keep the source code, header files, tests, and documentation manageable.

Traffic-Flow-Optimization/
│
├── src/        # Source code
├── include/    # Header files
├── tests/      # Unit tests
├── docs/       # Reports, screenshots and baseline results
│
├── README.md
├── Makefile / CMakeLists.txt
└── .gitignore

## Project Objective

The aim is to improve the existing traffic simulator so that it can handle different traffic conditions more effectively. We also want to compare adaptive traffic signals with fixed-time signals and evaluate how congestion-aware routing affects overall traffic flow.

Throughout development, we will use Scrum for sprint planning and task management, while GitHub will help us collaborate, review changes, and maintain the project.
