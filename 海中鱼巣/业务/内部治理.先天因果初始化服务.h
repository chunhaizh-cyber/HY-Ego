#pragma once

#include <atomic>
#include <memory>
#include "../领域/动作概念.只读投影合同.h"
#include "../领域/新_因果公共类型.h"

namespace 海中鱼巣 {
class 新_动态类;
class 概念_存在类;
class 概念_特征类;

struct 内部治理先天初始化回执 final {
    新关系先天元数据 元数据;
    std::vector<稳定编码> 动作概念组;
    std::vector<新关系先天因果信息> 规则组;
};

struct 内部治理来源前驱初始化回执 final {
    新服务取得来源前驱元数据 元数据;
    std::vector<稳定编码> 动作概念组;
    std::vector<新来源前驱规则信息> 规则组;
};

// 只预置已实现的治理规律；不执行治理，不发表动作发生或任务结果。
struct 重构_来源核交;
struct 重构_结算规则;
struct 重构_方法登记环境;
class 重构_因果类;
class 内部治理先天因果初始化服务 final {
public:
    static 重构_来源核交 核交来源规则(const 重构_方法登记环境&,const 重构_结算规则&,
        const 重构_因果类&,bool) noexcept;
};
}
