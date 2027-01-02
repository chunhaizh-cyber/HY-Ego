#pragma once
#include "../领域/结构.场景.h"
#include "../领域/结构.关系概念.h"

namespace 海中鱼巣 {
struct 重构_类型组结果 : 重构_当前组结果 { bool 多候选=false; bool 仅单项=false; };

// R160：请求只允许已获完整读取权的指定整体。统计范围不代表场景内其它存在。
struct 重构_组成计数范围 {
    重构_尝试绑定 绑定;
    重构_存在身份 整体;
};
struct 重构_对象统计 {
    重构_基础定义 定义;
    重构_关系参数位 角色;
    std::vector<std::vector<重构_组成信息>> 分组;
    std::vector<重构_组成计数范围> 请求;
    std::int64_t 数量{};
    bool 跨组重叠{};
};
struct 重构_统计结果 : 重构_结构回执 { std::optional<重构_对象统计> 信息; };

// ARCH-L3 仅在给定存在的完整直属持有范围取材，不作关系求值或业务采用。
class 重构_世界树特征组合 final {
public:
    // 只读、无写权。调用方保留联证，采用前仍须重核。
    static 重构_统计结果 按直接组成统计对象(const 重构_关系概念类&,const 重构_存在类&,
        const 重构_组成服务&,重构_关系定义身份,重构_关系参数位,std::span<const 重构_组成计数范围>,
        基础数据::变化组&) noexcept;
    static 重构_类型组结果 读取直接类型组(const 重构_关系概念类&,const 重构_签发服务&,
        重构_关系定义身份,重构_存在身份,const 重构_特征概念类&,重构_非标量来源,
        std::optional<基础数据::稳定码>) noexcept;
};
}
