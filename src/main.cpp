#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "BookingSystem.h"
#include "FileManager.h"

// TODO(C) 整合存档操作和最终菜单。
void handleSaveData(const BookingSystem& system);
void handleLoadData(BookingSystem& system);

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
        } else {
            std::cout << "Invalid choice.\n";
        }
    }
    return 0;
}
