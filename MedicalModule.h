#ifndef MEDICALMODULE_H
#define MEDICALMODULE_H

#include <iostream>
#include <string>
#include <fstream>
#include "DataStructures.h"
#include "Utils.h"

using namespace std;

// ============================================================================
// MEDICAL MODULE
// ============================================================================

struct Hospital {
    string hospitalID;
    string name;
    string sector;
    int emergencyBeds;
    string specialization;
};

struct Pharmacy {
    string pharmacyID;
    string name;
    string sector;
    string medicineName;
    string formula;
    double price = 0.0;
};

class MedicalModule {
private:
    HospitalMaxHeap* hospitalHeap;
    HashTable* pharmacyTable;
    
public:
    /**
     * [FUNCTION PURPOSE]
     * Constructs medical module with max-heap for hospitals and hash table for pharmacies.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Constant time allocation
     * Space Complexity: O(1) - Fixed number of data structure pointers
     * 
     * [MEMORY MANAGEMENT]
     * Allocates HospitalMaxHeap and HashTable on heap. Both are deallocated in destructor.
     * Max-heap prioritizes hospitals with most emergency beds for emergency routing.
     */
    MedicalModule() {
        hospitalHeap = new HospitalMaxHeap(100);
        pharmacyTable = new HashTable(1009);
        if (!hospitalHeap || !pharmacyTable) {
            cerr << "Error: Failed to initialize Medical Module!" << endl;
        }
    }
    
    HospitalMaxHeap* getHeap() { return hospitalHeap; }
    HashTable* getPharmacyTable() { return pharmacyTable; }
    
    /**
     * [FUNCTION PURPOSE]
     * Loads hospitals from CSV file into max-heap prioritized by emergency beds.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(N log N) where N is number of hospitals (heap insertion)
     * Space Complexity: O(N) - Stores all hospitals in heap
     * 
     * [PARAMETERS]
     * filename: Path to CSV file containing hospital data
     * 
     * [MEMORY MANAGEMENT]
     * Hospitals are stored in max-heap. Heap handles internal memory allocation.
     * Max-heap ensures hospitals with most emergency beds are at root for O(1) access.
     */
    void loadHospitals(string filename) {
        if (!hospitalHeap) {
            cerr << "Error: Hospital heap not initialized!" << endl;
            return;
        }
        
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Warning: Cannot open " << filename << ". Skipping hospitals loading." << endl;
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
            if (line.empty()) continue;
            
            string fields[5];
            int parsedFields = Utils::parseCSVLine(line, fields, 5);
            
            if (parsedFields < 5 || fields[0].length() == 0 || fields[1].length() == 0) {
                cerr << "Warning: Skipping malformed line " << lineCount << " in " << filename << endl;
                continue;
            }
            
            if (!Utils::isValidInt(fields[3])) {
                cerr << "Warning: Invalid emergency beds count '" << fields[3] << "' for hospital " << fields[1] << " at line " << lineCount << ". Skipping record." << endl;
                continue;
            }
            
            int beds = Utils::stringToInt(fields[3]);
            if (beds < 0) {
                cerr << "Warning: Negative bed count for hospital " << fields[1] << " at line " << lineCount << ". Skipping record." << endl;
                continue;
            }
            
            hospitalHeap->insert(fields[0], fields[1], fields[2], beds, fields[4]);
            successCount++;
        }
        
