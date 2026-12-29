#pragma once
#include "结构.自然句.h"
#include "结构.词条.h"

namespace 海中鱼巣 {
struct 重构_分段 {
    重构_句界 原文范围;
    std::optional<重构_词条身份> 词条; // 无值仅表示调用方已确认的分隔
};
struct 重构_词出现 {
    基础数据::稳定码 编码;
    重构_词条身份 词条;
    重构_句界 原文范围;
};
class 重构_词出现类 final {
    friend class 重构_解析类;
    static bool 核序列(const 重构_自然句信息&, std::span<const 重构_分段>,
        const 重构_不可变材料类&, const 重构_词条类&, 重构_结构回执&);
};
} // namespace 海中鱼巣
