#ifndef SEATBOOKING_CUSTOMER_H
#define SEATBOOKING_CUSTOMER_H

#include <string>

struct Customer {
    std::string name;
    std::string phone;  // 保留号码开头的 0
};

#endif
