#pragma once
#include "结构.词出现.h"

namespace 海中鱼巣 {
struct 重构_场景候选 {
    重构_场景身份 目标;
    重构_材料身份 来源;
};
struct 重构_子句输入 {
    std::int64_t 起始词, 结束词;
    重构_材料身份 原子结构定义;
    std::optional<重构_场景候选> 候选;
};
struct 重构_子句信息 {
    基础数据::稳定码 编码;
    重构_子句输入 定义;
    std::vector<重构_词出现> 局部词序;
};
class 重构_子句类 final {
    friend class 重构_解析类;
    static bool 核子句(const 重构_子句输入&, std::size_t, const 重构_不可变材料类&,
        const 重构_场景类&, 重构_结构回执&);
};
} // namespace 海中鱼巣
