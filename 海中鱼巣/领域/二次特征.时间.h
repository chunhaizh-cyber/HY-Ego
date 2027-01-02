#pragma once
#include <cstdint>
#include <limits>

namespace 海中鱼巣 {
struct 有向纳秒间隔 {
    std::int64_t 数值;
    bool 饱和;
};

// 右减左。先检查差的范围，合法的两个端点均为准确值。
[[nodiscard]] constexpr 有向纳秒间隔 计算有向纳秒间隔(
    std::int64_t 左, std::int64_t 右) noexcept {
    constexpr auto 下限 = (std::numeric_limits<std::int64_t>::min)();
    constexpr auto 上限 = (std::numeric_limits<std::int64_t>::max)();
    if (左 < 0 && 右 > 上限 + 左) return {上限, true};
    if (左 > 0 && 右 < 下限 + 左) return {下限, true};
    return {右 - 左, false};
}

static_assert(计算有向纳秒间隔(INT64_MIN, INT64_MAX).饱和);
static_assert(计算有向纳秒间隔(INT64_MAX, INT64_MIN).饱和);
static_assert(!计算有向纳秒间隔(0, INT64_MIN).饱和);
static_assert(!计算有向纳秒间隔(0, INT64_MAX).饱和);
static_assert(计算有向纳秒间隔(-1, -1).数值 == 0);
static_assert(计算有向纳秒间隔(5, 2).数值 == -3);
}
