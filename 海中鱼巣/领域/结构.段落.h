#pragma once
#include "结构.语言.h"

namespace 海中鱼巣 {
struct 重构_文章身份 { 基础数据::稳定码 编码; };
struct 重构_段落身份 { 基础数据::稳定码 编码; };
struct 重构_段落信息 {
    重构_段落身份 身份;
    重构_文章身份 文章;
    基础数据::稳定码 组成边;
    std::int64_t 序号, 起始, 结束;
    重构_材料身份 原文;
    重构_语言身份 语言;
};
struct 重构_段落结果 : 重构_结构回执 { std::optional<重构_段落信息> 信息; };
class 重构_段落类 final {
    friend class 重构_文章类;
    using 键组 = std::array<基础数据::稳定码,10>;
    using 区间 = std::pair<std::int64_t,std::int64_t>;
    static std::vector<区间> 划分(const 重构_条文&);
    static void 参加(基础数据::变化组&, const 键组&, 基础数据::本片位置, std::span<const 区间>);
    static bool 核段(const 基础数据::读取结果&, const 键组&, const 基础数据::外部关系&,
        std::size_t, 区间, 重构_结构回执&);
};
} // namespace 海中鱼巣
