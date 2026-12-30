#pragma once
#include "../领域/结构.方法登记.h"
#include "初始化.重构双根.h"

namespace 海中鱼巣 {
struct 重构_声明核收项 {
    std::string_view 登记名;
    基础数据::稳定码 方法,虚拟存在,动作;
    重构_方法初态 首态;
};
struct 重构_声明核收结果 : 重构_结构回执 {
    std::optional<重构_概念回执> 类型失败;
    std::string_view 当前登记名;
    std::size_t 已发表数{},已核数{};
    std::optional<std::array<重构_声明核收项,9>> 已核;
};
// 仅核首次声明及未变更的治理首态，不能用于恢复已发生执行的治理史。
class 重构_本能声明初始化 final {
public:
    static 重构_声明核收结果 首建(const 重构_方法登记环境&,重构_需求类&,const 重构_双根服务&,const 普通应用配置&) noexcept;
    static 重构_声明核收结果 独读(const 重构_方法登记环境&,重构_需求类&,const 重构_双根服务&,const 普通应用配置&) noexcept;
};
}
