#ifndef EDUCATIONMODULE_H
#define EDUCATIONMODULE_H

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "DataStructures.h"
#include "Utils.h"

using namespace std;

// ============================================================================
// EDUCATION MODULE
// ============================================================================

struct School {
    string schoolID;
    string name;
    string sector;
    double rating;
    string subjects;
};

// School Tree Node for Department Hierarchy
class SchoolTreeNode {
public:
    string data;
    SchoolTreeNode* firstChild;
    SchoolTreeNode* nextSibling;
    
    SchoolTreeNode(string d) : data(d), firstChild(nullptr), nextSibling(nullptr) {}
};

class SchoolTree {
private:
    SchoolTreeNode* root;
    
    void insertChild(SchoolTreeNode* parent, SchoolTreeNode* child) {
        if (!parent || !child) return;
        if (!parent->firstChild) {
            parent->firstChild = child;
        } else {
            SchoolTreeNode* temp = parent->firstChild;
            while (temp->nextSibling) {
                temp = temp->nextSibling;
            }
            temp->nextSibling = child;
        }
    }
    
public:
    SchoolTree() : root(nullptr) {}
    
    void insert(string schoolName, string subjects) {
        if (schoolName.length() == 0) {
            cerr << "Warning: Cannot insert school with empty name." << endl;
            return;
        }
        
        SchoolTreeNode* schoolNode = new SchoolTreeNode(schoolName);
        if (!schoolNode) {
            cerr << "Error: Memory allocation failed for school node!" << endl;
            return;
        }
        
        // Parse subjects string (comma-separated) as Departments
        // Create 3-level hierarchy: School -> Department -> Class
        if (subjects.length() > 0) {
            stringstream ss(subjects);
            string subject;
            bool first = true;
            
            while (getline(ss, subject, ',')) {
                // Use trim function for proper sanitization (handles space, tab, newline, carriage return)
                string trimmed = Utils::trim(subject);
                if (trimmed.length() > 0) {
                    // Level 2: Department (using subject as department name)
                    SchoolTreeNode* deptNode = new SchoolTreeNode(trimmed);
                    if (deptNode) {
                        // Level 3: Add Class nodes under each Department
                        // Add dummy class nodes: Class 9, Class 10, Class 11, Class 12
                        string classNames[4] = {"Class 9", "Class 10", "Class 11", "Class 12"};
                        bool firstClass = true;
                        
                        for (int i = 0; i < 4; i++) {
                            SchoolTreeNode* classNode = new SchoolTreeNode(classNames[i]);
                            if (classNode) {
                                if (firstClass) {
                                    deptNode->firstChild = classNode;
                                    firstClass = false;
                                } else {
                                    SchoolTreeNode* temp = deptNode->firstChild;
                                    while (temp && temp->nextSibling) {
                                        temp = temp->nextSibling;
                                    }
                                    if (temp) {
                                        temp->nextSibling = classNode;
                                    }
                                }
                            }
                        }
                        
                        // Add department to school
                        if (first) {
                            schoolNode->firstChild = deptNode;
                            first = false;
                        } else {
                            SchoolTreeNode* temp = schoolNode->firstChild;
                            while (temp && temp->nextSibling) {
                                temp = temp->nextSibling;
                            }
                            if (temp) {
                                temp->nextSibling = deptNode;
                            }
                        }
                    }
                }
            }
        }
        
        if (!root) {
            root = schoolNode;
        } else {
            SchoolTreeNode* temp = root;
            while (temp->nextSibling) {
                temp = temp->nextSibling;
            }
            temp->nextSibling = schoolNode;
        }
    }
    
    void displayHierarchy(SchoolTreeNode* node, int level = 0) {
        if (!node) return;
        
        for (int i = 0; i < level; i++) cout << "  ";
        cout << node->data << endl;
        
        displayHierarchy(node->firstChild, level + 1);
        displayHierarchy(node->nextSibling, level);
    }
    
    void display() {
        if (!root) {
            cout << "No schools in hierarchy." << endl;
            return;
        }
        displayHierarchy(root);
    }
    
    SchoolTreeNode* getRoot() { return root; }
};

