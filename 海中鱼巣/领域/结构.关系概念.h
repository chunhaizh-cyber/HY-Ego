#pragma once
#include "结构.语言.h"
#include "结构.存在.h"

namespace 海中鱼巣 {
struct 重构_关系登记根 {
    基础数据::稳定码 组织根, 登记根, 归属边;
};
struct 重构_关系登记结果 : 重构_结构回执 {
    std::optional<重构_关系登记根> 信息;
};
struct 重构_关系定义身份 { 基础数据::稳定码 编码; };
struct 重构_基础定义 {
    重构_关系定义身份 身份;
    基础数据::稳定码 登记根, 登记边;
    重构_存在签名 签名;
};
struct 重构_定义结果 : 重构_结构回执 { std::optional<重构_基础定义> 信息; };
class 重构_关系概念类 final {
    重构_定义结果 基础(const 重构_存在类&, 重构_存在连接, bool,
        std::optional<重构_关系定义身份> = {}) const noexcept;
    const 重构_语言类& 语言_;
    重构_关系登记结果 登记(bool) const noexcept;
public:
    explicit 重构_关系概念类(const 重构_语言类& 语言) noexcept : 语言_(语言) {}
    重构_关系登记结果 建立或取得登记根() noexcept;
    重构_关系登记结果 读取登记根() const noexcept;
    重构_定义结果 建立或取得基础定义(const 重构_存在类&, 重构_存在连接) noexcept;
    重构_定义结果 读取基础定义(const 重构_存在类&, 重构_存在连接) const noexcept;
    重构_定义结果 按码获取基础定义(const 重构_存在类&, 重构_关系定义身份) const noexcept;
};
} // namespace 海中鱼巣
