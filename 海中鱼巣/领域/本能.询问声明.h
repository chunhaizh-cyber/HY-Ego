#pragma once
#include <array>
#include <cstdint>
namespace 海中鱼巣::通用询问原据 {
struct 参数位 { std::uint32_t 序号; bool 需求范围,分支必核; };
// 5380 §3.6。初始全部成立，唯一执行分支只核两端。
inline constexpr std::array 规格{参数位{1,true,false},参数位{2,false,true},参数位{3,false,true}};
}