class EducationModule {
private:
    SchoolMinHeap* schoolHeap;
    SchoolTree* schoolTree;
    SchoolHeapNode* allSchools;
    int schoolCount;
    int maxSchools;
    
public:
    /**
     * [FUNCTION PURPOSE]
     * Constructs education module with min-heap for rankings, tree for hierarchy, and array for sorting.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Constant time allocation
     * Space Complexity: O(n) - Allocates array of size maxSchools
     * 
     * [MEMORY MANAGEMENT]
     * Allocates SchoolMinHeap, SchoolTree, and SchoolHeapNode array on heap.
     * All are deallocated in destructor. Array stores schools for top-N queries.
     */
    EducationModule() {
        schoolHeap = new SchoolMinHeap(1000);
        schoolTree = new SchoolTree();
        maxSchools = 1000;
        allSchools = new SchoolHeapNode[maxSchools];
        schoolCount = 0;
        
        if (!schoolHeap || !schoolTree || !allSchools) {
            cerr << "Error: Failed to initialize Education Module!" << endl;
            maxSchools = 0;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Expands schools array capacity by doubling when full to support dynamic growth.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must copy all existing schools
     * Space Complexity: O(n) - Allocates new array of double size
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new array, copies existing schools, then deletes old array.
     * Prevents array overflow during school data loading.
     */
    void expandSchoolsCapacity() {
        int newCapacity = maxSchools * 2;
        SchoolHeapNode* newAllSchools = new SchoolHeapNode[newCapacity];
        if (!newAllSchools) {
            cerr << "Error: Memory allocation failed for schools array expansion!" << endl;
            return;
        }
        
        // Copy existing schools
        for (int i = 0; i < schoolCount; i++) {
            newAllSchools[i] = allSchools[i];
        }
        
        delete[] allSchools;
        allSchools = newAllSchools;
        maxSchools = newCapacity;
    }
    
    SchoolMinHeap* getHeap() { return schoolHeap; }
    SchoolTree* getTree() { return schoolTree; }
    
    void loadSchools(string filename) {
        if (!schoolHeap || !schoolTree || !allSchools) {
            cerr << "Error: Education module not properly initialized!" << endl;
            return;
        }
        
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Warning: Cannot open " << filename << ". Skipping schools loading." << endl;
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
            
            string fields[5];
            int parsedFields = Utils::parseCSVLine(line, fields, 5);
            
            if (parsedFields < 5 || fields[0].length() == 0 || fields[1].length() == 0) {
                cerr << "Warning: Skipping malformed line " << lineCount << " in " << filename << endl;
                continue;
            }
            
            // Normalize school ID to uppercase for duplicate checking
            string normalizedSchoolID = Utils::toUpper(fields[0]);
            
            // Check for duplicate school ID (we'll use a simple check by searching in existing array)
            bool duplicateFound = false;
            for (int i = 0; i < schoolCount; i++) {
                if (Utils::toUpper(allSchools[i].schoolID) == normalizedSchoolID) {
                    cerr << "Warning: Duplicate School ID '" << normalizedSchoolID << "' found at line " << lineCount << ". Skipping..." << endl;
                    duplicateFound = true;
                    break;
                }
            }
            if (duplicateFound) continue;
            
            // Validate and convert rating
            if (!Utils::isValidDouble(fields[3])) {
                cerr << "Warning: Invalid rating '" << fields[3] << "' for school " << fields[1] << " at line " << lineCount << ". Skipping record." << endl;
                continue;
            }
            
            double rating = Utils::stringToDouble(fields[3]);
            // Logical validation: Rating must be between 0.0 and 5.0
            if (rating < 0.0 || rating > 5.0) {
                cerr << "Warning: Rating " << rating << " out of valid range [0.0-5.0] for school " << fields[1] << " at line " << lineCount << ". Skipping record." << endl;
                continue;
            }
            
            // Insert into Min-Heap
            schoolHeap->insert(fields[0], fields[1], fields[2], rating, fields[4]);
            
            // Store in array for top schools display
            // Expand array if needed
            if (schoolCount >= maxSchools) {
                expandSchoolsCapacity();
            }
            allSchools[schoolCount] = SchoolHeapNode(fields[0], fields[1], fields[2], rating, fields[4]);
            schoolCount++;
            
            // Insert into School Tree
            schoolTree->insert(fields[1], fields[4]);
            successCount++;
        }
        
        file.close();
        if (successCount > 0) {
            cout << "Schools loaded successfully! (" << successCount << " schools)" << endl;
        } else {
            cerr << "Warning: No schools were loaded from " << filename << endl;
        }
    }
    
    void topSchools() {
        if (!allSchools || schoolCount == 0) {
            cerr << "Error: No schools data available!" << endl;
            return;
        }
        
        cout << "\n=== Top 3 Schools (by Rating) ===" << endl;
        
        // Create a copy of schools array for sorting
        SchoolHeapNode* schools = new SchoolHeapNode[schoolCount];
        if (!schools) {
            cerr << "Error: Memory allocation failed for sorting!" << endl;
            return;
        }
        
        for (int i = 0; i < schoolCount; i++) {
            schools[i] = allSchools[i];
        }
        
        // Bubble sort by rating (descending) - O(n^2) but simple and sufficient for small datasets
        for (int i = 0; i < schoolCount - 1; i++) {
            for (int j = 0; j < schoolCount - i - 1; j++) {
                if (schools[j].rating < schools[j + 1].rating) {
                    SchoolHeapNode temp = schools[j];
                    schools[j] = schools[j + 1];
                    schools[j + 1] = temp;
                }
            }
        }
        
        // Display top 3
        int displayCount = (schoolCount < 3) ? schoolCount : 3;
        if (displayCount == 0) {
            cout << "No schools available to display." << endl;
        } else {
            for (int i = 0; i < displayCount; i++) {
                cout << "\n" << (i + 1) << ". " << schools[i].name << endl;
                cout << "   Sector: " << schools[i].sector << endl;
                cout << "   Rating: " << schools[i].rating << endl;
                cout << "   Subjects: " << schools[i].subjects << endl;
            }
        }
        
        delete[] schools;
    }
    
    void displaySchoolHierarchy() {
        if (!schoolTree) {
            cerr << "Error: School tree not initialized!" << endl;
            return;
        }
        cout << "\n=== School Organizational Hierarchy ===" << endl;
        schoolTree->display();
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Destructor that deallocates all education module data structures.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(N) - Heap, tree, and array destructors clean up their data
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Deletes SchoolMinHeap, SchoolTree, and SchoolHeapNode array.
     * Uses delete[] for array deallocation.
     */
    ~EducationModule() {
        if (schoolHeap) delete schoolHeap;
        if (schoolTree) delete schoolTree;
        if (allSchools) delete[] allSchools;
    }
};

#endif // EDUCATIONMODULE_H
