#ifndef SEATBOOKING_CINEMAHALL_H
#define SEATBOOKING_CINEMAHALL_H

#include <string>
#include <vector>
#include "Seat.h"

class CinemaHall {
private:
    static const int ROWS = 4;
    static const int COLS = 8;
    Seat seats[ROWS][COLS];

    // 只接受 A1 至 D8，成功后写入从 0 开始的下标。
    bool parseSeatId(const std::string& seatId, int& row, int& col) const;

public:
    CinemaHall();

    void displaySeatMap() const;
    bool isValidSeat(const std::string& seatId) const;
    bool isAvailable(const std::string& seatId) const;  // 无效座号返回 false
    int getAvailableCount() const;

    // 由 booking.seatId 定位座位。操作失败时保留原状态。
    bool reserveSeat(const Booking& booking);
    bool cancelSeat(const std::string& seatId);

    // 仅在找到有效订单时写入 result。
    bool findBooking(const std::string& seatId, Booking& result) const;
    std::vector<Booking> getAllBookings() const;  // 按行、列顺序返回有效订单
};

#endif
