#pragma once
#include "../领域/结构.语法.h"
#include "../领域/结构.表达模式.h"

namespace 海中鱼巣 {
struct 重构_语法签发结果 : 重构_结构回执 {
    std::optional<重构_规则组> 声明;
    std::vector<std::string> 所需基础编号;
    std::int64_t 当前行{};
};
struct 重构_句型签发结果 : 重构_结构回执 {
    std::optional<重构_句型组> 组;
    std::int64_t 当前行{};
};
struct 重构_模式签发结果 : 重构_结构回执 {
    std::optional<重构_模式组> 组;
    std::vector<std::string> 所求规则;
    std::int64_t 当前行{};
};
struct 重构_单值问式 {
    using 码=基础数据::稳定码;
    码 出处{},语种{},合同{};
    码 比较出处{},引介词{},相等词{},组织{},句型{},求助组织{};
    std::string 引介,比较面,求助引介;
    std::array<std::int64_t,5> 据行{}; // 目标、内嵌、主句、单位规则、SC
    std::array<码,4> 词{};
    std::array<std::string,4> 面{};
};
struct 重构_单值问式结果 : 重构_结构回执 {std::optional<重构_单值问式> 问式;};
class 重构_语法初始化 final {
public:
    static 重构_结构回执 核显式比较(const 重构_语言类&,重构_不可变材料类&,const 重构_词条类&,
        基础数据::稳定码,bool,重构_单值问式&,const class 重构_表达组织类&) noexcept;
    static 重构_单值问式结果 取单值问式(const 重构_语言类&,重构_不可变材料类&,const 重构_词条类&,重构_材料身份,bool 首建) noexcept;
    static 重构_结构回执 办理目标形式词义(const 重构_语言类&,重构_不可变材料类&,
        重构_词条类&,const class 重构_先天概念类&,基础数据::稳定码 范围,bool 首建,基础数据::稳定码& 相等词) noexcept;
    static 重构_模式结果 办理引述模式(重构_语法类& 语法,const 重构_表达模式类&,重构_不可变材料类&,
        重构_词条类&,const struct 重构_组织定义&,重构_材料身份 首建原文) noexcept;
    static 重构_结构回执 首建简单句(const 重构_语言类&,重构_不可变材料类&,重构_词条类&,
        const 重构_句型类&,重构_语法类&,重构_材料身份,const 重构_表达模式类&,
        重构_关系概念类&,const 重构_签发服务&) noexcept;
    static 重构_模式签发结果 签发二元模式(const 重构_语言类&,重构_不可变材料类&,重构_词条类&,
        const 重构_句型类&,const 重构_语法类&,重构_材料身份,const 重构_表达模式类* 子句=nullptr,重构_语法类* 首建规则=nullptr,bool 含入站=false) noexcept;
    static 重构_句型签发结果 签发二元陈述(const 重构_语言类&,重构_材料身份,bool 双=false,bool 含入站=false) noexcept;
    static 重构_语法签发结果 签发角色规则(const 重构_语言类&,const 重构_语法类&,重构_材料身份,
        std::span<const std::string> 所求={},const 重构_表达模式类* 子句=nullptr) noexcept;
    static 重构_语法签发结果 签发中文基础组(const 重构_语言类&, 重构_材料身份) noexcept;
};
} // namespace 海中鱼巣
