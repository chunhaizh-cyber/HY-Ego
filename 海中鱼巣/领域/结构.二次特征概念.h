#pragma once
#include "结构.定键取证.h"

namespace 海中鱼巣 {
namespace 二次定义内部 {
inline constexpr char 时间对象[]="时间间隔";
inline constexpr char 纳秒口径[]="治理时刻差与窗口余量按纳秒计";
}
// 仅为结构规格。枚举确定合同，实际算法引用和全部身份均为同库完整码。
enum class 重构_二次算法 : std::int64_t { 语言语义结构差异=6, 治理时间窗口余量=7, 服务任务来源新增数=9, 存在集合判等=11 };
enum class 重构_二次输入源 : std::int64_t { 特征准确值=1, 自然语言场景信息节点=6, 治理时间合同投影=7, 完整存在集合=11 };
enum class 重构_二次方向 : std::int64_t { 任意=1, 负=2, 零=4, 正=6, 离散=8 };
struct 重构_二次输入 {
    std::int64_t 位置{},角色{};
    重构_二次输入源 来源{};
    bool operator==(const 重构_二次输入&) const = default;
};
struct 重构_二次域 {
    基础数据::稳定码 节点{};
    重构_二次方向 方向{};
    std::int64_t 下界{},上界{},引用实例数{};
    bool operator==(const 重构_二次域&) const = default;
};
struct 重构_二次定义 {
    重构_二次算法 算法{};
    基础数据::稳定码 规则{},单位{};
    std::array<重构_二次输入,2> 输入{};
    // 首项为类型根，之后是所有者声明的严格子域。仅开放不自动聚合的 I64 数值。
    std::vector<重构_二次域> 域;
    基础数据::稳定码 输入类型{};
    std::vector<std::int64_t> 离散结果{}; // 离散域只用此集合，不读取连续端点。
    bool operator==(const 重构_二次定义&) const = default;
};
struct 重构_二次结果 : 重构_结构回执 { std::optional<重构_二次定义> 信息; };
}
