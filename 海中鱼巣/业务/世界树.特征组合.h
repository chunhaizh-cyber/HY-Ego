#pragma once
#include "../领域/结构.关系概念.h"

namespace 海中鱼巣 {
struct 重构_类型组结果 : 重构_当前组结果 { bool 多候选=false; bool 仅单项=false; };

// ARCH-L3 仅在给定存在的完整直属持有范围取材，不作关系求值或业务采用。
class 重构_世界树特征组合 final {
public:
    static 重构_类型组结果 读取直接类型组(const 重构_关系概念类&,const 重构_签发服务&,
        重构_关系定义身份,重构_存在身份,const 重构_特征概念类&,重构_非标量来源,
        std::optional<基础数据::稳定码>) noexcept;
};
}
