#ifndef SEATBOOKING_FILEMANAGER_H
#define SEATBOOKING_FILEMANAGER_H

#include <string>
#include "BookingSystem.h"

class FileManager {
public:
    // 每行一份有效订单，格式为 seatId|name|phone，无表头。
    static bool saveData(const BookingSystem& system, const std::string& filename);

    // 成功后替换全部订单。文件打不开、格式错误或座号重复时保留原系统。
    static bool loadData(BookingSystem& system, const std::string& filename);
};

#endif
