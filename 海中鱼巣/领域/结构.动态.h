#pragma once
#include "结构.状态.h"

namespace 海中鱼巣 {
enum class 重构_端态结论 {
    未核, 状态不足, 状态重复, 状态读取失败, 特征不一致, 场景不一致,
    时间不合法, 未知状态, 准确值未变化, 载体不一致, 端态符合
};
struct 重构_端态结果 : 重构_结构回执 {
    重构_端态结论 核验 = 重构_端态结论::未核;
    std::optional<std::array<重构_固定投影,2>> 两态;
};
class 重构_动态类 final {
    friend class 重构_因果类;
    void 参加计入(基础数据::稳定码, 基础数据::稳定码, 基础数据::本片位置, 基础数据::变化组&) const;
    friend class 重构_场景类;
    bool 参加颜色(struct 重构_颜色参与&) const;
    void 登记概念(重构_颜色参与&) const;
    const 重构_状态类& 状态_;
public:
    explicit 重构_动态类(const 重构_状态类& 状态) noexcept : 状态_(状态) {}
    重构_端态结果 核原子端态(重构_状态身份 前, 重构_状态身份 后) const noexcept;
};
} // namespace 海中鱼巣
