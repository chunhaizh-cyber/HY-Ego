#pragma once

#include <cstdint>
#include <optional>
#include <set>
#include <utility>
#include <vector>

#include "../核心/基础数据集.h"
#include "特征.引用材料.h"
#include "新_状态类.h"
#include "存在概念.定义材料.h"

namespace 海中鱼巣 {

struct 新存在初始特征 final {
    基础数据::稳定码 特征概念节点;
    新特征准确值 初始值;
    friend bool operator==(const 新存在初始特征&,
        const 新存在初始特征&) = default;
};

struct 新存在建立请求 final {
    std::optional<基础数据::稳定码> 父存在节点;
    std::vector<新存在初始特征> 初始特征组;
};

struct 新存在信息 final {
    基础数据::稳定码 节点;
    std::optional<基础数据::稳定码> 父存在节点;
    基础数据::稳定码 专属存在概念节点;
    std::vector<基础数据::稳定码> 特征节点组;
    std::vector<基础数据::稳定码> 子存在节点组;
    friend bool operator==(const 新存在信息&, const 新存在信息&) = default;
};

enum class 新存在操作状态 : std::uint8_t {
    已完成 = 1,
    无变化 = 2,
    入口拒绝 = 3,
    存在不存在 = 4,
    父存在不合法 = 5,
    初始特征不足 = 6,
    特征概念不合法 = 7,
    特征类型重复 = 8,
    专属概念失败 = 9,
    会形成环 = 10,
    结构不一致 = 11,
    资源失败 = 12,
    特征已更新但专属概念未完成 = 13,
    仍有子存在 = 14,
    状态时间不合法 = 15,
    特征已更新但状态未完成 = 16,
    仍被状态引用 = 17,
    仍被存在集合引用 = 18,
    清理前提已变化 = 19,
    特征联合更新占用 = 20,
    特征仍被外部引用 = 21,
    前提已变化 = 22
};

struct 新存在建立结果 final {
    新存在操作状态 状态 = 新存在操作状态::入口拒绝;
    std::optional<基础数据::稳定码> 存在节点;
    std::optional<基础数据::稳定码> 专属存在概念节点;
    std::vector<基础数据::稳定码> 初始状态节点组;
};

struct 新存在特征添加结果 final {
    新存在操作状态 状态 = 新存在操作状态::入口拒绝;
    std::optional<基础数据::稳定码> 特征节点;
    std::optional<新状态建立结果> 状态结果;
};

struct 新存在特征值更新结果 final {
    新存在操作状态 状态 = 新存在操作状态::入口拒绝;
    std::optional<新特征值添加结果> 特征结果;
    std::optional<存在概念操作状态> 专属概念结果;
    std::optional<新状态建立结果> 状态结果;
};

enum class 新存在概念匹配状态 : std::uint8_t { 匹配 = 1, 不符合, 材料不足 };
struct 新存在概念匹配结果 final {
    新存在概念匹配状态 状态 = 新存在概念匹配状态::材料不足;
    std::vector<基础数据::稳定码> 缺少特征类型组;
    std::vector<基础数据::稳定码> 不符合特征类型组;
    friend bool operator==(const 新存在概念匹配结果&, const 新存在概念匹配结果&) = default;
};

struct 新存在概念必需特征快照 final {
    存在概念特征项 来源;
    新特征匹配定义快照 定义;
    friend bool operator==(const 新存在概念必需特征快照&, const 新存在概念必需特征快照&) = default;
};

struct 新存在概念匹配材料 final {
    基础数据::稳定码 存在节点, 专属存在概念节点, 目标存在概念节点;
    std::vector<新存在概念必需特征快照> 必需特征组;
    std::vector<新特征匹配实例快照> 实际特征组;
    friend bool operator==(const 新存在概念匹配材料&, const 新存在概念匹配材料&) = default;
};

struct 新存在概念匹配采集结果 final {
    新存在概念匹配结果 匹配;
    std::optional<新存在概念匹配材料> 材料;
    std::vector<基础数据::稳定码> 尚缺固定比较依据特征组;
    bool 采集期间材料变化 = false;
    friend bool operator==(const 新存在概念匹配采集结果&, const 新存在概念匹配采集结果&) = default;
};

// CONCEPT-INFO-MEMBERSHIP：存在概念信息比较（自然语言“是”的意义）的结论与依据。
enum class 存在概念归属路径 : std::uint8_t { 无 = 0, 实例关系, 身份, 定义匹配 };
enum class 存在概念认知缺口种类 : std::uint8_t { 缺少特征类型 = 1, 材料不足 };
// 可以靠行动取得的认知缺口：存在Y缺少概念C对特征类型FT的要求K；引用路径为递归经过的特征类型链。
struct 存在概念认知缺口 final {
    基础数据::稳定码 存在节点, 归属概念, 特征类型, 要求概念;
    std::vector<基础数据::稳定码> 引用路径;
    存在概念认知缺口种类 种类 = 存在概念认知缺口种类::缺少特征类型;
    friend bool operator==(const 存在概念认知缺口&, const 存在概念认知缺口&) = default;
};
struct 存在概念信息比较结果 final {
    // 已完成 / 入口拒绝 / 前提已变化 / 资源失败；只有已完成时归属有效。
    特征概念规则状态 状态 = 特征概念规则状态::入口拒绝;
    特征成员概念归属 归属 = 特征成员概念归属::未知;
    存在概念归属路径 路径 = 存在概念归属路径::无;
    // 只有冲突组可作为否定依据；其余各组都只表示未能证明。
    std::vector<基础数据::稳定码> 冲突特征类型组, 缺少特征类型组, 材料不足特征类型组,
        比较未支持特征类型组, 递归未能判定特征类型组;
    bool 递归受限 = false, 子存在约束未支持 = false;
    std::vector<存在概念认知缺口> 认知缺口组;
    // 仅在请求时填充：本次判定实际读取的结构节点（含递归部分）快照。
    std::vector<基础联合节点快照> 依据保护;
    // 实际采集过本层材料时携带。
    std::optional<新存在概念匹配采集结果> 采集;
};

struct 新存在身份保护信息 final {
    基础数据::稳定码 存在节点, 专属存在概念节点;
};
struct 新存在身份保护结果 final {
    基础结构操作状态 状态 = 基础结构操作状态::入口拒绝;
    std::optional<新存在身份保护信息> 信息;
    std::vector<基础联合节点快照> 预期节点组;
    bool 前提已变化 = false;
};
struct 新存在直接组成保护结果 final {
    基础结构操作状态 状态 = 基础结构操作状态::入口拒绝;
    std::vector<基础外部关系> 组成边组;
    std::vector<基础联合节点快照> 预期节点组;
    bool 前提已变化 = false;
};
enum class 新存在顶层特征定位状态 : std::uint8_t {
    已读取 = 1, 输入不适用, 存在不存在, 依赖未就绪, 前提已变化, 资源失败,
    结构不一致, 范围未完成, 形状未支持
};
struct 新存在顶层特征定位信息 final {
    基础数据::稳定码 存在节点, 专属存在概念节点;
    std::vector<基础数据::稳定码> 顶层特征节点组;
    friend bool operator==(const 新存在顶层特征定位信息&,
        const 新存在顶层特征定位信息&) = default;
};
struct 新存在顶层特征定位结果 final {
    新存在顶层特征定位状态 状态 = 新存在顶层特征定位状态::依赖未就绪;
    std::optional<新存在顶层特征定位信息> 信息;
    std::vector<基础联合节点快照> 完整保护;
};
} // namespace 海中鱼巣
