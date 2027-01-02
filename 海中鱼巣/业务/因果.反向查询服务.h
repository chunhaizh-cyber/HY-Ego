#pragma once


namespace 海中鱼巣 {
class 因果反向查询服务 final
{
    friend class 新_任务管理线程类;
    static struct 重构_逆推结果 逆推服务取得(const struct 重构_完成服务&,const struct 重构_管理承接结果&,
        const struct 重构_结算规则&,const struct 重构_结算数据&,const struct 重构_任务现态&) noexcept;
    因果反向查询服务() = delete;
};
} // namespace 海中鱼巣
