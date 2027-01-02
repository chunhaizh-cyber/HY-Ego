#pragma once
#include "../领域/结构.方法登记.h"
#include "初始化.重构双根.h"

namespace 海中鱼巣 {
struct 重构_声明治理项 {
    std::string_view 登记名;
    基础数据::稳定码 方法,虚拟存在,动作;
    重构_方法治理投影 治理;
    std::optional<重构_表达配对> 表达配对;
};
struct 重构_声明治理批结果 : 重构_结构回执 {
    std::optional<重构_概念回执> 类型失败;
    std::string_view 当前登记名;
    std::size_t 已发表数{},已核数{};
    std::optional<std::array<重构_声明治理项,11>> 已核;
};
// 独读仅交当前声明与同根治理事实，不授予执行资格，不从计数推定配对。
struct 重构_候选方法材料 {
    重构_登记节点 实树;
    std::vector<基础数据::稳定码> 可能结果,登记改变;
    bool 索引命中{};
    std::array<基础数据::稳定码,3> 治理状态{};
    std::array<std::optional<重构_准确值载体>,3> 当前{};
    bool operator==(const 重构_候选方法材料&) const = default;
};
struct 重构_候选材料结果 : 重构_结构回执 {
    std::optional<std::vector<重构_候选方法材料>> 全部;
};
class 重构_本能声明初始化 final {
public:
    static 重构_候选材料结果 独读涉及方法(const 重构_方法登记环境&,重构_需求类&,const 重构_双根服务&,
        const 普通应用配置&,基础数据::稳定码,bool 核全域=false) noexcept;
    static 重构_声明治理批结果 首建(const 重构_方法登记环境&,重构_需求类&,const 重构_双根服务&,const 普通应用配置&) noexcept;
    static 重构_声明治理批结果 独读(const 重构_方法登记环境&,重构_需求类&,const 重构_双根服务&,const 普通应用配置&) noexcept;
};
}
