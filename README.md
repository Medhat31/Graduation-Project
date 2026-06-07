# Automated Fire Localization and Suppression via Wireless Sensor Networks and Robotics

An automated, end-to-end safety ecosystem designed to detect fires using an intelligent Wireless Sensor Network (WSN), map fire coordinates, communicate data across simulated network topologies, and deploy an autonomous firefighting robot to localized hot zones for real-time suppression.

---

## Project Overview
Traditional fire fighting systems rely heavily on manual human intervention or static localized sprinklers that cause broad water damage. This project integrates Wireless Sensor Networks (WSN) for early, distributed environmental tracking and data-driven localization with an Autonomous Firefighting Robot that navigates to the precise fire source to suppress it. 

### Key System Workflows:
1. Detection & Localization: Environment nodes constantly stream telemetry data (temperature, flame intensity, smoke levels) through a robust sensor grid.
2. Topology Management & Routing: Simulated network infrastructure pathways relay sensor thresholds safely back to a centralized tracking system.
3. Targeted Robotic Suppression: An autonomous mobile robot processes localization alerts, maneuvers away from obstacles toward the flame source, and triggers an onboard suppression system.

---

## Repository Structure

```path
├── Book/                  # Complete Graduation Project Documentation & Thesis Book
├── Code/                  # Source code for MCU nodes, Robot firmware, and Interfaces
│   ├── Node_Firmware/     # Sensor network communication and processing scripts
│   └── Robot_Control/     # Arduino/MCU logic for navigation, flame tracking, and pump control
├── Packet Tracer/         # Network topologies, signaling protocols, and infrastructure simulations
├── Presentation/          # Project Defense slide decks and visual assets
├── Project Summary/       # High-level briefs, executive summaries, and system overviews
├── Proteus Simulation/    # Circuit schematics, hardware testing environments, and PCB simulations
└── README.md              # Project Documentation

```
## System Components & Architecture
### 1. Wireless Sensor Network (WSN) & Telemetry
 * Sensor Nodes: Scaled microcontrollers paired with Flame sensors, MQ-2 Gas/Smoke sensors, and DHT temperature units.
 * Localization Mechanics: Nodes form a spatial grid layout to identify exactly which zone or coordinates are breaching safe thresholds.
### 2. Autonomous Firefighting Robot
 * Chassis: Differential drive mobile robot equipped with high-torque DC motors and motor drivers (e.g., L298N).
 * Navigation & Obstacle Avoidance: Utilizes Ultrasonic distance sensors to bypass physical obstructions while tracking thermal/light signatures.
 * Suppression Mechanism: A localized flame-sensor array guides the robot directly to the base of the fire, where a relay-controlled DC water pump and servo-steered nozzle suppress the threat.
### 3. Simulation & Networking Infrastructure
 * Proteus VSM: Full virtual hardware validation of microcontrollers, sensor configurations, and actuator electrical loops before hardware deployment.
 * Cisco Packet Tracer: Simulates the structural backhaul infrastructure, showing how sensor-to-gateway configurations route alerts securely across remote localized networks.
## Tech Stack & Tools
 * Hardware & Firmware: C++, Arduino IDE / Embedded C
 * Web Interfaces & Telemetry dashboards: HTML5, CSS3, JavaScript
 * Circuit Design & Validation: Proteus Simulation
 * Network Design: Cisco Packet Tracer
## Getting Started
### Prerequisites
 * Hardware Development: Arduino IDE (or preferred IDE with AVR/ESP toolchains installed).
 * Simulation Environments: Lab access or licenses for Proteus (v8.x or later) and Cisco Packet Tracer.
### Installation & Execution
 1. Clone the Repository:
```bash
   git clone [https://github.com/Medhat31/Graduation-Project.git](https://github.com/Medhat31/Graduation-Project.git)
   cd Graduation-Project

```
 2. Run Circuit Simulations:
 * Open the .pdsprj file inside the Proteus Simulation/ folder using Proteus.
 * Compile the corresponding firmware files from the Code/ directory to generate the .hex file.
 * Load the .hex file into the simulated MCU and press Play to run the circuit testing.
 3. Deploy Firmware to Hardware:
 * Connect your sensor nodes or robot microcontroller to your workstation.
 * Open the firmware sketch from Code/Robot_Control/ or Code/Node_Firmware/ in your IDE.
 * Select the correct target board and COM port, and click Upload.
 4. Review Network Schemes:
 * Launch Cisco Packet Tracer and open the configuration maps located in the Packet Tracer/ folder to view logical network routing tables and node assignments.
## Results & Documentation
 * Comprehensive engineering specifications, methodology breakdowns, and hardware mathematical models can be reviewed inside the Book/ documentation directory.
 * High-level architectural summaries and conceptual overviews can be found in Project Summary/.
