#pragma once
#include "../领域/结构.场景.h"

namespace 海中鱼巣 {
// ARCH-L3 具名场景成员综合；无独立数据、身份或缓存。
class 重构_世界树成员组合 final {
    static 重构_成员结果 读取(const 重构_场景类&, const 重构_存在类&,
        const 重构_尝试绑定&, std::span<const 重构_场景身份>,
        std::optional<重构_存在身份>, 重构_成员范围) noexcept;
public:
    static 重构_成员结果 建立本地空成员(重构_场景类&, const 重构_存在类&,
        const 重构_尝试绑定&, std::span<const 重构_场景身份>) noexcept;
    static 重构_成员结果 核本地成员(const 重构_场景类&, const 重构_存在类&,
        const 重构_尝试绑定&, std::span<const 重构_场景身份>, 重构_存在身份) noexcept;
    // 含子树要求调用方已获整个绑定子树的读取权。
    static 重构_成员结果 读取本地成员范围(const 重构_场景类&, const 重构_存在类&,
        const 重构_尝试绑定&, 重构_成员范围) noexcept;
};
}
