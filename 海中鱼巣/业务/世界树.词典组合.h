#pragma once
#include "世界树.引用组合.h"
#include "../领域/结构.词典记录.h"

namespace 海中鱼巣 {
struct 重构_词典读口 {
    const 重构_词典记录类& 记录;
    const 重构_存在类& 存在;
    const 重构_组成服务& 服务;
    const 重构_特征值类& 值;
};
// 原调用的检索与新回执复核分开，前者不打开词典，不以现包重算历史。
class 重构_世界树词典组合 final {
    using 码=基础数据::稳定码;
    static 重构_查询结果 取(const 重构_词典读口&,码,码,const 重构_查询来源*,
        const 重构_查询记录*) noexcept;
public:
    static 重构_查询结果 按调用读取(const 重构_词典读口&,const 重构_查询来源&) noexcept;
    static 重构_查询结果 按记录读取(const 重构_词典读口&,码) noexcept;
    static 重构_查询结果 按义项读取(const 重构_词典读口&,码) noexcept;
    static 重构_查询结果 核原回执(const 重构_词典读口&,const 重构_查询记录&) noexcept;
};
}