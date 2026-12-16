#ifndef STUDY_SESSION_H
#define STUDY_SESSION_H

#include <iostream>
#include <stdexcept>
#include <string>

// 24 小时制的时间，一天内的分钟数用于时长计算。
class Time {
public:
    Time() : hour_(0), minute_(0) {}

    Time(int hour, int minute) : hour_(hour), minute_(minute) {
        if (hour < 0 || hour >= 24 || minute < 0 || minute >= 60) {
            throw std::invalid_argument("Time 必须使用合法的 24 小时制数据");
        }
    }

    int getHour() const { return hour_; }
    int getMinute() const { return minute_; }

    // 自 00:00 起的分钟数，例如 08:10 返回 490。
    int minutes() const { return hour_ * 60 + minute_; }

    std::string toString() const {
        std::string text;
        if (hour_ < 10) {
            text += '0';
        }
        text += std::to_string(hour_);
        text += ':';
        if (minute_ < 10) {
            text += '0';
        }
        text += std::to_string(minute_);
        return text;
    }

    bool operator<(const Time& other) const {
        return minutes() < other.minutes();
    }

    void show() const {
        std::cout << toString();
    }

private:
    int hour_;
    int minute_;
};

enum class SeatType {
    Standard,  // 标准座：2 元 / 30 分钟
    Quiet      // 安静座：3 元 / 30 分钟
};

inline std::string seatTypeName(SeatType seatType) {
    return seatType == SeatType::Quiet ? "安静座" : "标准座";
}

inline int feePerHalfHour(SeatType seatType) {
    return seatType == SeatType::Quiet ? 3 : 2;
}

// 一条自习室使用记录。finish 成功后记录才变为“已结束”。
class StudySession {
public:
    StudySession(int id, SeatType seatType, const Time& startTime,
                 const std::string& name)
        : id_(id),
          seatType_(seatType),
          name_(name),
          start_(startTime),
          end_(),
          finished_(false),
          durationMinutes_(0),
          feeYuan_(0) {}

    int getId() const { return id_; }

    const std::string& getName() const { return name_; }

    void setName(const std::string& name) { name_ = name; }

    // 结束时间必须严格晚于开始时间；首次成功结算返回 true。
    // 重复结算或结束时间不晚于开始时间时，对象状态保持不变并返回 false。
    bool finish(const Time& endTime) {
        if (finished_ || !(start_ < endTime)) {
            return false;
        }

        end_ = endTime;
        durationMinutes_ = endTime.minutes() - start_.minutes();
        // 不足 30 分钟也按一段计费。
        feeYuan_ = ((durationMinutes_ + 29) / 30) * feePerHalfHour(seatType_);
        finished_ = true;
        return true;
    }

    bool isFinished() const { return finished_; }
    int durationMinutes() const { return durationMinutes_; }
    int feeYuan() const { return feeYuan_; }

    Time getStartTime() const { return start_; }
    Time getEndTime() const { return end_; }

    void show() const {
        std::cout << "编号 " << id_
                  << " | 姓名 " << name_
                  << " | " << seatTypeName(seatType_)
                  << " | 开始 " << start_.toString()
                  << " | 结束 ";
        if (finished_) {
            std::cout << end_.toString();
        } else {
            std::cout << "未结束";
        }
        std::cout << " | 时长 " << durationMinutes_ << "分钟"
                  << " | 费用 " << feeYuan_ << "元"
                  << " | " << (finished_ ? "已结束" : "使用中")
                  << '\n';
    }

private:
    int id_;
    SeatType seatType_;
    std::string name_;
    Time start_;
    Time end_;
    bool finished_;
    int durationMinutes_;
    int feeYuan_;
};

// 在数组前 n 个元素中按编号查找，返回元素地址；未找到返回 nullptr。
StudySession* findById(StudySession* a, int n, int id);

// 统计数组前 n 个元素中已结束的记录数，不修改记录。
int countFinished(const StudySession* a, int n);

// 累加数组前 n 个元素的费用，不修改记录。
int totalFee(const StudySession* a, int n);

#endif
