#ifndef SEATBOOKING_CINEMAHALL_H
#define SEATBOOKING_CINEMAHALL_H

#include <string>
#include "Seat.h"

class CinemaHall {
private:
    static const int ROWS = 4;
    static const int COLS = 8;
    Seat seats[ROWS][COLS];

    // 订单校验复用放映厅的尺寸和座号解析规则。
    friend class BookingSystem;

    // 只接受 A1 至 D8，成功后写入从 0 开始的下标。
    bool parseSeatId(const std::string& seatId, int& row, int& col) const;

public:
    CinemaHall();

    void displaySeatMap() const;
    bool isValidSeat(const std::string& seatId) const;
    bool isAvailable(const std::string& seatId) const;  // 无效座号返回 false

    // 仅操作一个座位，失败时保持原状态。
    bool reserveSeat(const std::string& seatId);
    bool releaseSeat(const std::string& seatId);

    int getAvailableCount() const;
    int getBookedCount() const;
};

#endif
