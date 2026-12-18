#include "CinemaHall.h"
#include <iostream>

CinemaHall::CinemaHall() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            std::string id;
            id += char('A' + i);
            id += char('1' + j);
            seats[i][j] = Seat(id);
        }
    }
}

bool CinemaHall::parseSeatId(const std::string& seatId, int& row, int& col) const {
    if (seatId.size() != 2) {
        return false;
    }

    int r = seatId[0] - 'A';
    int c = seatId[1] - '1';

    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
        return false;
    }

    row = r;
    col = c;
    return true;
}

bool CinemaHall::isValidSeat(const std::string& seatId) const {
    int row, col;
    return parseSeatId(seatId, row, col);
}

bool CinemaHall::isAvailable(const std::string& seatId) const {
    int row, col;

    if (!parseSeatId(seatId, row, col)) {
        return false;
    }

    return !seats[row][col].isBooked();
}

bool CinemaHall::reserveSeat(const std::string& seatId) {
    int row, col;

    if (!parseSeatId(seatId, row, col)) {
        return false;
    }

    return seats[row][col].reserve();
}

bool CinemaHall::releaseSeat(const std::string& seatId) {
    int row, col;

    if (!parseSeatId(seatId, row, col)) {
        return false;
    }

    return seats[row][col].release();
}

int CinemaHall::getAvailableCount() const {
    int count = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (!seats[i][j].isBooked()) {
                count++;
            }
        }
    }

    return count;
}

int CinemaHall::getBookedCount() const {
    return ROWS * COLS - getAvailableCount();
}

void CinemaHall::displaySeatMap() const {
    std::cout << "\n              SCREEN\n";
    std::cout << "      ----------------------\n\n";
    std::cout << "      ";

    for (int j = 0; j < COLS; j++) {
        std::cout << j + 1 << "  ";
    }

    std::cout << "\n\n";

    for (int i = 0; i < ROWS; i++) {
        char rowLabel = char('A' + i);
        std::cout << "  " << rowLabel << "   ";

        for (int j = 0; j < COLS; j++) {
            if (seats[i][j].isBooked()) {
                std::cout << "X  ";
            } else {
                std::cout << "O  ";
            }
        }

        std::cout << '\n';
    }

    std::cout << "\nO = Available    X = Booked\n";
    std::cout << "Available: " << getAvailableCount() << '\n';
    std::cout << "Booked: " << getBookedCount() << '\n';
}
