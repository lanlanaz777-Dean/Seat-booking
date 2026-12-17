#ifndef SEATBOOKING_BOOKING_H
#define SEATBOOKING_BOOKING_H

#include <string>
#include <vector>
#include "Customer.h"

// 查询前可用 Booking result{}; 初始化输出对象，创建订单时显式填写状态。
struct Booking {
    std::string bookingId;  // 同一笔订单中的座位共用一个编号，如 B001
    Customer customer;
    std::vector<std::string> seatIds;
    bool active;  // true 为有效，false 为已取消。取消后仍保留原座号。
};

#endif
