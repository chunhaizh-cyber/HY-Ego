#pragma once
#include "世界树.词典组合.h"
#include <functional>
#include <memory>

namespace 海中鱼巣 {
class 离线词典数据源;
// 递归的根取材只交正式同源 Q 和原序 I/M；不把根 A 当作任何子查阅来源。
重构_内部词典结果 核递归根材料(const 重构_词典读口&,const 重构_词典材料类&,
    基础数据::稳定码 主动作,基础数据::稳定码 Q,基础数据::稳定码 内部来源,
    const 重构_词条键&,const 离线词典数据源&) noexcept;
} // namespace 海中鱼巣
