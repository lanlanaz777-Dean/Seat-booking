# Cinema Seat Booking System

单厅、单场次的 C++11 影院订座课设。座位共 4 排，每排 8 个，编号为 A1 至 D8。顾客可在一笔订单中选择多个座位，用同一个 Booking ID 查询或取消整单。

**当前为 B 阶段。** 菜单 1 查看座位及订单统计，2 预订，3 取消，4 查询，0 退出。预订时依次输入姓名、电话（可直接回车）和空格分隔的座号（如 `A1 B3 D8`）。查询或取消使用订单号（如 `B001`）。订单仅在本次运行期间保留，菜单 5、6 留给 C 阶段。

## 三个开发阶段

| 阶段 | 先看这些接口 | 实现位置 | 交接前演示 |
| --- | --- | --- | --- |
| A · 座位 | [Seat](include/Seat.h)、[CinemaHall](include/CinemaHall.h) | [Seat.cpp](src/Seat.cpp)、[CinemaHall.cpp](src/CinemaHall.cpp) | 查看座位图，预订和释放 D8，检查余座数 |
| B · 订单 | [Customer](include/Customer.h)、[Booking](include/Booking.h)、[BookingSystem](include/BookingSystem.h) | [BookingSystem.cpp](src/BookingSystem.cpp) | 一次预订 A1、B3、D8，按订单号查询和取消，核对订单数与座位数 |
| C · 存档与交付 | [FileManager](include/FileManager.h) | [FileManager.cpp](src/FileManager.cpp)、[main.cpp](src/main.cpp) | 保存后重启并载入，核对订单、座位和下一个编号，完成测试和打包 |

三人依次接手 [main.cpp](src/main.cpp)。A 可直接用 `CinemaHall` 演示座位操作。B 接入 `BookingSystem` 后，所有修改座位的菜单操作都经过订单系统，以免漏记订单。C 接入读写和输入检查。各阶段只调用已经实现的函数，避免链接时找不到定义。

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
2. Book Seat(s)
3. Cancel Booking
4. Search Booking
5. Save Data
6. Load Data
0. Exit
```

## 协作约定

- [类职责和数据约定](docs/class_design.md) 说明订单编号、整单预订和 TXT 存档格式。请只用虚构顾客信息。
- [测试用例](tests/test_cases.md) 已列出七个建议场景。程序实现后，补充具体输入并填写 [实际测试结果](tests/test_results.md)。
- 每位成员在 [协助记录](docs/AI_usage.md) 中记录实际采用的建议、自己完成的内容和验证过程。
