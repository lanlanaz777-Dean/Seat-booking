#ifndef SEATBOOKING_CUSTOMER_H
#define SEATBOOKING_CUSTOMER_H

#include <string>

struct Customer {
    std::string name;   // 必填，可包含空格
    std::string phone;  // 可选，保留号码开头的 0
};

#endif
