# Cinema Seat Booking System

单厅、单场次的 C++11 影院订座课设。座位共 4 排，每排 8 个，编号为 A1 至 D8。顾客可在一笔订单中选择多个座位，用同一个 Booking ID 查询或取消整单；预订记录可以保存到本地 TXT 文件，并在重启后重新载入。

**当前已完成 C 阶段（功能完整）。** 菜单包含查看座位图、预订座位、取消订单、查询订单、保存数据和载入数据。预订时依次输入姓名、电话（可直接回车跳过）和空格分隔的座号（如 `A1 B3 D8`）；查询或取消使用订单号（如 `B001`）。程序不会自动保存，退出前请选菜单 5；未保存的运行中数据会在退出后丢失。

## 团队成员

本项目是 **Group 7**（第 7 组）的 C++11 期末项目，由三位成员协作完成：

| 成员 | 角色 | 负责模块与主要贡献 |
| --- | --- | --- |
| 舒怡轩 | 成员 A · 座位与放映厅 | 实现 `Seat` 和 `CinemaHall`：座位状态、座号校验、座位图显示，以及单座预订与释放，为后续订单系统提供基础。 |
| 温知棉 | 成员 B · 订单业务 | 实现 `Customer`、`Booking` 和 `BookingSystem`：多座预订、订单号生成、占座冲突检测、订单查询与取消。 |
| 丁胡斌 | 成员 C · 存档与交付 | 实现 `FileManager` 和菜单 5–6，接入文件保存与载入，完成整体整合、最终测试与交付文档。 |

后文中的“成员 A / 成员 B / 成员 C”分别指舒怡轩、温知棉、丁胡斌。项目演示幻灯片见 [项目演示幻灯片](Cinema+Seat+Booking+System.pptx)。

## 三个开发阶段

