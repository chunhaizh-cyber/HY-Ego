#pragma once
#include "../领域/结构.任务承接.h"
#include "../领域/本能需求.运行接口.h"

namespace 海中鱼巣 {
struct 重构_原句结果;
// 样例只在本次调度中交接。现实命中、动作和持有均不能从此回执取得。
class 重构_主体取样 final {
    friend class 新_任务管理线程类;
    friend class 重构_方法登记;
    friend class 服务对象新需求本能运行服务;
    struct 样例;
    重构_主体方法据 源_;
    重构_单值重述材料 版本_;
    基础数据::稳定码 来话_{},登记_{};
    重构_主体取样()=default;
    static 重构_结构回执 运行(const 重构_主体方法据&,const 重构_原句结果&,
        std::shared_ptr<const 重构_主体取样>&) noexcept;
};
}
