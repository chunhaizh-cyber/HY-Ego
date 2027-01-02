#pragma once


namespace 海中鱼巣 {
namespace 基础数据 { struct 变化组; }
struct 重构_完成服务结果;
struct 重构_服务治理结果;
struct 重构_先天因果核交结果;
class 重构_因果类;
class 重构_动态概念类;
class 重构_任务类;
class 重构_需求类;
struct 重构_双根服务;
struct 普通应用配置;
class 服务值结算本能运行服务 final {
    服务值结算本能运行服务() = delete;
    friend class 重构_任务承接;
    friend class 重构_停门装配;
    friend class 新_任务管理线程类;
    static 重构_先天因果核交结果 核交先天因果(const 重构_任务类&,重构_需求类&,const 重构_双根服务&,
        const 普通应用配置&,const 重构_服务治理结果&,const 重构_动态概念类&,const 重构_因果类&,bool) noexcept;
    static 重构_服务治理结果 核交治理定义(const 重构_任务类&,重构_需求类&,const 重构_双根服务&,
        const 普通应用配置&,bool) noexcept;
    static 重构_完成服务结果 办首子(重构_需求类&,const 重构_双根服务&,const 普通应用配置&,bool,
        基础数据::变化组* = nullptr) noexcept;
public:
    static 重构_完成服务结果 首建完成服务需求(重构_需求类&,const 重构_双根服务&,const 普通应用配置&) noexcept;
    static 重构_完成服务结果 独读完成服务需求(重构_需求类&,const 重构_双根服务&,const 普通应用配置&) noexcept;
};
} // namespace 海中鱼巣
