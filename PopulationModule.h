#ifndef POPULATIONMODULE_H
#define POPULATIONMODULE_H

#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include "DataStructures.h"
#include "Utils.h"

using namespace std;

// ============================================================================
// POPULATION MODULE
// ============================================================================

struct Citizen {
    string cnic;
    string name;
    int age = 0;
    string sector;
    string street;
    string houseNo;
    string occupation;
};

// Simple key-value pair for statistics (replaces map)
struct StringIntPair {
    string key;
    int value;
    StringIntPair* next;
    
    StringIntPair(string k, int v) : key(k), value(v), next(nullptr) {}
};

// Simple linked list for occupation counting
class OccupationList {
private:
    StringIntPair* head;
    
public:
    OccupationList() : head(nullptr) {}
    
    /**
     * [FUNCTION PURPOSE]
     * Increments the count for a given occupation key, or creates new entry if not found.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(k) where k is number of existing entries
     * Space Complexity: O(1) - Only creates one new node if needed
     * 
     * [PARAMETERS]
     * key: Occupation name to increment
     */
    void increment(string key) {
        StringIntPair* current = head;
        while (current) {
            if (current->key == key) {
                current->value++;
                return;
            }
            current = current->next;
        }
        // Not found, add new entry
        StringIntPair* newNode = new StringIntPair(key, 1);
        newNode->next = head;
        head = newNode;
    }
    
    StringIntPair* getHead() { return head; }
    
