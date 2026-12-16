#include "studysession.h"

#include <iostream>
#include <string>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

// 拓展 A 的代码单独放在 extension_vector.cpp 中。
bool runVectorExtension();

StudySession* findById(StudySession* a, int n, int id) {
    if (a == nullptr || n <= 0) {
        return nullptr;
    }
    for (int i = 0; i < n; ++i) {
        if (a[i].getId() == id) {
            return &a[i];
        }
    }
    return nullptr;
}

int countFinished(const StudySession* a, int n) {
    if (a == nullptr || n <= 0) {
        return 0;
    }

    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i].isFinished()) {
            ++count;
        }
    }
    return count;
}

int totalFee(const StudySession* a, int n) {
    if (a == nullptr || n <= 0) {
        return 0;
    }

    int total = 0;
    for (int i = 0; i < n; ++i) {
        total += a[i].feeYuan();
    }
    return total;
}

namespace {

int testsPassed = 0;
int testsFailed = 0;

// Windows 控制台默认可能是 GBK（936），会把 UTF-8 中文显示成乱码。
// 程序启动时切换为 UTF-8，VS Code 集成终端 / Code Runner 中也能正常显示。
void useUtf8Console() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

struct TestResult {
    bool ok = true;

    void expect(bool condition, const std::string& message) {
        if (!condition) {
            ok = false;
            std::cout << "  [检查失败] " << message << '\n';
        }
    }
};

void finishTest(const TestResult& result) {
    if (result.ok) {
        ++testsPassed;
        std::cout << "  [通过]\n";
    } else {
        ++testsFailed;
        std::cout << "  [失败]\n";
    }
}

void test01() {
    TestResult result;
    std::cout << "\n测试 1：Time 的默认值与分钟换算\n";

    Time defaultTime;
    Time time(8, 10);

    std::cout << "  默认 Time：";
    defaultTime.show();
    std::cout << "（" << defaultTime.minutes() << " 分钟）\n";
    std::cout << "  Time(8,10)：";
    time.show();
    std::cout << "（" << time.minutes() << " 分钟）\n";

    result.expect(defaultTime.toString() == "00:00" &&
                      defaultTime.minutes() == 0,
                  "默认 Time 应为 00:00 / 0 分钟");
    result.expect(time.toString() == "08:10" && time.minutes() == 490,
                  "Time(8,10) 应为 08:10 / 490 分钟");
    finishTest(result);
}

void test02() {
    TestResult result;
    std::cout << "\n测试 2：新记录尚未结束\n";

    StudySession session(401, SeatType::Standard, Time(10, 0), "测试同学");
    std::cout << "  ";
    session.show();

    result.expect(!session.isFinished(), "新记录的 isFinished 应为 false");
    result.expect(session.durationMinutes() == 0, "新记录的时长应为 0");
    result.expect(session.feeYuan() == 0, "新记录的费用应为 0");
    finishTest(result);
}

void test03() {
    TestResult result;
    std::cout << "\n测试 3：标准座 55 分钟 / 安静座 91 分钟\n";

    StudySession standard(402, SeatType::Standard, Time(8, 10), "标准座同学");
    standard.finish(Time(9, 5));

    StudySession quiet(403, SeatType::Quiet, Time(9, 0), "安静座同学");
    quiet.finish(Time(10, 31));

    std::cout << "  标准座：";
    standard.show();
    std::cout << "  安静座：";
    quiet.show();

    result.expect(standard.durationMinutes() == 55 && standard.feeYuan() == 4,
                  "标准座 55 分钟应为 4 元");
    result.expect(quiet.durationMinutes() == 91 && quiet.feeYuan() == 12,
                  "安静座 91 分钟应为 12 元");
    finishTest(result);
}

void test04() {
    TestResult result;
    std::cout << "\n测试 4：标准座 30 分钟 / 31 分钟\n";

    StudySession thirty(404, SeatType::Standard, Time(8, 10), "三十分钟");
    thirty.finish(Time(8, 40));

    StudySession thirtyOne(405, SeatType::Standard, Time(8, 10), "三十一分钟");
    thirtyOne.finish(Time(8, 41));

    std::cout << "  30 分钟：";
    thirty.show();
    std::cout << "  31 分钟：";
    thirtyOne.show();

    result.expect(thirty.durationMinutes() == 30 && thirty.feeYuan() == 2,
                  "标准座 30 分钟应为 1 段、2 元");
    result.expect(thirtyOne.durationMinutes() == 31 && thirtyOne.feeYuan() == 4,
                  "标准座 31 分钟应为 2 段、4 元");
    finishTest(result);
}

void test05() {
    TestResult result;
    std::cout << "\n测试 5：结束时间等于或早于开始时间\n";

    StudySession session(406, SeatType::Standard, Time(8, 10), "边界测试");

    const bool sameTime = session.finish(Time(8, 10));
    const bool earlier = session.finish(Time(8, 9));
    std::cout << "  结束时间 08:10 返回：" << (sameTime ? "true" : "false")
              << "；结束时间 08:09 返回：" << (earlier ? "true" : "false")
              << '\n';

    result.expect(!sameTime && !earlier, "结束时间不晚于开始时间时应返回 false");
    result.expect(!session.isFinished() && session.durationMinutes() == 0 &&
                      session.feeYuan() == 0,
                  "失败结算后状态、时长和费用应保持不变");

    const bool legal = session.finish(Time(9, 0));
    std::cout << "  合法结束时间 09:00 返回：" << (legal ? "true" : "false")
              << '\n';

    result.expect(legal && session.isFinished(), "合法结束应返回 true 并结算");
    result.expect(session.durationMinutes() == 50 && session.feeYuan() == 4,
                  "08:10-09:00 应为 50 分钟、4 元");
    finishTest(result);
}

void test06() {
    TestResult result;
    std::cout << "\n测试 6：再次结束已完成的记录\n";

    StudySession session(407, SeatType::Standard, Time(8, 10), "重复结算测试");
    session.finish(Time(9, 5));

    const int feeBefore = session.feeYuan();
    const std::string endBefore = session.getEndTime().toString();
    const bool again = session.finish(Time(10, 0));

    std::cout << "  再次 finish(10:00) 返回：" << (again ? "true" : "false")
              << "；结束时间仍为 " << session.getEndTime().toString()
              << "，费用仍为 " << session.feeYuan() << " 元\n";

    result.expect(!again, "重复结算应返回 false");
    result.expect(session.feeYuan() == feeBefore,
                  "重复结算后费用应保持不变");
    result.expect(session.getEndTime().toString() == endBefore,
                  "重复结算后结束时间应保持不变");
    finishTest(result);
}

void test07() {
    TestResult result;
    std::cout << "\n测试 7：按编号查找数组首、末与缺失编号\n";

    StudySession records[3] = {
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
        StudySession(202, SeatType::Quiet, Time(9, 0), "李同学"),
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
    };

    StudySession* first = findById(records, 3, 101);
    StudySession* last = findById(records, 3, 303);
    StudySession* missing = findById(records, 3, 999);

    std::cout << "  findById(101) " << (first == &records[0] ? "等于" : "不等于")
              << " &records[0]\n";
    std::cout << "  findById(303) " << (last == &records[2] ? "等于" : "不等于")
              << " &records[2]\n";
    std::cout << "  findById(999) 返回 "
              << (missing == nullptr ? "nullptr" : "非空指针") << '\n';

    result.expect(first == &records[0], "101 应返回 records[0] 的地址");
    result.expect(last == &records[2], "303 应返回 records[2] 的地址");
    result.expect(missing == nullptr, "缺失编号 999 应返回 nullptr");
    finishTest(result);
}

void test08() {
    TestResult result;
    std::cout << "\n测试 8：通过 101 号记录的指针结算\n";

    StudySession records[3] = {
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
        StudySession(202, SeatType::Quiet, Time(9, 0), "李同学"),
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
    };

    StudySession* p = findById(records, 3, 101);
    const bool settled = (p != nullptr) && p->finish(Time(9, 5));

    std::cout << "  p = findById(..., 101)；p == &records[0]："
              << (p == &records[0] ? "是" : "否") << '\n';
    std::cout << "  p->finish(09:05) 返回：" << (settled ? "true" : "false")
              << '\n';
    std::cout << "  ";
    records[0].show();
    std::cout << "  ";
    records[1].show();
    std::cout << "  ";
    records[2].show();

    result.expect(settled, "通过指针结算 101 应成功");
    result.expect(records[0].isFinished() &&
                      records[0].durationMinutes() == 55 &&
                      records[0].feeYuan() == 4,
                  "records[0] 应变为已结束、55 分钟、4 元");
    result.expect(!records[1].isFinished() && !records[2].isFinished(),
                  "其余记录应保持不变");
    finishTest(result);
}

void test09() {
    TestResult result;
    std::cout << "\n测试 9：按演示数据显示全部记录并批量统计，n 为 0\n";

    StudySession records[3] = {
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
        StudySession(202, SeatType::Quiet, Time(9, 0), "李同学"),
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
    };
    records[0].finish(Time(9, 5));
    records[1].finish(Time(10, 31));

    const int finished = countFinished(records, 3);
    const int total = totalFee(records, 3);
    const int inUse = 3 - finished;
    const int finishedZero = countFinished(records, 0);
    const int totalZero = totalFee(records, 0);

    std::cout << "  全部记录：\n";
    for (int i = 0; i < 3; ++i) {
        std::cout << "    ";
        records[i].show();
    }
    std::cout << "  n = 3：已结束 " << finished << " 条，使用中 " << inUse
              << " 条，总费用 " << total << " 元\n";
    std::cout << "  n = 0：已结束 " << finishedZero << " 条，总费用 "
              << totalZero << " 元\n";

    result.expect(finished == 2 && inUse == 1 && total == 16,
                  "演示数据应为已结束 2 条、使用中 1 条、总费用 16 元");
    result.expect(finishedZero == 0 && totalZero == 0,
                  "n 为 0 时两项统计均应为 0");
    finishTest(result);
}

void test10() {
    TestResult result;
    std::cout << "\n测试 10：复制未结束的 101 号记录为 backup\n";

    StudySession records[3] = {
        StudySession(101, SeatType::Standard, Time(8, 10), "张同学"),
        StudySession(202, SeatType::Quiet, Time(9, 0), "李同学"),
        StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming")
    };
    records[1].finish(Time(10, 31));

    // backup 是由复制构造函数产生的独立对象，不是数组元素的别名。
    StudySession backup = records[0];
    records[0].finish(Time(9, 5));
    backup.finish(Time(8, 40));

    std::cout << "  原记录：";
    records[0].show();
    std::cout << "  backup：";
    backup.show();
    std::cout << "  records 数组汇总：" << totalFee(records, 3) << " 元\n";

    result.expect(records[0].durationMinutes() == 55 &&
                      records[0].feeYuan() == 4,
                  "原记录应为 55 分钟、4 元");
    result.expect(backup.durationMinutes() == 30 && backup.feeYuan() == 2,
                  "backup 应为 30 分钟、2 元");
    result.expect(totalFee(records, 3) == 16,
                  "backup 不应加入原数组汇总，合计仍为 16 元");
    finishTest(result);
}

void test11() {
    TestResult result;
    std::cout << "\n测试 11：姓名为 Chen Ming 时保留空格\n";

    StudySession session(408, SeatType::Standard, Time(10, 0), "临时姓名");
    session.setName("Chen Ming");

    std::cout << "  ";
    session.show();
    std::cout << "  读取姓名：\"" << session.getName() << "\"（长度 "
              << session.getName().size() << "）\n";

    result.expect(session.getName() == "Chen Ming",
                  "getName 应完整返回 Chen Ming");
    result.expect(session.getName().size() == 9 &&
                      session.getName().find(' ') != std::string::npos,
                  "姓名中的空格应被保留");
    finishTest(result);
}

}  // namespace

int main() {
    useUtf8Console();

    std::cout << "================ 自习室计费单 ================\n";
    std::cout << "C++17 | 第六章作业：对象数组、指针查找与批量统计\n";
    std::cout << "\n================ 必做测试 ================\n";

    test01();
    test02();
    test03();
    test04();
    test05();
    test06();
    test07();
    test08();
    test09();
    test10();
    test11();

    const bool extensionPassed = runVectorExtension();

    std::cout << "\n================ 测试汇总 ================\n";
    std::cout << "必做测试：" << testsPassed << " / " << (testsPassed + testsFailed)
              << " 通过\n";
    std::cout << "拓展 A（vector）：" << (extensionPassed ? "通过" : "未通过")
              << '\n';

    if (testsFailed == 0 && extensionPassed) {
        std::cout << "全部自检通过。\n";
        return 0;
    }

    std::cout << "存在未通过项，请查看上方输出。\n";
    return 1;
}
