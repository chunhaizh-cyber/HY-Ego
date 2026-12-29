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
struct 重构_动态身份 { 基础数据::稳定码 编码; };
struct 重构_原子动态投影 {
    重构_动态身份 动态;
    基础数据::稳定码 主题, 实例概念;
    std::array<重构_固定投影,2> 两态;
};
struct 重构_原子动态结果 : 重构_结构回执 { std::optional<重构_原子动态投影> 信息; };
class 重构_动态类 final {
    friend class 重构_关系概念类;
    bool 签发连接(重构_规范连接, 重构_连接签名&, 基础数据::变化组&, 重构_结构回执&) const;
    friend class 重构_因果类;
    void 参加计入(基础数据::稳定码, 基础数据::稳定码, 基础数据::端点, 基础数据::变化组&) const;
    friend class 重构_场景类;
    bool 参加颜色(struct 重构_颜色参与&) const;
    void 登记概念(重构_颜色参与&) const;
    const 重构_状态类& 状态_;
public:
    explicit 重构_动态类(const 重构_状态类& 状态) noexcept : 状态_(状态) {}
    重构_原子动态结果 按码读取原子动态(重构_动态身份) const noexcept;
    重构_端态结果 核原子端态(重构_状态身份 前, 重构_状态身份 后) const noexcept;
};
} // namespace 海中鱼巣
