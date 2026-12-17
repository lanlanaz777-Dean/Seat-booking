#include "FileManager.h"

// TODO(C) 把全部订单写入 TXT，状态使用 ACTIVE 或 CANCELLED。
// TODO(C) 读取并检查完整文件，再将记录交给 BookingSystem::restoreBookings()。
// 载入已有记录时要保留原订单号，不调用生成新编号的 bookSeats()。