| 阶段 | 状态 | 接口与实现 | 阶段演示 |
| --- | --- | --- | --- |
| [A · 座位](#a-阶段座位管理) | 已完成 | [Seat](include/Seat.h)、[CinemaHall](include/CinemaHall.h) / [Seat.cpp](src/Seat.cpp)、[CinemaHall.cpp](src/CinemaHall.cpp) | [演示 D8 的预订、冲突和释放](#座位演示)，核对座位图与余座数 |
| B · 订单 | 已完成 | [Customer](include/Customer.h)、[Booking](include/Booking.h)、[BookingSystem](include/BookingSystem.h) / [BookingSystem.cpp](src/BookingSystem.cpp) | 一次预订 A1、B3、D8，按订单号查询和取消，核对订单数与座位数 |
| C · 存档与交付 | 已完成 | [FileManager](include/FileManager.h) / [FileManager.cpp](src/FileManager.cpp)、[main.cpp](src/main.cpp) | 保存后重启并载入，核对订单、座位和下一个编号，完成测试与交付文档 |

三个阶段按 A → B → C 顺序完成。A 提供座位模块；B 建立订单业务并接入菜单 1–4；C 接入 FileManager 和菜单 5、6。最终所有修改座位的菜单操作都经过订单系统，以免漏记订单。

## 菜单

```text
========== Cinema Seat System ==========
1. View Seat Map
2. Book Seat(s)
3. Cancel Booking
4. Search Booking
5. Save Data
6. Load Data
0. Exit
```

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

## 存档

默认存档为 `data/bookings.txt`。每行保存一笔订单，依次为订单号、姓名、电话、逗号分隔的座号、状态；文件无表头。姓名和电话不能包含 `|` 或换行，空电话保留两个分隔符之间的空字段。

```text
B001|Alice Chen||A1,D8|CANCELLED
B002|Bob Li|00000000002|A1,B3|ACTIVE
```

保存时会写入全部订单，包括已取消订单。载入时先解析并校验整个文件，再一次性替换当前订单、座位状态和下一个编号；读取或校验失败时保留当前状态。空文件会恢复为初始的 32 个空闲座位，下一个订单号取全部记录中最大的数字部分加一。更详细的规则见 [类职责和数据约定](docs/class_design.md)。

## 代码逻辑结构与伪代码

本节说明程序从启动到退出的调用关系，以及各个操作在类之间怎样流转。更细的类职责和存档数据规则见 [类职责和数据约定](docs/class_design.md)。

### 1. 文件与依赖结构

| 文件 | 职责 |
| --- | --- |
| `src/main.cpp` | 程序入口、菜单循环和输入读取。选项 1 直接调用 `viewSeatMap()`，选项 2 至 6 分别调用五个处理函数。 |
| `include/Seat.h`、`src/Seat.cpp` | 单个座位的编号与空闲/已订状态；`reserve()`、`release()` |
| `include/CinemaHall.h`、`src/CinemaHall.cpp` | 持有 4×8 个座位；座号解析、座位图显示、按座号预订/释放、余座统计 |
| `include/Customer.h`、`include/Booking.h` | 顾客信息（姓名、电话）和订单记录（订单号、座位列表、状态） |
| `include/BookingSystem.h`、`src/BookingSystem.cpp` | 订单业务：预订、取消、查询、统计、恢复订单；持有 `CinemaHall` 和订单列表 |
| `include/FileManager.h`、`src/FileManager.cpp` | 把全部订单写入 TXT，或从 TXT 解析并恢复；不持有业务对象 |
| `build.bat`、`run.bat` | 用 C++11 编译并运行整个项目 |

依赖方向是单向的：`main.cpp` 依赖 `BookingSystem` 和 `FileManager`；`FileManager` 依赖 `BookingSystem` 的公共接口；`BookingSystem` 不依赖 `FileManager`。所有实现文件通过 `-Iinclude` 找到头文件，`build.bat` 把 5 个 `.cpp` 一起编译链接。

```text
main.cpp
├── BookingSystem.h
│   ├── Booking.h ── Customer.h
│   └── CinemaHall.h ── Seat.h
└── FileManager.h ── BookingSystem.h
```

**对象所有权：**

```text
main()
└── BookingSystem system              （栈对象；main 结束时自动析构）
    ├── CinemaHall hall               （按值成员）
    │   └── Seat seats[4][8]          （32 个座位）
    ├── std::vector<Booking> bookings （包括已取消订单）
    │   └── Booking
    │       └── Customer              （姓名、电话）
    └── unsigned int nextBookingId    （下一个订单序号）

FileManager                           （静态方法，无成员状态）
```

所有业务对象都按值组合，不使用裸 `new/delete`。`FileManager` 只通过引用读写 `BookingSystem`，不拥有座位或订单对象。

### 2. 启动和总体运行流程

`main()` 先构造一个 `BookingSystem`：32 个座位全部空闲，订单列表为空，`nextBookingId` 从 1 开始（即下一笔为 `B001`）。程序**不会自动读取存档**；只有用户选择菜单 6 时才会读取 `data/bookings.txt`。退出时如果已经选择菜单 5 保存，文件中的数据才会保留到下次运行。

```text
启动
 └─ BookingSystem system（32 空座，0 订单，nextBookingId = 1）
      └─ 循环：显示菜单 → 读取选项 → 调用对应处理函数
           ├─ 1 View Seat Map     → 只读显示座位和有效订单数
           ├─ 2 Book Seat(s)      → 校验 → 生成订单 → 占用座位
           ├─ 3 Cancel Booking    → 释放该订单所有座位，保留取消记录
           ├─ 4 Search Booking    → 查询 ACTIVE 或 CANCELLED 订单
           ├─ 5 Save Data         → 把全部订单写入 TXT
           ├─ 6 Load Data         → 解析 TXT，校验后整体替换内存状态
           └─ 0 Exit / 输入结束   → 退出
```

### 3. 各操作的调用链

| 菜单 | 处理函数 | 业务层与数据层调用 | 结果 |
| --- | --- | --- | --- |
| 1 | `main` → `BookingSystem::viewSeatMap` | `CinemaHall::displaySeatMap`；`BookingSystem::getActiveBookingCount` | 显示 `O/X` 座位图、余座/已订数量和有效订单数，不修改状态 |
| 2 | `handleBookSeats` → `BookingSystem::bookSeats` | `applyBooking` → `CinemaHall::reserveSeat` → `Seat::reserve` | 成功后生成订单号并占座；任一座位无效、重复或已占用时整单失败 |
| 3 | `handleCancelBooking` → `BookingSystem::cancelBooking` | `CinemaHall::releaseSeat` → `Seat::release` | 释放该订单的全部座位，订单 `active` 改为 `false` |
| 4 | `handleSearchBooking` → `BookingSystem::searchBooking` | 遍历订单列表 | 返回顾客、座位列表和 `ACTIVE`/`CANCELLED` 状态 |
| 5 | `handleSaveData` → `FileManager::saveData` | `BookingSystem::getAllBookings` → 文件流写入 | 写入全部订单（包括已取消订单） |
| 6 | `handleLoadData` → `FileManager::loadData` | 解析 TXT → `BookingSystem::restoreBookings` | 先完整解析校验，再一次性替换订单、座位和下一个编号 |

### 4. 核心伪代码

以下伪代码省略了部分重复的输出文字和输入失败分支，但保留了决定状态是否改变的关键步骤。

**主循环：**

```text
procedure main:
    system ← BookingSystem()           // 32 个空座；bookings 为空；nextBookingId = 1
    repeat
        print menu
        if not read choice: break
        if choice == 0: break
        else if choice == 1: system.viewSeatMap()
        else if choice == 2:
            read customer.name, customer.phone, seat line
            seatIds ← split seat line by whitespace
            if system.bookSeats(customer, seatIds, out bookingId):
                print "Booking successful. Booking ID: " + bookingId
        else if choice == 3: system.cancelBooking(read bookingId)
        else if choice == 4: system.searchBooking(read bookingId, out result)
        else if choice == 5: FileManager.saveData(system, "data/bookings.txt")
        else if choice == 6: FileManager.loadData(system, "data/bookings.txt")
        else: print "Invalid choice."
    until exit
```

#### A 阶段座位管理

**单个座位** · [Seat.cpp](src/Seat.cpp)

`isBooked()` 回答“现在有人订这个座位吗”，`reserve()` 和 `release()` 的返回值回答“这次操作成功了吗”。例如释放成功时，`release()` 返回 `true`，此时 `isBooked()` 返回 `false`。

```text
constructor Seat():
    seatId ← ""
    booked ← false

constructor Seat(id):
    seatId ← id
    booked ← false

procedure Seat.getSeatId():
    return seatId

procedure Seat.isBooked():
    return booked

procedure Seat.reserve():
    if booked: return false
    booked ← true
    return true

procedure Seat.release():
    if not booked: return false
    booked ← false
    return true
```

**初始化和座号转换** · [CinemaHall.cpp](src/CinemaHall.cpp)

放映厅持有 `seats[4][8]`。数组元素先调用默认构造函数，再由双重循环分配编号。生成座号与解析座号互为逆操作，例如 `[3][7]` 生成 `D8`，解析时用 `'D' - 'A'` 得到 3，用 `'8' - '1'` 得到 7。

```text
constructor CinemaHall():
    for row from 0 to ROWS - 1:
        for col from 0 to COLS - 1:
            id ← concatenate(char('A' + row), char('1' + col))
            seats[row][col] ← Seat(id)

procedure CinemaHall.parseSeatId(id, out row, out col):
    if length(id) != 2: return false
    r ← id[0] - 'A'
    c ← id[1] - '1'
    if r < 0 or r >= ROWS or c < 0 or c >= COLS: return false
    row ← r
    col ← c
    return true
```

**检查、预订和释放单座**

先验证座号，再访问数组。`D8` 被占用时仍是合法座号，`isValidSeat("D8")` 返回 `true`，`isAvailable("D8")` 返回 `false`。输入 `D9` 时两个函数都返回 `false`。

```text
procedure CinemaHall.isValidSeat(id):
    return parseSeatId(id, out row, out col)

procedure CinemaHall.isAvailable(id):
    if not parseSeatId(id, out row, out col): return false
    return not seats[row][col].isBooked()

procedure CinemaHall.reserveSeat(id):
    if not parseSeatId(id, out row, out col): return false
    return seats[row][col].reserve()

procedure CinemaHall.releaseSeat(id):
    if not parseSeatId(id, out row, out col): return false
    return seats[row][col].release()
```

**座位图和统计**

座位图和计数都读取同一组座位对象。每次显示时，空闲数与已订数之和为 32。一笔订单可以占用多个座位，有效订单数由 `BookingSystem` 另行统计。

```text
procedure CinemaHall.getAvailableCount():
    count ← 0
    for each seat in seats:
        if not seat.isBooked(): count ← count + 1
    return count

procedure CinemaHall.getBookedCount():
    return ROWS × COLS - getAvailableCount()

procedure CinemaHall.displaySeatMap():
    print "SCREEN" and column numbers 1 to COLS
    for row from 0 to ROWS - 1:
        print char('A' + row)
        for col from 0 to COLS - 1:
            if seats[row][col].isBooked(): print "X"
            else: print "O"
        start a new line
    print the legend, getAvailableCount() and getBookedCount()
```

<details>
<summary>A 阶段的单座菜单与最终版的区别</summary>

[第一阶段的 main.cpp](https://github.com/lanlanaz777-Dean/Seat-booking/blob/4861eda3854ab8a7b48a7fafcee3a26229f8f7fb/src/main.cpp) 在循环外创建一个放映厅，使连续操作共享同一份座位状态。选项 3 直接按座号释放。最终版的选项 3 接收订单号，由订单系统逐座释放并更新订单状态。

```text
procedure displayMenu():
    print "1 View Seat Map", "2 Reserve Seat", "3 Release Seat", "0 Exit"

procedure main (stage A):
    hall ← CinemaHall()
    loop:
        displayMenu()
        if not readLine(choice) or choice == "0": break
        if choice == "1":
            hall.displaySeatMap()
            continue
        if choice not in {"2", "3"}: report invalid choice and continue
        if not readLine(seatId): break
        if not hall.isValidSeat(seatId): report invalid seat and continue
        if choice == "2": report the result of hall.reserveSeat(seatId)
        else: report the result of hall.releaseSeat(seatId)
```

</details>

#### 座位演示

启动最终版，不载入存档。两次预订分别用虚构姓名 `Alice` 和 `Bob`，电话留空。每步操作后选 `1` 看座位图。

| 操作 | A1 | D8 | 空闲 / 已订 | 有效订单 |
| --- | --- | --- | --- | --- |
| 启动后查看座位图 | O | O | 32 / 0 | 0 |
| 选 2，预订 `D8`，获得 `B001` | O | X | 31 / 1 | 1 |
| 选 2，输入 `A1 D8`，整单被拒绝 | O | X | 31 / 1 | 1 |
| 选 3，输入 `B001` 取消订单 | O | O | 32 / 0 | 0 |

第三步中，`BookingSystem::applyBooking` 先检查整组座号。它发现 D8 已被占用，尚未对 A1 调用 `reserveSeat()`，所以 A1 仍然空闲。最后可选 `4` 查询 `B001`，确认状态为 `CANCELLED`。[座位模块说明](docs/class_design.md) 解释了两个类如何分工及友元声明的作用。

#### 订单与存档

**预订前校验整单**

```text
procedure BookingSystem.bookSeats(customer, requestedSeats, out bookingId):
    if nextBookingId == 0:
        print "Booking failed. No booking IDs left."
        return false

    candidate ← Booking{
        id      = generateBookingId(nextBookingId),   // B001, B002, ...
        customer = customer,
        seatIds = requestedSeats,
        active   = true
    }

    try:
        applyBooking(hall, candidate)
    catch InvalidArgument as error:
        print "Booking failed. " + error.message
        return false          // 不改座位、不加入订单、不递增编号、不写 out 参数

    bookings.push_back(candidate)
    bookingId ← candidate.id
    nextBookingId ← nextBookingId + 1
    return true

procedure applyBooking(targetHall, booking):
    if customer.name has no non-space character: throw "Customer name is required."
    if name or phone contains '|', '\r' or '\n': throw
    if booking.seatIds is empty: throw "Select at least one seat."

    seen ← 4×8 array of false
    for seatId in booking.seatIds:
        if not targetHall.parseSeatId(seatId, out row, out col):
            throw "Invalid seat: ..."
        if seen[row][col]: throw "Duplicate seat: ..."
        if booking.active and targetHall.seats[row][col].isBooked():
            throw "Seat ... is already booked."
        seen[row][col] ← true

    if booking.active:
        for each seatId in booking.seatIds:
            targetHall.reserveSeat(seatId)

    // booking.active == false 时只保留历史记录，不重新占座
```

**取消和查询订单**

```text
procedure BookingSystem.cancelBooking(bookingId):
    for each booking in bookings:
        if booking.id == bookingId and booking.active:
            for each seatId in booking.seatIds:
                hall.releaseSeat(seatId)
            booking.active ← false           // 订单记录保留，后续仍可查询
            return true
    return false                             // 未找到或已经取消

procedure BookingSystem.searchBooking(bookingId, out result):
    for each booking in bookings:            // 包括已取消订单
        if booking.id == bookingId:
            result ← booking
            return true
    return false                             // 不改写 result
```

**保存、载入与整文件校验**

```text
procedure FileManager.saveData(system, filename):
    records ← system.getAllBookings()        // 包含 CANCELLED
    for each booking in records:
        if id empty or name empty or seatIds empty: return false
        if id, name or phone contains '|', '\r' or '\n': return false

    open filename for write and truncate
    if open fails: return false

    for each booking in records:
        write id + "|" + name + "|" + phone + "|"
              + join(booking.seatIds, ",") + "|"
              + (ACTIVE if booking.active else CANCELLED)
    flush and close; return stream state is good

procedure FileManager.loadData(system, filename):
    open filename for read
    if open fails: return false

    records ← empty list
    while read line from file:
        strip trailing '\r'
        fields ← split line into exactly 5 '|' fields
        if field count != 5: return false
        if bookingId empty: return false
        if status is not in {ACTIVE, CANCELLED}: return false

        seatIds ← split fields[3] seat list by ','
        if any seat entry is empty or list is empty: return false

        records.add(Booking{bookingId, name, phone, seatIds,
                            active = (status == "ACTIVE")})
        // 姓名、座号合法性和占座冲突在 restoreBookings 中继续检查
    if file read error: return false

    return system.restoreBookings(records)    // 失败时原系统保持不变

procedure BookingSystem.restoreBookings(records):
    restoredHall ← CinemaHall()                // 临时的 32 空座
    usedNumbers ← empty set
    largestNumber ← 0

    for each booking in records:
        parse booking.id as 'B' + number
        if invalid or number == 0:
            return false
        if booking.id != generateBookingId(number):
            return false
        if number in usedNumbers:
            return false
        usedNumbers.add(number)

        try:
            applyBooking(restoredHall, booking)  // 在临时放映厅重建并检查
        catch InvalidArgument:
            return false

        largestNumber ← max(largestNumber, number)

    bookings ← records
    hall ← restoredHall
    nextBookingId ← largestNumber + 1
    return true
```

### 5. 运行中的关键规则

- 预订先检查整单的姓名、座号是否存在、是否重复以及是否已被占用，全部通过后才占座；失败时座位、订单列表、下一个编号和输出订单号都不改变。
- 取消不会删除订单，而是把它标记为 `CANCELLED` 并释放全部座位；取消后的订单仍能查询，但不能再次取消。
- 载入文件时先完整解析，再由 `restoreBookings` 在临时放映厅中重建；全部记录合法才一次性替换当前状态，否则保留当前内存数据。
- 空文件恢复为 32 个空闲座位和订单号 `B001`；下一个编号取文件中最大订单号加一，已取消订单的编号也参与计算。
- `Seat` 的 `booked` 状态只能通过 `reserve()` / `release()` 修改；`CinemaHall` 负责座号解析和座位数组管理；`BookingSystem` 负责订单与座位状态之间的一致性。

## 测试

[测试用例](tests/test_cases.md) 列出了 T01–T07，覆盖初始化、多座订单、占座冲突、输入校验、取消重订、保存恢复和载入冲突。最终 C 阶段执行了 T01–T07 以及文件读写异常检查，实际结果见 [测试结果](tests/test_results.md)，全部通过。

## 协作约定

- 类职责、订单和存档格式以 [类职责和数据约定](docs/class_design.md) 为准。请只使用虚构顾客信息。
- 每位成员在 [协助记录](docs/AI_usage.md) 中记录实际采用的建议、自己完成的内容和验证过程。

## 个人手写伪代码（按 A / B / C 分工）

这一节给出三个人各自负责部分的精简伪代码，适合作为“个人一页”材料的底稿。上面 [代码逻辑结构与伪代码](#代码逻辑结构与伪代码) 是完整的项目运行说明；本节三段可以分别手写，不必照抄完整 C++ 代码。最终提交请由本人用自己的话手写。若个人页空间有限，可优先保留每人的核心函数，辅助 getter 和简单统计函数用一行概括。

### 成员 A：座位与放映厅

负责 [Seat](src/Seat.cpp) 和 [CinemaHall](src/CinemaHall.cpp)：单个座位的状态、32 个座位的初始化、座号解析、座位图、单座预订/释放和座位统计。

```text
Seat:
    Seat(id = ""): seatId ← id; booked ← false
    getSeatId(): return seatId
    isBooked(): return booked
    reserve(): if booked return false; booked ← true; return true
    release(): if not booked return false; booked ← false; return true

CinemaHall: seats[4][8]

    CinemaHall():
        for row = 0..3:
            for col = 0..7:
                seats[row][col] ← Seat(char('A'+row) + char('1'+col))

    parseSeatId(id, out row, out col):
        if length(id) != 2: return false
        r ← id[0] - 'A'; c ← id[1] - '1'
        if r < 0 or r >= 4 or c < 0 or c >= 8: return false
        row ← r; col ← c
        return true

    isValidSeat(id): return parseSeatId(id, row, col)

    isAvailable(id):
        if not parseSeatId(id, row, col): return false
        return not seats[row][col].isBooked()

    reserveSeat(id):
        if not parseSeatId(id, row, col): return false
        return seats[row][col].reserve()

    releaseSeat(id):
        if not parseSeatId(id, row, col): return false
        return seats[row][col].release()

    getAvailableCount():
        count ← 0
        for every seat: if not seat.isBooked(): count ← count + 1
        return count

    getBookedCount(): return 32 - getAvailableCount()

    displaySeatMap():
        print SCREEN and columns 1..8
        for row 0..3:
            print row label; for col 0..7: print X if booked else O
        print legend and counts
```

最终菜单 1 的入口是 `BookingSystem::viewSeatMap()`：它调用 `CinemaHall::displaySeatMap()`，再打印有效订单数。

### 成员 B：订单业务

负责 [Customer](include/Customer.h)、[Booking](include/Booking.h) 和 [BookingSystem](src/BookingSystem.cpp)：多座订单、订单号、整单校验、查询、取消、统计，以及恢复订单接口。

`Customer` 保存 `name` 和 `phone`；`Booking` 保存 `bookingId`、`customer`、`seatIds` 和 `active`。

```text
BookingSystem: hall, bookings[], nextBookingId = 1

generateBookingId(n): return "B" + zero-padded 3-digit n
viewSeatMap(): hall.displaySeatMap(); print active count
getActiveBookingCount(): count bookings with active == true
getAllBookings(): return all bookings, including cancelled

applyBooking(targetHall, b):           // check the whole order before reserving
    if name has no non-space word, name/phone has '|' or newline, or seats empty: fail
    seen[4][8] ← false
    for seatId in b.seatIds:
        if parseSeatId(seatId) invalid or seen[row][col]: fail
        if b.active and targetHall.seats[row][col].isBooked(): fail
        seen[row][col] ← true
    if b.active:
        for seatId in b.seatIds: targetHall.reserveSeat(seatId)
    return true

bookSeats(customer, seatIds, out bookingId):
    if nextBookingId == 0: return false
    b ← Booking(generateBookingId(nextBookingId), customer, seatIds, true)
    if applyBooking(hall, b) fails: print reason; return false
    bookings.push_back(b)
    bookingId ← b.bookingId
    nextBookingId ← nextBookingId + 1
    return true

cancelBooking(bookingId):
    find active b with b.bookingId == bookingId; if none return false
    for seatId in b.seatIds: hall.releaseSeat(seatId)
    b.active ← false
    return true

searchBooking(bookingId, out result):
    find b with b.bookingId == bookingId (active or cancelled)
    if none return false
    result ← b
    return true

restoreBookings(records):
    temp ← CinemaHall(); usedNumbers ← {}; largest ← 0
    for b in records:
        parse b.bookingId as "B" + number
        if number == 0 or b.bookingId != generateBookingId(number)
           or number in usedNumbers: return false
        usedNumbers.add(number)
        if applyBooking(temp, b) fails: return false
        largest ← max(largest, number)
    bookings ← records; hall ← temp; nextBookingId ← largest + 1
    return true

menu 2–4: read input → bookSeats / cancelBooking / searchBooking → print result
```

`applyBooking` 是预订和恢复订单共用的整单校验逻辑；`bookSeats` 失败时不会消耗订单号。

### 成员 C：存档、载入与最终菜单

负责 [FileManager](src/FileManager.cpp) 和 [main.cpp](src/main.cpp) 的存档接入：TXT 读写、文件格式检查、菜单 5–6、错误提示、最终测试与交付文档。

```text
DATA_FILE ← "data/bookings.txt"

saveData(system, filename):
    records ← system.getAllBookings()
    if id/name/seats empty, or id/name/phone contains '|' or newline: return false
    if open(filename, write/truncate) fails: return false
    for b in records:
        write b.bookingId|b.name|b.phone|join(b.seatIds,",")|(ACTIVE/CANCELLED)
    flush/close; return stream good

loadData(system, filename):
    if open(filename, read) fails: return false
    records ← []
    for each line:
        strip trailing '\r'
        fields ← split(line, "|"); require exactly 5
        require fields[0] nonempty and fields[4] in {ACTIVE, CANCELLED}
        seats ← split(fields[3], ","); require nonempty and no empty entry
        records.add(Booking(fields[0], fields[1], fields[2], seats,
                            active = (fields[4] == "ACTIVE")))
    if read error: return false
    return system.restoreBookings(records)    // failure keeps current state

menu 5: saveData(system, DATA_FILE); print success or failure
menu 6: loadData(system, DATA_FILE); print success or "failed, state unchanged"
```

解析辅助函数 `parseSeatIds` 负责按逗号拆分并拒绝空座号；`parseRecord` 负责检查 5 个字段和 `ACTIVE/CANCELLED` 状态；`hasInvalidFieldChars` 负责拒绝字段中的 `|` 和换行符。保存会写入已取消订单，载入失败则不改动当前内存状态。
