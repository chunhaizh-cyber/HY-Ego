#pragma once
#include "自我.学习材料子项.h"

namespace 海中鱼巣 {
struct 新学习查找反馈 final {
    static bool 核对条件候选(const 新任务筹办处理结果&, const 新学习查找回执&);
    std::optional<新自我消息处理状态> 推进(新自我消息处理结果&, const 新学习交接上下文&,
        新_自我工作线程类&,新_任务管理线程类&,新_方法类&,std::stop_token,
        const std::function<bool(const 新词典学习发现&)>&,
        const std::function<bool(const 新方法学习请求&)>&,
        const std::function<std::optional<bool>(const 新缺失方法信息&,新学习记录标识,稳定编码)>&,
        const std::function<新自我筹办裁决接收状态(const 新自我筹办裁决&)>&);
    bool 退出核收(新_自我工作线程类&);
    std::shared_ptr<新学习查找反馈> 退出下一项;
private:
    friend std::optional<新自我消息处理状态> 推进材料子项(新学习查找反馈&, const 新任务筹办处理结果&,
        const 新学习交接上下文&, 新_自我工作线程类&, std::stop_token);
    std::optional<新学习来源交接> 子项交接;
    稳定编码 已交子项{};
    新学习治理状态 子项处理=新学习治理状态::未就绪;
    std::optional<新学习子项来源> 待读来源;
    新学习取材请求 请求;
    std::shared_future<std::shared_ptr<const 新学习取材结果>> 在途;
    std::optional<新自我筹办裁决> 待交;
    std::optional<新缺失方法登记请求> 未明;
    std::optional<新学习记录标识> 已交方法;
};
} // namespace 海中鱼巣
