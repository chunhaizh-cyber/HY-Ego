#pragma once
#include "../核心/新_基础数据集.数据.h"
#include <array>

namespace 海中鱼巣 {
struct 重构_来源规则族;
struct 重构_结构回执;
struct 重构_来源链据 {
    using 码=基础数据::稳定码;
    码 主体需求关系{},对象需求类型{},投影关系{},服务集合类型{};
    std::array<码,4> 规则{};
    bool operator==(const 重构_来源链据&) const = default;
};
class 因果任务筹办服务 final {
public:
    static 重构_结构回执 读取来源链据(const 重构_来源规则族&,重构_来源链据&) noexcept;
private:
    因果任务筹办服务() = delete;
};
} // namespace 海中鱼巣
