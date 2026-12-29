#pragma once
#include "结构.语言.h"

namespace 海中鱼巣 {
struct 重构_关系登记根 {
    基础数据::稳定码 组织根, 登记根, 归属边;
};
struct 重构_关系登记结果 : 重构_结构回执 {
    std::optional<重构_关系登记根> 信息;
};
class 重构_关系概念类 final {
    const 重构_语言类& 语言_;
    重构_关系登记结果 登记(bool) const noexcept;
public:
    explicit 重构_关系概念类(const 重构_语言类& 语言) noexcept : 语言_(语言) {}
    重构_关系登记结果 建立或取得登记根() noexcept;
    重构_关系登记结果 读取登记根() const noexcept;
};
} // namespace 海中鱼巣
