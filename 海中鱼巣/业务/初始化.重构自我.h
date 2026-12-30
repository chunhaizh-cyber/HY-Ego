#pragma once
#include "../领域/结构.场景.h"

namespace 海中鱼巣 {
// 仅初始化所有者签发角色及首次值。存量恢复仍需双根目标同一性核收。
class 重构_自我初始化 final {
    friend class 重构_双根初始化;
    static 重构_单例结果 办(const 重构_存在类&, const 重构_组成服务&,
        const 重构_特征值类&, 重构_场景身份, bool, 基础数据::变化组* = nullptr) noexcept;
public:
    static 重构_单例结果 首建(const 重构_存在类&, const 重构_组成服务&,
        const 重构_特征值类&, 重构_场景身份) noexcept;
    static 重构_单例结果 独读(const 重构_存在类&, const 重构_组成服务&,
        const 重构_特征值类&, 重构_场景身份) noexcept;
};
} // namespace 海中鱼巣
