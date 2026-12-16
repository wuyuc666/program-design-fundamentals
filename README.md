# 自习室计费单

姓名：________（请填写）  
学号：________（请填写）

## 功能

本程序使用 C++17 实现校园自习室的计费与记录管理，沿用并完善了 `Time`、`StudySession` 两个类。

- **时间**：`Time` 支持默认构造（00:00）和 `Time(hour, minute)` 构造，提供 `getHour()`、`getMinute()`、`minutes()`、`show()`；`08:10` 会换算为 490 分钟。
- **记录**：`StudySession` 保存编号、姓名、座位类型、开始时间、结束时间、状态、时长和费用。
  - 标准座 2 元 / 30 分钟，安静座 3 元 / 30 分钟；不足 30 分钟按一段计费。
  - 新记录初始为“使用中”，时长为 0、费用为 0。
  - 首次调用 `finish()` 时，仅当结束时间严格晚于开始时间才结算并返回 `true`；重复结算或时间不合法返回 `false`，原状态不变。
  - 提供 `getId()`、`getName()`、`setName()`、`isFinished()`、`durationMinutes()`、`feeYuan()` 和 `show()`。
- **对象数组**：`main.cpp` 用 `StudySession records[3]` 保存 101、202、303 三条演示记录，并显示全部记录、已结束数量和总费用。
- **指针查找**：`StudySession* findById(StudySession* a, int n, int id)` 遍历数组前 `n` 个元素，匹配时返回 `&a[i]`，未找到返回 `nullptr`；演示中通过返回的指针调用 `p->finish(...)` 完成结算。
- **批量统计**：`countFinished(const StudySession* a, int n)` 统计已结束数量，`totalFee(const StudySession* a, int n)` 累加费用；两者只读取记录，不修改数组。
- **姓名空格**：姓名使用 `std::string` 保存，`"Chen Ming"` 这类带空格姓名可以完整读取和显示。
- **Windows 中文显示**：Windows 下程序启动时会调用 `SetConsoleOutputCP(CP_UTF8)`，把控制台输出代码页切换为 UTF-8（65001），避免 VS Code 集成终端中中文乱码。
- **自检**：程序内置任务书要求的 11 项必做测试，并附带拓展 A 的自动检查；任一检查失败时给出明确提示并返回非 0 退出码。

### 拓展 A：`vector<StudySession>`

拓展源码位于 `extension_vector.cpp`。实现流程如下：

1. 用 `vector<StudySession>` 保存前 3 条记录；
2. 用 `push_back` 增加第 4 条记录（404 / 王同学）；
3. 显示全部记录，并统计已结束数量和总费用；
4. **第 4 条记录新增完成后再**调用 `findById` 查找，取得 `&records[3]`，通过指针完成结算。

第 4 条记录初始未结束，加入后统计仍为“已结束 2 条、使用中 2 条、16 元”；通过指针按 11:00–12:05 结算后，安静座 65 分钟为 3 段、9 元，最终为“已结束 3 条、使用中 1 条、25 元”。

> 说明：`vector` 的元素仍连续存放，`records.data()` 可以作为数组首地址传给接收指针的查找、统计函数。但 `push_back` 可能扩容并搬迁元素，扩容前取得的元素指针会失效，因此本拓展示范在最后一次 `push_back` 之后再查找取址。

## 编译与运行

所需文件位于同一目录：

```text
main.cpp
extension_vector.cpp
studysession.h
.vscode/                   # VS Code 运行与 UTF-8 配置（可选）
```

使用支持 C++17 的编译器（无需额外第三方库）。在 Windows 的 MSYS2 UCRT64 / MinGW、Linux 或 macOS 终端中执行：

```bash
# Windows
g++ -std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8 -Wall -Wextra -Wpedantic -O2 main.cpp extension_vector.cpp -o study_room.exe
.\study_room.exe

# Linux / macOS
g++ -std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8 -Wall -Wextra -Wpedantic -O2 main.cpp extension_vector.cpp -o study_room
./study_room
```

本机使用 `g++ 16.2.0`，以 `-finput-charset=UTF-8 -fexec-charset=UTF-8 -Wall -Wextra -Wpedantic -Werror` 编译通过，无警告。

