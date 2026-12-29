#pragma once
#include "结构.定键.h"

namespace 海中鱼巣 {
struct 重构_任务归属布局 {
    基础数据::稳定码 任务{}, 建立需求{}, 虚拟存在{}, 反指任务{}, 状态特征{}, 状态持有者{};
};
class 重构_任务类 final {
public:
    // 只核交付投影。建立需求不代表该任务服务的全部需求。
    static 重构_结构回执 核归属布局(const 重构_任务归属布局&) noexcept;
};
} // namespace 海中鱼巣
