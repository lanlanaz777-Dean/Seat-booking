#ifndef SEATBOOKING_SEAT_H
#define SEATBOOKING_SEAT_H

#include <string>

class Seat {
private:
    std::string seatId;
    bool booked = false;

public:
    Seat();
    explicit Seat(const std::string& id);

    std::string getSeatId() const;
    bool isBooked() const;

    // 重复预订或释放空座时返回 false，座位状态不变。
    bool reserve();
    bool release();
};

#endif
