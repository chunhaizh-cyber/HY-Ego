#pragma once
#include "结构.定键.h"

namespace 海中鱼巣 {
enum class 重构_需求执行域 { 自我执行 = 1, 被认知 };
enum class 重构_目标形式 { 值 = 1, 变化方向 };
enum class 重构_目标方向 { 增加 = 1, 减少 };
struct 重构_需求目标布局 {
    基础数据::稳定码 主体{}, 目标节点{}, 信息类型{}, 特征类型{};
    重构_需求执行域 执行域{};
    std::optional<重构_目标形式> 形式;
    std::optional<基础数据::稳定码> 值域, 比较关系;
    std::optional<重构_目标方向> 方向;
};
struct 重构_目标布局结果 : 重构_结构回执 { std::optional<bool> 完整; };
class 重构_需求类 final {
    重构_登记定键 登记_;
    static 重构_结构结论 核登记(const 重构_登记节点&);
public:
    重构_结构回执 初始化登记(新_基础数据集&, 重构_引导方式) noexcept;
    重构_登记结果 发布(const 重构_登记节点&, const 重构_登记所有者*) const noexcept;
    重构_登记定位结果 按登记码定位(基础数据::稳定码) const noexcept;
    重构_登记定位结果 按来源项查询(基础数据::稳定码) const noexcept;
    重构_登记结果 按码读取(基础数据::稳定码, const 重构_登记所有者*) const noexcept;

    // 只核字段组合。适用性、准入及满足状态由需求所有者决定。
    static 重构_目标布局结果 核目标布局(const 重构_需求目标布局&) noexcept;
};
} // namespace 海中鱼巣
