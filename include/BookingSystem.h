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
    std::vector<Booking> bookings;  // 包括已取消的订单
    int nextBookingId = 1;

    std::string generateBookingId();

public:
    BookingSystem();

    void viewSeatMap() const;

    // 成功时写回新订单号。任一座位无效、重复或已占用时整单失败，
    // 不改变座位、订单、下一个编号和输出参数。
    bool bookSeats(const Customer& customer,
                   const std::vector<std::string>& seatIds,
                   std::string& bookingId);

    // 仅可取消有效订单，释放该单全部座位并保留记录。
    bool cancelBooking(const std::string& bookingId);

    // 可查询已取消的订单。未找到时不改写 result。
    bool searchBooking(const std::string& bookingId, Booking& result) const;
    int getActiveBookingCount() const;
    std::vector<Booking> getAllBookings() const;

    // 保留原订单号，只用有效订单恢复占座。恢复失败时系统不变。
    bool restoreBookings(const std::vector<Booking>& records);
};

#endif
