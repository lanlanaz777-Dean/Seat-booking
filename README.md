# Cinema Seat Booking System

单厅、单场次的 C++11 影院订座课设。座位共 4 排，每排 8 个，编号为 A1 至 D8。

**当前是可编译的项目骨架。** 头文件已定义接口，源文件中的 TODO 标出了分工。程序启动后直接退出，菜单与业务逻辑由三位成员实现。

## 从哪里开始

| 成员 | 先看这些接口 | 实现位置 | 负责内容 |
| --- | --- | --- | --- |
| A | [Seat](include/Seat.h)、[CinemaHall](include/CinemaHall.h) | [Seat.cpp](src/Seat.cpp)、[CinemaHall.cpp](src/CinemaHall.cpp) | 座位状态、座号校验、座位图、预订与释放 |
| B | [Customer](include/Customer.h)、[Booking](include/Booking.h)、[BookingSystem](include/BookingSystem.h) | [BookingSystem.cpp](src/BookingSystem.cpp) | 顾客校验、购票、取消与查询 |
| C | [FileManager](include/FileManager.h) | [FileManager.cpp](src/FileManager.cpp)、[main.cpp](src/main.cpp) | 文件读写、菜单整合、边界测试与打包 |

先按头文件里的签名在各自的 `.cpp` 里定义函数。三人共同确认接口修改后再合并。接入主菜单前，先补齐要调用的构造函数和成员函数，否则链接时会找不到定义。

## 编译和运行

在已配置 g++ 的 Windows PowerShell 中进入项目根目录，按需选择命令。

| 命令 | 用途 |
| --- | --- |
| `.\build.bat` | 编译并生成 SeatBooking.exe |
| `.\run.bat` | 重新编译，成功后启动程序 |

也可以手动编译和运行。

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/Seat.cpp src/CinemaHall.cpp src/BookingSystem.cpp src/FileManager.cpp -o SeatBooking.exe
.\SeatBooking.exe
```

## 计划实现的菜单

```text
1. View Seat Map
2. Book Seat
3. Cancel Booking
4. Search Booking
5. Save Data
6. Load Data
0. Exit
```

## 协作约定

- [类职责和数据约定](docs/class_design.md) 说明座位状态、订单查询与存档格式。请只用虚构顾客信息。
- 在 [测试用例](tests/test_cases.md) 中先写预期结果，程序实现后再填写 [实际测试结果](tests/test_results.md)。
- 每位成员在 [协助记录](docs/AI_usage.md) 中记录实际采用的建议、自己完成的内容和验证过程。
