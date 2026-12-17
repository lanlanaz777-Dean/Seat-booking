#ifndef SEATBOOKING_SEAT_H
#define SEATBOOKING_SEAT_H

#include "Booking.h"

class Seat {
private:
    Booking currentBooking;

public:
    Seat();

    bool isBooked() const;

    // 空订单、重复预订或取消空座时返回 false，原订单保持不变。
    bool reserve(const Booking& booking);
    bool cancel();

    // 返回当前订单的只读引用，空座的订单没有座位号。
    const Booking& getBooking() const;
};

#endif