        file.close();
        if (successCount > 0) {
            cout << "Hospitals loaded successfully! (" << successCount << " hospitals)" << endl;
        } else {
            cerr << "Warning: No hospitals were loaded from " << filename << endl;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Loads pharmacy/medicine data from CSV file into hash table for fast lookup.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(N) where N is number of medicines (hash table insertion)
     * Space Complexity: O(N) - Stores all Pharmacy objects in hash table
     * 
     * [PARAMETERS]
     * filename: Path to CSV file containing pharmacy data
     * 
     * [MEMORY MANAGEMENT]
     * Allocates Pharmacy objects on heap. Objects are stored in hash table
     * and deallocated in destructor. Uses medicine name as hash key for O(1) lookup.
     */
    void loadPharmacies(string filename) {
        if (!pharmacyTable) {
            cerr << "Error: Pharmacy table not initialized!" << endl;
            return;
        }
        
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Warning: Cannot open " << filename << ". Skipping pharmacies loading." << endl;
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
            if (line.empty()) continue;
            
            string fields[6];
            int parsedFields = Utils::parseCSVLine(line, fields, 6);
            
            if (parsedFields < 6 || fields[0].length() == 0 || fields[3].length() == 0) {
                cerr << "Warning: Skipping malformed line " << lineCount << " in " << filename << endl;
                continue;
            }
            
            string normalizedMedicineName = Utils::toUpper(fields[3]);
            
            if (pharmacyTable->keyExists(normalizedMedicineName)) {
                cerr << "Warning: Duplicate Medicine '" << normalizedMedicineName << "' found at line " << lineCount << ". Skipping..." << endl;
                continue;
            }
            
            Pharmacy* pharm = new Pharmacy();
            if (!pharm) {
                cerr << "Error: Memory allocation failed for pharmacy at line " << lineCount << endl;
                continue;
            }
            
            pharm->pharmacyID = fields[0];
            pharm->name = fields[1];
            pharm->sector = fields[2];
            pharm->medicineName = fields[3];
            pharm->formula = fields[4];
            
            if (!Utils::isValidDouble(fields[5])) {
                cerr << "Warning: Invalid price '" << fields[5] << "' for medicine " << fields[3] << " at line " << lineCount << ". Skipping record." << endl;
                delete pharm;
                continue;
            }
            
            pharm->price = Utils::stringToDouble(fields[5]);
            if (pharm->price < 0.0) {
                cerr << "Warning: Negative price for medicine " << fields[3] << " at line " << lineCount << ". Skipping record." << endl;
                delete pharm;
                continue;
            }
            
            pharmacyTable->insert(normalizedMedicineName, pharm);
            successCount++;
        }
        
        file.close();
        if (successCount > 0) {
            cout << "Pharmacies loaded successfully! (" << successCount << " medicines)" << endl;
        } else {
            cerr << "Warning: No pharmacies were loaded from " << filename << endl;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Interactive function to search for medicine in pharmacies using hash table lookup.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) average - Hash table search
     * Space Complexity: O(1) - No additional space used
     */
    void findMedicine() {
        if (!pharmacyTable) {
            cerr << "Error: Pharmacy table not initialized!" << endl;
            return;
        }
        
        string medicineName;
        cout << "\nEnter Medicine Name: ";
        getline(cin, medicineName);
        
        if (medicineName.length() == 0) {
            cerr << "Error: Medicine name cannot be empty!" << endl;
            return;
        }
        
        string normalizedMedicineName = Utils::toUpper(medicineName);
        
        Pharmacy* pharm = (Pharmacy*)pharmacyTable->search(normalizedMedicineName);
        if (!pharm) {
            cerr << "Error: Medicine '" << medicineName << "' not found in any pharmacy!" << endl;
            return;
        }
        
        cout << "\n=== Medicine Found ===" << endl;
        cout << "Medicine: " << pharm->medicineName << endl;
        cout << "Formula: " << pharm->formula << endl;
        cout << "Pharmacy: " << pharm->name << endl;
        cout << "Sector: " << pharm->sector << endl;
        cout << "Price: Rs. " << pharm->price << endl;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Recommends hospital with most emergency beds using max-heap peek operation.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Direct access to heap root
     * Space Complexity: O(1) - Returns node by value
     * 
     * [ALGORITHM LOGIC]
     * Max-heap ensures hospital with most emergency beds is at root.
     * Peek operation returns root without removing it, maintaining heap structure.
     */
    void emergency() {
        if (!hospitalHeap) {
            cerr << "Error: Hospital heap not initialized!" << endl;
            return;
        }
        
        cout << "\n=== Emergency Hospital Recommendation ===" << endl;
        
        if (hospitalHeap->isEmpty()) {
            cerr << "Error: No hospitals available in the system!" << endl;
            return;
        }
        
        HospitalHeapNode hospital = hospitalHeap->peekMax();
        
        if (hospital.emergencyBeds == 0) {
            cerr << "Warning: No hospitals with available emergency beds!" << endl;
            return;
        }
        
        cout << "Recommended Hospital: " << hospital.name << endl;
        cout << "Sector: " << hospital.sector << endl;
        cout << "Available Emergency Beds: " << hospital.emergencyBeds << endl;
        cout << "Specialization: " << hospital.specialization << endl;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Destructor that deallocates all medical module data structures.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(N) - Heap and hash table destructors clean up their data
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Deletes HospitalMaxHeap and HashTable objects. Hash table destructor
     * handles Pharmacy object cleanup.
     */
    ~MedicalModule() {
        if (hospitalHeap) delete hospitalHeap;
        if (pharmacyTable) delete pharmacyTable;
    }
};

#endif // MEDICALMODULE_H
