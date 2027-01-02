#pragma once

#include <memory>
#include <stop_token>
#include "../领域/本能字段询问.运行接口.h"
#include "../领域/新_本能函数集.h"

namespace 海中鱼巣 {class 接收需求认知服务; namespace 基础数据 {struct 变化组;}}
namespace 海中鱼巣 {
struct 重构_结构回执;
struct 重构_声明治理结果;
struct 重构_询问筹办据;
struct 重构_任务现态;
struct 重构_引述成文;
class 重构_方法登记;
struct 重构_方法登记环境;
struct 重构_登记方法身份;
struct 新任务因果子需求提议;
class 新_任务管理线程类;
struct 新服务反馈回执;
struct 新服务反馈授权;
class 新_世界树类; class 新_方法类;
class 新_需求类; class 新_存在类; class 新_特征类; class 新_动态类;
class 概念_存在类; class 概念_特征类;
class 新_语言类; class 新_自然语言世界树类;

// 问话入列并在语言场景建立“问题”，不解释回复、不写回需求；等待答案由任务按出站来源到自然语言世界检测（ASK-READ-SCENE v0.5 §3.2）。
class 字段询问本能运行服务 final {
    字段询问本能运行服务() = delete;
    friend class 新_自我线程类;
    friend class 新_本能函数集;
    static 新本能函数本次条件结果对 执行通用询问(const 方法参数场景&,struct 重构_询问调用&) noexcept;
    friend class 新_任务管理线程类;
    friend class 新_任务工作线程类;
    static 重构_声明治理结果 读写窗口声明(const 重构_方法登记环境&,bool,const 重构_登记方法身份&,基础数据::变化组*,重构_方法登记* = nullptr);
    static 重构_声明治理结果 读写询问声明(const 重构_方法登记环境&,bool,const 重构_登记方法身份&,基础数据::变化组*,重构_方法登记* = nullptr);
    static 重构_结构回执 联核询问筹办(const 重构_方法登记环境&,const 重构_任务现态&,
        const 重构_引述成文&,重构_询问筹办据&,基础数据::变化组*,重构_方法登记* = nullptr) noexcept;
    static struct 重构_表达承接结果 交付交往表达(const struct 重构_承接输入&,const class 重构_语言类&,
        const struct 重构_窗口出站环境&,const struct 重构_交往表达&,const 基础数据::变化组&) noexcept;
public:
    static 重构_结构回执 取得表达配对(const 重构_声明治理结果&,struct 重构_表达配对&) noexcept;
    static 重构_声明治理结果 核交窗口表达登记(const 重构_方法登记环境&,bool,
        const 重构_登记方法身份&) noexcept;
    static 重构_结构回执 核交询问筹办(const 重构_方法登记环境&,const 重构_任务现态&,
        const 重构_引述成文&,重构_询问筹办据&) noexcept;
    static 重构_声明治理结果 核交询问登记(const 重构_方法登记环境&,bool,
        const 重构_登记方法身份&) noexcept;
private:
    static struct 重构_窗口消息结果 提交新库出站(class 网页外设运行模块&,
        const struct 重构_窗口出站环境&, const struct 重构_承接输入&,const struct 重构_方法登记环境&,
        const struct 重构_原句环境&,const struct 重构_原句结果&,const struct 重构_引述成文&,
        const class 重构_任务承接&,const struct 重构_执行事实&,const struct 重构_入尾依据&) noexcept;
};

} // namespace 海中鱼巣
