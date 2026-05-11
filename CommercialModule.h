#ifndef COMMERCIALMODULE_H
#define COMMERCIALMODULE_H

#include <iostream>
#include <string>
#include <fstream>
#include "DataStructures.h"
#include "Utils.h"

// Forward declaration to avoid circular dependency
class Graph;

using namespace std;

// ============================================================================
// COMMERCIAL MODULE
// ============================================================================

struct Mall {
    string mallID;
    string name;
    string location;  // Sector or Stop Name
    string sector;
};

struct Product {
    string productID;
    string name;
    string category;
    double price = 0.0;
    Mall* mall = nullptr;  // Pointer to the mall that sells this product
};

class CommercialModule {
private:
    HashTable* productTable;  // Key: Product Name (normalized)
    Mall** malls;  // Array of mall pointers
    int mallCount;
    int maxMalls;
    Graph* transportGraph;  // Reference to transport graph for nearest mall calculation
    
public:
    CommercialModule() {
        productTable = new HashTable(1009);  // Larger hash table for scalability
        maxMalls = 500;  // Increased capacity for large datasets
        malls = new Mall*[maxMalls];
        mallCount = 0;
        transportGraph = nullptr;
        
        if (!productTable || !malls) {
            cerr << "Error: Failed to initialize Commercial Module!" << endl;
            maxMalls = 0;
        }
        
        // Initialize mall array
        for (int i = 0; i < maxMalls; i++) {
            malls[i] = nullptr;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Expands the mall array capacity dynamically when it reaches maximum size.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(m) where m is current mall count
     * Space Complexity: O(2m) - Creates new array with double capacity
     */
    void expandMallCapacity() {
        int newCapacity = maxMalls * 2;
        Mall** newMalls = new Mall*[newCapacity];
        if (!newMalls) {
            cerr << "Error: Memory allocation failed for mall array expansion!" << endl;
            return;
        }
        
        // Copy existing malls
        for (int i = 0; i < mallCount; i++) {
            newMalls[i] = malls[i];
        }
        
        // Initialize new slots
        for (int i = mallCount; i < newCapacity; i++) {
            newMalls[i] = nullptr;
        }
        
        delete[] malls;
        malls = newMalls;
        maxMalls = newCapacity;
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
     * Gets the product hash table.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1)
     * Space Complexity: O(1)
     * 
     * [RETURNS]
     * Pointer to the product hash table
     */
    HashTable* getProductTable() { return productTable; }
    
    /**
     * [FUNCTION PURPOSE]
     * Loads mall data from a CSV file into the mall array.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is number of lines in file
     * Space Complexity: O(m) where m is number of malls loaded
     * 
     * [PARAMETERS]
     * filename: Path to the CSV file containing mall data
     */
    void loadMalls(string filename) {
        if (!malls) {
            cerr << "Error: Mall array not initialized!" << endl;
            return;
        }
        
        // Try multiple path options (absolute paths)
        string paths[] = {
            filename,  // Try the provided path first
            "SmartCity_dataset/malls.csv"  // Relative path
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
            cerr << "Error: Cannot open malls.csv file. Tried:" << endl;
            for (int i = 0; i < 4; i++) {
                cerr << "  - " << paths[i] << endl;
            }
            cerr << "Warning: Falling back to mock mall data. Please ensure malls.csv exists." << endl;
            createMockMalls();
            return;
        }
        
        string line;
        if (!getline(file, line)) {
            cerr << "Warning: File " << usedPath << " is empty or header missing. Creating mock data." << endl;
            file.close();
            createMockMalls();
            return;
        }
        // Skip header
        
        int lineCount = 0;
        int successCount = 0;
        
        while (getline(file, line)) {
            // Expand array if needed
            if (mallCount >= maxMalls) {
                expandMallCapacity();
            }
            lineCount++;
            if (line.empty()) continue;
            
            string fields[4];
            int parsedFields = Utils::parseCSVLine(line, fields, 4);
            
            if (parsedFields < 3 || fields[0].length() == 0 || fields[1].length() == 0) {
                cerr << "Warning: Skipping malformed line " << lineCount << " in " << usedPath << endl;
                continue;
            }
            
            Mall* mall = new Mall();
            if (!mall) {
                cerr << "Error: Memory allocation failed for mall at line " << lineCount << endl;
                continue;
            }
            
            mall->mallID = fields[0];
            mall->name = fields[1];
            mall->location = (parsedFields >= 3) ? fields[2] : "";
            mall->sector = (parsedFields >= 4) ? fields[3] : "";
            
            malls[mallCount++] = mall;
            successCount++;
        }
        
        file.close();
        if (successCount > 0) {
            cout << "Malls loaded successfully from " << usedPath << "! (" << successCount << " malls)" << endl;
        } else {
            cerr << "Error: No malls were loaded from " << usedPath << ". File may be empty or malformed." << endl;
            cerr << "Warning: Falling back to mock mall data. Please check the CSV file format." << endl;
            createMockMalls();
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Creates mock mall data when CSV file is not available.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Fixed number of mock malls
     * Space Complexity: O(1) - Fixed number of mock malls
     */
    void createMockMalls() {
        // Create mock mall data
        string mockMalls[5][4] = {
            {"M01", "Centaurus Mall", "Centaurus", "F-8"},
            {"M02", "Giga Mall", "G-9 Bus Adda", "G-9"},
            {"M03", "Safa Gold Mall", "F-10 Park", "F-10"},
            {"M04", "Jinnah Super", "F-7 Jinnah", "F-7"},
            {"M05", "Blue Area Mall", "Blue Area", "Blue Area"}
        };
        
        for (int i = 0; i < 5 && mallCount < maxMalls; i++) {
            Mall* mall = new Mall();
            if (mall) {
                mall->mallID = mockMalls[i][0];
                mall->name = mockMalls[i][1];
                mall->location = mockMalls[i][2];
                mall->sector = mockMalls[i][3];
                malls[mallCount++] = mall;
            }
        }
        cout << "Mock malls created! (" << mallCount << " malls)" << endl;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Loads product data from a CSV file into the product hash table.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is number of lines in file
     * Space Complexity: O(p) where p is number of products loaded
     * 
     * [PARAMETERS]
     * filename: Path to the CSV file containing product data
     */
    void loadProducts(string filename) {
        if (!productTable) {
            cerr << "Error: Product table not initialized!" << endl;
            return;
        }
        
        ifstream file(filename);
        if (!file.is_open()) {
            // If file doesn't exist, create mock data
            cerr << "Warning: Cannot open " << filename << ". Creating mock product data." << endl;
            createMockProducts();
            return;
        }
        
        string line;
        if (!getline(file, line)) {
            cerr << "Warning: File " << filename << " is empty or header missing. Creating mock data." << endl;
            file.close();
            createMockProducts();
            return;
        }
        // Skip header
        
        int lineCount = 0;
        int successCount = 0;
        
        while (getline(file, line)) {
            lineCount++;
            if (line.empty()) continue;
            
            string fields[5];
            int parsedFields = Utils::parseCSVLine(line, fields, 5);
            
            if (parsedFields < 4 || fields[0].length() == 0 || fields[1].length() == 0) {
                cerr << "Warning: Skipping malformed line " << lineCount << " in " << filename << endl;
                continue;
            }
            
            // Find mall by ID or name
            Mall* associatedMall = nullptr;
            string mallIdentifier = (parsedFields >= 5) ? fields[4] : "";
            
            if (mallIdentifier.length() > 0) {
                for (int i = 0; i < mallCount; i++) {
                    if (malls[i] && (malls[i]->mallID == mallIdentifier || malls[i]->name == mallIdentifier)) {
                        associatedMall = malls[i];
                        break;
                    }
                }
            }
            
            // If no mall found, use first mall as default
            if (!associatedMall && mallCount > 0) {
                associatedMall = malls[0];
            }
            
            Product* product = new Product();
            if (!product) {
                cerr << "Error: Memory allocation failed for product at line " << lineCount << endl;
                continue;
            }
            
            product->productID = fields[0];
            product->name = fields[1];
            product->category = fields[2];
            
            // Validate and convert price
            if (!Utils::isValidDouble(fields[3])) {
                cerr << "Warning: Invalid price '" << fields[3] << "' for product " << fields[1] << " at line " << lineCount << ". Skipping record." << endl;
                delete product;
                continue;
            }
            
            product->price = Utils::stringToDouble(fields[3]);
            // Logical validation: Price must be >= 0
            if (product->price < 0.0) {
                cerr << "Warning: Negative price for product " << fields[1] << " at line " << lineCount << ". Skipping record." << endl;
                delete product;
                continue;
            }
            
            product->mall = associatedMall;
            
            // Normalize product name to uppercase for case-insensitive duplicate checking
            string normalizedProductName = Utils::toUpper(fields[1]);
            
            // Check for duplicate product name
            if (productTable->keyExists(normalizedProductName)) {
                cerr << "Warning: Duplicate Product '" << normalizedProductName << "' found at line " << lineCount << ". Skipping..." << endl;
                delete product;
                continue;
            }
            
            // Store in hash table with normalized (uppercase) product name as key
            productTable->insert(normalizedProductName, product);
            successCount++;
        }
        
        file.close();
        if (successCount > 0) {
            cout << "Products loaded successfully! (" << successCount << " products)" << endl;
        } else {
            cerr << "Warning: No products were loaded. Creating mock data." << endl;
            createMockProducts();
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Creates mock product data when CSV file is not available.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Fixed number of mock products
     * Space Complexity: O(1) - Fixed number of mock products
     */
    void createMockProducts() {
        // Create mock products linked to malls
        string mockProducts[10][5] = {
            {"P001", "Laptop", "Electronics", "50000", "M01"},
            {"P002", "Mobile Phone", "Electronics", "25000", "M01"},
            {"P003", "Headphones", "Electronics", "5000", "M02"},
            {"P004", "T-Shirt", "Clothing", "1500", "M02"},
            {"P005", "Jeans", "Clothing", "3500", "M03"},
            {"P006", "Shoes", "Footwear", "4500", "M03"},
            {"P007", "Watch", "Accessories", "8000", "M04"},
            {"P008", "Bag", "Accessories", "2000", "M04"},
            {"P009", "Book", "Education", "500", "M05"},
            {"P010", "Notebook", "Education", "200", "M05"}
        };
        
        int successCount = 0;
        for (int i = 0; i < 10; i++) {
            // Find mall
            Mall* associatedMall = nullptr;
            for (int j = 0; j < mallCount; j++) {
                if (malls[j] && malls[j]->mallID == mockProducts[i][4]) {
                    associatedMall = malls[j];
                    break;
                }
            }
            
            // If no mall found, use first mall
            if (!associatedMall && mallCount > 0) {
                associatedMall = malls[0];
            }
            
            Product* product = new Product();
            if (product) {
                product->productID = mockProducts[i][0];
                product->name = mockProducts[i][1];
                product->category = mockProducts[i][2];
                product->price = Utils::stringToDouble(mockProducts[i][3]);
                product->mall = associatedMall;
                
                string normalizedName = Utils::toUpper(mockProducts[i][1]);
                if (!productTable->keyExists(normalizedName)) {
                    productTable->insert(normalizedName, product);
                    successCount++;
                } else {
                    delete product;
                }
            }
        }
        cout << "Mock products created! (" << successCount << " products)" << endl;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Searches for a product by name and displays its information including mall location.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) average case for hash table lookup
     * Space Complexity: O(1) - Only uses local variables
     */
    void findProduct() {
        if (!productTable) {
            cerr << "Error: Product table not initialized!" << endl;
            return;
        }
        
        string productName;
        cout << "\nEnter Product Name: ";
        getline(cin, productName);
        
        if (productName.length() == 0) {
            cerr << "Error: Product name cannot be empty!" << endl;
            return;
        }
        
        // Normalize to uppercase for case-insensitive search
        string normalizedProductName = Utils::toUpper(productName);
        
        Product* product = (Product*)productTable->search(normalizedProductName);
        if (!product) {
            cerr << "Error: Product '" << productName << "' not found in any mall!" << endl;
            return;
        }
        
        cout << "\n=== Product Found ===" << endl;
        cout << "Product: " << product->name << endl;
        cout << "Category: " << product->category << endl;
        cout << "Price: Rs. " << product->price << endl;
        if (product->mall) {
            cout << "Available at: " << product->mall->name << endl;
            cout << "Location: " << product->mall->location << " (" << product->mall->sector << ")" << endl;
        } else {
            cout << "Mall information not available." << endl;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Finds the nearest mall to a given user location using Dijkstra's algorithm.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V^2 + M) where V is vertices, M is number of malls
     * Space Complexity: O(V) for distance and parent arrays
     * 
     * [PARAMETERS]
     * userLocation: Location of the user to find nearest mall from
     */
    void findNearestMall(string userLocation) {
        if (!transportGraph) {
            cerr << "Error: Transport graph not available for distance calculation!" << endl;
            // Fallback: just list malls
            cout << "\n=== Available Malls ===" << endl;
            for (int i = 0; i < mallCount; i++) {
                if (malls[i]) {
                    cout << (i + 1) << ". " << malls[i]->name << " - " << malls[i]->location << " (" << malls[i]->sector << ")" << endl;
                }
            }
            return;
        }
        
        if (userLocation.length() == 0) {
            cerr << "Error: User location cannot be empty!" << endl;
            return;
        }
        
        // Normalize user location
        string normalizedUserLoc = Utils::toUpper(userLocation);
        
        // Check if user location exists in graph
        int userVertex = transportGraph->findVertex(normalizedUserLoc);
        
        if (userVertex == -1) {
            cerr << "Warning: Location '" << userLocation << "' not found in transport network." << endl;
            cout << "\n=== Available Malls ===" << endl;
            for (int i = 0; i < mallCount; i++) {
                if (malls[i]) {
                    cout << (i + 1) << ". " << malls[i]->name << " - " << malls[i]->location << " (" << malls[i]->sector << ")" << endl;
                }
            }
            return;
        }
        
        // OPTIMIZATION: Run Dijkstra ONCE to compute distances to ALL vertices
        // Complexity: O(V^2 + M) instead of O(M * V^2) where M is number of malls
        int graphSize = transportGraph->getNumVertices();
        if (graphSize <= 0) {
            cerr << "Error: Graph is empty!" << endl;
            return;
        }
        
        // Allocate arrays for Dijkstra (run once for all malls)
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
        
        // Now find nearest mall by checking dist[] array for each mall (O(M) instead of O(M * V^2))
        double minDistance = 999999.0;
        Mall* nearestMall = nullptr;
        string nearestMallLocation = "";
        const double INF = 999999.0;
        
        for (int i = 0; i < mallCount; i++) {
            if (!malls[i]) continue;
            
            // Normalize mall location
            string normalizedMallLoc = Utils::toUpper(malls[i]->location);
            int mallVertex = transportGraph->findVertex(normalizedMallLoc);
            
            if (mallVertex != -1) {
                // Skip malls at the same location as user (distance 0)
                if (mallVertex == userVertex) continue;
                
                // Check distance from pre-computed dist[] array
                if (dist[mallVertex] < minDistance && dist[mallVertex] < INF && dist[mallVertex] > 0) {
                    minDistance = dist[mallVertex];
                    nearestMall = malls[i];
                    nearestMallLocation = normalizedMallLoc;
                }
            }
        }
        
        // Clean up
        delete[] parent;
        delete[] dist;
        
        cout << "\n=== Nearest Mall ===" << endl;
        if (nearestMall) {
            cout << "Mall: " << nearestMall->name << endl;
            cout << "Location: " << nearestMall->location << " (" << nearestMall->sector << ")" << endl;
            cout << "Distance: " << minDistance << " km" << endl;
        } else {
            // Check if user is already at a mall location
            bool userAtMall = false;
            for (int i = 0; i < mallCount; i++) {
                if (!malls[i]) continue;
                string normalizedMallLoc = Utils::toUpper(malls[i]->location);
                if (normalizedMallLoc == normalizedUserLoc) {
                    cout << "You are already at " << malls[i]->name << "!" << endl;
                    cout << "Location: " << malls[i]->location << " (" << malls[i]->sector << ")" << endl;
                    userAtMall = true;
                    break;
                }
            }
            
            if (!userAtMall) {
                cout << "No accessible mall found in the transport network." << endl;
                cout << "\n=== Available Malls ===" << endl;
                for (int i = 0; i < mallCount; i++) {
                    if (malls[i]) {
                        cout << (i + 1) << ". " << malls[i]->name << " - " << malls[i]->location << " (" << malls[i]->sector << ")" << endl;
                    }
                }
            }
        }
    }
    
    ~CommercialModule() {
        if (productTable) delete productTable;
        if (malls) {
            for (int i = 0; i < mallCount; i++) {
                if (malls[i]) delete malls[i];
            }
            delete[] malls;
        }
    }
};

#endif // COMMERCIALMODULE_H

