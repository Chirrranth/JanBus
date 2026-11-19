#ifndef BUS_H
#define BUS_H

#include <string>
#include <vector>

/**
 * @class Bus
 * @brief Represents a transit bus in the JanBus system.
 * 
 * Demonstrates Object-Oriented Programming (OOP) concepts:
 * - Classes & Objects: Bus models real-world buses with state and behaviors.
 * - Encapsulation: Private data members protect bus state from direct external modification.
 * - Constructors: Initializes bus ID, seating capacity, and route stops safely.
 */
class Bus {
private:
    // Private data members (Data Encapsulation)
    std::string busId;              // Unique identifier for the bus
    int seatingCapacity;            // Maximum number of seats available
    int onboardPassengers;          // Number of passengers currently on board
    bool tripActive;                // True if a trip is currently active, false otherwise
    std::vector<std::string> stops; // List of scheduled stops along the route
    int currentStopIndex;           // Index of the current stop in the stops vector

public:
    /**
     * @brief Constructor to initialize the bus with an ID, capacity, and route stops.
     * @param id Bus identifier (e.g., KA-01-F-1234)
     * @param capacity Total number of seats (e.g., 4)
     * @param stopList Vector of route stop names
     */
    Bus(const std::string& id, int capacity, const std::vector<std::string>& stopList);

    // Trip lifecycle and passenger management
    bool startTrip();
    bool endTrip();
    bool boardPassenger();
    bool deboardPassenger();
    bool moveToNextStop();
    bool advanceToNextStop(); // Alias for moveToNextStop

    // Encapsulated data accessors (Getters)
    std::string getBusId() const;
    int getSeatingCapacity() const;
    int getOnboardPassengers() const;
    bool isTripActive() const;
    std::string getCurrentStop() const;
    std::string getNextStop() const;
    int getAvailableSeats() const;
    int getStandingPassengers() const;
    bool isAtFinalStop() const;

    // Display functions for Conductor and Passenger modes
    void displayBusStatus() const;
    void displayConductorStatus() const; // Alias for displayBusStatus
    void displayPassengerView() const;
};

#endif // BUS_H