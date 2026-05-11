#ifndef TRANSPORTMODULE_H
#define TRANSPORTMODULE_H

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cmath>
#include "DataStructures.h"
#include "Utils.h"

using namespace std;

// ============================================================================
// TRANSPORT MODULE
// ============================================================================

struct Stop {
    string stopID;
    string name;
    string coordinates;
};

struct Bus {
    string busNo;
    string company;
    string currentStop;
    StringLinkedList* route = nullptr;  // Using Linked List for route order
};

class TransportModule {
private:
    Graph* transportGraph;
    HashTable* busTable;
    HashTable* stopIDToNameMap;
    HashTable* stopNameToCoordsMap;
    
    double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
        if (lat1 == lat2 && lon1 == lon2) {
            return 0.0;
        }
        
        const double R = 6371.0;
        const double PI = 3.14159265358979323846;
        double dLat = (lat2 - lat1) * PI / 180.0;
        double dLon = (lon2 - lon1) * PI / 180.0;
        double lat1Rad = lat1 * PI / 180.0;
        double lat2Rad = lat2 * PI / 180.0;
        
        double sinDLat = sin(dLat / 2.0);
        double sinDLon = sin(dLon / 2.0);
        double a = sinDLat * sinDLat +
                   cos(lat1Rad) * cos(lat2Rad) *
                   sinDLon * sinDLon;
        
        if (a < 0.0) a = 0.0;
        if (a > 1.0) a = 1.0;
        
        double sqrtA = sqrt(a);
        double sqrtOneMinusA = sqrt(1.0 - a);
        if (sqrtOneMinusA < 0.0) sqrtOneMinusA = 0.0;
        
        double c = 2.0 * atan2(sqrtA, sqrtOneMinusA);
        double distance = R * c;
        
        if (distance != distance || distance < 0.0) {
            return 0.0;
        }
        
        return distance;
    }
    
    void parseCoordinates(const string& coordStr, double& lat, double& lon) {
        lat = 0.0;
        lon = 0.0;
        if (coordStr.length() == 0) return;
        
        string trimmed = Utils::trim(coordStr);
        if (trimmed.length() == 0) return;
        
        if (trimmed[0] == '"') {
            trimmed = trimmed.substr(1);
        }
        if (trimmed.length() > 0 && trimmed[trimmed.length() - 1] == '"') {
            trimmed = trimmed.substr(0, trimmed.length() - 1);
        }
        trimmed = Utils::trim(trimmed);
        
        if (trimmed.length() == 0) return;
        
        size_t commaPos = trimmed.find(',');
        if (commaPos == string::npos || commaPos == 0 || commaPos >= trimmed.length() - 1) {
            return;
        }
        
        string latStr = Utils::trim(trimmed.substr(0, commaPos));
        string lonStr = Utils::trim(trimmed.substr(commaPos + 1));
        
        if (latStr.length() == 0 || lonStr.length() == 0) {
            return;
        }
        
        stringstream latStream(latStr);
        stringstream lonStream(lonStr);
        
        latStream >> lat;
        lonStream >> lon;
        
        if (latStream.fail() || lonStream.fail()) {
            lat = 0.0;
            lon = 0.0;
            return;
        }
        
        if (lat != lat || lon != lon) {
            lat = 0.0;
            lon = 0.0;
        }
    }
    
    double getDistanceBetweenStops(const string& stop1, const string& stop2) {
        if (stop1.length() == 0 || stop2.length() == 0) {
            return 5.0;
        }
        
        string stop1Trimmed = Utils::trim(stop1);
        string stop2Trimmed = Utils::trim(stop2);
        
        if (stop1Trimmed.length() == 0 || stop2Trimmed.length() == 0) {
            return 5.0;
        }
        
        string stop1Upper = Utils::toUpper(stop1Trimmed);
        string stop2Upper = Utils::toUpper(stop2Trimmed);
        
        if (stop1Upper == stop2Upper) {
            return 0.0;
        }
        
        if (!stopNameToCoordsMap) {
            return 5.0;
        }
        
        string* coords1Ptr = (string*)stopNameToCoordsMap->search(stop1Upper);
        string* coords2Ptr = (string*)stopNameToCoordsMap->search(stop2Upper);
        
        if (!coords1Ptr || !coords2Ptr) {
            return 5.0;
        }
        
        double lat1 = 0.0, lon1 = 0.0, lat2 = 0.0, lon2 = 0.0;
        parseCoordinates(*coords1Ptr, lat1, lon1);
        parseCoordinates(*coords2Ptr, lat2, lon2);
        
        if (lat1 == 0.0 && lon1 == 0.0) return 5.0;
        if (lat2 == 0.0 && lon2 == 0.0) return 5.0;
        if (lat1 < -90.0 || lat1 > 90.0 || lat2 < -90.0 || lat2 > 90.0) return 5.0;
        if (lon1 < -180.0 || lon1 > 180.0 || lon2 < -180.0 || lon2 > 180.0) return 5.0;
        
        double distance = calculateDistance(lat1, lon1, lat2, lon2);
        if (distance != distance || distance < 0.0 || distance > 1000.0) {
            return 5.0;
        }
        
        return distance;
    }
    
