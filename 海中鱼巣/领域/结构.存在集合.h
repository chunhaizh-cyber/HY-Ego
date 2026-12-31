#pragma once
#include "结构.定键取证.h"

namespace 海中鱼巣 {
class 重构_存在类;
struct 重构_存在身份 {
    基础数据::稳定码 编码;
    bool operator==(const 重构_存在身份&) const = default;
};
struct 重构_存在快照 {
    std::vector<重构_存在身份> 成员;
    bool operator==(const 重构_存在快照&) const = default;
};
struct 重构_快照有限域 {
    std::vector<基础数据::稳定码> 快照;
    bool operator==(const 重构_快照有限域&) const = default;
};
struct 重构_成员约束域 {
    std::vector<重构_存在身份> 必含;
    std::vector<基础数据::稳定码> 至少一个属于, 全部属于;
    bool 非空{};
    bool operator==(const 重构_成员约束域&) const = default;
};
using 重构_集合内容 = std::variant<重构_存在快照, 重构_快照有限域, 重构_成员约束域>;
struct 重构_集合材料 {
    基础数据::稳定码 身份, 类型;
    重构_集合内容 内容;
    std::int64_t 引用实例数{};
};
struct 重构_集合结果 : 重构_结构回执 { std::optional<重构_集合材料> 信息; };
struct 重构_集合比较结果 : 重构_结构回执 { std::optional<std::int64_t> 结果; };
struct 重构_首次空集 {};
} // namespace 海中鱼巣
