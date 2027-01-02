#pragma once
#include "../领域/结构.任务承接.h"
#include <array>

namespace 海中鱼巣 {
struct 重构_结算数据;
struct 重构_双根;
struct 重构_完成服务;
class 新_自我线程类 final {
    friend class 重构_停门装配;
    friend class 新_任务管理线程类;
    friend class 网页外设运行模块;
    static 重构_结构回执 告知能力(重构_服务查找回执&,const struct 重构_承接输入&,
        const struct 重构_方法登记环境&,const struct 重构_原句环境&,const struct 重构_原句结果&,
        const struct 重构_交往内容&,基础数据::变化组&,基础数据::稳定码&) noexcept;
    static 重构_结构回执 核收服务查找(重构_服务查找回执&,const 重构_服务筹办目标&,
        const 重构_取得工作材料&,const 重构_服务路径&,const struct 重构_承接输入&,
        const struct 重构_方法登记环境&,基础数据::变化组&) noexcept;
    static struct 重构_内窗结果 办理新库本窗(const struct 重构_窗口出站环境&,const struct 重构_承接输入&,
        const struct 重构_方法登记环境&,struct 重构_传输凭据*,const struct 重构_交互确认*) noexcept;
    static struct 重构_内窗结果 采用新库确认事件(class 网页外设运行模块&,const struct 网页对话框目标&,
        const struct 重构_承接输入&,const struct 重构_方法登记环境&) noexcept;
    static struct 重构_结构回执 判断原需求(const struct 重构_原句结果&,const struct 重构_完成服务&,
        const struct 重构_结算数据&,const struct 重构_任务现态&,struct 重构_完善候选&,const struct 重构_主体方法据* 关联=nullptr,基础数据::稳定码 发生={}) noexcept;
    static struct 重构_结构回执 采用本窗自述(const struct 重构_窗口出站环境&,
        const struct 重构_承接输入&,const struct 重构_方法登记环境&,
        const struct 重构_交往内容&,const struct 重构_原句结果&,bool&) noexcept;
    static struct 重构_结构回执 复核本窗自述(const struct 重构_窗口出站环境&,const struct 重构_方法登记环境&,
        const struct 重构_原句环境&,const struct 重构_交往内容&,struct 重构_原句结果&) noexcept;
    static struct 重构_结构回执 核原来话(const struct 重构_窗口出站环境&,const struct 重构_承接输入&,
        const struct 重构_方法登记环境&,基础数据::稳定码,基础数据::稳定码,struct 重构_交往内容&) noexcept;
    static struct 重构_取得承接结果 确认取得目标(const struct 重构_前驱环境&,struct 重构_调度工作域&,
        const struct 重构_调度读取&,const struct 重构_取得提议&) noexcept;
    static struct 重构_逆推结果 复核取得提议(const struct 重构_前驱环境&,struct 重构_调度工作域&,
        const struct 重构_调度读取&,const struct 重构_取得提议&) noexcept;
    static 重构_结构结论 复核本问等待(const 重构_完成服务&,const struct 重构_执行事实&,const struct 重构_任务现态&) noexcept;
    static 重构_结构结论 复核交付完成(const 重构_完成服务&,const struct 重构_执行事实&,const struct 重构_任务现态&) noexcept;
    static 重构_结构结论 复核同窗执行(const 重构_完成服务&,const 重构_执行冻结&,const struct 重构_引述成文&,
        const struct 重构_表达条件结果&,const struct 重构_执行事实*) noexcept;
    static 重构_结构结论 裁决主体关联(const 重构_完成服务&,const 重构_执行冻结&,const struct 重构_完善来源&) noexcept;
    static 重构_结构结论 裁决内部询问(const 重构_完成服务&,const 重构_执行冻结&) noexcept;
    static bool 核双根当前(const 重构_双根&,const 重构_完成服务&,std::array<std::uint64_t,2>&) noexcept;
    static bool 签交结算数据(const 重构_双根&,const 重构_完成服务&,重构_结算数据&) noexcept;
    新_自我线程类() = delete;
};
} // namespace 海中鱼巣
