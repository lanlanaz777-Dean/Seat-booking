#include "BookingSystem.h"

#include <cassert>
#include <iomanip>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>

BookingSystem::BookingSystem() = default;

// 先检查整单，不修改座位。全部通过后再统一预订。
void BookingSystem::applyBooking(CinemaHall& hall, const Booking& booking) {
    std::istringstream name(booking.customer.name);
    std::string word;
    if (!(name >> word)) {
        throw std::invalid_argument("Customer name is required.");
    }
    if (booking.customer.name.find_first_of("|\r\n") != std::string::npos ||
        booking.customer.phone.find_first_of("|\r\n") != std::string::npos) {
        throw std::invalid_argument("Name and phone cannot contain | or a line break.");
    }
    if (booking.seatIds.empty()) {
        throw std::invalid_argument("Select at least one seat.");
    }

    bool seen[CinemaHall::ROWS][CinemaHall::COLS] = {};
    for (const std::string& id : booking.seatIds) {
        int row, col;
        if (!hall.parseSeatId(id, row, col)) {
            throw std::invalid_argument("Invalid seat: " + id + ". Use A1-D8.");
        }
        assert(row >= 0 && row < CinemaHall::ROWS && col >= 0 && col < CinemaHall::COLS);
        if (seen[row][col]) {
            throw std::invalid_argument("Duplicate seat: " + id + ".");
        }
        if (booking.active && hall.seats[row][col].isBooked()) {
            throw std::invalid_argument("Seat " + id + " is already booked.");
        }
        seen[row][col] = true;
    }

    // 已取消的订单只保留历史记录。
    if (booking.active) {
        for (const std::string& id : booking.seatIds) {
            hall.reserveSeat(id);
        }
    }
}

void BookingSystem::viewSeatMap() const {
    hall.displaySeatMap();
    std::cout << "Active bookings: " << getActiveBookingCount() << '\n';
}

std::string BookingSystem::generateBookingId(unsigned int number) const {
    std::ostringstream id;
    id << 'B' << std::setfill('0') << std::setw(3) << number;
    return id.str();
}

bool BookingSystem::bookSeats(const Customer& customer,
                              const std::vector<std::string>& seatIds,
                              std::string& bookingId) {
    Booking booking{generateBookingId(nextBookingId), customer, seatIds, true};
    try {
        if (nextBookingId == 0) {
            throw std::invalid_argument("No booking IDs left.");
        }
        applyBooking(hall, booking);
    } catch (const std::invalid_argument& e) {
        std::cout << "Booking failed. " << e.what() << '\n';
        return false;
    }

    bookings.push_back(booking);
    bookingId = booking.bookingId;
    ++nextBookingId;
    return true;
}

bool BookingSystem::cancelBooking(const std::string& bookingId) {
    for (Booking& booking : bookings) {
        if (booking.bookingId == bookingId && booking.active) {
            for (const std::string& id : booking.seatIds) {
                hall.releaseSeat(id);
            }
            booking.active = false;
            return true;
        }
    }
    return false;
}

bool BookingSystem::searchBooking(const std::string& bookingId, Booking& result) const {
    for (const Booking& booking : bookings) {
        if (booking.bookingId == bookingId) {
            result = booking;
            return true;
        }
    }
    return false;
}

int BookingSystem::getActiveBookingCount() const {
    int count = 0;
    for (const Booking& booking : bookings) {
        if (booking.active) {
            ++count;
        }
    }
    return count;
}

std::vector<Booking> BookingSystem::getAllBookings() const {
    return bookings;
}

bool BookingSystem::restoreBookings(const std::vector<Booking>& records) {
    // 先在临时放映厅重建占座，任一记录有误时保留原系统。
    CinemaHall restored;
    std::set<unsigned int> numbers;
    unsigned int largest = 0;
    for (const Booking& booking : records) {
        // 检查编号格式，再检查是否重复。
        std::istringstream input(booking.bookingId);
        char prefix;
        unsigned int number;
        if (!(input >> prefix >> number) || number == 0) {
            return false;
        }
        if (booking.bookingId != generateBookingId(number) || numbers.count(number)) {
            return false;
        }
        numbers.insert(number);

        try {
            applyBooking(restored, booking);
        } catch (const std::invalid_argument&) {
            return false;
        }
        if (number > largest) {
            largest = number;
        }
    }
    bookings = records;
    hall = restored;
    nextBookingId = largest + 1;
    return true;
}
