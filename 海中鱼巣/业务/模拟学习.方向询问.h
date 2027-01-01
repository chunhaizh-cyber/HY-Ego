#pragma once
#include "模拟学习.服务.h"

namespace 海中鱼巣 {
新定向学习结束材料 学习通用询问(新_方法类&,const 新_存在类&,const 概念_存在类&,
    稳定编码,const 新方法信息&,const 新学习查找回执*,
    const std::function<bool()>& 停止);
}

namespace 海中鱼巣 {
struct 重构_询问筹办据;
struct 重构_引述成文;
struct 重构_结构回执;
// 私有签发。回执只活到本次方法发布独读，不能序列化或由调用者补值。
class 重构_询问模拟 final {
    friend class 新_任务管理线程类;
    friend class 重构_方法登记;
    重构_询问模拟()=default;
    static 重构_结构回执 运行(const 重构_询问筹办据&,const 重构_引述成文&,
        std::shared_ptr<const 重构_询问模拟>&) noexcept;
    std::shared_ptr<const 重构_询问筹办据> 原_;
    std::shared_ptr<const struct 重构_隔离条件> 实_;
};
}
