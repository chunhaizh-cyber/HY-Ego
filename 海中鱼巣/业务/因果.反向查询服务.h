#pragma once
#include "../领域/结构.定键取证.h"


namespace 海中鱼巣 {
class 因果反向查询服务 final
{
    friend class 新_任务管理线程类;
    static struct 重构_逆推结果 逆推服务取得(const struct 重构_完成服务&,const struct 重构_管理承接结果&,
        const struct 重构_结算规则&,const struct 重构_结算数据&,const struct 重构_任务现态&) noexcept;
    因果反向查询服务() = delete;
public:
    static struct 重构_结构回执 核服务路径(const struct 重构_前驱环境&,const struct 重构_方法登记环境&,const struct 重构_服务筹办目标&,
        const struct 重构_取得工作材料&,struct 重构_服务路径&,基础数据::变化组* = nullptr) noexcept;
};
} // namespace 海中鱼巣
