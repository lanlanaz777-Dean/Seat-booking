#ifndef SEATBOOKING_FILEMANAGER_H
#define SEATBOOKING_FILEMANAGER_H

#include <string>
#include "BookingSystem.h"

class FileManager {
public:
    // 保存所有订单，每行 bookingId|name|phone|seatIds|status，座号用逗号分隔。
    static bool saveData(const BookingSystem& system, const std::string& filename);

    // 解析全部记录后调用 restoreBookings()。读取或校验失败时保留原系统。
    static bool loadData(BookingSystem& system, const std::string& filename);
};

#endif
