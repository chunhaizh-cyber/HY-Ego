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
class 新_世界树类; class 新_外设世界树类; class 新_方法类;
class 新_需求类; class 新_存在类; class 新_特征类; class 新_动态类;
class 概念_存在类; class 概念_特征类;
class 新_语言类; class 新_自然语言世界树类;

// 问话入列并在语言场景建立“问题”，不解释回复、不写回需求；等待答案由任务按出站来源到自然语言世界检测（ASK-READ-SCENE v0.5 §3.2）。
class 字段询问本能运行服务 final : public 新本能字段询问运行接口,
    public 新字段询问登记端口 {
public:
private:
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
    字段询问本能运行服务(新_世界树类&,新_外设世界树类&,新_方法类&,
        新_需求类&,新_存在类&,新_特征类&,新_动态类&,
        概念_存在类&,概念_特征类&,新_语言类&,新_自然语言世界树类&,
        std::shared_ptr<const 新字段询问语言接口>, 新_任务类* 表达任务所有者=nullptr,
        新_任务管理线程类* 管理=nullptr,稳定编码 完成服务={},接收需求认知服务* 认知=nullptr) noexcept;
    新服务反馈回执 准备服务反馈(const 新服务反馈授权&,std::stop_token);
    ~字段询问本能运行服务();
    bool 初始化(const 新字段询问登记配置&) noexcept;
    void 关闭() noexcept;
    std::optional<新字段询问登记配置> 读取登记材料() const noexcept override;
    新补问同窗副本读回 读取补问同窗副本(稳定编码 原接收消息) const override;
    新主动登记同窗读回 读取主动登记同窗(稳定编码 自我, 稳定编码 服务对象, 稳定编码 登记状态) const override;
    新方法建立结果 登记通用询问方法() noexcept override;
    新方向比较读回 读取方向比较(const 新学习来源&) const override;
    新方法建立结果 确保窗口表达方法登记(const 新方法知识建立请求&) noexcept override;
    新字段表达需求发布结果 准备服务取得表达(const 新任务因果子需求提议&,稳定编码 自我,std::stop_token,std::optional<稳定编码> 来话);
    新本能函数本次条件结果对 执行通用询问(const 方法参数场景&) override;
    新本能函数本次条件结果对 执行窗口表达(const 方法参数场景&) override;
    新字段询问答案读回 读取执行问题答案(稳定编码) const noexcept override;
    新字段询问答案读回 取得执行问题答案(稳定编码) noexcept override;
    std::optional<新表达结构组织结果> 组织询问含义(
        const 新正式字段询问目标&,const 新字段询问材料&) const override;
    新字段询问材料读回 读取询问材料(const 方法参数场景&) const override;
    新字段询问文字结果 生成询问文字(const 新正式字段询问目标&) const override;
    新字段询问文字结果 生成已组织询问文字(
        const 新正式字段询问目标&,const 新表达结构组织结果&) const override;
    新字段询问文字结果 生成需求信息询问文字(const 新字段询问材料&) const;
    bool 已请求停止() const noexcept override;
    稳定编码 建立输出动作(const 方法参数场景&,const 新字段询问材料&) override;
    新出站表达留档状态 留档出站具体表达(const 方法参数场景&,
        const 新字段询问材料&,稳定编码,const 新字段询问文字结果&) override;
    新字段询问问题建立读回 建立出站问题(const 方法参数场景&,const 新字段询问材料&,稳定编码) override;
    std::optional<新字段询问入列读回> 提交询问输出(const 方法参数场景&,
        const 新字段询问材料&,稳定编码,稳定编码,std::string_view) override;

private:
    static struct 重构_窗口消息结果 提交新库出站(class 网页外设运行模块&,
        const struct 重构_窗口出站环境&, const struct 重构_承接输入&,const struct 重构_方法登记环境&,
        const struct 重构_原句环境&,const struct 重构_原句结果&,const struct 重构_引述成文&,
        const class 重构_任务承接&,const struct 重构_执行事实&,const struct 重构_入尾依据&) noexcept;
    新字段询问材料读回 读取字段来源(const 方法参数场景&,std::optional<新补问同窗副本读回>*) const;
    新补问同窗副本读回 读取已租用同窗副本(稳定编码 原接收消息, std::optional<稳定编码> 限定原角色) const;
    struct 实现;
    std::unique_ptr<实现> 实现_;
};

} // namespace 海中鱼巣
