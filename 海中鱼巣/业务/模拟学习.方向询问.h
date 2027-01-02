#pragma once
#include <memory>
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
