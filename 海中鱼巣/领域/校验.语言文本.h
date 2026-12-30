#pragma once
#include <cstdint>
#include <string>

namespace 海中鱼巣 {
inline bool 严格语言文本(const std::string& 文本) noexcept {
    if (文本.empty()) return false;
    const auto* 字节 = reinterpret_cast<const unsigned char*>(文本.data());
    std::size_t 位置 = 0;
    while (位置 < 文本.size()) {
        const auto 首字节 = 字节[位置];
        std::uint32_t 码点 = 0;
        std::size_t 长度 = 0;
        if (首字节 <= 0x7F) {
            码点 = 首字节;
            长度 = 1;
        } else if (首字节 >= 0xC2 && 首字节 <= 0xDF) {
            码点 =首字节 & 0x1F;
            长度 = 2;
        } else if (首字节 >= 0xE0 && 首字节 <= 0xEF) {
            码点 = 首字节 & 0x0F;
            长度 = 3;
        } else if (首字节 >= 0xF0 && 首字节 <= 0xF4) {
            码点 = 首字节 & 0x07;
            长度 = 4;
        } else {
            return false;
        }
        if (位置 + 长度 > 文本.size()) return false;
        for (std::size_t i = 1; i < 长度; ++i) {
            const auto 后续 = 字节[位置 + i];
            if ((后续 & 0xC0) != 0x80) return false;
            码点 = (码点 << 6) | (后续 & 0x3F);
        }
        if ((长度 == 2 && 码点 < 0x80)
            || (长度 == 3 && 码点 < 0x800)
            || (长度 == 4 && 码点 < 0x10000)
            || (码点 >= 0xD800 && 码点 <= 0xDFFF)
            || 码点 > 0x10FFFF
            || 码点 == 0xFEFF
            || 码点 == 0xFFFD) {
            return false;
        }
        位置 += 长度;
    }
    return true;
}
} // namespace 海中鱼巣
