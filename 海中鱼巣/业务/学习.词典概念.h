#pragma once
#include "../领域/词典语言.数据.h"
#include <functional>

namespace 海中鱼巣 {
class 新_语言类;
class 概念_名称关系类;

// 只消费已独读的真实释义。未决不写，需重读只续接原动作。
enum class 词典概念学习状态 { 未决, 需重读, 已建立, 已复用 };
词典概念学习状态 学习词典概念(新_语言类&,概念_名称关系类&,const 新词典概念依据&,
    const std::function<bool()>& 停止);
}
