#pragma once
#include <string>
#include <string_view>

#include "../领域/方法.条件材料.h"
#include "../领域/服务对象.材料合同.h"

namespace 海中鱼巣
{
namespace 基础数据 { struct 变化组; }
struct 重构_声明治理结果;
struct 重构_方法登记环境;
struct 重构_登记方法身份;
class 重构_需求类;
struct 重构_双根服务;
struct 普通应用配置;
class 新_世界树类;
struct 新临时交互场景信息;
class 新_任务类;
class 新_动态类;

class 服务对象本能运行服务 final
{
    服务对象本能运行服务() = delete;
  public:
    static 重构_声明治理结果 核交服务对象登记(const 重构_方法登记环境&,重构_需求类&,
        const 重构_双根服务&,const 普通应用配置&,bool,const 重构_登记方法身份&) noexcept;
    static 重构_声明治理结果 核交交互者登记(const 重构_方法登记环境&,重构_需求类&,
        const 重构_双根服务&,const 普通应用配置&,bool,const 重构_登记方法身份&) noexcept;
  private:
    friend class 新_自我线程类;
    static bool 登记同窗服务(const struct 重构_窗口出站环境&,const struct 重构_承接输入&,
        const 重构_方法登记环境&,const struct 重构_内窗参与&,基础数据::稳定码,基础数据::稳定码,
        bool,struct 重构_结构回执&);
    static struct 重构_交互确认结果 获取新库已确认窗口交互事实(const struct 重构_窗口出站环境&,
        const struct 重构_承接输入&,const 重构_方法登记环境&,struct 重构_单例信息&,基础数据::变化组&) noexcept;
};
} // namespace 海中鱼巣
