# AI 与其他协助记录

## 项目骨架

小组提出影院场景、菜单、座位布局和三人分工。OpenAI Codex 协助建立目录、头文件、源文件占位、文档模板和基础编译脚本。根据小组补充的多座订单要求，Codex 又将座位与订单接口分开，整理了按订单号操作、存档恢复的约定和七个建议测试场景。各阶段采用的代码、文档及测试协助见下表。

Codex 在 Windows 上使用 g++ 16.1.0 的 C++11 模式逐个检查了六个头文件，确认座位模块不依赖订单头文件，并对多座预订、查询、取消和恢复记录的调用进行了语法检查。`run.bat` 编译、链接并运行空入口，退出码为 0。此项检查仅覆盖骨架。

## 成员记录

各成员按实际情况填写所用工具、协助者或外部代码来源，说明自己完成的工作及验证方法。

| 成员 | 任务或文件 | 工具、协助者或来源 | 采用了哪些内容 | 自己完成的部分 | 如何验证及结果 |
| --- | --- | --- | --- | --- | --- |
| A | [Seat.cpp](../src/Seat.cpp)、[CinemaHall.cpp](../src/CinemaHall.cpp) | OpenAI Codex | 协助设计类结构、生成成员函数初始代码、解释构造函数及引用传参、检查边界条件 | 确定 4 排 8 列的座位布局、字符运算生成座号的方式，以及 `isValidSeat()` 的座号范围、`getAvailableCount()` 的统计需求和 `displaySeatMap()` 的显示布局 | 使用 Windows g++ 和 C++11，在 Codex 协助下验证 32 个座位、重复预订、重复释放、非法输入和余座统计，全部通过 |
| A | [第一阶段 main.cpp](https://github.com/lanlanaz777-Dean/Seat-booking/blob/4861eda3854ab8a7b48a7fafcee3a26229f8f7fb/src/main.cpp) | OpenAI Codex | 协助实现菜单循环、输入处理、函数调用及程序调试 | 确定基础菜单结构、用户操作流程及座位图展示效果 | 验证预订和释放 B3，剩余座位依次为 32、31、32，结果符合预期 |
| B 阶段对 A 接口的调整 | [CinemaHall.h](../include/CinemaHall.h) | OpenAI Codex | 添加 `friend class BookingSystem`，允许订单层复用座号解析和占用检查 | 此项变更随 B 阶段提交 `8bb62fc` 引入 | Codex 验证了全部 32 个座位及非法输入 |
| B | BookingSystem、main.cpp 的订单操作及测试 | OpenAI Codex | 生成订单管理、异常处理和菜单代码，执行编译和测试，整理测试记录 | 明确成员 B 的任务范围，个人编写或复核内容由本人据实补充 | Codex 用 Windows g++ 16.2.0 验证了菜单和内存恢复接口，见 tests/test_results.md |
| C | FileManager、菜单 5/6、测试结果与 README | DeepSeek Harness（AI 编程助手） | 协助解读项目要求，实现 FileManager 的 TXT 读取、写入和整文件校验，接入菜单 5、6，执行 T01–T07 和文件异常测试，整理 README 与测试结果 | 待成员 C 补填：本人编写、复核或确认的部分 | DeepSeek Harness 使用 Windows g++ 16.2.0 的 C++11 模式完成默认构建和 `-DNDEBUG` 构建，14 项检查全部通过；见 tests/test_results.md |

## A 模块接入最终版后的复核

Codex 协助整理了[座位伪代码与演示](../README.md#a-阶段座位管理)、[座位模块说明](class_design.md)和测试记录。

Codex 在独立临时目录中编译并运行 `1a86093` 的源码，按 [D8 演示步骤](../README.md#座位演示) 检查座位状态。预订 D8 得到 B001。再次选择 A1 和 D8 时整单被拒绝，A1 仍空闲，余座保持 31。取消 B001 后余座恢复为 32，查询原单得到 CANCELLED。随后单订 A1 得到 B002，确认失败的预订没有占用编号。
