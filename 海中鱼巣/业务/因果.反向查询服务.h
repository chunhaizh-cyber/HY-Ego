#pragma once
#include "../领域/因果反向查询.数据.h"
#include "../领域/语言分界.数据.h"
#include "../领域/因果筹办.只读合同.h"

namespace 海中鱼巣
{
class 新_因果类;
class 新方法步骤实证;
class 新_语言类;
class 新_特征值类;
class 新_词类;
class 新_特征类;
class 概念_存在类;
class 概念_动态类;
class 新_动态类;
class 新_存在类;
class 新_场景类;

class 因果反向查询服务 final
{
    friend class 新_任务管理线程类;
    static struct 重构_逆推结果 逆推服务取得(const struct 重构_完成服务&,const struct 重构_管理承接结果&,
        const struct 重构_结算规则&,const struct 重构_结算数据&,const struct 重构_任务现态&) noexcept;
  public:
    因果反向查询服务(const 新_因果类 &, const 新_特征类 &, const 概念_特征类 &, const 概念_存在类 &,
                     const 概念_动态类 &, const 新_动态类 &, const 新_存在类 &,
                     const 新_场景类 &, const 新治理参与者读取接口 * = nullptr) noexcept;
    // 从已计数发生中核对动作与原子结果的真实联系，未取得匹配证据时返回空组。
    特征概念规则状态 读取发生时序(稳定编码 具体因果, const 新_状态类&,
        std::vector<新因果发生时序>&,std::vector<基础联合节点快照>&) const;
    // 本次材料事实的有向依赖，不混入普通存在或已计数的因果规律。
    static 新语言分界调用结果<std::vector<新语言分界材料信息>> 读取语言范围前提(
        const 新_语言类&,const 新_特征值类&,const 新_词类&,稳定编码 范围,
        稳定编码 输出特征,稳定编码 输入,std::vector<基础联合节点快照>&);
    新语言分界调用结果<std::vector<std::uint32_t>> 读取步骤对应(
        const 新_语言类&,const 新_特征值类&,const 新_词类&,const 新_状态类&,
        稳定编码 前执行,稳定编码 后执行,新方法步骤实证* 实证=nullptr) const;
    反向因果查询结果 查询(const 反向因果查询请求 &) const noexcept;
    新因果筹办读回 查询筹办(const 新因果筹办请求 &) const;

  private:
    const 新_因果类 &因果服务_;
    const 新_特征类 &特征服务_;
    const 概念_特征类 &特征概念服务_;
    const 概念_存在类 &存在概念服务_;
    const 概念_动态类 &动态概念服务_;
    const 新_动态类 &动态服务_;
    const 新_存在类 &存在服务_;
    const 新_场景类 &场景服务_;
    const 新治理参与者读取接口 *治理参与者_ = nullptr;
};
} // namespace 海中鱼巣