public:
    TransportModule() {
        transportGraph = nullptr;
        busTable = nullptr;
        stopIDToNameMap = nullptr;
        stopNameToCoordsMap = nullptr;
        
        transportGraph = new Graph(1000);
        busTable = new HashTable(1009);
        stopIDToNameMap = new HashTable(1009);
        stopNameToCoordsMap = new HashTable(1009);
        
        if (!transportGraph || !busTable || !stopIDToNameMap || !stopNameToCoordsMap) {
            cerr << "Error: Failed to initialize Transport Module!" << endl;
            if (transportGraph) { delete transportGraph; transportGraph = nullptr; }
            if (busTable) { delete busTable; busTable = nullptr; }
            if (stopIDToNameMap) { delete stopIDToNameMap; stopIDToNameMap = nullptr; }
            if (stopNameToCoordsMap) { delete stopNameToCoordsMap; stopNameToCoordsMap = nullptr; }
        }
    }
    
    Graph* getGraph() { return transportGraph; }
    HashTable* getBusTable() { return busTable; }
    
    void getDistanceCalculationDetails(const string& stop1, const string& stop2, 
                                       double& lat1, double& lon1, double& lat2, double& lon2, 
                                       double& distance, bool& valid) {
        valid = false;
        lat1 = 0.0; lon1 = 0.0; lat2 = 0.0; lon2 = 0.0; distance = 0.0;
        
        if (stop1.length() == 0 || stop2.length() == 0) return;
        
        string stop1Trimmed = Utils::trim(stop1);
        string stop2Trimmed = Utils::trim(stop2);
        
        if (stop1Trimmed.length() == 0 || stop2Trimmed.length() == 0) return;
        
        string stop1Upper = Utils::toUpper(stop1Trimmed);
        string stop2Upper = Utils::toUpper(stop2Trimmed);
        
        if (stop1Upper == stop2Upper) {
            valid = true;
            distance = 0.0;
            return;
        }
        
        if (!stopNameToCoordsMap) return;
        
        string* coords1Ptr = (string*)stopNameToCoordsMap->search(stop1Upper);
        string* coords2Ptr = (string*)stopNameToCoordsMap->search(stop2Upper);
        
        if (!coords1Ptr || !coords2Ptr) return;
        
        parseCoordinates(*coords1Ptr, lat1, lon1);
        parseCoordinates(*coords2Ptr, lat2, lon2);
        
        if (lat1 == 0.0 && lon1 == 0.0) return;
        if (lat2 == 0.0 && lon2 == 0.0) return;
        if (lat1 < -90.0 || lat1 > 90.0 || lat2 < -90.0 || lat2 > 90.0) return;
        if (lon1 < -180.0 || lon1 > 180.0 || lon2 < -180.0 || lon2 > 180.0) return;
        
        distance = calculateDistance(lat1, lon1, lat2, lon2);
        if (distance != distance || distance < 0.0 || distance > 1000.0) {
            return;
        }
        
        valid = true;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Loads bus stops from CSV file into the transport graph.
     * Creates vertices for each stop and maintains StopID-to-StopName mapping.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(N) where N is number of stops in CSV
     * Space Complexity: O(N) - Stores all stops in graph and hash table
     * 
     * [PARAMETERS]
     * filename: Path to CSV file containing stop data (stopID, name, coordinates)
     * 
     * [MEMORY MANAGEMENT]
     * Allocates string pointers on heap for hash table mapping.
     * Graph handles vertex storage internally. Normalizes names to uppercase
     * for case-insensitive lookups.
     */
    void loadStops(string filename) {
        if (!transportGraph) {
            cerr << "Error: Transport graph not initialized!" << endl;
            return;
        }
        
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Warning: Cannot open " << filename << ". Skipping stops loading." << endl;
            return;
        }
        
        string line;
        if (!getline(file, line)) {
            cerr << "Warning: File " << filename << " is empty or header missing." << endl;
            file.close();
            return;
        }
        
        int lineCount = 0;
        int successCount = 0;
        
        while (getline(file, line)) {
            lineCount++;
            if (line.empty() || !file.good()) continue;
            
            string fields[3];
            int parsedFields = Utils::parseCSVLine(line, fields, 3);
            
            if (parsedFields < 2 || fields[1].length() == 0) {
                cerr << "Warning: Skipping malformed line " << lineCount << " in " << filename << endl;
                continue;
            }
            
            string stopNameTrimmed = Utils::trim(fields[1]);
            string stopIDTrimmed = Utils::trim(fields[0]);
            
            if (stopNameTrimmed.length() == 0 || stopIDTrimmed.length() == 0) {
                cerr << "Warning: Skipping line " << lineCount << " with empty stop name or ID." << endl;
                continue;
            }
            
            string normalizedStopName = Utils::toUpper(stopNameTrimmed);
            string normalizedStopID = Utils::toUpper(stopIDTrimmed);
            
            if (transportGraph->findVertex(normalizedStopName) != -1) {
                cerr << "Warning: Duplicate stop '" << normalizedStopName << "' found at line " << lineCount << ". Skipping..." << endl;
                continue;
            }
            
            int vertexIndex = transportGraph->addVertex(normalizedStopName);
            if (vertexIndex >= 0) {
                successCount++;
                
                string* stopNamePtr = new string(normalizedStopName);
                if (stopNamePtr && stopIDToNameMap) {
                    stopIDToNameMap->insert(normalizedStopID, stopNamePtr);
                } else if (stopNamePtr) {
                    delete stopNamePtr;
                }
                
                if (parsedFields >= 3 && fields[2].length() > 0 && stopNameToCoordsMap) {
                    string coordStr = Utils::trim(fields[2]);
                    if (coordStr.length() > 0) {
                        string* coordsPtr = new string(coordStr);
                        if (coordsPtr) {
                            stopNameToCoordsMap->insert(normalizedStopName, coordsPtr);
                        }
                    }
                }
            } else {
                cerr << "Warning: Failed to add stop '" << normalizedStopName << "' - graph may be full." << endl;
            }
        }
        
        file.close();
        if (successCount > 0) {
            cout << "Stops loaded successfully! (" << successCount << " stops)" << endl;
        } else {
            cerr << "Warning: No stops were loaded from " << filename << endl;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Loads bus data from CSV file, creates Bus objects, and builds graph edges.
     * Converts StopIDs to StopNames using mapping and creates bidirectional edges.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(N*M) where N is number of buses, M is average route length
     * Space Complexity: O(N*M) - Stores all buses and routes
     * 
     * [PARAMETERS]
     * filename: Path to CSV file containing bus data (busNo, company, currentStop, route)
     * 
     * [MEMORY MANAGEMENT]
     * Allocates Bus objects and StringLinkedList routes on heap.
     * Bus objects are stored in hash table and deallocated in destructor.
     * Converts StopIDs to StopNames using stopIDToNameMap for route processing.
     */
    void loadBuses(string filename) {
        if (!transportGraph || !busTable) {
            cerr << "Error: Transport module not properly initialized!" << endl;
            return;
        }
        
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Warning: Cannot open " << filename << ". Skipping buses loading." << endl;
            return;
        }
        
        string line;
        if (!getline(file, line)) {
            cerr << "Warning: File " << filename << " is empty or header missing." << endl;
            file.close();
            return;
        }
        
        int lineCount = 0;
        int successCount = 0;
        
        while (getline(file, line)) {
            lineCount++;
            if (line.empty() || !file.good()) continue;
            
            string fields[4];
            int parsedFields = Utils::parseCSVLine(line, fields, 4);
            
            if (parsedFields < 4 || fields[0].length() == 0 || fields[3].length() == 0) {
                cerr << "Warning: Skipping malformed line " << lineCount << " in " << filename << endl;
                continue;
            }
            
            string normalizedBusNo = Utils::toUpper(fields[0]);
            
            if (busTable->keyExists(normalizedBusNo)) {
                cerr << "Warning: Duplicate Bus '" << normalizedBusNo << "' found at line " << lineCount << ". Skipping..." << endl;
                continue;
            }
            
            Bus* bus = new Bus();
            if (!bus) {
                cerr << "Error: Memory allocation failed for bus at line " << lineCount << endl;
                continue;
            }
            
            bus->busNo = fields[0];
            bus->company = fields[1];
            string normalizedCurrentStopID = Utils::toUpper(fields[2]);
            string* currentStopNamePtr = (string*)stopIDToNameMap->search(normalizedCurrentStopID);
            if (currentStopNamePtr) {
                bus->currentStop = *currentStopNamePtr;
            } else {
                bus->currentStop = fields[2];
            }
            bus->route = new StringLinkedList();
            
            if (!bus->route) {
                cerr << "Error: Memory allocation failed for bus route at line " << lineCount << endl;
                delete bus;
                continue;
            }
            
            if (fields[3].length() > 0) {
                stringstream ss(fields[3]);
                string stop;
                int routeStopCount = 0;
                while (getline(ss, stop, '>') && routeStopCount < 1000) {
                    string trimmed = Utils::trim(stop);
                    if (trimmed.length() > 0) {
                        bus->route->insertAtEnd(trimmed);
                        routeStopCount++;
                    }
                }
            }
            
            if (bus->route->isEmpty()) {
                cerr << "Warning: Bus " << bus->busNo << " has an empty route. Skipping." << endl;
                delete bus->route;
                delete bus;
                continue;
            }
            
            StringNode* routeNode = bus->route->getHead();
            while (routeNode) {
                if (routeNode->data.length() > 0) {
                    string originalData = Utils::trim(routeNode->data);
                    string normalizedStopID = Utils::toUpper(originalData);
                    
                    string* stopNamePtr = (string*)stopIDToNameMap->search(normalizedStopID);
                    if (stopNamePtr && stopNamePtr->length() > 0) {
                        routeNode->data = Utils::trim(*stopNamePtr);
                    } else {
                        routeNode->data = originalData;
                    }
                }
                
                routeNode = routeNode->next;
            }
            
            busTable->insert(normalizedBusNo, bus);
            
            StringNode* current = bus->route->getHead();
            if (!current) {
                cerr << "Warning: Bus " << bus->busNo << " route has no head node." << endl;
                continue;
            }
            
            StringNode* next = current->next;
            
            while (next) {
                string stop1Name = Utils::trim(current->data);
                string stop2Name = Utils::trim(next->data);
                
                if (stop1Name.length() == 0 || stop2Name.length() == 0) {
                    current = next;
                    next = next->next;
                    continue;
                }
                
                string normalizedCurrent = Utils::toUpper(stop1Name);
                string normalizedNext = Utils::toUpper(stop2Name);
                
                if (normalizedCurrent == normalizedNext) {
                    current = next;
                    next = next->next;
                    continue;
                }
                
                int src = transportGraph->findVertex(normalizedCurrent);
                int dest = transportGraph->findVertex(normalizedNext);
                
                if (src != -1 && dest != -1 && src != dest) {
                    double weight = getDistanceBetweenStops(stop1Name, stop2Name);
                    if (weight != weight || weight < 0.0 || weight > 1000.0) {
                        weight = 5.0;
                    }
                    if (weight > 0.0) {
                        transportGraph->addEdge(src, dest, weight);
                        transportGraph->addEdge(dest, src, weight);
                    }
                } else {
                    if (src == -1) {
                        cerr << "Warning: Stop '" << normalizedCurrent << "' not found in graph for bus " << bus->busNo << endl;
                    }
                    if (dest == -1) {
                        cerr << "Warning: Stop '" << normalizedNext << "' not found in graph for bus " << bus->busNo << endl;
                    }
                }
                
                current = next;
                next = next->next;
            }
            
            successCount++;
        }
        
        file.close();
        if (successCount > 0) {
            cout << "Buses loaded successfully! (" << successCount << " buses)" << endl;
        } else {
            cerr << "Warning: No buses were loaded from " << filename << endl;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Interactive function to find shortest path between two stops using Dijkstra's algorithm.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V^2) - Dijkstra's algorithm dominates
     * Space Complexity: O(V) - For distance, parent, and visited arrays
     * 
     * [ALGORITHM LOGIC]
     * Uses Dijkstra's shortest path algorithm implemented in Graph class.
     * Path is reconstructed using stack to reverse parent chain.
     */
    void findShortestPath() {
        if (!transportGraph) {
            cerr << "Error: Transport graph not initialized!" << endl;
            return;
        }
        
        string src, dest;
        cout << "\nEnter Source Stop Name: ";
        getline(cin, src);
        
        if (src.length() == 0) {
            cerr << "Error: Source stop name cannot be empty!" << endl;
            return;
        }
        
        cout << "Enter Destination Stop Name: ";
        getline(cin, dest);
        
        if (dest.length() == 0) {
            cerr << "Error: Destination stop name cannot be empty!" << endl;
            return;
        }
        
        string normalizedSrc = Utils::toUpper(src);
        string normalizedDest = Utils::toUpper(dest);
        
        transportGraph->printShortestPath(normalizedSrc, normalizedDest);
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Interactive function to track a bus by number and display its information.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) average - Hash table lookup
     * Space Complexity: O(1) - No additional space used
     * 
     * [PARAMETERS]
     * User input: Bus number via console
     * 
     * [RETURNS]
     * Displays bus information including current stop and route
     */
    void trackBus() {
        if (!busTable) {
            cerr << "Error: Bus table not initialized!" << endl;
            return;
        }
        
        string busNo;
        cout << "\nEnter Bus Number: ";
        getline(cin, busNo);
        
        if (busNo.length() == 0) {
            cerr << "Error: Bus number cannot be empty!" << endl;
            return;
        }
        
        busNo = Utils::trim(busNo);
        string normalizedBusNo = Utils::toUpper(busNo);
        
        Bus* bus = (Bus*)busTable->search(normalizedBusNo);
        if (!bus) {
            cerr << "Error: Bus '" << busNo << "' not found in the system!" << endl;
            return;
        }
        
        cout << "\n=== Bus Information ===" << endl;
        cout << "Bus Number: " << bus->busNo << endl;
        cout << "Company: " << bus->company << endl;
        cout << "Current Stop: " << bus->currentStop << endl;
        cout << "Route: ";
        
        if (bus->route) {
            if (bus->route->isEmpty()) {
                cout << "No route defined." << endl;
            } else {
                bus->route->display();
            }
        } else {
            cerr << "Error: Route data is null!" << endl;
        }
    }
    
    void findNearestBus(string userLocation) {
        if (!transportGraph || !busTable) {
            cerr << "Error: Transport module not properly initialized!" << endl;
            return;
        }
        
        if (userLocation.length() == 0) {
            cerr << "Error: User location cannot be empty!" << endl;
            return;
        }
        
        userLocation = Utils::trim(userLocation);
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
        
        // If still not found, show available stops and return
        if (userVertex == -1) {
            cerr << "Warning: Location '" << userLocation << "' not found in transport network." << endl;
            cout << "\n=== Available Bus Stops (Sample) ===" << endl;
            int graphSize = transportGraph->getNumVertices();
            int count = 0;
            for (int i = 0; i < graphSize && count < 10; i++) {
                string stopName = transportGraph->getVertexName(i);
                if (stopName.length() > 0) {
                    cout << "- " << stopName << endl;
                    count++;
                }
            }
            if (graphSize > 10) {
                cout << "... and " << (graphSize - 10) << " more stops." << endl;
            }
            cout << "\nTip: Try entering an exact stop name from the list above." << endl;
            return;
        }
        
        // Optimization: Run Dijkstra once to compute distances to all vertices
        // This reduces complexity from O(M * V^2) to O(V^2) where M is number of stops
        int graphSize = transportGraph->getNumVertices();
        if (graphSize <= 0) {
            cerr << "Error: Graph is empty!" << endl;
            return;
        }
        
        int* parent = new int[graphSize];
        double* dist = new double[graphSize];
        
        if (!parent || !dist) {
            cerr << "Error: Memory allocation failed!" << endl;
            if (parent) delete[] parent;
            if (dist) delete[] dist;
            return;
        }
        
        transportGraph->dijkstra(userVertex, 0, parent, dist);
        
        // Find closest stop by checking pre-computed distance array (O(V) instead of O(V^2) per stop)
        int closestStopVertex = -1;
        double closestDistance = 999999.0;
        string closestStopName = "";
        const double INF = 999999.0;
        
        for (int i = 0; i < graphSize; i++) {
            if (i == userVertex) continue;
            
            string stopName = transportGraph->getVertexName(i);
            if (stopName.length() == 0) continue;
            
            if (dist[i] < closestDistance && dist[i] < INF && dist[i] > 0) {
                closestDistance = dist[i];
                closestStopVertex = i;
                closestStopName = stopName;
            }
        }
        
        delete[] parent;
        delete[] dist;
        
        cout << "\n=== Nearest Bus Stop ===" << endl;
        cout << "Your Location: " << userLocation << endl;
        if (closestStopVertex != -1) {
            cout << "Nearest Stop: " << closestStopName << endl;
            cout << "Distance: " << closestDistance << " km" << endl;
            cout << "\nNote: Use 'Track Bus' option to find buses at this stop." << endl;
        } else {
            // If no accessible stop found, show nearby stops by name similarity
            cout << "No accessible bus stop found via transport network." << endl;
            cout << "\n=== Nearby Stops (by name similarity) ===" << endl;
            int graphSize2 = transportGraph->getNumVertices();
            int shown = 0;
            for (int i = 0; i < graphSize2 && shown < 5; i++) {
                if (i == userVertex) continue;
                string stopName = transportGraph->getVertexName(i);
                if (stopName.length() > 0) {
                    cout << "- " << stopName << endl;
                    shown++;
                }
            }
            cout << "\nNote: These stops may not be directly connected. Use 'Track Bus' to find buses." << endl;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Destructor that deallocates all transport module data structures.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(N) - Hash table and graph destructors clean up their data
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Deletes Graph and HashTable objects. Note: stopIDToNameMap contains string*
     * pointers that are not automatically deleted by HashTable destructor.
     * In production, add iterator to HashTable for proper cleanup of value pointers.
     */
    ~TransportModule() {
        if (busTable) {
            void* allBuses[10000];
            int busCount = 0;
            busTable->getAllValues(allBuses, busCount);
            for (int i = 0; i < busCount; i++) {
                Bus* bus = (Bus*)allBuses[i];
                if (bus) {
                    if (bus->route) {
                        delete bus->route;
                        bus->route = nullptr;
                    }
                    delete bus;
                }
            }
            delete busTable;
            busTable = nullptr;
        }
        
        if (stopIDToNameMap) {
            void* allValues[10000];
            int valueCount = 0;
            stopIDToNameMap->getAllValues(allValues, valueCount);
            for (int i = 0; i < valueCount; i++) {
                string* strPtr = (string*)allValues[i];
                if (strPtr) {
                    delete strPtr;
                }
            }
            delete stopIDToNameMap;
            stopIDToNameMap = nullptr;
        }
        
        if (stopNameToCoordsMap) {
            void* allValues[10000];
            int valueCount = 0;
            stopNameToCoordsMap->getAllValues(allValues, valueCount);
            for (int i = 0; i < valueCount; i++) {
                string* strPtr = (string*)allValues[i];
                if (strPtr) {
                    delete strPtr;
                }
            }
            delete stopNameToCoordsMap;
            stopNameToCoordsMap = nullptr;
        }
        
        if (transportGraph) {
            delete transportGraph;
            transportGraph = nullptr;
        }
    }
};

#endif // TRANSPORTMODULE_H
