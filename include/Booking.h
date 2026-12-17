#ifndef SEATBOOKING_BOOKING_H
#define SEATBOOKING_BOOKING_H

#include <string>
#include "Customer.h"

struct Booking {
    std::string seatId;  // 座位上的空订单用空字符串表示，有效编号为 A1 至 D8
    Customer customer;
};

#endif
