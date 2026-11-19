#include "Bus.h"
#include <iostream>
#include <algorithm> // For std::max

// Constructor implementation
Bus::Bus(const std::string& id, int capacity, const std::vector<std::string>& stopList)
    : busId(id),
      seatingCapacity(capacity),
      onboardPassengers(0),
      tripActive(false),
      stops(stopList),
      currentStopIndex(0) {
}

// Start a new trip (resets count to 0 and bus to first stop)
bool Bus::startTrip() {
    tripActive = true;
    onboardPassengers = 0;   // Reset passenger count to zero
    currentStopIndex = 0;    // Reset bus to the first stop

    std::cout << "\n[OK] Trip started successfully for Bus " << busId << ".\n";
    if (!stops.empty()) {
        std::cout << "     First stop: " << stops[currentStopIndex] << "\n";
    }
    std::cout << "     Onboard passenger count reset to: " << onboardPassengers << "\n";
    return true;
}

// End the active trip
bool Bus::endTrip() {
    if (!tripActive) {
        std::cout << "\n[!] Notice: No active trip is currently running to end.\n";
        return false;
    }

    tripActive = false;
    std::cout << "\n[OK] Trip ended successfully for Bus " << busId << ".\n";
    if (onboardPassengers > 0) {
        std::cout << "     " << onboardPassengers << " passenger(s) deboarded at terminus.\n";
        onboardPassengers = 0;
    }
    std::cout << "     Trip status is now: No active trip.\n";
    return true;
}

// Board one passenger (requires active trip; allows standing passengers)
bool Bus::boardPassenger() {
    if (!tripActive) {
        std::cout << "\n[!] Error: Cannot board passenger. No active trip.\n";
        return false;
    }

    onboardPassengers++;
    std::cout << "\n[+] 1 passenger boarded.\n";
    std::cout << "    Onboard passengers: " << onboardPassengers 
              << " | Available seats: " << getAvailableSeats() << "\n";

    if (onboardPassengers > seatingCapacity) {
        std::cout << "    Note: Bus seating is full (" 
                  << getStandingPassengers() << " passenger(s) standing)\n";
    }
    return true;
}

// Deboard one passenger (requires active trip; prevents negative count)
bool Bus::deboardPassenger() {
    if (!tripActive) {
        std::cout << "\n[!] Error: Cannot deboard passenger. No active trip.\n";
        return false;
    }

    if (onboardPassengers <= 0) {
        std::cout << "\n[!] Notice: Passenger count is already 0. Cannot deboard.\n";
        return false;
    }

    onboardPassengers--;
    std::cout << "\n[-] 1 passenger deboarded.\n";
    std::cout << "    Onboard passengers: " << onboardPassengers 
              << " | Available seats: " << getAvailableSeats() << "\n";
    return true;
}

// Move to the next stop (requires active trip; detects final stop)
bool Bus::moveToNextStop() {
    if (!tripActive) {
        std::cout << "\n[!] Error: Cannot move to next stop. No active trip.\n";
        return false;
    }

    if (isAtFinalStop()) {
        std::cout << "\n[!] Final stop reached: " << getCurrentStop() << ".\n";
        std::cout << "    Cannot advance further. Conductor may now end the trip.\n";
        return false;
    }

    currentStopIndex++;
    std::cout << "\n[>] Bus moved to: " << getCurrentStop() << "\n";

    if (isAtFinalStop()) {
        std::cout << "    Final stop reached. Conductor may end the trip.\n";
    }

    return true;
}

bool Bus::advanceToNextStop() {
    return moveToNextStop();
}

// Encapsulated Getters
std::string Bus::getBusId() const {
    return busId;
}

int Bus::getSeatingCapacity() const {
    return seatingCapacity;
}

int Bus::getOnboardPassengers() const {
    return onboardPassengers;
}

bool Bus::isTripActive() const {
    return tripActive;
}

std::string Bus::getCurrentStop() const {
    if (!tripActive || stops.empty()) {
        return "N/A";
    }
    return stops[currentStopIndex];
}

std::string Bus::getNextStop() const {
    if (!tripActive || stops.empty()) {
        return "N/A";
    }
    if (isAtFinalStop()) {
        return "None (Final stop reached)";
    }
    return stops[currentStopIndex + 1];
}

// Estimated available seats = max(0, seatingCapacity - onboardPassengers)
int Bus::getAvailableSeats() const {
    return std::max(0, seatingCapacity - onboardPassengers);
}

// Standing passengers count (when onboard count exceeds seating capacity)
int Bus::getStandingPassengers() const {
    if (onboardPassengers > seatingCapacity) {
        return onboardPassengers - seatingCapacity;
    }
    return 0;
}

bool Bus::isAtFinalStop() const {
    if (stops.empty()) return false;
    return currentStopIndex >= static_cast<int>(stops.size()) - 1;
}

// Conductor view displaying full bus status
void Bus::displayBusStatus() const {
    std::cout << "\n=========================================\n";
    std::cout << "           BUS STATUS OVERVIEW           \n";
    std::cout << "=========================================\n";
    std::cout << " Bus ID            : " << busId << "\n";
    std::cout << " Trip Status       : " << (tripActive ? "Active" : "No active trip") << "\n";
    if (tripActive) {
        std::cout << " Current Stop      : " << getCurrentStop() 
                  << " (Stop " << (currentStopIndex + 1) << " of " << stops.size() << ")\n";
        std::cout << " Next Stop         : " << getNextStop() << "\n";
    } else {
        std::cout << " Current Stop      : N/A\n";
        std::cout << " Next Stop         : N/A\n";
    }
    std::cout << " Seating Capacity  : " << seatingCapacity << "\n";
    std::cout << " Onboard Passengers: " << onboardPassengers << "\n";
    std::cout << " Available Seats   : " << getAvailableSeats() << "\n";
    std::cout << " Standing Count    : " << getStandingPassengers() << "\n";
    if (tripActive && isAtFinalStop()) {
        std::cout << " Note              : Final stop reached\n";
    }
    std::cout << "=========================================\n";
}

void Bus::displayConductorStatus() const {
    displayBusStatus();
}

// Passenger Mode view
void Bus::displayPassengerView() const {
    std::cout << "\n=========================================\n";
    std::cout << "        PASSENGER INFORMATION DISPLAY    \n";
    std::cout << "=========================================\n";
    std::cout << " Bus ID                  : " << busId << "\n";
    if (!tripActive) {
        std::cout << " Trip Status             : No active trip\n";
        std::cout << " Current Stop            : N/A\n";
        std::cout << " Next Stop               : N/A\n";
        std::cout << " Onboard Passenger Count : 0\n";
        std::cout << " Estimated Available Seats: N/A\n";
    } else {
        std::cout << " Trip Status             : Active Trip\n";
        std::cout << " Current Stop            : " << getCurrentStop() << "\n";
        std::cout << " Next Stop               : " << getNextStop() << "\n";
        std::cout << " Onboard Passenger Count : " << onboardPassengers << "\n";
        std::cout << " Estimated Available Seats: " << getAvailableSeats() 
                  << " (out of " << seatingCapacity << " seats)\n";
        if (getStandingPassengers() > 0) {
            std::cout << " Standing Passengers     : " << getStandingPassengers() 
                      << " (Seating full)\n";
        }
    }
    std::cout << "=========================================\n";
}