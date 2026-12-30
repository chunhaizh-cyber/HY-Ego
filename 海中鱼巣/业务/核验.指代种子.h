#pragma once
#include "解释.初始化最小结构.h"
#include <algorithm>
#include <array>
#include <stdexcept>
#include <string_view>

namespace 海中鱼巣 {
inline constexpr 初始化最小资源额度 指代种子额度{64 * 1024, 16384, 64, 18, 256, 64, 256};

// 交项只填写调用期材料。全批通过前不允许进行领域写入。
template<class 接收>
std::string_view 核验指代首批(const 初始化定义材料& 材料, 接收 交项) {
    constexpr std::array<std::string_view, 6> 六词{"我", "你", "他", "这", "那", "谁"};
    constexpr std::array<指代声明规则, 6> 六规则{
        指代声明规则::作用域说话者, 指代声明规则::作用域受话者,
        指代声明规则::作用域第三方, 指代声明规则::相对近指,
        指代声明规则::相对远指, 指代声明规则::受限身份变量};
    if (材料.定义组.size() != 六词.size() || 材料.符号组.size() != 六词.size())
        return "必须恰有六项独立指代声明";
    std::array<bool, 6> 已见{};
    for (const auto& 定义 : 材料.定义组) {
        if (定义.模板 != 初始化最小模板::指代定义声明
            || !std::holds_alternative<初始化指代声明材料>(定义.载荷))
            return "混入非指代模板";
        const auto& 载荷 = std::get<初始化指代声明材料>(定义.载荷);
        if (载荷.指代概念.局部编号 >= 材料.符号组.size())
            throw std::logic_error("pronoun symbol index invariant");
        const auto& 符号 = 材料.符号组[载荷.指代概念.局部编号];
        const auto it = std::find(六词.begin(), 六词.end(), 符号.词面);
        if (it == 六词.end())
            return "首批包含未批准词面";
        const auto i = static_cast<std::size_t>(it - 六词.begin());
        if (已见[i] || 载荷.定义.规则 != 六规则[i]
            || 符号.角色类型 != 初始化符号角色类型::指代概念引用)
            return "重复词面或词面与规则不符";
        已见[i] = true;
        交项(i,定义,符号,载荷.定义);
    }
    if (std::find(已见.begin(), 已见.end(), false) != 已见.end())
        return "缺少首批声明";
    return {};
}
} // namespace 海中鱼巣
