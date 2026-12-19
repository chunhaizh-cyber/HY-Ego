#pragma once
#include "新_任务管理线程类.h"

namespace 海中鱼巣 {

// 仅由管理实例在原互斥内访问。定位用于复核，不替代领域读据。
struct 新学习激活管理 final {
    struct 预约 final {
        std::uint64_t 工作号;
        新学习激活定位 定位;
        std::uint64_t 代次;
    };
    bool 开放 = false;
    std::vector<新学习激活定位> 待核;
    std::optional<预约> 在途;
    新学习提示接收 合并(const 新学习激活定位&, std::uint64_t 容量) noexcept;
    void 附入(新任务工作请求&, const 新学习激活定位&, std::uint64_t 代次) noexcept;
    bool 同号(const 新任务工作请求&, std::uint64_t 代次) const noexcept;
    bool 仍适用(const 新任务工作请求&) const noexcept;
    void 释放(const 新任务工作请求&) noexcept;
    void 核收(const 新任务工作请求&, const 新学习激活回执*, 新学习迁移状态) noexcept;
    static bool 匹配(const 新任务工作处理结果&) noexcept;
    static 新学习迁移状态 交还(新_任务类&, const 新任务工作处理结果&, std::stop_token) noexcept;
};

} // namespace 海中鱼巣