如果 Windows 终端内中文显示乱码，可先执行 `chcp 65001` 再运行程序。

程序运行后会依次打印测试 1–11、拓展 A 演示和汇总；全部通过时末尾显示：

```text
必做测试：11 / 11 通过
拓展 A（vector）：通过
全部自检通过。
```

## VS Code 运行（中文不乱码）

1. 用 VS Code 打开本目录（含 `main.cpp` 的 `自习室第六章_提交` 文件夹）作为工作区，不要只打开单个源文件。
2. 按 `Ctrl+Shift+B` 运行默认任务“自习室计费单：编译并运行（UTF-8）”；也可以在命令面板执行 `Tasks: Run Task` 后选择同名任务。
3. 项目已做三处适配：
   - `main.cpp`：Windows 下启动时调用 `SetConsoleOutputCP(CP_UTF8)`，把控制台输出代码页切到 65001。
   - `.vscode/settings.json`：源文件按 UTF-8 打开；默认集成终端使用会执行 `chcp 65001` 的 `PowerShell (UTF-8)` 配置；Code Runner 在终端中运行。
   - `.vscode/tasks.json`：同时编译 `main.cpp` 和 `extension_vector.cpp`，并显式指定 `-finput-charset=UTF-8 -fexec-charset=UTF-8`。
4. **修改后必须重新编译**；此前生成的 `study_room.exe` 不含新的控制台编码设置。
5. 如果仍有乱码：关闭旧终端后重新运行任务，确认 VS Code 右下角显示 `UTF-8`；也可在集成终端手动执行 `chcp 65001` 后再运行程序。

> 注意：Code Runner / C/C++ 扩展直接点“运行单个文件”时可能只编译当前 `.cpp`。本项目包含两个源文件，优先使用上面的多文件任务；若沿用原有运行方式，请确认编译命令同时包含 `main.cpp` 和 `extension_vector.cpp`。

## 测试结果摘要

本次实际运行结果：

| 测试 | 覆盖内容 | 实际结果 |
|---|---|---|
| 1 | 默认 `Time`、`Time(8,10)` | 00:00 / 0 分钟；08:10 / 490 分钟 |
| 2 | 新记录尚未结束 | `isFinished=false`，时长 0，费用 0 |
| 3 | 标准座 55 分钟、安静座 91 分钟 | 4 元、12 元 |
| 4 | 标准座 30 分钟、31 分钟 | 2 元、4 元 |
| 5 | 结束时间等于或早于开始时间 | 两次 `false`；随后合法结束返回 `true` |
| 6 | 再次结束已完成记录 | 返回 `false`；结束时间 09:05、费用 4 元不变 |
| 7 | 查找数组首、末、缺失编号 | 101、303 返回对应元素地址；999 返回 `nullptr` |
| 8 | 通过 101 的指针结算 | `p->finish(9:05)` 后 `records[0]` 为已结束、55 分钟、4 元；其余记录不变 |
| 9 | 显示全部记录并汇总、`n=0` | 显示 3 条记录：已结束 2 条、使用中 1 条、总费用 16 元；`n=0` 时两项均为 0 |
| 10 | 复制未结束的 101 为 `backup` | 原记录 55 分钟 / 4 元；`backup` 30 分钟 / 2 元；原数组汇总仍为 16 元 |
| 11 | 姓名 `Chen Ming` | 空格保留，完整姓名长度为 9 |

- **必做测试：11 / 11 通过。**
- **拓展 A（vector）：通过。**
- **设计说明：** `design.pdf` 为 1 页 A4，包含 `records[0..2]`、指针 `p`、独立对象 `backup` 的关系图和四个设计问题的回答。

## 拓展方向

选择 **A：`vector<StudySession>`**。将记录容器改为 `std::vector<StudySession>`，使用 `push_back` 增加第 4 条记录后再显示和统计，新增完成后再查找并取得元素地址，完整演示了顺序容器的连续存储与指针取址时机。

## GitHub

仓库地址：https://github.com/wuyuc666/program-design-fundamentals  
本次提交：595b147（[查看提交](https://github.com/wuyuc666/program-design-fundamentals/commit/595b147bb59c15049659e06c1555d3f4d962fc28)）
