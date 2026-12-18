#include "Seat.h"

Seat::Seat() {
    seatId = "";
    booked = false;
}

Seat::Seat(const std::string& id) {
    seatId = id;
    booked = false;
}

std::string Seat::getSeatId() const {
    return seatId;
}

bool Seat::isBooked() const {
    return booked;
}

bool Seat::reserve() {
    if (booked) {
        return false;
    }

    booked = true;
    return true;
}

bool Seat::release() {
    if (!booked) {
        return false;
    }

    booked = false;
    return true;
}
