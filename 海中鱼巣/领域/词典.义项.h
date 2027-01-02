#pragma once
#include <cstdint>
#include <array>
#include <string>

namespace 海中鱼巣 {
// 来自只读词典的值式义项材料；不依赖加载服务或执行身份。
struct 词典义项材料 final {
    std::string 记录键, 词头语种, 词面, 义项键, 汉语释义;
    std::string 例句原文, 例句汉译, 读音;
    std::string 来源页URL, 来源版本, 许可标识, 署名, 原始来源定位;
    friend bool operator==(const 词典义项材料&, const 词典义项材料&) = default;
};

inline constexpr std::array<std::string 词典义项材料::*,12> 词典原栏{
    &词典义项材料::记录键,
    &词典义项材料::词头语种,
    &词典义项材料::词面,
    &词典义项材料::义项键,
    &词典义项材料::例句原文,
    &词典义项材料::例句汉译,
    &词典义项材料::读音,
    &词典义项材料::来源页URL,
    &词典义项材料::来源版本,
    &词典义项材料::许可标识,
    &词典义项材料::署名,
    &词典义项材料::原始来源定位};
enum class 新词典查阅结局 : std::uint8_t { 命中 = 1, 正式未命中 = 2 };
}
