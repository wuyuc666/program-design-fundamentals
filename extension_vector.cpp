#include "studysession.h"

#include <iostream>
#include <string>
#include <vector>

// 拓展 A：把记录容器改成 vector<StudySession>。
// 先 push_back 第 4 条记录，再显示、统计，最后查找并取得元素地址。
bool runVectorExtension() {
    bool ok = true;

    const auto expect = [&ok](bool condition, const std::string& message) {
        if (!condition) {
            ok = false;
            std::cout << "  [检查失败] " << message << '\n';
        }
    };

    std::cout << "\n================ 拓展 A：vector ================\n";

    std::vector<StudySession> records;
    records.push_back(StudySession(101, SeatType::Standard, Time(8, 10), "张同学"));
    records.push_back(StudySession(202, SeatType::Quiet, Time(9, 0), "李同学"));
    records.push_back(StudySession(303, SeatType::Standard, Time(10, 0), "Chen Ming"));

    records[0].finish(Time(9, 5));
    records[1].finish(Time(10, 31));

    const auto printStats = [&records]() {
        const int count = static_cast<int>(records.size());
        const int finished = countFinished(records.data(), count);
        const int inUse = count - finished;
        std::cout << "   统计：已结束 " << finished << " 条，使用中 " << inUse
                  << " 条，总费用 " << totalFee(records.data(), count) << " 元\n";
    };

    std::cout << "1) 初始 vector，共 " << records.size() << " 条：\n";
    for (std::size_t i = 0; i < records.size(); ++i) {
        std::cout << "   [" << i << "] ";
        records[i].show();
    }
    printStats();

    expect(records.size() == 3, "初始应有 3 条记录");
    expect(countFinished(records.data(), 3) == 2 &&
               totalFee(records.data(), 3) == 16,
           "初始统计应为已结束 2 条、总费用 16 元");

    // 第 4 条记录先保持“使用中”，稍后通过查到的指针结算。
    records.push_back(StudySession(404, SeatType::Quiet, Time(11, 0), "王同学"));

    std::cout << "\n2) push_back 第 4 条记录后，size = " << records.size()
              << "：\n";
    for (std::size_t i = 0; i < records.size(); ++i) {
        std::cout << "   [" << i << "] ";
        records[i].show();
    }
    printStats();

    expect(records.size() == 4 && records[3].getId() == 404,
           "push_back 后应有 4 条记录，末条编号为 404");
    expect(countFinished(records.data(), 4) == 2 &&
               totalFee(records.data(), 4) == 16,
           "未结算的第 4 条记录不应改变原统计");

    // 新增完成后才查找。不能复用 push_back 之前的指针：
    // vector 扩容时会把元素搬到新的连续缓冲区，旧地址会失效。
    StudySession* p = findById(records.data(), 4, 404);
    const StudySession* elementAddress = &records[3];

    std::cout << "\n3) 新增完成后再查找 404：\n";
    std::cout << "   p = " << p << "，&records[3] = " << elementAddress << '\n';
    std::cout << "   两者相同："
              << (p == elementAddress ? "是" : "否") << '\n';

    expect(p == elementAddress, "查找到的地址应等于 &records[3]");
    expect(p != nullptr, "应能查到编号 404");

    if (p != nullptr) {
        const bool settled = p->finish(Time(12, 5));
        std::cout << "   p->finish(12:05) 返回："
                  << (settled ? "true" : "false") << '\n';
        std::cout << "   结算后的 records[3]：";
        records[3].show();
        printStats();

        expect(settled, "通过指针结算 404 应成功");
        expect(records[3].isFinished() &&
                   records[3].durationMinutes() == 65 &&
                   records[3].feeYuan() == 9,
               "安静座 65 分钟应为 3 段、9 元");
        expect(countFinished(records.data(), 4) == 3 &&
                   totalFee(records.data(), 4) == 25,
               "最终统计应为已结束 3 条、总费用 25 元");
    }

    std::cout << "\n4) 指针说明：\n";
    std::cout << "   vector 的元素仍连续存放，records.data() 可当作数组首地址使用。\n";
    std::cout << "   push_back 可能重新分配缓冲区，所以应在新增完成后重新查找取址。\n";
    std::cout << "   拓展 A 自检：" << (ok ? "通过" : "未通过") << '\n';

    return ok;
}
