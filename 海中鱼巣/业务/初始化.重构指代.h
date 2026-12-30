#pragma once
#include "../领域/结构.名称.h"

namespace 海中鱼巣 {
struct 重构_指代词面 {
    std::int64_t 行{},起始{},结束{};
    std::string 文本;
};
struct 重构_指代批结果 : 重构_结构回执 {
    重构_材料结果 来源;
    std::array<重构_指代结果,6> 逐项;
    std::array<重构_指代词面,6> 词面;
    std::size_t 完成数{};
};
struct 重构_指代名称项 {
    重构_材料结果 词面;
    重构_词条结果 词条;
    重构_名称结果 名称;
};
struct 重构_指代名称批结果 : 重构_结构回执 {
    重构_指代批结果 声明;
    重构_先天来源结果 来源;
    std::array<重构_指代名称项,6> 逐项;
    std::size_t 完成数{};
};
class 重构_指代初始化 final {
    static 重构_指代名称批结果 办理名称(重构_名称类&,重构_词条类&,重构_材料身份,bool) noexcept;
    static 重构_指代批结果 办理(const 重构_指代类&,const std::string*,重构_材料身份) noexcept;
public:
    static 重构_指代名称批结果 登记名称(重构_名称类& 名,重构_词条类& 词,重构_材料身份 文) noexcept {
        return 办理名称(名,词,文,true);
    }
    static 重构_指代名称批结果 读取名称(重构_名称类& 名,重构_词条类& 词,重构_材料身份 文) noexcept {
        return 办理名称(名,词,文,false);
    }
    static 重构_指代批结果 登记(重构_指代类&,const std::string& 原文) noexcept;
    static 重构_指代批结果 读取(const 重构_指代类&,重构_材料身份) noexcept;
};
} // namespace 海中鱼巣
