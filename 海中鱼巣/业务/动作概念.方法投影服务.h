#pragma once
#include "../领域/动作概念.只读投影合同.h"
#include "../领域/结构.任务.h"

namespace 海中鱼巣 {
class 新_方法类;
class 新_任务类;
class 概念_存在类;
class 概念_特征类;
// 借用生命周期由组合根保证；只投影正式声明，不读取本次实参或写事实。
class 动作方法投影服务 final : public 动作方法定义只读提供者 {
    friend class 重构_停门装配;
    static 重构_结构回执 核交学习定义(新_基础数据集&,class 重构_方法类&,const class 重构_特征概念类&,
        class 重构_动态概念类&,const 重构_服务治理定义&,bool) noexcept;
    static 重构_结构回执 核交迁移定义(新_基础数据集&,const 重构_任务类&,class 重构_动态概念类&,
        const 重构_服务治理定义&,基础数据::稳定码,bool) noexcept;
public:
    动作方法投影服务(新_方法类&, const 新_任务类&,
        const 概念_存在类&, const 概念_特征类&,
        const 关系治理动作只读提供者* = nullptr) noexcept;
    // 语义投影与真实动作的冻结投影分开。无已登记关系时不合成定义。
    std::optional<动作概念定义> 读取先天取材投影(const 先天特征取材声明&) const;
    动作概念定义 读取动作方法投影(const 动作方法投影请求&) const override;
    bool 核验普通治理动作定义(const 动作概念定义&) const override;
private:
    新_方法类& 方法_;
    const 新_任务类& 任务_;
    const 概念_存在类& 存在概念_;
    const 概念_特征类& 特征概念_;
    const 关系治理动作只读提供者* 关系治理动作_;
};
}
