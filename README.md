# 程序设计基础

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white" alt="C++17">
  <img src="https://img.shields.io/badge/tests-11%2F11%20passed-brightgreen" alt="11/11 tests passed">
  <img src="https://img.shields.io/badge/VS%20Code-UTF--8-007ACC?logo=visualstudiocode&logoColor=white" alt="VS Code UTF-8">
  <img src="https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey" alt="Supported platforms">
</p>

> **C++17 课程项目 · 第六章「自习室计费单」**
>
> 从一条使用记录出发，练习对象数组、按编号指针查找、批量统计、复制语义和
> `std::vector` 的连续存储。所有功能均配有可自动检查的测试用例。

作者：[@wuyuc666](https://github.com/wuyuc666)　·　课程：程序设计基础　·　语言标准：C++17

## 项目简介

本仓库保存「自习室计费单」项目的完整实现和设计说明。

程序为校园自习室保存多条使用记录，能够：

- 按编号查找记录，并通过返回的地址完成结算；
- 按标准座 / 安静座的规则计算时长和费用；
- 显示全部记录，统计已结束数量、使用中数量和总费用；
- 通过独立对象副本验证值拷贝行为；
- 在拓展 A 中改用 `std::vector<StudySession>` 保存记录。

项目覆盖的第六章知识点包括：对象数组、字符串成员、指针与对象地址、
`const` 只读统计函数、对象复制和 `vector::push_back` 后的指针失效问题。

## 功能特性

| 模块 | 实现内容 |
|---|---|
| `Time` | 默认构造为 00:00，支持 24 小时制构造、分钟换算和格式化显示 |
| `StudySession` | 保存编号、姓名、座位类型、开始 / 结束时间、状态、时长和费用 |
| 计费规则 | 标准座 2 元 / 30 分钟，安静座 3 元 / 30 分钟，不足 30 分钟按一段计费 |
| 对象数组 | `StudySession records[3]` 保存 101、202、303 三条演示记录 |
| 指针查找 | `findById()` 返回 `&a[i]`，未找到返回 `nullptr` |
| 批量统计 | `countFinished()` 统计已结束数量，`totalFee()` 累加费用 |
| 姓名空格 | 使用 `std::string`，`"Chen Ming"` 的空格被完整保留 |
| 自检用例 | 11 项必做测试 + 拓展 A 自动检查 |
| Windows 适配 | 启动时把控制台输出代码页切换为 UTF-8，避免中文乱码 |
| VS Code | 内置 UTF-8 终端配置和多文件编译运行任务 |

### 计费规则

| 座位类型 | 每 30 分钟单价 | 计费规则 |
|---|---:|---|
| Standard 标准座 | 2 元 | 不足 30 分钟按一段计费 |
| Quiet 安静座 | 3 元 | 总费用 = 段数 × 单价 |

时间使用合法的 24 小时制数据，同一记录在当天结束。新记录的初始状态为
“使用中”，时长和费用均为 0；首次 `finish()` 只有在结束时间晚于开始时间时
才结算并返回 `true`，重复结算或时间不合法返回 `false` 且状态不变。

## 快速开始

### 环境要求

- 支持 C++17 的编译器（Windows 推荐 MSYS2 UCRT64 / MinGW-w64）
- 可选：VS Code 及 C/C++、Code Runner 扩展

### 克隆仓库

```bash
git clone https://github.com/wuyuc666/program-design-fundamentals.git
cd program-design-fundamentals
```

### 命令行编译与运行

```bash
# Windows
g++ -std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8 \
    -Wall -Wextra -Wpedantic -O2 main.cpp extension_vector.cpp -o study_room.exe
.\study_room.exe

# Linux / macOS
g++ -std=c++17 -finput-charset=UTF-8 -fexec-charset=UTF-8 \
    -Wall -Wextra -Wpedantic -O2 main.cpp extension_vector.cpp -o study_room
./study_room
```

程序不需要任何第三方库。运行后会打印 11 项必做测试、拓展 A 演示和汇总，
全部通过时退出码为 0。

### VS Code 一键运行

用 VS Code 打开本仓库作为工作区，然后按 `Ctrl+Shift+B`，执行默认任务：

```text
自习室计费单：编译并运行（UTF-8）
```

也可以在命令面板执行 `Tasks: Run Task` 后选择同名任务。任务会同时编译
`main.cpp` 和 `extension_vector.cpp`。

仓库内的 VS Code 配置：

- `.vscode/settings.json`：源文件按 UTF-8 打开；默认集成终端使用会执行
  `chcp 65001` 的 PowerShell UTF-8 配置；
- `.vscode/tasks.json`：提供“编译”和“编译并运行（UTF-8）”两个任务；
- `main.cpp` 启动时调用 `SetConsoleOutputCP(CP_UTF8)`，使程序在 Windows
  控制台和 VS Code 集成终端中都能正确显示中文。

> 如果仍然显示乱码，请先关闭旧终端并重新运行任务；确认 VS Code 右下角
> 文件编码为 `UTF-8`。修改代码后必须重新编译，旧的可执行文件不会自动更新。

## 项目结构

```text
.
├── main.cpp                  # 数组函数、程序入口和 11 项自检
├── studysession.h            # Time、SeatType、StudySession 声明
├── extension_vector.cpp      # 拓展 A：vector<StudySession>
├── design.pdf                # 1 页设计说明：指针关系图 + 四个问题回答
├── assets/
│   └── design-preview.png    # README 中使用的设计页预览
├── .vscode/
│   ├── settings.json         # UTF-8 终端与文件编码
│   └── tasks.json            # 编译 / 编译并运行任务
├── .gitignore
├── .gitattributes
└── README.md
```

## 演示数据与测试结果

### 演示数据

| 编号 | 姓名 | 座位 | 起止时间 | 结果 |
|---:|---|---|---|---|
| 101 | 张同学 | 标准座 | 08:10 – 09:05 | 55 分钟 / 4 元 / 已结束 |
| 202 | 李同学 | 安静座 | 09:00 – 10:31 | 91 分钟 / 12 元 / 已结束 |
| 303 | Chen Ming | 标准座 | 10:00 开始 | 使用中 / 0 元 |

汇总：**已结束 2 条、使用中 1 条、总费用 16 元**。

### 必做测试

| # | 场景 | 实际结果 |
|---:|---|---|
| 1 | 默认 `Time`、`Time(8, 10)` | 00:00 / 0 分钟；08:10 / 490 分钟 |
| 2 | 新记录尚未结束 | `isFinished=false`，时长 0，费用 0 |
| 3 | 标准座 55 分钟、安静座 91 分钟 | 4 元；12 元 |
| 4 | 标准座 30 分钟、31 分钟 | 2 元；4 元 |
| 5 | 结束时间等于或早于开始时间 | 两次 `false`；合法结束返回 `true` |
| 6 | 再次结束已完成记录 | 返回 `false`，结束时间和费用不变 |
| 7 | 查找数组首、末、缺失编号 | 101 → `&records[0]`；303 → `&records[2]`；999 → `nullptr` |
| 8 | 通过 101 号记录的指针结算 | `records[0]` 变为已结束、55 分钟、4 元；其余记录不变 |
| 9 | 显示全部记录、批量统计、`n=0` | 已结束 2 条、使用中 1 条、16 元；`n=0` 时为 0 |
| 10 | 复制未结束的 101 为 `backup` | 原记录 55 分钟 / 4 元，`backup` 30 分钟 / 2 元，合计仍为 16 元 |
| 11 | 姓名为 `Chen Ming` | 空格保留，姓名长度为 9 |

**运行结果：必做测试 11 / 11 通过，拓展 A 通过，退出码 0。**

测试输出末尾示例：

```text
================ 测试汇总 ================
必做测试：11 / 11 通过
拓展 A（vector）：通过
全部自检通过。
```

## 设计说明

项目的设计页同时提供 PDF 和 README 预览：

- [design.pdf](design.pdf)（1 页 A4）
- [设计页预览](assets/design-preview.png)

![设计说明预览](assets/design-preview.png)

设计页画出了 `records[0..2]`、`p` 和 `backup` 的关系。四个核心问题的回答如下：

1. **`findById` 返回的地址属于哪个对象？** 属于匹配的数组元素本身，返回
   `&a[i]`；演示数据中 101 对应 `&records[0]`，不是指针变量 `p` 的地址。
2. **`p->finish` 为什么会改变数组元素？** `p` 保存 `records[0]` 的地址，
   `p->finish(...)` 等价于 `(*p).finish(...)`，直接调用数组元素的成员函数。
3. **`backup` 与指针 `p` 分别复制了什么？** `backup` 是独立对象（值拷贝），
   复制全部成员；`p` 只复制一个地址值，仍然指向原对象。
4. **姓名中的空格怎样保存？** `std::string` 原样保存空格；输入时应使用
   `getline` 而不是 `cin >>`。本程序直接用字符串字面量构造和赋值。

## 拓展 A：vector

拓展代码位于 `extension_vector.cpp`，使用 `std::vector<StudySession>` 保存记录：

1. `push_back` 加入第 4 条记录（404 / 王同学）；
2. 显示全部记录并统计；
3. 新增完成后再调用 `findById`，取得 `&records[3]`；
4. 通过指针结算：11:00 – 12:05，安静座 65 分钟，费用 9 元。

最终统计为 **已结束 3 条、使用中 1 条、总费用 25 元**。

这里保留了一个重要的工程细节：`vector` 的元素在连续缓冲区中存放，
`records.data()` 可以作为数组首地址；但 `push_back` 可能重新分配缓冲区，
扩容前取得的元素指针会失效。因此指针必须在最后一次新增之后再查找取得。

## 进一步思考

- 数组名与指针变量都包含地址，但数组元素本身才是对象；指针不会复制对象内容。
- `const StudySession*` 让统计函数在编译期只能读取记录，表达“不修改”的意图。
- 对象赋值 / 复制构造会复制成员，之后对 `backup` 的结算不会影响原数组元素。
- `vector` 的顺序容器接口与裸数组可以互通：查找和统计函数接收首地址与长度。

## 常见问题

**运行后中文显示为乱码？**

请使用仓库提供的 VS Code 任务运行；Windows 下程序会自动把控制台代码页切换到
UTF-8。如果从旧终端手动运行，可先执行 `chcp 65001` 再启动程序。

**Code Runner 点击 Run Code 编译失败？**

本项目有两个 `.cpp` 源文件，Code Runner 默认命令可能只编译当前文件。请使用
`Ctrl+Shift+B` 调用项目自带的多文件任务，或手动同时编译 `main.cpp` 和
`extension_vector.cpp`。

**为什么不是单文件程序？**

类接口、主程序和拓展实现分开放置，便于观察“基础实现”和“vector 拓展”的差异，
也让编译命令明确包含两个源文件。

## GitHub

- 仓库地址：<https://github.com/wuyuc666/program-design-fundamentals>
- 本次作业提交：`595b147`（[查看提交](https://github.com/wuyuc666/program-design-fundamentals/commit/595b147bb59c15049659e06c1555d3f4d962fc28)）
- 后续提交记录：[Commits](https://github.com/wuyuc666/program-design-fundamentals/commits/main)
- 作者主页：<https://github.com/wuyuc666>

> 仓库名按 GitHub 的 ASCII 命名限制使用 `program-design-fundamentals`，
> 中文课程名称为「程序设计基础」。
