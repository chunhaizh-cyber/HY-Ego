#pragma once
#include "新_任务管理线程类.h"
#include <map>

namespace 海中鱼巣 {
// 只在原管理互斥内维护。仅存调度进度与当前轮读据，正式状态仍从任务所有者读取。
struct 新学习查找管理 final {
    enum class 阶段 { 预留, 待核, 就绪, 查找中, 待反馈, 等待, 保留原工作 };
    struct 进度 {
        新学习查找定位 定位;
        阶段 当前=阶段::预留;
        std::shared_ptr<const 新学习查找回执> 材料;
        std::uint64_t 工作号=0;
        bool 已提醒=false;
        std::int64_t 检查就绪微秒{};
    };
    std::map<std::uint64_t,进度> 项;
    std::uint64_t 游标=0;
    bool 先查=false;
    void 预留(const 新学习激活定位&);
    bool 激活交回(const 新学习激活定位&,新学习迁移状态,const 新学习激活回执*) noexcept;
    void 加入轮转(std::vector<新任务调度定位>&) const;
    bool 匹配(const 新任务工作处理结果&) const noexcept;
    static bool 定位方向来源(新学习查找定位&,const 新学习激活读据&,新学习激活定位) noexcept;
    static void 更新修订(进度&,const 新学习查找回执&);
    static bool 需退回(新学习激活读取状态) noexcept;
};
} // namespace 海中鱼巣
