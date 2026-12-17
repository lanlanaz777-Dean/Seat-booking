#ifndef SEATBOOKING_BOOKINGSYSTEM_H
#define SEATBOOKING_BOOKINGSYSTEM_H

#include <string>
#include <vector>
#include "Booking.h"
#include "CinemaHall.h"
#include "Customer.h"

class BookingSystem {
private:
    CinemaHall hall;

    // 姓名和电话不能为空，字段中不能有文件分隔符 | 或换行符。
    bool isValidCustomer(const Customer& customer) const;

public:
    BookingSystem();

    void viewSeatMap() const;

    // 交互订座和文件载入共用同一套校验。操作失败时保持原状态。
    bool bookSeat(const Booking& booking);
    bool cancelBooking(const std::string& seatId);

    // 按座号查找，失败时不改写 result。
    bool searchBooking(const std::string& seatId, Booking& result) const;
    std::vector<Booking> getAllBookings() const;
};

#endif
