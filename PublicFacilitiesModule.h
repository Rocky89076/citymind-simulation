#ifndef PUBLICFACILITIESMODULE_H
#define PUBLICFACILITIESMODULE_H

#include <iostream>
#include <string>
#include <fstream>
#include "DataStructures.h"
#include "Utils.h"

// Forward declaration to avoid circular dependency
class Graph;

using namespace std;

// ============================================================================
// PUBLIC FACILITIES MODULE
// ============================================================================

struct Facility {
    string facilityID;
    string name;
    string type;  // "Mosque", "Park", "Library", etc.
    string location;  // Stop Name or Sector
    string sector;
};

class PublicFacilitiesModule {
private:
    Facility** facilities;  // Array of facility pointers
    int facilityCount;
    int maxFacilities;
    Graph* transportGraph;  // Reference to transport graph for nearest facility calculation
    
public:
    PublicFacilitiesModule() {
        maxFacilities = 1000;  // Increased capacity for large datasets
        facilities = new Facility*[maxFacilities];
        facilityCount = 0;
        transportGraph = nullptr;
        
        if (!facilities) {
            cerr << "Error: Failed to initialize Public Facilities Module!" << endl;
            maxFacilities = 0;
        }
        
        // Initialize facility array
        for (int i = 0; i < maxFacilities; i++) {
            facilities[i] = nullptr;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Expands the facility array capacity dynamically when it reaches maximum size.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(f) where f is current facility count
     * Space Complexity: O(2f) - Creates new array with double capacity
     */
    void expandFacilityCapacity() {
        int newCapacity = maxFacilities * 2;
        Facility** newFacilities = new Facility*[newCapacity];
        if (!newFacilities) {
            cerr << "Error: Memory allocation failed for facility array expansion!" << endl;
            return;
        }
        
        // Copy existing facilities
        for (int i = 0; i < facilityCount; i++) {
            newFacilities[i] = facilities[i];
        }
        
        // Initialize new slots
        for (int i = facilityCount; i < newCapacity; i++) {
            newFacilities[i] = nullptr;
        }
        
        delete[] facilities;
        facilities = newFacilities;
        maxFacilities = newCapacity;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Sets the transport graph reference for distance calculations.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1)
     * Space Complexity: O(1)
     * 
     * [PARAMETERS]
     * graph: Pointer to the transport graph
     */
    void setTransportGraph(Graph* graph) {
        transportGraph = graph;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Loads facility data from a CSV file into the facility array.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is number of lines in file
     * Space Complexity: O(f) where f is number of facilities loaded
     * 
     * [PARAMETERS]
     * filename: Path to the CSV file containing facility data
     */
    void loadFacilities(string filename) {
        if (!facilities) {
            cerr << "Error: Facility array not initialized!" << endl;
            return;
        }
        
        // Try multiple path options (absolute paths)
        string paths[] = {
            filename,  // Try the provided path first
            "SmartCity_dataset/facilities.csv"  // Relative path
        };
        
        ifstream file;
        string usedPath;
        bool fileOpened = false;
        
        for (int i = 0; i < 4; i++) {
            file.open(paths[i]);
            if (file.is_open()) {
                usedPath = paths[i];
                fileOpened = true;
                break;
            }
        }
        
        if (!fileOpened) {
            // If file doesn't exist after trying all paths, create mock data
            cerr << "Error: Cannot open facilities.csv file. Tried:" << endl;
            for (int i = 0; i < 4; i++) {
                cerr << "  - " << paths[i] << endl;
            }
            cerr << "Warning: Falling back to mock facility data. Please ensure facilities.csv exists." << endl;
            createMockFacilities();
            return;
        }
        
        string line;
        if (!getline(file, line)) {
            cerr << "Warning: File " << usedPath << " is empty or header missing. Creating mock data." << endl;
            file.close();
            createMockFacilities();
            return;
        }
        // Skip header
        
        int lineCount = 0;
        int successCount = 0;
        
        while (getline(file, line)) {
            // Expand array if needed
            if (facilityCount >= maxFacilities) {
                expandFacilityCapacity();
            }
            lineCount++;
            if (line.empty()) continue;
            
            string fields[5];
            int parsedFields = Utils::parseCSVLine(line, fields, 5);
            
            if (parsedFields < 4 || fields[0].length() == 0 || fields[1].length() == 0) {
                cerr << "Warning: Skipping malformed line " << lineCount << " in " << usedPath << endl;
                continue;
            }
            
            Facility* facility = new Facility();
            if (!facility) {
                cerr << "Error: Memory allocation failed for facility at line " << lineCount << endl;
                continue;
            }
            
            facility->facilityID = fields[0];
            facility->name = fields[1];
            facility->type = fields[2];
            facility->location = (parsedFields >= 4) ? fields[3] : "";
            facility->sector = (parsedFields >= 5) ? fields[4] : "";
            
            // Array expansion already checked above
            facilities[facilityCount++] = facility;
            successCount++;
        }
        
        file.close();
        if (successCount > 0) {
            cout << "Public facilities loaded successfully from " << usedPath << "! (" << successCount << " facilities)" << endl;
        } else {
            cerr << "Error: No facilities were loaded from " << usedPath << ". File may be empty or malformed." << endl;
            cerr << "Warning: Falling back to mock facility data. Please check the CSV file format." << endl;
            createMockFacilities();
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Creates mock facility data when CSV file is not available.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Fixed number of mock facilities
     * Space Complexity: O(1) - Fixed number of mock facilities
     */
    void createMockFacilities() {
        // Create mock facility data
        string mockFacilities[10][5] = {
            {"F01", "Faisal Mosque", "Mosque", "Faisal Mosque", "F-8"},
            {"F02", "Daman-e-Koh Park", "Park", "Faisal Mosque", "F-8"},
            {"F03", "Shakarparian Park", "Park", "F-7 Jinnah", "F-7"},
            {"F04", "National Library", "Library", "Blue Area", "Blue Area"},
            {"F05", "Centaurus Mosque", "Mosque", "Centaurus", "F-8"},
            {"F06", "Lake View Park", "Park", "Lake View", "F-9"},
            {"F07", "G-10 Park", "Park", "G-10 Markaz", "G-10"},
            {"F08", "F-6 Mosque", "Mosque", "F-6 Super", "F-6"},
            {"F09", "Margalla Hills Park", "Park", "Faisal Mosque", "F-8"},
            {"F10", "Islamabad Library", "Library", "F-7 Jinnah", "F-7"}
        };
        
        for (int i = 0; i < 10 && facilityCount < maxFacilities; i++) {
            Facility* facility = new Facility();
            if (facility) {
                facility->facilityID = mockFacilities[i][0];
                facility->name = mockFacilities[i][1];
                facility->type = mockFacilities[i][2];
                facility->location = mockFacilities[i][3];
                facility->sector = mockFacilities[i][4];
                // Array expansion already checked above
            facilities[facilityCount++] = facility;
            }
        }
        cout << "Mock facilities created! (" << facilityCount << " facilities)" << endl;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Finds the nearest facility of a specific type to a given user location using Dijkstra's algorithm.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V^2 + F) where V is vertices, F is number of facilities
     * Space Complexity: O(V) for distance and parent arrays
     * 
     * [PARAMETERS]
     * userLocation: Location of the user to find nearest facility from
     * facilityType: Type of facility to search for (e.g., "Park", "Mosque", "Library")
     */
    void findNearestFacility(string userLocation, string facilityType) {
        if (!transportGraph) {
            cerr << "Error: Transport graph not available for distance calculation!" << endl;
            // Fallback: just list facilities
            cout << "\n=== Available " << facilityType << " Facilities ===" << endl;
            int count = 0;
            for (int i = 0; i < facilityCount; i++) {
                if (facilities[i] && facilities[i]->type == facilityType) {
                    cout << (++count) << ". " << facilities[i]->name << " - " << facilities[i]->location << " (" << facilities[i]->sector << ")" << endl;
                }
            }
            if (count == 0) {
                cout << "No " << facilityType << " facilities found." << endl;
            }
            return;
        }
        
        if (userLocation.length() == 0) {
            cerr << "Error: User location cannot be empty!" << endl;
            return;
        }
        
        // Normalize user location
        string normalizedUserLoc = Utils::toUpper(userLocation);
        
        // Check if user location exists in graph (exact match)
        int userVertex = transportGraph->findVertex(normalizedUserLoc);
        
        // If exact match not found, try fuzzy/partial matching
        if (userVertex == -1) {
            int graphSize = transportGraph->getNumVertices();
            string bestMatch = "";
            int bestMatchVertex = -1;
            
            // Try to find partial match (location name contains user input or vice versa)
            for (int i = 0; i < graphSize; i++) {
                string stopName = transportGraph->getVertexName(i);
                string normalizedStop = Utils::toUpper(stopName);
                
                // Check if user input is contained in stop name or vice versa
                if (normalizedStop.find(normalizedUserLoc) != string::npos || 
                    normalizedUserLoc.find(normalizedStop) != string::npos) {
                    bestMatch = stopName;
                    bestMatchVertex = i;
                    break; // Take first match
                }
            }
            
            if (bestMatchVertex != -1) {
                userVertex = bestMatchVertex;
                cout << "Note: Using location '" << bestMatch << "' (matched from your input)." << endl;
            }
        }
        
        // If still not found, show available facilities and return
        if (userVertex == -1) {
            cerr << "Warning: Location '" << userLocation << "' not found in transport network." << endl;
            cout << "\n=== Available " << facilityType << " Facilities ===" << endl;
            int count = 0;
            for (int i = 0; i < facilityCount; i++) {
                if (facilities[i] && facilities[i]->type == facilityType) {
                    cout << (++count) << ". " << facilities[i]->name << " - " << facilities[i]->location << " (" << facilities[i]->sector << ")" << endl;
                }
            }
            if (count == 0) {
                cout << "No " << facilityType << " facilities found." << endl;
            }
            return;
        }
        
        // OPTIMIZATION: Run Dijkstra ONCE to compute distances to ALL vertices
        // Complexity: O(V^2 + M) instead of O(M * V^2) where M is number of facilities
        int graphSize = transportGraph->getNumVertices();
        if (graphSize <= 0) {
            cerr << "Error: Graph is empty!" << endl;
            return;
        }
        
        // Allocate arrays for Dijkstra (run once for all facilities)
        int* parent = new int[graphSize];
        double* dist = new double[graphSize];
        
        if (!parent || !dist) {
            cerr << "Error: Memory allocation failed!" << endl;
            if (parent) delete[] parent;
            if (dist) delete[] dist;
            return;
        }
        
        // Run Dijkstra once from user location to compute distances to ALL vertices
        transportGraph->dijkstra(userVertex, 0, parent, dist);
        
        // Now find nearest facility by checking dist[] array for each facility (O(M) instead of O(M * V^2))
        double minDistance = 999999.0;
        Facility* nearestFacility = nullptr;
        Facility* facilityAtUserLocation = nullptr; // Track if there's a facility at user's location
        const double INF = 999999.0;
        
        for (int i = 0; i < facilityCount; i++) {
            if (!facilities[i] || facilities[i]->type != facilityType) continue;
            
            // Normalize facility location
            string normalizedFacilityLoc = Utils::toUpper(facilities[i]->location);
            int facilityVertex = transportGraph->findVertex(normalizedFacilityLoc);
            
            // If exact match not found, try fuzzy matching for facility location
            if (facilityVertex == -1) {
                // Try to find partial match for facility location
                for (int j = 0; j < graphSize; j++) {
                    string stopName = transportGraph->getVertexName(j);
                    string normalizedStop = Utils::toUpper(stopName);
                    
                    // Check if facility location is contained in stop name or vice versa
                    if (normalizedStop.find(normalizedFacilityLoc) != string::npos || 
                        normalizedFacilityLoc.find(normalizedStop) != string::npos) {
                        facilityVertex = j;
                        break; // Take first match
                    }
                }
            }
            
            if (facilityVertex != -1) {
                // Check if facility is at the same location as user
                if (facilityVertex == userVertex) {
                    // Store facility at user location (will show this if no other facility found)
                    if (!facilityAtUserLocation) {
                        facilityAtUserLocation = facilities[i];
                    }
                    continue; // Skip for distance calculation, but remember it
                }
                
                // Check distance from pre-computed dist[] array
                if (dist[facilityVertex] < minDistance && dist[facilityVertex] < INF && dist[facilityVertex] > 0) {
                    minDistance = dist[facilityVertex];
                    nearestFacility = facilities[i];
                }
            }
        }
        
        // Clean up
        delete[] parent;
        delete[] dist;
        
        cout << "\n=== Nearest " << facilityType << " Facility ===" << endl;
        if (nearestFacility) {
            cout << "Facility: " << nearestFacility->name << endl;
            cout << "Location: " << nearestFacility->location << " (" << nearestFacility->sector << ")" << endl;
            cout << "Distance: " << minDistance << " km" << endl;
        } else if (facilityAtUserLocation) {
            // Show facility at user's location if no other facility found
            cout << "You are already at " << facilityAtUserLocation->name << "!" << endl;
            cout << "Location: " << facilityAtUserLocation->location << " (" << facilityAtUserLocation->sector << ")" << endl;
            cout << "Distance: 0 km (at your location)" << endl;
        } else {
            cout << "No accessible " << facilityType << " facility found in the transport network." << endl;
            cout << "\n=== Available " << facilityType << " Facilities ===" << endl;
            int count = 0;
            for (int i = 0; i < facilityCount; i++) {
                if (facilities[i] && facilities[i]->type == facilityType) {
                    cout << (++count) << ". " << facilities[i]->name << " - " << facilities[i]->location << " (" << facilities[i]->sector << ")" << endl;
                }
            }
            if (count == 0) {
                cout << "No " << facilityType << " facilities found." << endl;
            }
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Displays all public facilities in the system with their details.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(f) where f is number of facilities
     * Space Complexity: O(1) - Only uses local variables
     */
    void displayAllFacilities() {
        if (facilityCount == 0) {
            cout << "No facilities available." << endl;
            return;
        }
        
        cout << "\n=== All Public Facilities ===" << endl;
        for (int i = 0; i < facilityCount; i++) {
            if (facilities[i]) {
                cout << (i + 1) << ". " << facilities[i]->name << " (" << facilities[i]->type << ")" << endl;
                cout << "   Location: " << facilities[i]->location << " (" << facilities[i]->sector << ")" << endl;
            }
        }
    }
    
    ~PublicFacilitiesModule() {
        if (facilities) {
            for (int i = 0; i < facilityCount; i++) {
                if (facilities[i]) delete facilities[i];
            }
            delete[] facilities;
        }
    }
};

#endif // PUBLICFACILITIESMODULE_H

