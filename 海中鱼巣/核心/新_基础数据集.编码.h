#pragma once

#include "新_基础数据集.数据.h"
#include <span>

namespace 海中鱼巣::基础数据 {
using 字节串 = std::vector<std::uint8_t>;
using 字节段 = std::span<const std::uint8_t>;

// 仅 DATA-L1 内部使用。计数、码与不透明内容分别编解码，不能猜测类型。
class 编码器 final {
public:
    static std::strong_ordering 全码比较(const 稳定码& 甲, const 稳定码& 乙) noexcept;
    static 稳定码 扩展界(const 稳定码& 起点, std::uint64_t 增量);
    static void 编码写出(字节串& 输出, const 稳定码& 码);
    static void 编码写出(字节串& 输出, const 记录& 项);
    static void 编码写出(字节串& 输出, std::uint64_t 长度);
    static 稳定码 编码读入(字节段& 输入);
    static 记录 编码读入(字节段& 输入, 种类 预期);
    static void 编码写出(字节串& 输出, const 稳定码& 首, const 稳定码& 次, const 稳定码& 码);
    static void 编码读入(字节段& 输入, 稳定码& 首, 稳定码& 次, 稳定码& 码);
    static std::uint64_t 编码长度(const 稳定码& 码, bool 页键 = false) noexcept;
    static std::uint64_t 编码长度(const 字段关系& 值);
    static std::uint64_t 编码长度(const 记录& 值);
    static std::uint64_t 编码读入计数(字节段& 输入);
};
}
