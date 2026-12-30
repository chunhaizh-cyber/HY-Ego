#pragma once
#include "结构.定键.h"

namespace 海中鱼巣 {
struct 重构_任务归属布局 {
    基础数据::稳定码 任务{}, 建立需求{}, 虚拟存在{}, 反指任务{}, 状态特征{}, 状态持有者{};
};
class 重构_任务类 final {
    重构_登记定键 登记_;
    static 重构_结构结论 核登记(const 重构_登记节点&);
public:
    重构_结构回执 初始化登记(新_基础数据集&, 重构_引导方式) noexcept;
    重构_登记结果 发布(const 重构_登记节点&, const 重构_登记所有者*) const noexcept;
    重构_登记定位结果 按登记码定位(基础数据::稳定码) const noexcept;
    重构_登记定位结果 按建立需求查询(基础数据::稳定码) const noexcept;
    重构_登记结果 按码读取(基础数据::稳定码, const 重构_登记所有者*) const noexcept;

    // 只核交付投影。建立需求不代表该任务服务的全部需求。
    static 重构_结构回执 核归属布局(const 重构_任务归属布局&) noexcept;
};
} // namespace 海中鱼巣
