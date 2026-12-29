#pragma once
#include "结构.存在.h"

namespace 海中鱼巣 {
struct 重构_世界类型身份 {
    基础数据::稳定码 编码;
    bool operator==(const 重构_世界类型身份&) const = default;
};
struct 重构_场景身份 { 基础数据::稳定码 编码; };
struct 重构_世界登记 {
    重构_世界类型身份 现实, 自然语言, 内部治理, 模拟, 抽象, 外设;
};
struct 重构_世界根信息 {
    重构_场景身份 场景, 全局根;
    重构_世界类型身份 类型;
    重构_零特征身份 身份;
    基础数据::稳定码 挂接;
};
struct 重构_世界结果 : 重构_结构回执 {
    std::optional<重构_世界根信息> 信息;
};
struct 重构_场景引导结果 : 重构_结构回执 {
    std::optional<重构_场景身份> 全局根;
    std::optional<重构_世界登记> 登记;
    std::array<重构_结构回执, 3> 首三世界;
};

class 重构_场景类 final {
    新_基础数据集& 库_;
    const 重构_存在类& 存在_;
    std::array<基础数据::稳定码, 13> 键_{};
    bool 就绪_ = false;
    bool 核全局(重构_结构回执&) const;
    重构_世界结果 世界(const 重构_世界类型身份&, bool 建立) const noexcept;
public:
    重构_场景类(新_基础数据集& 库, const 重构_存在类& 存在) noexcept : 库_(库), 存在_(存在) {}
    重构_场景类(const 重构_场景类&) = delete;
    重构_场景类& operator=(const 重构_场景类&) = delete;
    重构_场景引导结果 系统引导(重构_引导方式) noexcept;
    重构_世界结果 按需引导(const 重构_世界类型身份&) noexcept;
    重构_世界结果 查询世界根(const 重构_世界类型身份&) const noexcept;
    重构_世界结果 读取世界根(const 重构_场景身份&) const noexcept;
    std::optional<重构_场景身份> 全局根引用() const noexcept;
};
} // namespace 海中鱼巣
