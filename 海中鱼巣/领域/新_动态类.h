#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

#include "新_状态类.h"
#include "二次特征.材料.h"
#include "概念_动态类.h"
#include "新_内部治理对象引用.h"

#include "引用保持.数据.h"

namespace 海中鱼巣 {

class 新_存在类;
class 新_词类;
class 新_语言类;

inline constexpr std::int64_t 新复合动态成员关系角色 = 0x44594E4D;
inline constexpr std::int64_t 新动作导致变化关系角色 = 0x41435401;
inline constexpr std::int64_t 新动作观察取得关系角色 = 0x41435402;

enum class 新动态种类 : std::uint8_t {
    原子 = 1,
    动作 = 2,
    复合 = 3
};

enum class 新动作结果关系类型 : std::int64_t {
    导致变化 = 1,
    观察取得 = 2
};

struct 新动作动态建立请求 final {
    基础数据::稳定码 执行主体节点;
    基础数据::稳定码 动作定义节点;
    基础数据::稳定码 动作来源节点;
    基础数据::稳定码 目标存在节点;
    std::optional<基础数据::稳定码> 目标特征节点;
    新状态强时间 动作时间;

    friend bool operator==(const 新动作动态建立请求&,
        const 新动作动态建立请求&) = default;
};

enum class 新动作目标种类 : std::int64_t {
    普通存在 = 1,
    任务虚拟存在 = 2,
    方法虚拟存在 = 3,  // METHOD-LEARN-STATE：方法状态变化治理动作。
    词条 = 4,
    语言材料范围 = 5
};

struct 新词条动作动态建立请求 final {
    基础数据::稳定码 执行主体节点, 动作定义节点, 动作来源节点, 目标词条节点;
    std::optional<基础数据::稳定码> 目标特征节点;
    新状态强时间 动作时间;
};

struct 新语言范围动作动态建立请求 final {
    基础数据::稳定码 执行主体节点, 动作定义节点, 动作来源节点, 目标语言范围节点, 目标特征节点;
    新状态强时间 动作时间;
    std::optional<基础数据::稳定码> 语言输入材料节点{};
};

struct 新动作结果关联 final {
    新动作结果关系类型 类型 = 新动作结果关系类型::导致变化;
    基础数据::稳定码 结果动态节点;

    friend bool operator==(const 新动作结果关联&,
        const 新动作结果关联&) = default;
};

struct 新动态跨特征时间项 final {
    基础数据::稳定码 前状态节点;
    基础数据::稳定码 后状态节点;
    基础数据::稳定码 前特征类型概念节点;
    基础数据::稳定码 后特征类型概念节点;
    基础数据::稳定码 二次特征类型概念节点;
    基础数据::稳定码 结果值域概念节点;
    std::int64_t 时间差纳秒 = 0;
    friend bool operator==(const 新动态跨特征时间项&,
        const 新动态跨特征时间项&) = default;
};

struct 新动态信息 final {
    基础数据::稳定码 节点;
    新动态种类 种类 = 新动态种类::原子;
    基础数据::稳定码 主题存在节点;
    // 原子动态直接保存两个状态；复合动态从外部原子成员关系汇总、
    // 去重并按状态时间排序。同特征原子在读回后按时间串行，跨特征并行。
    std::vector<基础数据::稳定码> 状态节点组;
    std::vector<基础数据::稳定码> 成员动态节点组;
    std::vector<新动态跨特征时间项> 跨特征时间组;
    // 动作动态不复制结果变化。它保存本次动作的定义、来源、目标与发生
    // 时间，并通过强类型外部关系引用零到多个结果动态。
    std::optional<基础数据::稳定码> 动作定义节点;
    std::optional<基础数据::稳定码> 动作来源节点;
    std::optional<基础数据::稳定码> 动作目标存在节点;
    std::optional<基础数据::稳定码> 动作目标特征节点;
    新动作目标种类 动作目标种类 = 新动作目标种类::普通存在;
    std::optional<新任务虚拟存在引用> 动作目标任务虚拟存在;
    std::optional<新方法虚拟存在引用> 动作目标方法虚拟存在;
    std::optional<新状态强时间> 动作时间;
    std::vector<新动作结果关联> 动作结果组;
    // 每个正式动态实例都先引用自己的专属实例动态概念；聚合稳定后可改为
    // 引用共享聚合动态概念。
    std::optional<基础数据::稳定码> 动态概念节点;
    std::int64_t 被引用次数 = 0;
    std::optional<基础数据::稳定码> 动作目标词条节点;
    std::optional<基础数据::稳定码> 动作语言输入材料节点{};
    friend bool operator==(const 新动态信息&, const 新动态信息&) = default;
};

enum class 新动态操作状态 : std::uint8_t {
    已完成 = 1,
    入口拒绝 = 2,
    状态不足 = 3,
    状态不存在 = 4,
    主题不一致 = 5,
    特征类型不一致 = 6,
    时间不合法 = 7,
    状态重复 = 8,
    动态不存在 = 9,
    实例概念失败 = 10,
    动态仍被引用 = 11,
    引用计数溢出 = 12,
    结构不一致 = 13,
    资源失败 = 14,
    概念不合法 = 15,
    状态数量不合法 = 16,
    不是原子动态 = 18,
    端点不连续 = 19,
    复合成员不足 = 20,
    主题不属于存在树 = 22,
    跨特征不足 = 23,
    二次特征计算失败 = 24,
    依赖未配置 = 25,
    会形成环 = 26,
    无变化 = 27,
    动作信息不合法 = 28,
    动作来源冲突 = 29,
    不是动作动态 = 30,
    动作结果不匹配 = 31,
    动作关系冲突 = 32,
    动作前提已变化 = 33 // 词条动作未发表；释放本轮材料后按当前事实重新准备。
};

struct 新动态动作来源查询结果 final {
    新动态操作状态 状态 = 新动态操作状态::入口拒绝;
    std::optional<新动态信息> 动作;
};

struct 新动态关系读取 final {
    基础结构操作状态 状态 = 基础结构操作状态::入口拒绝;
    std::optional<新动态信息> 信息;
    std::vector<基础联合节点快照> 保护;
    bool 前提已变化 = false;
};
struct 新动态建立结果 final {
    新动态操作状态 状态 = 新动态操作状态::入口拒绝;
    std::optional<基础数据::稳定码> 动态节点;
    std::optional<基础数据::稳定码> 动态概念节点;
};

// 同线程一次性共同发表准备；持有原owner锁直到完成或取消。
class 新_动态类;
class 新动态计数准备 final {
public:
    ~新动态计数准备();
    新动态计数准备(新动态计数准备&&) noexcept;
    新动态计数准备& operator=(新动态计数准备&&) noexcept;
    新动态计数准备(const 新动态计数准备&) = delete;
    新动态计数准备& operator=(const 新动态计数准备&) = delete;
private:
    struct 实现;
    explicit 新动态计数准备(std::unique_ptr<实现>) noexcept;
    std::unique_ptr<实现> 实现_;
    friend class 新_动态类;
};
struct 新动态计数准备结果 final {
    新动态操作状态 状态 = 新动态操作状态::入口拒绝;
    std::optional<新动态计数准备> 准备;
};

class 新_动态类;

} // namespace 海中鱼巣
