#pragma once
#include <memory>
#include <string_view>
#include "../领域/方法.条件材料.h"
#include "../领域/服务要求.材料合同.h"
#include "../领域/本能需求.运行接口.h"

namespace 海中鱼巣 {
#ifdef HY_EGO_DEBUG_LOG_NEW_DEMAND_STARTUP
// 诊断暂存不做I/O；装配层释放上下文锁后统一输出，不参与业务裁决。
void 暂存新需求启动观察(std::wstring_view 模块, std::wstring_view 入口,
    std::wstring_view 内容) noexcept;
void 输出新需求启动观察() noexcept;
#endif
class 新_世界树类;
class 新_动态类;
class 新_任务类;
class 服务对象需求发布服务;
class 新本能需求运行接口;

// 只落实参数中的既有需求D；不建立D、不承接自我需求，不建立任务。
struct 重构_方法登记环境;
struct 重构_登记方法身份;
struct 重构_补全治理结果;
struct 重构_声明治理结果;
struct 重构_补全筹办据;
struct 重构_结构回执;
class 服务对象新需求本能运行服务 final : public 新服务对象新需求本能端口,
    public 新本能需求任务参数工厂,
    public std::enable_shared_from_this<服务对象新需求本能运行服务> {
public:
    static 重构_声明治理结果 核交对象需求登记(const 重构_方法登记环境&,bool,
        const 重构_登记方法身份&) noexcept;
private:
    static 重构_声明治理结果 办主体声明(class 重构_方法登记&,bool,const 重构_登记方法身份&,基础数据::变化组*);
    friend class 新_任务管理线程类;
    static 重构_结构回执 执行引用落实(const 重构_方法登记环境&,class 重构_任务承接&,
        const struct 重构_窗口出站环境&,const struct 重构_交往内容&,const struct 重构_主体方法据&,
        struct 重构_完善来源&,struct 重构_执行事实&,基础数据::稳定码,基础数据::稳定码&) noexcept;
    static 重构_结构回执 核交主体筹办(const 重构_方法登记环境&,const struct 重构_取得工作材料&,
        const struct 重构_原句结果&,const struct 重构_交往内容&,const struct 重构_窗口出站环境&,
        基础数据::变化组&,struct 重构_主体方法据&) noexcept;
public:
    static 重构_结构回执 核交补全筹办(const 重构_方法登记环境&,重构_补全筹办据&) noexcept;
    static 重构_补全治理结果 核交补全登记(const 重构_方法登记环境&,bool 建立,
        const 重构_登记方法身份& 方法) noexcept;
    ~服务对象新需求本能运行服务();
    服务对象新需求本能运行服务(const 服务对象新需求本能运行服务&) = delete;
    服务对象新需求本能运行服务& operator=(const 服务对象新需求本能运行服务&) = delete;
    bool 初始化(const 新服务对象新需求配置&) noexcept;
    bool 恢复正式登记(const 新服务对象新需求配置&, 基础数据::稳定码 方法节点) noexcept;
    bool 关闭() noexcept;
    std::optional<新服务对象新需求配置> 读取登记材料() const noexcept override;
    新方法建立结果 确保方法登记(const 新方法知识建立请求&) noexcept override;
    新方法建立结果 确保补全指定需求登记(const 新方法知识建立请求&) noexcept override;
    新本能函数本次条件结果对 读取补全指定需求(const 方法参数场景&) noexcept override;
    std::shared_ptr<新本能需求运行接口> 建立参数操作提供者(
        基础数据::稳定码 方法节点, const std::vector<新方法参数角色绑定>& 参数,
        基础数据::稳定码 动作场景, 基础数据::稳定码 动作主体, 基础数据::稳定码 动作来源);
    新方法参数场景结果 建立执行参数场景(
        基础数据::稳定码 方法节点, std::vector<新方法参数角色绑定> 参数,
        基础数据::稳定码 动作场景, 基础数据::稳定码 动作主体, 基础数据::稳定码 动作来源);
    bool 支持任务方法(基础数据::稳定码 方法节点) const noexcept override;
    新本能已发布需求核验结果 核验任务新需求结果(
        基础数据::稳定码,const 新本能已发布需求结果&) const noexcept override;
    std::shared_ptr<新本能需求运行接口> 建立任务参数操作提供者(
        const 新本能需求任务参数请求&) override;
    新方法参数场景结果 建立任务参数场景(
        const 新本能需求任务参数请求&,
        const 新内部治理对象读取接口*,
        std::optional<新方法任务成员绑定>) override;
    // 外层工厂固定K/X记录来源；执行只消费场景能力及未完成发布的临时恢复材料。
    新本能函数本次条件结果对 执行(const 方法参数场景&) noexcept override;
private:
    struct 实现;
    std::unique_ptr<实现> 实现_;
};
} // namespace 海中鱼巣
