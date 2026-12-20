#pragma once

#include "../领域/新_语言类.h"
#include <array>
#include <optional>
#include <string>

namespace 海中鱼巣 {
void 登记方向称名表达模式(新_语言类&, 新_词类&, 稳定编码 语种);

// 按语义返回词条和比较概念的局部角色，二者均未绑定到本次来话。
std::optional<std::array<std::string, 2>> 取方向称名模板角色(
    const 新语言结构概念定义&, 稳定编码 挂接类型);
}
