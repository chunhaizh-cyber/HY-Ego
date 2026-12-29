#pragma once
#include "结构.场景.h"

namespace 海中鱼巣 {
struct 重构_发生材料 {
    基础数据::稳定码 动态;
    重构_概念身份 实例概念;
    重构_场景身份 场景;
    重构_固定投影 必有条件, 结果;
};
struct 重构_发生结果 : 重构_结构回执 { std::optional<重构_发生材料> 信息; };
struct 重构_因果根身份 { 基础数据::稳定码 编码; };
struct 重构_因果根结果 : 重构_结构回执 { std::optional<重构_因果根身份> 根; };

// 按库由宿主持有，生命周期覆盖因果服务。
class 重构_因果根引用 final {
    friend class 重构_因果类;
    std::optional<重构_因果根身份> 绑定_;
public:
    重构_因果根引用() = default;
    重构_因果根引用(const 重构_因果根引用&) = delete;
    重构_因果根引用& operator=(const 重构_因果根引用&) = delete;
};
class 重构_因果类 final {
    新_基础数据集& 库_;
    重构_因果根引用& 引用_;
    std::array<基础数据::稳定码,3> 键_{};
    bool 就绪_ = false;
public:
    重构_因果类(新_基础数据集& 库, 重构_因果根引用& 引用) noexcept : 库_(库), 引用_(引用) {}
    重构_因果类(const 重构_因果类&) = delete;
    重构_发生结果 核发生输入(const 重构_场景类&, const 重构_尝试绑定&, const 重构_加工服务&,
        基础数据::稳定码 动态, std::span<const 重构_状态身份> 窗口) const noexcept;
    重构_因果根结果 初始化(重构_引导方式) noexcept;
    重构_因果根结果 读取组织根() const noexcept;
};
} // namespace 海中鱼巣
