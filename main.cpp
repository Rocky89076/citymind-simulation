

#include "SmartCitySystem.h"

/**
 * [FUNCTION PURPOSE]
 * Main entry point for the Smart City System application.
 * Displays mode selection menu and launches either console or graphical interface.
 * 
 * [COMPLEXITY]
 * Time Complexity: O(1) - Simple menu display and mode selection
 * Space Complexity: O(1) - Only uses local variables
 * 
 * [RETURNS]
 * 0 on successful execution
 */
int main() {
    SmartCitySystem city;
    
    Utils::clearScreen();
    Utils::printBoxedTitle("SMART CITY SYSTEM - ISLAMABAD", 70);
    cout << "\n";
    Utils::printCentered("Welcome to the Smart City Management System", 70);
    cout << "\n";
    Utils::printSeparator('=', 70);
    cout << "\n";
    cout << "  Please select your preferred mode:\n" << endl;
    cout << "  1. Console Mode (Text-Based Interface)" << endl;
    cout << "  2. Dashboard Mode (SFML Graphical Interface)" << endl;
    cout << "\n";
    Utils::printSeparator('=', 70);
    cout << "\n  >> Enter your choice (1 or 2): ";
    
    string input;
    getline(cin, input);
    
    int choice = Utils::stringToInt(input);
    
    if (choice == 2) {
        city.runGraphicalMode();
    } else {
        // Default to console mode if invalid input
        city.run();
    }
    
    return 0;
}

