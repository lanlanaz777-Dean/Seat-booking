#include "BookingSystem.h"
#include "FileManager.h"

void displayMenu();
void handleBookSeat(BookingSystem& system);
void handleCancelBooking(BookingSystem& system);
void handleSearchBooking(const BookingSystem& system);
void handleSaveData(const BookingSystem& system);
void handleLoadData(BookingSystem& system);

int main() {
    // TODO(C / 全组) 类实现完成后创建 BookingSystem，接入菜单循环和输入检查。
    // 1 View Seat Map   2 Book Seat       3 Cancel Booking
    // 4 Search Booking  5 Save Data       6 Load Data       0 Exit
    return 0;
}
