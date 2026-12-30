#pragma once
#include "../领域/结构.解析.h"
#include "../领域/结构.表达模式.h"

namespace 海中鱼巣 {
struct 重构_词序证据 {
    重构_句界 范围;
    重构_片段证据 片段;
    std::vector<重构_句界> 未覆盖;
};
struct 重构_词序取材结果 : 重构_结构回执 { std::optional<重构_词序证据> 信息; };

struct 重构_匹配片 {
    重构_模式记录 模式;
    重构_句型记录 句型;
    std::array<重构_词出现,2> 逻辑;
    // 入站需要按 H、E 和后续 C、可选 V 交付。仅词出现，未作所指采用。
    std::vector<重构_词出现> 后续;
};
struct 重构_当前词序 {
    重构_自然句信息 句;
    重构_解析信息 析;
    std::vector<重构_匹配片> 候选;
};
struct 重构_单句匹配 : 重构_结构回执 { std::optional<重构_当前词序> 信息; };
class 重构_词序取材 final {
public:
    static 重构_单句匹配 按当前解析(const 重构_解析类&,const 重构_表达模式类&,
        重构_自然句身份,基础数据::变化组&) noexcept;
    // 只给指定原文内可供解释的词面及名称，不裁决词界、词义或有效分界。
    static 重构_词序取材结果 读取(const 重构_解析类&,const 重构_名称类&,
        重构_自然句身份,重构_材料身份 合同,重构_句界 范围,std::size_t 区间预算) noexcept;
};
} // namespace 海中鱼巣
