#ifndef PASSENGERMODULE_H
#define PASSENGERMODULE_H

#include <iostream>
#include <string>
#include "DataStructures.h"

using namespace std;

// ============================================================================
// PASSENGER MODULE
// ============================================================================

class PassengerModule {
private:
    StringCircularQueue* passengerQueue;
    
public:
    PassengerModule() {
        passengerQueue = new StringCircularQueue(10);  // Capacity of 10 passengers
        if (!passengerQueue) {
            cerr << "Error: Failed to initialize Passenger Module!" << endl;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Gets the passenger queue.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1)
     * Space Complexity: O(1)
     * 
     * [RETURNS]
     * Pointer to the passenger circular queue
     */
    StringCircularQueue* getQueue() { return passengerQueue; }
    
    /**
     * [FUNCTION PURPOSE]
     * Simulates a passenger queue system with options to add passengers, board bus, and view queue status.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) per operation (enqueue/dequeue)
     * Space Complexity: O(c) where c is queue capacity
     */
    void simulatePassengerQueue() {
        if (!passengerQueue) {
            cerr << "Error: Passenger queue not initialized!" << endl;
            return;
        }
        
        int subChoice = 0;
        do {
            cout << "\n=== Passenger Queue Simulation ===" << endl;
            cout << "1. Add Passenger" << endl;
            cout << "2. Board Bus" << endl;
            cout << "3. View Queue Status" << endl;
            cout << "0. Back to Main Menu" << endl;
            cout << "Enter your choice: ";
            
            // Input validation - handle non-numeric input and infinite loop fix
            if (cin.fail() || !(cin >> subChoice)) {
                cin.clear();  // Clear error flag
                cin.ignore(10000, '\n');  // Discard invalid input
                cerr << "Error: Invalid input. Please enter a number." << endl;
                continue;
            }
            
            switch (subChoice) {
                case 1: {
                    string passengerName;
                    cout << "\nEnter Passenger Name: ";
                    cin.ignore();
                    getline(cin, passengerName);
                    
                    if (passengerName.length() == 0) {
                        cerr << "Error: Passenger name cannot be empty!" << endl;
                        break;
                    }
                    
                    if (passengerQueue->isFull()) {
                        cerr << "Error: Queue is Full! Cannot add more passengers." << endl;
                    } else {
                        passengerQueue->enqueue(passengerName);
                        cout << passengerName << " has been added to the queue." << endl;
                        cout << "Current queue size: " << passengerQueue->getSize() << endl;
                    }
                    break;
                }
                case 2: {
                    if (passengerQueue->isEmpty()) {
                        cerr << "Error: Queue is Empty! No passengers waiting." << endl;
                    } else {
                        string passenger = passengerQueue->dequeue();
                        if (passenger.length() > 0) {
                            cout << "\n" << passenger << " boarded the bus." << endl;
                            cout << "Remaining passengers in queue: " << passengerQueue->getSize() << endl;
                        } else {
                            cerr << "Error: Failed to dequeue passenger!" << endl;
                        }
                    }
                    break;
                }
                case 3: {
                    cout << "\n=== Current Queue Status ===" << endl;
                    if (passengerQueue->isEmpty()) {
                        cout << "No passengers waiting." << endl;
                    } else {
                        cout << "Total waiting: " << passengerQueue->getSize() << " passenger(s)" << endl;
                        passengerQueue->displayQueue();
                    }
                    break;
                }
                case 0:
                    cout << "Returning to main menu..." << endl;
                    break;
                default:
                    cerr << "Error: Invalid choice! Please try again." << endl;
            }
        } while (subChoice != 0);
    }
    
    ~PassengerModule() {
        if (passengerQueue) delete passengerQueue;
    }
};

#endif // PASSENGERMODULE_H
