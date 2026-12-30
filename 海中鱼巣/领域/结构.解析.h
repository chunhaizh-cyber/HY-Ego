#pragma once
#include "结构.子句.h"

namespace 海中鱼巣 {
struct 重构_解析输入 {
    重构_自然句身份 句;
    重构_材料身份 原文, 解析器, 规则, 分界依据;
    bool 无语境依赖 = false;
    std::vector<重构_分段> 分段;
    std::vector<重构_子句输入> 子句;
};
struct 重构_解析信息 {
    基础数据::稳定码 编码;
    重构_解析输入 内容;
    std::vector<重构_词出现> 词序;
    std::vector<重构_子句信息> 子句;
};
struct 重构_解析结果 : 重构_结构回执 { std::optional<重构_解析信息> 信息; };
struct 重构_片段候选 {
    重构_自然句身份 句;
    重构_材料身份 原文;
    重构_句界 范围;
    重构_词条身份 词条;
};
struct 重构_片段结果 : 重构_结构回执 { std::optional<重构_片段候选> 候选; };
class 重构_解析类 final {
    friend class 重构_关系实例类;
    const 重构_自然句类& 句_;
    const 重构_词条类& 词_;
    新_基础数据集& 库_;
    std::array<基础数据::稳定码,16> 键_{};
    bool 就绪_ = false;
    bool 核输入(const 重构_解析输入&, 重构_结构回执&) const;
public:
    重构_解析类(const 重构_自然句类& 句, const 重构_词条类& 词) noexcept
        : 句_(句), 词_(词), 库_(句.库_) {}
    重构_解析类(const 重构_解析类&) = delete;
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_片段结果 查询片段(重构_自然句身份,重构_材料身份 合同,重构_句界) const noexcept;
    重构_解析结果 保存首次完整解析(const 重构_解析输入&) const noexcept;
    重构_解析结果 读取当前解析(重构_自然句身份) const noexcept;
};
} // namespace 海中鱼巣
