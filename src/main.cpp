#include "BookingSystem.h"
#include "FileManager.h"

void displayMenu();
void handleBookSeats(BookingSystem& system);
void handleCancelBooking(BookingSystem& system);
void handleSearchBooking(const BookingSystem& system);
void handleSaveData(const BookingSystem& system);
void handleLoadData(BookingSystem& system);

int main() {
    // TODO(A) 第一阶段用 CinemaHall 验证座位图、单座预订与释放。
    // TODO(B) 接入 BookingSystem，输入姓名和一组座号，显示新订单号。
    //         查询和取消均输入订单号，座位图可同时显示有效订单数。
    // TODO(C) 整合菜单、输入检查和存档操作。
    // 1 View Seat Map   2 Book Seat(s)   3 Cancel Booking
    // 4 Search Booking  5 Save Data      6 Load Data       0 Exit
    return 0;
}
