#pragma once
#include <cstdint>

namespace 海中鱼巣 {
// 对正式说明的局部投影。与方法实际是否适用、目标是否已达成分账。
enum class 参数投影 : std::uint8_t { 成员=1, 类别, 计量单位, 数量 };
enum class 参数限定方式 : std::uint8_t { 声明=1, 一致, 完整, 不相交, 限域, 唯一, 交付 };
struct 参数限定定义 final {
    参数投影 投影{};
    参数限定方式 限定{};
    friend bool operator==(const 参数限定定义&,const 参数限定定义&)=default;
};
}
