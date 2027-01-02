#pragma once

#include <array>
#include <cstdint>

namespace 海中鱼巣 {

// 原普通装配已确认的首个成员。精确点和成员集合是不同定义。
struct 装配颜色声明 final {
    static constexpr char 精确点[]="RGB精确值255_255_255";
    static constexpr std::array<std::int64_t,3> 成员{255,255,255};
    static constexpr char 名称[]="白色";
    static constexpr char 依据[]="装配.普通应用.初始化白色首个成员";
};

// 普通装配首版温标与确认原文，首建和按原声明重开共用。
struct 装配温度声明 final {
    static constexpr char 单位[] = "摄氏度";
    static constexpr char 类型[] = "温度";
    static constexpr char 原文[] = "水温是水的温度。";
    static constexpr char 主名[] = "水温";
    static constexpr char 别名[] = "水的温度";
};
} // namespace 海中鱼巣
