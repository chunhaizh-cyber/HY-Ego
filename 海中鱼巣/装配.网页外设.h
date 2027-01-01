#pragma once

#include "业务/新_外设世界树类.h"
#include "界面/宿主.网页对话.h"
#include "领域/结构.窗口消息.h"
#include <memory>
#include <functional>
#include <optional>
#include <string_view>

namespace 海中鱼巣 {

struct 网页接收会话来源 final {
    std::optional<稳定编码> 接纳会话绑定人;
};
using 网页接收会话来源读取 = std::optional<网页接收会话来源> (*)(std::string_view);

// 组合根保证外设world存活到关闭返回；回调不借用普通应用上下文。
class 网页外设运行模块 final {
public:
    explicit 网页外设运行模块(新_外设世界树类&);
    ~网页外设运行模块();
    新世界初始化结果 初始化() noexcept;
    网页外设运行回调组 取得运行回调(网页接收会话来源读取 = nullptr);
    // 新建外设交互场景后在模块锁外调用一次（6120 §11.1）；启动宿主前设置。
    void 设置交互场景建立通知(void (*通知)(稳定编码) noexcept) noexcept;
    void 设置明确交互确认通知(void (*通知)(std::string_view, std::string_view) noexcept) noexcept;
    void 关闭() noexcept;
    网页外设运行模块(const 网页外设运行模块&) = delete;
    网页外设运行模块& operator=(const 网页外设运行模块&) = delete;
private:
    friend class 重构_停门装配;
    friend class 新_任务管理线程类;
    friend class 新_任务工作线程类;
    static bool 核对应队列(const 重构_窗口出站环境&,const 重构_内窗参与&,const struct 重构_表达配对&,
        基础数据::变化组&,struct 重构_表达条件结果&);
    重构_结构回执 核隔离单次(const 基础数据::库标识&,const struct 重构_引述成文&,
        const struct 重构_表达条件结果&,基础数据::变化组&,bool 只读) noexcept;
    std::uint64_t 预留同窗提交(基础数据::稳定码) noexcept;
    bool 有许可应答() noexcept;
    struct 本次原页 {
        重构_外设窗口 窗口;
        const 重构_窗口消息类* 消息{};
        重构_特征值类* 值{};
    };
    std::function<void()> 来话提示_;
    std::function<bool(基础数据::稳定码)> 收件提示_;
    重构_结构回执 重读收件原页(基础数据::稳定码,本次原页&) noexcept;
    std::function<bool(const 网页对话框目标&)> 确认提示_;
    网页外设运行回调组 绑定完整码(const struct 重构_承接输入&,const struct 重构_方法登记环境&);
    重构_结构回执 读取待核来话(std::vector<基础数据::稳定码>&) noexcept;
    重构_结构回执 重读新库来话(基础数据::稳定码,const struct 重构_承接输入&,
        const struct 重构_原句环境&,struct 重构_原句结果&,
        const struct 重构_方法登记环境&,const struct 重构_原句结果* 工作=nullptr,
        基础数据::变化组* 联收=nullptr,struct 重构_交往内容* 原窗=nullptr,本次原页* 读页=nullptr) noexcept;
    friend class 新_自我线程类;
    struct 重构_内窗结果 办理新库参与(const 网页对话框目标&,const struct 重构_承接输入&,
        const struct 重构_方法登记环境&,重构_传输凭据*,const 重构_交互确认*) noexcept;
    重构_内窗结果 新库本窗角色(const 网页对话框目标&,const 重构_承接输入&,
        const 重构_方法登记环境&,const 重构_交互确认&) noexcept;
    重构_窗口消息结果 新库来话(const 网页对话框目标&,const struct 重构_承接输入&,
        const struct 重构_方法登记环境&,重构_传输凭据) noexcept;
    网页外设运行模块(const 重构_窗口消息类&,const 重构_存在类&,const 重构_组成服务&,重构_特征值类&,const 重构_加工服务&);
    // 仅由原装配向真实宿主交付；模块关闭前必须排空渠道。
    重构_结构回执 新库会话(std::string_view 标识,bool 开始) noexcept;
    重构_外设窗口结果 新库确认页面(const 网页对话框目标&) noexcept;
    重构_交互确认结果 新库交互确认(const 网页对话框目标&,bool 提交) noexcept;
    重构_窗口消息结果 新库传输(const 网页对话框目标&,重构_传输凭据) noexcept;
    重构_窗口消息结果 新库领取(const 网页对话框目标&) noexcept;
    重构_窗口消息结果 新库收口(const 网页对话框目标&,const 重构_窗口消息结果& 领取,bool 完整写出) noexcept;
    friend class 接收需求认知服务;
    friend class 字段询问本能运行服务;
    friend class 字段询问语言服务;
    struct 重构_窗口消息结果 提交新库出站(const struct 重构_窗口出站环境&,
        const struct 重构_传输凭据&) noexcept;
    struct 实现;
    std::shared_ptr<实现> 实现_;
};

} // namespace 海中鱼巣
