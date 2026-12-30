#pragma once
#include "结构.段落.h"

namespace 海中鱼巣 {
struct 重构_文章信息 {
    重构_文章身份 身份;
    重构_语言身份 语言;
    重构_材料身份 原文;
    std::vector<重构_段落信息> 段落;
};
struct 重构_文章结果 : 重构_结构回执 { std::optional<重构_文章信息> 信息; };
class 重构_文章类 final {
    friend class 重构_自然句类;
    friend class 接收需求认知服务;
    重构_文章结果 办接收(重构_材料身份,重构_语言身份,基础数据::稳定码,基础数据::变化组) const noexcept;
    新_基础数据集& 库_;
    const 重构_不可变材料类& 材料_;
    const 重构_语言类& 语言_;
    重构_段落类::键组 键_{};
    bool 就绪_ = false;
    bool 核来源(重构_材料身份, 重构_语言身份, 重构_条文&, 重构_结构回执&) const;
public:
    重构_文章类(新_基础数据集& 库, const 重构_不可变材料类& 材料, const 重构_语言类& 语言) noexcept
        : 库_(库), 材料_(材料), 语言_(语言) {}
    重构_文章类(const 重构_文章类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_文章结果 接收(重构_材料身份, 重构_语言身份) const noexcept;
    重构_文章结果 获取文章(重构_文章身份) const noexcept;
    重构_段落结果 获取段落(重构_段落身份) const noexcept;
};
} // namespace 海中鱼巣
