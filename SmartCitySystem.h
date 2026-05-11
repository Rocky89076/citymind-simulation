#ifndef SMARTCITYSYSTEM_H
#define SMARTCITYSYSTEM_H

#include <iostream>
#include <string>
#include "Utils.h"
#include "TransportModule.h"
#include "EducationModule.h"
#include "MedicalModule.h"
#include "PopulationModule.h"
#include "PassengerModule.h"
#include "CommercialModule.h"
#include "PublicFacilitiesModule.h"
#include "BonusModule.h"
#include "CityRenderer.h"

using namespace std;

// ============================================================================
// SMART CITY SYSTEM - MAIN INTEGRATOR
// ============================================================================

class SmartCitySystem {
private:
    TransportModule* transportModule;
    EducationModule* educationModule;
    MedicalModule* medicalModule;
    PopulationModule* populationModule;
    PassengerModule* passengerModule;
    CommercialModule* commercialModule;
    PublicFacilitiesModule* publicFacilitiesModule;
    BonusModule* bonusModule;
    
public:
    /**
     * [FUNCTION PURPOSE]
     * Initializes all city management modules with manual memory allocation.
     * Each module is allocated on the heap to ensure proper lifetime management.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Constant time allocation
     * Space Complexity: O(1) - Fixed number of module pointers
     * 
     * [MEMORY MANAGEMENT]
     * All modules are allocated using new and must be deleted in destructor
     * to prevent memory leaks. Manual memory management is required since STL
     * containers are not available.
     */
    SmartCitySystem() {
        transportModule = new TransportModule();
        educationModule = new EducationModule();
        medicalModule = new MedicalModule();
        populationModule = new PopulationModule();
        passengerModule = new PassengerModule();
        commercialModule = new CommercialModule();
        publicFacilitiesModule = new PublicFacilitiesModule();
        bonusModule = new BonusModule();
        
        if (!transportModule || !educationModule || !medicalModule || 
            !populationModule || !passengerModule || !commercialModule || 
            !publicFacilitiesModule || !bonusModule) {
            cerr << "Error: Failed to initialize one or more modules!" << endl;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Loads all city data from CSV files into respective modules.
     * Coordinates sequential loading of transport, education, medical, population,
     * commercial, and public facilities data with progress tracking.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(N) where N is total number of records across all CSV files
     * Space Complexity: O(N) - Data structures store all loaded records
     * 
     * [PARAMETERS]
     * minimal: If true, suppresses loading screen output (used for graphical mode)
     * 
     * [MEMORY MANAGEMENT]
     * Each module handles its own memory allocation during CSV parsing.
     * Modules use manual memory management (new/delete) instead of STL containers.
     */
    void loadAllData(bool minimal = false) {
        if (!minimal) {
            Utils::clearScreen();
            Utils::printCentered("Loading Smart City System...", 70);
            cout << "\n";
        }
        
        int totalSteps = 6;
        int currentStep = 0;
        
        currentStep++;
        if (!minimal) Utils::printProgress(currentStep, totalSteps, "");
        if (transportModule) {
            transportModule->loadStops("SmartCity_dataset/stops.csv");
            transportModule->loadBuses("SmartCity_dataset/buses.csv");
        }
        
        currentStep++;
        if (!minimal) Utils::printProgress(currentStep, totalSteps, "");
        if (educationModule) {
            educationModule->loadSchools("SmartCity_dataset/schools.csv");
        }
        
        currentStep++;
        if (!minimal) Utils::printProgress(currentStep, totalSteps, "");
        if (medicalModule) {
            medicalModule->loadHospitals("SmartCity_dataset/hospitals.csv");
            medicalModule->loadPharmacies("SmartCity_dataset/pharmacies.csv");
        }
        
        currentStep++;
        if (!minimal) Utils::printProgress(currentStep, totalSteps, "");
        if (populationModule) {
            populationModule->loadPopulation("SmartCity_dataset/population.csv");
        }
        
        currentStep++;
        if (!minimal) Utils::printProgress(currentStep, totalSteps, "");
        if (commercialModule) {
            if (transportModule) {
                commercialModule->setTransportGraph(transportModule->getGraph());
            }
            commercialModule->loadMalls("SmartCity_dataset/malls.csv");
            commercialModule->loadProducts("SmartCity_dataset/products.csv");
        }
        
        currentStep++;
        if (!minimal) Utils::printProgress(currentStep, totalSteps, "");
        if (publicFacilitiesModule) {
            if (transportModule) {
                publicFacilitiesModule->setTransportGraph(transportModule->getGraph());
            }
            publicFacilitiesModule->loadFacilities("SmartCity_dataset/facilities.csv");
        }
        
        if (!minimal) cout << "\n";
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Displays the main console menu with all available system features.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Fixed output operations
     * Space Complexity: O(1) - No additional memory allocation
     */
    void displayMenu() {
        Utils::clearScreen();
        
        cout << "\n";
        Utils::printSeparator('=', 70);
        Utils::printCentered("SMART CITY SYSTEM - ISLAMABAD", 70);
        Utils::printSeparator('=', 70);
        cout << "\n";
        
        cout << "  | TRANSPORT MODULE" << endl;
        cout << "  |   1. Find Shortest Path" << endl;
        cout << "  |   2. Track Bus" << endl;
        cout << "\n";
        
        cout << "  | EDUCATION MODULE" << endl;
        cout << "  |   3. Top Schools" << endl;
        cout << "  |   4. Display School Hierarchy" << endl;
        cout << "\n";
        
        cout << "  | MEDICAL MODULE" << endl;
        cout << "  |   5. Find Medicine" << endl;
        cout << "  |   6. Emergency Hospital" << endl;
        cout << "\n";
        
        cout << "  | POPULATION MODULE" << endl;
        cout << "  |   7. Search Citizen" << endl;
        cout << "  |   8. Census Report" << endl;
        cout << "\n";
        
        cout << "  | COMMERCIAL MODULE" << endl;
        cout << "  |   9. Find Product" << endl;
        cout << "  |  10. Find Nearest Mall" << endl;
        cout << "\n";
        
        cout << "  | PUBLIC FACILITIES MODULE" << endl;
        cout << "  |  11. Find Nearest Facility" << endl;
        cout << "  |  12. Display All Facilities" << endl;
        cout << "\n";
        
        cout << "  | TRANSPORT SIMULATION" << endl;
        cout << "  |  13. Passenger Simulation" << endl;
        cout << "  |  14. Find Nearest Bus" << endl;
        cout << "\n";
        
        cout << "  | BONUS FEATURES" << endl;
        cout << "  |  15. Population Heatmap" << endl;
        cout << "  |  16. Emergency Transport Routing" << endl;
        cout << "  |  17. School Bus Tracking & Simulation" << endl;
        cout << "  |  18. Airport/Rail Integration" << endl;
        cout << "  |  19. Traffic Congestion Analyzer" << endl;
        cout << "  |  20. Resource Allocation Optimizer" << endl;
        cout << "  |  21. Emergency Response Time Calculator" << endl;
        cout << "  |  22. City Statistics Dashboard" << endl;
        cout << "  |  23. Route Efficiency Analyzer" << endl;
        cout << "  |  24. Service Coverage Analyzer" << endl;
        cout << "\n";
        
        Utils::printSeparator('-', 70);
        cout << "  |  25. Help & Information" << endl;
        cout << "  |   0. Exit System" << endl;
        Utils::printSeparator('=', 70);
        cout << "\n  >> Enter your choice: ";
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Displays comprehensive help information about all system features and modules.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Fixed output operations
     * Space Complexity: O(1) - No additional memory allocation
     */
    void displayHelp() {
        Utils::clearScreen();
        Utils::printBoxedTitle("HELP & INFORMATION", 70);
        cout << "\n";
        
        cout << "  WELCOME TO SMART CITY SYSTEM - ISLAMABAD\n" << endl;
        cout << "  This system provides comprehensive city management features:\n" << endl;
        
        cout << "  TRANSPORT MODULE:" << endl;
        cout << "    - Find shortest paths between locations" << endl;
        cout << "    - Track buses in real-time\n" << endl;
        
        cout << "  EDUCATION MODULE:" << endl;
        cout << "    - View top-rated schools" << endl;
        cout << "    - Explore school hierarchy\n" << endl;
        
        cout << "  MEDICAL MODULE:" << endl;
        cout << "    - Search for medicines in pharmacies" << endl;
        cout << "    - Find nearest emergency hospitals\n" << endl;
        
        cout << "  POPULATION MODULE:" << endl;
        cout << "    - Search for citizens" << endl;
        cout << "    - Generate census reports\n" << endl;
        
        cout << "  COMMERCIAL MODULE:" << endl;
        cout << "    - Find products in stores" << endl;
        cout << "    - Locate nearest shopping malls\n" << endl;
        
        cout << "  PUBLIC FACILITIES MODULE:" << endl;
        cout << "    - Find nearest facilities (Mosques, Parks, Libraries)" << endl;
        cout << "    - View all available facilities\n" << endl;
        
        cout << "  BONUS FEATURES:" << endl;
        cout << "    - Population heatmaps by sector" << endl;
        cout << "    - Emergency transport routing" << endl;
        cout << "    - School bus journey simulation" << endl;
        cout << "    - Airport and railway integration" << endl;
        cout << "    - Traffic congestion analysis" << endl;
        cout << "    - Resource allocation optimization" << endl;
        cout << "    - Emergency response time calculator" << endl;
        cout << "    - City statistics dashboard" << endl;
        cout << "    - Route efficiency analyzer" << endl;
        cout << "    - Service coverage analyzer\n" << endl;
        
        Utils::printSeparator('=', 70);
        cout << "\n  TIPS:" << endl;
        cout << "    - Enter the number corresponding to your desired option" << endl;
        cout << "    - Follow on-screen prompts for each feature" << endl;
        cout << "    - Use '0' to exit the system at any time\n" << endl;
        
        Utils::pause();
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Main console application loop that handles user input and routes to appropriate modules.
     * Implements a menu-driven interface with input validation and error handling.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) per iteration - Menu operations are constant time
     * Space Complexity: O(1) - Only local variables used
     * 
     * [ALGORITHM LOGIC]
     * Uses a do-while loop with switch statement to handle 25 different menu options.
     * Input is validated as integer before processing to prevent crashes from invalid input.
     */
    void run() {
        loadAllData();
        
        int choice;
        string input;
        bool firstRun = true;
        
        do {
            if (!firstRun) {
                cout << "\n";
            }
            firstRun = false;
            
            displayMenu();
            
            getline(cin, input);
            
            if (!Utils::isValidInt(input)) {
                cout << "\n";
                Utils::printSeparator('-', 70);
                cerr << "  [ERROR] Invalid input! Please enter a number (0-25)." << endl;
                Utils::printSeparator('-', 70);
                Utils::pause();
                choice = -1;
                continue;
            }
            
            choice = Utils::stringToInt(input);
            
            if (choice != 0 && choice != 25) {
                Utils::clearScreen();
            }
            
            switch (choice) {
                case 1:
                    if (transportModule) {
                        Utils::printBoxedTitle("FIND SHORTEST PATH", 70);
                        cout << endl;
                        transportModule->findShortestPath();
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Transport module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 2:
                    if (transportModule) {
                        Utils::printBoxedTitle("TRACK BUS", 70);
                        cout << endl;
                        transportModule->trackBus();
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Transport module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 3:
                    if (educationModule) {
                        Utils::printBoxedTitle("TOP SCHOOLS", 70);
                        cout << endl;
                        educationModule->topSchools();
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Education module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 4:
                    if (educationModule) {
                        Utils::printBoxedTitle("SCHOOL HIERARCHY", 70);
                        cout << endl;
                        educationModule->displaySchoolHierarchy();
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Education module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 5:
                    if (medicalModule) {
                        Utils::printBoxedTitle("FIND MEDICINE", 70);
                        cout << endl;
                        medicalModule->findMedicine();
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Medical module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 6:
                    if (medicalModule) {
                        Utils::printBoxedTitle("EMERGENCY HOSPITAL", 70);
                        cout << endl;
                        medicalModule->emergency();
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Medical module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 7:
                    if (populationModule) {
                        Utils::printBoxedTitle("SEARCH CITIZEN", 70);
                        cout << endl;
                        populationModule->searchCitizen();
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Population module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 8:
                    if (populationModule) {
                        Utils::printBoxedTitle("CENSUS REPORT", 70);
                        cout << endl;
                        populationModule->censusReport();
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Population module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 9:
                    if (commercialModule) {
                        Utils::printBoxedTitle("FIND PRODUCT", 70);
                        cout << endl;
                        commercialModule->findProduct();
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Commercial module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 10:
                    if (commercialModule) {
                        Utils::printBoxedTitle("FIND NEAREST MALL", 70);
                        cout << endl;
                        string userLocation;
                        cout << "  Enter Your Location (Stop Name or Sector): ";
                        getline(cin, userLocation);
                        cout << endl;
                        commercialModule->findNearestMall(userLocation);
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Commercial module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 11:
                    if (publicFacilitiesModule) {
                        Utils::printBoxedTitle("FIND NEAREST FACILITY", 70);
                        cout << endl;
                        string userLocation, facilityType;
                        cout << "  Enter Your Location (Stop Name or Sector): ";
                        getline(cin, userLocation);
                        cout << "  Enter Facility Type (Mosque/Park/Library): ";
                        getline(cin, facilityType);
                        cout << endl;
                        publicFacilitiesModule->findNearestFacility(userLocation, facilityType);
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Public Facilities module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 12:
                    if (publicFacilitiesModule) {
                        Utils::printBoxedTitle("ALL FACILITIES", 70);
                        cout << endl;
                        publicFacilitiesModule->displayAllFacilities();
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Public Facilities module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 13:
                    if (passengerModule) {
                        Utils::printBoxedTitle("PASSENGER SIMULATION", 70);
                        cout << endl;
                        passengerModule->simulatePassengerQueue();
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Passenger module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 14:
                    if (transportModule) {
                        Utils::printBoxedTitle("FIND NEAREST BUS", 70);
                        cout << endl;
                        string userLocation;
                        cout << "  Enter Your Location (Stop Name): ";
                        getline(cin, userLocation);
                        cout << endl;
                        transportModule->findNearestBus(userLocation);
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Transport module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 15:
                    if (bonusModule && populationModule) {
                        Utils::printBoxedTitle("POPULATION HEATMAP", 70);
                        cout << endl;
                        bonusModule->displayPopulationHeatmap(populationModule->getTree());
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Bonus module or Population module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 16:
                    if (bonusModule && transportModule && medicalModule) {
                        Utils::printBoxedTitle("EMERGENCY TRANSPORT ROUTING", 70);
                        cout << endl;
                        string emergencyLocation;
                        cout << "  Enter Emergency Location (Stop Name): ";
                        getline(cin, emergencyLocation);
                        cout << endl;
                        bonusModule->triggerEmergencyAlert(
                            transportModule->getGraph(),
                            medicalModule->getHeap(),
                            emergencyLocation
                        );
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Bonus module, Transport module, or Medical module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 17:
                    if (bonusModule && transportModule) {
                        Utils::printBoxedTitle("SCHOOL BUS TRACKING & SIMULATION", 70);
                        cout << endl;
                        string busID;
                        cout << "  Enter Bus ID: ";
                        getline(cin, busID);
                        cout << endl;
                        bonusModule->simulateSchoolBusJourney(busID, transportModule->getBusTable());
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Bonus module or Transport module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 18:
                    if (bonusModule && transportModule) {
                        Utils::printBoxedTitle("AIRPORT/RAIL INTEGRATION", 70);
                        cout << endl;
                        bonusModule->loadIntercityTransport(transportModule->getGraph());
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Bonus module or Transport module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 19:
                    if (bonusModule && transportModule) {
                        Utils::printBoxedTitle("TRAFFIC CONGESTION ANALYZER", 70);
                        cout << endl;
                        bonusModule->analyzeTrafficCongestion(transportModule->getGraph(), transportModule->getBusTable());
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Bonus module or Transport module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 20:
                    if (bonusModule && transportModule && populationModule && publicFacilitiesModule) {
                        Utils::printBoxedTitle("RESOURCE ALLOCATION OPTIMIZER", 70);
                        cout << endl;
                        bonusModule->optimizeResourceAllocation(
                            transportModule->getGraph(),
                            populationModule->getTree(),
                            publicFacilitiesModule
                        );
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Required modules not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 21:
                    if (bonusModule && transportModule && medicalModule) {
                        Utils::printBoxedTitle("EMERGENCY RESPONSE TIME CALCULATOR", 70);
                        cout << endl;
                        string location;
                        cout << "  Enter Location: ";
                        getline(cin, location);
                        cout << endl;
                        bonusModule->calculateEmergencyResponseTime(
                            transportModule->getGraph(),
                            medicalModule->getHeap(),
                            location
                        );
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Required modules not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 22:
                    if (bonusModule && transportModule && populationModule && educationModule && 
                        medicalModule && commercialModule && publicFacilitiesModule) {
                        Utils::printBoxedTitle("CITY STATISTICS DASHBOARD", 70);
                        cout << endl;
                        bonusModule->displayCityStatistics(
                            transportModule->getGraph(),
                            transportModule->getBusTable(),
                            populationModule->getTree(),
                            educationModule,
                            medicalModule,
                            commercialModule,
                            publicFacilitiesModule
                        );
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Required modules not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 23:
                    if (bonusModule && transportModule) {
                        Utils::printBoxedTitle("ROUTE EFFICIENCY ANALYZER", 70);
                        cout << endl;
                        bonusModule->analyzeRouteEfficiency(
                            transportModule->getBusTable(),
                            transportModule->getGraph()
                        );
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Bonus module or Transport module not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 24:
                    if (bonusModule && transportModule && populationModule && medicalModule && 
                        educationModule && publicFacilitiesModule) {
                        Utils::printBoxedTitle("SERVICE COVERAGE ANALYZER", 70);
                        cout << endl;
                        bonusModule->analyzeServiceCoverage(
                            transportModule->getGraph(),
                            populationModule->getTree(),
                            medicalModule,
                            educationModule,
                            publicFacilitiesModule
                        );
                    } else {
                        Utils::printSeparator('=', 70);
                        cerr << "  [ERROR] Required modules not available!" << endl;
                        Utils::printSeparator('=', 70);
                    }
                    Utils::pause();
                    break;
                case 25:
                    displayHelp();
                    break;
                case 0:
                    Utils::clearScreen();
                    Utils::printBoxedTitle("EXITING SYSTEM", 70);
                    cout << "\n";
                    Utils::printCentered("Thank you for using Smart City System!", 70);
                    Utils::printCentered("Have a great day!", 70);
                    cout << "\n";
                    Utils::printSeparator('=', 70);
                    cout << endl;
                    break;
                default:
                    Utils::printSeparator('=', 70);
                    cerr << "  [ERROR] Invalid choice! Please enter a number between 0-25." << endl;
                    Utils::printSeparator('=', 70);
                    Utils::pause();
            }
        } while (choice != 0);
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Launches the SFML graphical dashboard interface for visual city management.
     * Initializes CityRenderer with all module data and starts the render loop.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Module initialization and renderer creation
     * Space Complexity: O(N) - Renderer allocates graphics resources based on data size
     * 
     * [MEMORY MANAGEMENT]
     * CityRenderer manages its own SFML resources. Modules are passed as pointers
     * and remain owned by SmartCitySystem (deleted in destructor).
     */
    void runGraphicalMode() {
        loadAllData(true);
        
        if (transportModule && educationModule && medicalModule && 
            commercialModule && publicFacilitiesModule && populationModule) {
            
            CityRenderer renderer(
                transportModule->getGraph(), 
                transportModule->getBusTable(),
                educationModule,
                medicalModule,
                commercialModule,
                publicFacilitiesModule,
                populationModule
            );
            
            renderer.run();
            
        } else {
            cerr << "Error: Modules not initialized. Cannot launch graphical mode." << endl;
        }
    }

    /**
     * [FUNCTION PURPOSE]
     * Destructor that deallocates all module memory to prevent leaks.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(N) - Each module's destructor may clean up its data structures
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Manually deletes each module pointer allocated in constructor.
     * Null checks prevent double-deletion if allocation failed during construction.
     */
    ~SmartCitySystem() {
        if (transportModule) delete transportModule;
        if (educationModule) delete educationModule;
        if (medicalModule) delete medicalModule;
        if (populationModule) delete populationModule;
        if (passengerModule) delete passengerModule;
        if (commercialModule) delete commercialModule;
        if (publicFacilitiesModule) delete publicFacilitiesModule;
        if (bonusModule) delete bonusModule;
    }
};

#endif // SMARTCITYSYSTEM_H
