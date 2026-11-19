#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "Bus.h"

/**
 * @brief Helper function to safely read an integer choice within a given range.
 * Clears input error flags and ignores trailing invalid characters to prevent infinite loops.
 */
int getValidMenuChoice(int minVal, int maxVal) {
    int choice;
    while (true) {
        std::cout << "Enter your choice (" << minVal << "-" << maxVal << "): ";
        if (std::cin >> choice) {
            if (choice >= minVal && choice <= maxVal) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return choice;
            } else {
                std::cout << "[!] Invalid choice! Please select an option between "
                          << minVal << " and " << maxVal << ".\n";
            }
        } else {
            std::cout << "[!] Invalid input! Please enter a valid number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

/**
 * @brief Conductor Mode menu loop.
 * @param bus Reference to the single shared Bus object.
 */
void runConductorMode(Bus& bus) {
    int choice = 0;
    while (choice != 7) {
        std::cout << "\n========================================\n";
        std::cout << "             CONDUCTOR MODE             \n";
        std::cout << "========================================\n";
        std::cout << " 1. Start trip\n";
        std::cout << " 2. Board one passenger\n";
        std::cout << " 3. Deboard one passenger\n";
        std::cout << " 4. Move to the next stop\n";
        std::cout << " 5. View bus status\n";
        std::cout << " 6. End trip\n";
        std::cout << " 7. Return to the main menu\n";
        std::cout << "----------------------------------------\n";

        choice = getValidMenuChoice(1, 7);

        switch (choice) {
            case 1:
                bus.startTrip();
                break;
            case 2:
                bus.boardPassenger();
                break;
            case 3:
                bus.deboardPassenger();
                break;
            case 4:
                bus.advanceToNextStop();
                break;
            case 5:
                bus.displayBusStatus();
                break;
            case 6:
                bus.endTrip();
                break;
            case 7:
                std::cout << "\nReturning to the main menu...\n";
                break;
            default:
                break;
        }
    }
}

/**
 * @brief Passenger Mode menu loop.
 * @param bus Reference to the single shared Bus object.
 */
void runPassengerMode(const Bus& bus) {
    int choice = 0;
    while (choice != 2) {
        bus.displayPassengerView();

        std::cout << "\n----------------------------------------\n";
        std::cout << " 1. Refresh bus status\n";
        std::cout << " 2. Return to the main menu\n";
        std::cout << "----------------------------------------\n";

        choice = getValidMenuChoice(1, 2);

        if (choice == 1) {
            std::cout << "\n[~] Refreshing live passenger display...\n";
        } else if (choice == 2) {
            std::cout << "\nReturning to the main menu...\n";
        }
    }
}

int main() {
    // Demonstration configuration
    const std::string demoBusId = "KA-01-F-1234";
    const int demoCapacity = 4;
    const std::vector<std::string> demoStops = {
        "Demo Stop A",
        "Demo Stop B",
        "Demo Stop C"
    };

    // Single Bus object instantiated in main() and passed by reference to both modes
    Bus janBus(demoBusId, demoCapacity, demoStops);

    int mainChoice = 0;

    std::cout << "\n==================================================\n";
    std::cout << "    WELCOME TO JANBUS - BENGALURU BUS PROTOTYPE   \n";
    std::cout << "         College Class Demonstration Demo         \n";
    std::cout << "==================================================\n";

    while (mainChoice != 3) {
        std::cout << "\n========================================\n";
        std::cout << "               MAIN MENU                \n";
        std::cout << "========================================\n";
        std::cout << " 1. Conductor Mode\n";
        std::cout << " 2. Passenger Mode\n";
        std::cout << " 3. Exit\n";
        std::cout << "----------------------------------------\n";

        mainChoice = getValidMenuChoice(1, 3);

        switch (mainChoice) {
            case 1:
                runConductorMode(janBus);
                break;
            case 2:
                runPassengerMode(janBus);
                break;
            case 3:
                std::cout << "\nThank you for using the JanBus prototype. Goodbye!\n";
                break;
            default:
                break;
        }
    }

    return 0;
}