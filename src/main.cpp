#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "BookingSystem.h"
#include "FileManager.h"

namespace {
const char* const DATA_FILE = "data/bookings.txt";
}

void handleSaveData(const BookingSystem& system) {
    if (FileManager::saveData(system, DATA_FILE)) {
        std::cout << "Data saved to " << DATA_FILE << ".\n";
    } else {
        std::cout << "Failed to save data to " << DATA_FILE << ".\n";
    }
}

void handleLoadData(BookingSystem& system) {
    if (FileManager::loadData(system, DATA_FILE)) {
        std::cout << "Data loaded from " << DATA_FILE << ".\n";
    } else {
        std::cout << "Failed to load data. Current data unchanged.\n";
    }
}

void handleBookSeats(BookingSystem& system) {
    Customer customer;
    std::string line;
    std::cout << "Customer name: ";
    if (!std::getline(std::cin, customer.name)) return;
    std::cout << "Phone (optional): ";
    if (!std::getline(std::cin, customer.phone)) return;
    std::cout << "Seats (A1-D8, separated by spaces, e.g. A1 B3 D8): ";
    if (!std::getline(std::cin, line)) return;

    std::istringstream input(line);
    std::vector<std::string> seatIds;
    std::string seatId;
    while (input >> seatId) {
        seatIds.push_back(seatId);
    }

    std::string bookingId;
    if (system.bookSeats(customer, seatIds, bookingId)) {
        std::cout << "Booking successful. Booking ID: " << bookingId << '\n';
    }
}

void handleCancelBooking(BookingSystem& system) {
    std::string id;
    std::cout << "Booking ID to cancel: ";
    if (!std::getline(std::cin, id)) return;

    if (system.cancelBooking(id)) {
        std::cout << "Booking cancelled. All seats released.\n";
    } else {
        std::cout << "Booking not found or already cancelled.\n";
    }
}

void handleSearchBooking(const BookingSystem& system) {
    std::string id;
    std::cout << "Booking ID to find: ";
    if (!std::getline(std::cin, id)) return;

    Booking result{};
    if (!system.searchBooking(id, result)) {
        std::cout << "Booking not found.\n";
        return;
    }

    std::cout << "Booking ID: " << result.bookingId << '\n'
              << "Customer: " << result.customer.name << '\n'
              << "Phone: " << (result.customer.phone.empty() ? "-" : result.customer.phone)
              << "\nSeats:";
    for (const std::string& seat : result.seatIds) {
        std::cout << ' ' << seat;
    }
    std::cout << "\nStatus: " << (result.active ? "ACTIVE" : "CANCELLED") << '\n';
}

void displayMenu() {
    std::cout << "\n=== Cinema Seat System ===\n";
    std::cout << "1. View Seat Map\n";
    std::cout << "2. Book Seat(s)\n";
    std::cout << "3. Cancel Booking\n";
    std::cout << "4. Search Booking\n";
    std::cout << "5. Save Data\n";
    std::cout << "6. Load Data\n";
    std::cout << "0. Exit\n";
    std::cout << "Enter your choice: ";
}

int main() {
    BookingSystem system;
    std::string choice;

    while (std::cin) {
        displayMenu();
        if (!std::getline(std::cin, choice) || choice == "0") {
            break;
        }

        if (choice == "1") {
            system.viewSeatMap();
        } else if (choice == "2") {
            handleBookSeats(system);
        } else if (choice == "3") {
            handleCancelBooking(system);
        } else if (choice == "4") {
            handleSearchBooking(system);
        } else if (choice == "5") {
            handleSaveData(system);
        } else if (choice == "6") {
            handleLoadData(system);
        } else {
            std::cout << "Invalid choice.\n";
        }
    }
    return 0;
}
