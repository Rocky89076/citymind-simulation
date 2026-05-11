# CityMind: Urban Intelligence Simulation

CityMind is an advanced smart city simulation built in C++. It models complex urban networks—including transportation, healthcare, and commercial sectors—using real-time rendering and intelligent routing. Powered by backtracking algorithms and dynamic CSV datasets, it provides a localized, visual representation of a functioning metropolitan environment.

## Features
* **Intelligent Pathfinding:** Implements D* Lite pathfinding and backtracking algorithms for efficient navigation, traffic routing, and urban resource allocation.
* **Robust Architecture:** Features seamless, reliable communication between the frontend GUI and backend algorithms, ensuring accurate real-time state updates without synchronization drops.
* **Modular City Systems:** Separated core modules for scalable management, including `TransportModule`, `PopulationModule`, `MedicalModule`, `EducationModule`, and `CommercialModule`.
* **Custom Rendering:** Integrated `CityRenderer` utilizing custom 2D sprites, dynamic backdrops, and custom typography to visualize city activity.
* **Data-Driven Initialization:** Loads infrastructure and population states dynamically from localized structured CSV datasets.

## Project Structure
* `main.cpp`: Entry point and primary simulation loop.
* `SmartCitySystem.h` & Module Headers: Core logic and data structures managing the city's subsystems.
* `SmartCity_dataset/`: Contains the localized database (CSVs for buses, facilities, hospitals, schools, pharmacies, etc.).
* `assets/`: Visual assets, including environment sprites, location markers, and custom fonts.

## Tech Stack
* **Language:** C++
* **Algorithms:** Graph Theory, Backtracking, D* Lite
* **Data Management:** File I/O (CSV parsing)
* **Rendering:** Custom 2D GUI Integration

## Setup and Execution
To compile and run this project locally, ensure you have a standard C++ compiler (like GCC or Clang) installed.

```bash
# Clone the repository
git clone [https://github.com/yourusername/citymind-simulation.git](https://github.com/yourusername/citymind-simulation.git)

# Navigate to the project directory
cd citymind-simulation

# Compile the source code
g++ main.cpp -o CityMind

# Run the executable
./CityMind