    ~OccupationList() {
        while (head) {
            StringIntPair* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

class PopulationModule {
private:
    HashTable* citizenTable;
    NaryTree* populationTree;
    
public:
    PopulationModule() {
        citizenTable = new HashTable(1009);  // Larger hash table for scalability
        populationTree = new NaryTree();
        if (!citizenTable || !populationTree) {
            cerr << "Error: Failed to initialize Population Module!" << endl;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Gets the citizen hash table.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1)
     * Space Complexity: O(1)
     * 
     * [RETURNS]
     * Pointer to the citizen hash table
     */
    HashTable* getCitizenTable() { return citizenTable; }
    
    /**
     * [FUNCTION PURPOSE]
     * Gets the population tree.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1)
     * Space Complexity: O(1)
     * 
     * [RETURNS]
     * Pointer to the population N-ary tree
     */
    NaryTree* getTree() { return populationTree; }
    
    /**
     * [FUNCTION PURPOSE]
     * Loads population data from a CSV file into hash table and N-ary tree.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is number of lines in file
     * Space Complexity: O(n) for storing citizens and tree nodes
     * 
     * [PARAMETERS]
     * filename: Path to the CSV file containing population data
     */
    void loadPopulation(string filename) {
        if (!citizenTable || !populationTree) {
            cerr << "Error: Population module not properly initialized!" << endl;
            return;
        }
        
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Warning: Cannot open " << filename << ". Skipping population loading." << endl;
            return;
        }
        
        string line;
        if (!getline(file, line)) {
            cerr << "Warning: File " << filename << " is empty or header missing." << endl;
            file.close();
            return;
        }
        // Skip header
        
        int lineCount = 0;
        int successCount = 0;
        
        while (getline(file, line)) {
            lineCount++;
            if (line.empty()) continue;
            
            string fields[7];
            int parsedFields = Utils::parseCSVLine(line, fields, 7);
            
            if (parsedFields < 7 || fields[0].length() == 0 || fields[1].length() == 0) {
                cerr << "Warning: Skipping malformed line " << lineCount << " in " << filename << endl;
                continue;
            }
            
            // Normalize CNIC to uppercase for case-insensitive duplicate checking
            string normalizedCNIC = Utils::toUpper(fields[0]);
            
            // Check for duplicate CNIC
            if (citizenTable->keyExists(normalizedCNIC)) {
                cerr << "Warning: Duplicate CNIC '" << normalizedCNIC << "' found at line " << lineCount << ". Skipping..." << endl;
                continue;
            }
            
            Citizen* citizen = new Citizen();
            if (!citizen) {
                cerr << "Error: Memory allocation failed for citizen at line " << lineCount << endl;
                continue;
            }
            
            citizen->cnic = fields[0];  // Keep original case for display
            citizen->name = fields[1];
            
            // Validate and convert age
            if (!Utils::isValidInt(fields[2])) {
                cerr << "Warning: Invalid age '" << fields[2] << "' for citizen " << fields[1] << " at line " << lineCount << ". Skipping record." << endl;
                delete citizen;
                continue;
            }
            
            citizen->age = Utils::stringToInt(fields[2]);
            // Logical validation: Age must be > 0 and < 120
            if (citizen->age <= 0 || citizen->age >= 120) {
                cerr << "Warning: Age " << citizen->age << " out of valid range (1-119) for citizen " << fields[1] << " at line " << lineCount << ". Skipping record." << endl;
                delete citizen;
                continue;
            }
            
            citizen->sector = fields[3];
            citizen->street = fields[4];
            citizen->houseNo = fields[5];
            citizen->occupation = fields[6];
            
            // Store in hash table with normalized (uppercase) CNIC as key
            citizenTable->insert(normalizedCNIC, citizen);
            
            // Insert into N-ary tree with Family Tree structure
            // Hierarchy: Sector -> Street -> House -> Family -> Resident
            if (fields[3].length() > 0 && fields[4].length() > 0 && fields[5].length() > 0) {
                // Extract family name from citizen name (last word)
                string familyName = "";
                string fullName = fields[1];
                int lastSpace = static_cast<int>(fullName.length() - 1);
                while (lastSpace >= 0 && fullName[lastSpace] != ' ') {
                    lastSpace--;
                }
                if (lastSpace >= 0 && lastSpace < (int)fullName.length() - 1) {
                    familyName = fullName.substr(lastSpace + 1);
                } else {
                    // If no space found, use full name as family name
                    familyName = fullName;
                }
                
                populationTree->insert(fields[3], fields[4], fields[5], fields[1], familyName);
            } else {
                cerr << "Warning: Incomplete address information for citizen " << fields[1] << ". Skipping tree insertion." << endl;
            }
            
            successCount++;
        }
        
        file.close();
        if (successCount > 0) {
            cout << "Population loaded successfully! (" << successCount << " citizens)" << endl;
        } else {
            cerr << "Warning: No citizens were loaded from " << filename << endl;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Searches for a citizen by CNIC and displays their information.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) average case for hash table lookup
     * Space Complexity: O(1) - Only uses local variables
     */
    void searchCitizen() {
        if (!citizenTable) {
            cerr << "Error: Citizen table not initialized!" << endl;
            return;
        }
        
        string cnic;
        cout << "\nEnter CNIC: ";
        getline(cin, cnic);
        
        if (cnic.length() == 0) {
            cerr << "Error: CNIC cannot be empty!" << endl;
            return;
        }
        
        // Normalize to uppercase for case-insensitive search
        string normalizedCNIC = Utils::toUpper(cnic);
        
        Citizen* citizen = (Citizen*)citizenTable->search(normalizedCNIC);
        if (!citizen) {
            cerr << "Error: Citizen with CNIC '" << cnic << "' not found in the system!" << endl;
            return;
        }
        
        cout << "\n=== Citizen Information ===" << endl;
        cout << "CNIC: " << citizen->cnic << endl;
        cout << "Name: " << citizen->name << endl;
        cout << "Age: " << citizen->age << endl;
        cout << "Sector: " << citizen->sector << endl;
        cout << "Street: " << citizen->street << endl;
        cout << "House No: " << citizen->houseNo << endl;
        cout << "Occupation: " << citizen->occupation << endl;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Generates a comprehensive census report with age distribution, occupation summary, and gender ratio.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is number of citizens
     * Space Complexity: O(o) where o is number of unique occupations
     * 
     * [RETURNS]
     * Displays census report to console
     */
    void censusReport() {
        if (!citizenTable || !populationTree) {
            cerr << "Error: Population module not properly initialized!" << endl;
            return;
        }
        
        int totalCitizens = citizenTable->getSize();
        if (totalCitizens == 0) {
            cout << "\n=== Census Report ===" << endl;
            cout << "No citizens loaded in the system." << endl;
            return;
        }
        
        // Get all citizens from hash table
        void** allValues = new void*[totalCitizens];
        int count = 0;
        citizenTable->getAllValues(allValues, count);
        
        // Initialize statistics (using manual structures instead of map)
        OccupationList occupationCount;
        int ageGroupCount[5] = {0, 0, 0, 0, 0};  // 0-18, 19-35, 36-50, 51-65, 65+
        string ageGroupNames[5] = {"0-18", "19-35", "36-50", "51-65", "65+"};
        int maleCount = 0;
        int femaleCount = 0;
        
        // Process each citizen
        for (int i = 0; i < count; i++) {
            Citizen* citizen = (Citizen*)allValues[i];
            if (!citizen) continue;
            
            // Count occupation
            occupationCount.increment(citizen->occupation);
            
            // Count age groups
            if (citizen->age <= 18) {
                ageGroupCount[0]++;
            } else if (citizen->age <= 35) {
                ageGroupCount[1]++;
            } else if (citizen->age <= 50) {
                ageGroupCount[2]++;
            } else if (citizen->age <= 65) {
                ageGroupCount[3]++;
            } else {
                ageGroupCount[4]++;
            }
            
            // Determine gender from CNIC
            // Pakistan CNIC format: XXXXX-XXXXXXX-X
            // The second-to-last digit (before the check digit) indicates gender
            // Even = Female, Odd = Male
            string cnic = citizen->cnic;
            if (cnic.length() >= 2) {
                // Find the last digit before the final check digit
                // Format is typically: XXXXX-XXXXXXX-X
                // We need the digit before the last dash
                int lastDashPos = static_cast<int>(cnic.find_last_of('-'));
                if (lastDashPos != string::npos && lastDashPos > 0) {
                    // Get the character before the last dash
                    char genderDigit = cnic[lastDashPos - 1];
                    if (genderDigit >= '0' && genderDigit <= '9') {
                        int digit = genderDigit - '0';
                        if (digit % 2 == 0) {
                            femaleCount++;
                        } else {
                            maleCount++;
                        }
                    } else {
                        // If we can't determine, try the last digit of the middle section
                        // Format: XXXXX-XXXXXXX-X, middle section ends at lastDashPos-1
                        if (lastDashPos >= 2) {
                            genderDigit = cnic[lastDashPos - 2];
                            if (genderDigit >= '0' && genderDigit <= '9') {
                                int digit = genderDigit - '0';
                                if (digit % 2 == 0) {
                                    femaleCount++;
                                } else {
                                    maleCount++;
                                }
                            }
                        }
                    }
                } else {
                    // Fallback: use last digit if format is different
                    char lastDigit = cnic[cnic.length() - 1];
                    if (lastDigit >= '0' && lastDigit <= '9') {
                        int digit = lastDigit - '0';
                        if (digit % 2 == 0) {
                            femaleCount++;
                        } else {
                            maleCount++;
                        }
                    }
                }
            }
        }
        
        // Display Census Report
        cout << "\n==========================================" << endl;
        cout << "         CENSUS REPORT" << endl;
        cout << "==========================================" << endl;
        cout << "Total Population: " << totalCitizens << endl;
        cout << "\n";
        
        // Age Distribution
        cout << "--- Age Distribution ---" << endl;
        for (int i = 0; i < 5; i++) {
            double percentage = (totalCitizens > 0) ? (ageGroupCount[i] * 100.0 / totalCitizens) : 0.0;
            cout << ageGroupNames[i] << " years: " << ageGroupCount[i] << " (" 
                 << fixed << setprecision(2) << percentage << "%)" << endl;
        }
        cout << "\n";
        
        // Occupation Summary
        cout << "--- Occupation Summary ---" << endl;
        StringIntPair* current = occupationCount.getHead();
        while (current) {
            double percentage = (totalCitizens > 0) ? (current->value * 100.0 / totalCitizens) : 0.0;
            cout << current->key << ": " << current->value << " (" 
                 << fixed << setprecision(2) << percentage << "%)" << endl;
            current = current->next;
        }
        cout << "\n";
        
        // Gender Ratio
        cout << "--- Gender Ratio ---" << endl;
        double malePercentage = (totalCitizens > 0) ? (maleCount * 100.0 / totalCitizens) : 0.0;
        double femalePercentage = (totalCitizens > 0) ? (femaleCount * 100.0 / totalCitizens) : 0.0;
        cout << "Male: " << maleCount << " (" << fixed << setprecision(2) << malePercentage << "%)" << endl;
        cout << "Female: " << femaleCount << " (" << fixed << setprecision(2) << femalePercentage << "%)" << endl;
        if (maleCount > 0 && femaleCount > 0) {
            double ratio = (double)maleCount / femaleCount;
            cout << "Gender Ratio (M:F): " << fixed << setprecision(2) << ratio << ":1" << endl;
        }
        cout << "==========================================\n" << endl;
        
        // Clean up
        delete[] allValues;
    }
    
    ~PopulationModule() {
        if (citizenTable) delete citizenTable;
        if (populationTree) delete populationTree;
    }
};

#endif // POPULATIONMODULE_H
