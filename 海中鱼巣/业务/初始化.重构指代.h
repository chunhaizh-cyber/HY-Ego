#pragma once
#include "../领域/结构.指代.h"

namespace 海中鱼巣 {
struct 重构_指代批结果 : 重构_结构回执 {
    重构_材料结果 来源;
    std::array<重构_指代结果,6> 逐项;
    std::size_t 完成数{};
};
class 重构_指代初始化 final {
    static 重构_指代批结果 办理(重构_指代类&,const std::string*,重构_材料身份) noexcept;
public:
    static 重构_指代批结果 登记(重构_指代类&,const std::string& 原文) noexcept;
    static 重构_指代批结果 读取(重构_指代类&,重构_材料身份) noexcept;
};
} // namespace 海中鱼巣
