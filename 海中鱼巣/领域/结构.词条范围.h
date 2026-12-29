#pragma once
#include "结构.先天概念.h"
#include "结构.词条.h"

namespace 海中鱼巣 {
struct 重构_词条范围信息 {
    重构_概念身份 身份;
    重构_词条身份 来源;
    重构_词条键 键;
};
struct 重构_词条范围结果 : 重构_结构回执 {
    std::optional<重构_词条范围信息> 信息;
    bool 已退出=false;
};
struct 重构_词条范围判断 : 重构_结构回执 { std::optional<bool> 成立; };

class 重构_词条范围类 final {
    using 码=基础数据::稳定码;
    const 重构_先天概念类& 域_;
    const 重构_词条类& 词_;
    std::array<码,4> 键_{};
    码 全域_{};
    bool 首建_=false;
    重构_词条范围结果 办(码,码,bool) const noexcept;
public:
    重构_词条范围类(const 重构_先天概念类& 域,const 重构_词条类& 词) noexcept : 域_(域),词_(词) {}
    重构_结构回执 初始化(重构_引导方式) noexcept;
    重构_词条范围结果 建立或取得(重构_词条身份 W) const noexcept { return 办({},W.编码,false); }
    重构_词条范围结果 按码读取(重构_概念身份 C) const noexcept { return 办(C.编码,{},false); }
    重构_词条范围结果 退出(重构_概念身份 C) const noexcept { return 办(C.编码,{},true); }
    重构_词条范围判断 判断(重构_概念身份,重构_词条身份) const noexcept;
    重构_词条范围判断 包含(重构_概念身份 外,重构_概念身份 内) const noexcept;
};
}
