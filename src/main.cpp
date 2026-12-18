#include <iostream>
#include <string>
#include "CinemaHall.h"
#include "BookingSystem.h"
#include "FileManager.h"

// TODO(B) 接入 BookingSystem，输入姓名和一组座号，按订单号查询和取消。
void handleBookSeats(BookingSystem& system);
void handleCancelBooking(BookingSystem& system);
void handleSearchBooking(const BookingSystem& system);

// TODO(C) 整合存档操作和最终菜单。
void handleSaveData(const BookingSystem& system);
void handleLoadData(BookingSystem& system);

void displayMenu() {
    std::cout << "\n=== Cinema Seat System ===\n";
    std::cout << "1. View Seat Map\n";
    std::cout << "2. Reserve Seat\n";
    std::cout << "3. Release Seat\n";
    std::cout << "0. Exit\n";
    std::cout << "Enter your choice: ";
}

int main() {
    CinemaHall hall;
    std::string choice;
    std::string seatId;

    while (true) {
        displayMenu();

        if (!std::getline(std::cin, choice) || choice == "0") {
            break;
        }

        if (choice == "1") {
            hall.displaySeatMap();
            continue;
        }

        if (choice != "2" && choice != "3") {
            std::cout << "Invalid choice.\n";
            continue;
        }

        std::cout << "Enter seat ID (A1-D8): ";
        if (!std::getline(std::cin, seatId)) {
            break;
        }

        if (!hall.isValidSeat(seatId)) {
            std::cout << "Invalid seat ID.\n";
            continue;
        }

        if (choice == "2") {
            if (hall.reserveSeat(seatId)) {
                std::cout << "Seat reserved.\n";
            } else {
                std::cout << "Seat already booked.\n";
            }
        } else {
            if (hall.releaseSeat(seatId)) {
                std::cout << "Seat released.\n";
            } else {
                std::cout << "Seat already available.\n";
            }
        }
    }

    return 0;
}
