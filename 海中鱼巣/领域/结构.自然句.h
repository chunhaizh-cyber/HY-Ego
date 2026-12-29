#pragma once
#include "结构.文章.h"

namespace 海中鱼巣 {
struct 重构_自然句身份 { 基础数据::稳定码 编码; };
struct 重构_句界 {
    std::int64_t 起始, 结束;
    bool operator==(const 重构_句界&) const = default;
};
struct 重构_自然句信息 {
    重构_自然句身份 身份;
    重构_段落身份 段落;
    重构_材料身份 原文;
    重构_语言身份 语言;
    基础数据::稳定码 组成边;
    std::int64_t 序号;
    重构_句界 范围;
};
struct 重构_句组结果 : 重构_结构回执 {
    std::optional<std::vector<重构_自然句信息>> 组成;
};
struct 重构_自然句结果 : 重构_结构回执 { std::optional<重构_自然句信息> 信息; };

class 重构_自然句类 final {
    friend class 重构_解析类;
    重构_文章类& 文章_;
    新_基础数据集& 库_;
    std::array<基础数据::稳定码,4> 键_{};
    bool 就绪_ = false;
    bool 读句(const 重构_段落信息&, std::optional<std::int64_t>,
        std::vector<重构_自然句信息>&, 重构_结构回执&) const;
public:
    explicit 重构_自然句类(重构_文章类& 文) noexcept;
    重构_自然句类(const 重构_自然句类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_句组结果 保存组成(重构_段落身份, 重构_材料身份, std::span<const 重构_句界>) const noexcept;
    重构_句组结果 读取组成(重构_段落身份) const noexcept;
    重构_自然句结果 获取自然句(重构_自然句身份) const noexcept;
};
} // namespace 海中鱼巣
