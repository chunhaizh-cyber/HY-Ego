#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

#include "../核心/基础数据集.持久运行包.h"
#include "新_状态类.h"
#include "新_二次特征类.h"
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
    稳定编码 执行主体节点;
    稳定编码 动作定义节点;
    稳定编码 动作来源节点;
    稳定编码 目标存在节点;
    std::optional<稳定编码> 目标特征节点;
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
    稳定编码 执行主体节点, 动作定义节点, 动作来源节点, 目标词条节点;
    std::optional<稳定编码> 目标特征节点;
    新状态强时间 动作时间;
};

struct 新语言范围动作动态建立请求 final {
    稳定编码 执行主体节点, 动作定义节点, 动作来源节点, 目标语言范围节点, 目标特征节点;
    新状态强时间 动作时间;
    std::optional<稳定编码> 语言输入材料节点{};
};

struct 新内部治理动作动态建立请求 final {
    稳定编码 执行主体节点;
    稳定编码 动作定义节点;
    稳定编码 动作来源节点;
    新任务虚拟存在引用 目标;
    新状态强时间 动作时间;
};

// METHOD-LEARN-STATE（4211 §4）：以学习记录为来源、目标为方法虚拟存在上某一特征的治理动作。
struct 新内部治理方法动作动态建立请求 final {
    稳定编码 执行主体节点, 动作定义节点, 动作来源节点;
    新方法虚拟存在引用 目标;
    稳定编码 目标特征节点;
    新状态强时间 动作时间;
};

struct 新内部治理特征动作动态建立请求 final {
    稳定编码 执行主体节点, 动作定义节点, 动作来源节点;
    新任务虚拟存在特征引用 目标;
    新状态强时间 动作时间;
};

struct 新动作结果关联 final {
    新动作结果关系类型 类型 = 新动作结果关系类型::导致变化;
    稳定编码 结果动态节点;

    friend bool operator==(const 新动作结果关联&,
        const 新动作结果关联&) = default;
};

struct 新动态跨特征时间项 final {
    稳定编码 前状态节点;
    稳定编码 后状态节点;
    稳定编码 前特征类型概念节点;
    稳定编码 后特征类型概念节点;
    稳定编码 二次特征类型概念节点;
    稳定编码 结果值域概念节点;
    std::int64_t 时间差纳秒 = 0;
    friend bool operator==(const 新动态跨特征时间项&,
        const 新动态跨特征时间项&) = default;
};

struct 新动态信息 final {
    稳定编码 节点;
    新动态种类 种类 = 新动态种类::原子;
    稳定编码 主题存在节点;
    // 原子动态直接保存两个状态；复合动态从外部原子成员关系汇总、
    // 去重并按状态时间排序。同特征原子在读回后按时间串行，跨特征并行。
    std::vector<稳定编码> 状态节点组;
    std::vector<稳定编码> 成员动态节点组;
    std::vector<新动态跨特征时间项> 跨特征时间组;
    // 动作动态不复制结果变化。它保存本次动作的定义、来源、目标与发生
    // 时间，并通过强类型外部关系引用零到多个结果动态。
    std::optional<稳定编码> 动作定义节点;
    std::optional<稳定编码> 动作来源节点;
    std::optional<稳定编码> 动作目标存在节点;
    std::optional<稳定编码> 动作目标特征节点;
    新动作目标种类 动作目标种类 = 新动作目标种类::普通存在;
    std::optional<新任务虚拟存在引用> 动作目标任务虚拟存在;
    std::optional<新方法虚拟存在引用> 动作目标方法虚拟存在;
    std::optional<新状态强时间> 动作时间;
    std::vector<新动作结果关联> 动作结果组;
    // 每个正式动态实例都先引用自己的专属实例动态概念；聚合稳定后可改为
    // 引用共享聚合动态概念。
    std::optional<稳定编码> 动态概念节点;
    std::int64_t 被引用次数 = 0;
    std::optional<稳定编码> 动作目标词条节点;
    std::optional<稳定编码> 动作语言输入材料节点{};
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

struct 新动态建立结果 final {
    新动态操作状态 状态 = 新动态操作状态::入口拒绝;
    std::optional<稳定编码> 动态节点;
    std::optional<稳定编码> 动态概念节点;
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

struct 新候选首次数量动态结构 final {
    std::array<稳定编码, 10> 键;
    稳定编码 首次形成UTC键;
};
struct 新候选首次数量动态草案 final {
    基础组内节点引用 动态槽, 前态项槽, 后态项槽;
    稳定编码 状态引用键;
    std::int64_t 首次形成UTC;
};
struct 新候选首次数量动态材料 final {
    新候选首次接收发生 发生;
    稳定编码 数量特征, 类型根, 前状态;
    新状态强时间 前事实时间;
    std::int64_t 后状态首次形成UTC, 动态首次形成UTC;
    基础候选节点凭据 后状态, 动态, 实例动态概念;
};

class 新_动态类 final {
public:
    新_动态类(
        新_状态类& 状态服务,
        概念_动态类& 动态概念服务,
        const 概念_特征类& 特征概念服务) noexcept;

    新_动态类(
        新_状态类& 状态服务,
        概念_动态类& 动态概念服务,
        新_存在类& 存在服务,
        新_二次特征类& 二次特征服务,
        const 概念_特征类& 特征概念服务) noexcept;

    bool 初始化() noexcept;
    static 基础结构操作状态 发表已初始化原子持久自键() noexcept;
    // 冷装配只发表复合和动作键。完整核验和恢复同时读取独立登记的原子键。
    static 基础结构操作状态 发表已初始化完整持久自键() noexcept;
    static 基础结构自键读回 读取恢复复合与动作持久结构(const 基础持久视图&) noexcept;
    static 基础结构操作状态 核验持久结构自键(const 基础持久视图&, bool 与当前初始化登记核同) noexcept;
    static 基础持久状态 恢复当前权威(const 基础持久视图&) noexcept;
    static 基础结构自键读回 读取恢复原子持久结构(const 基础持久视图&) noexcept;
    static 基础结构操作状态 登记冷建动态首次形成UTC键() noexcept;
    static 基础结构自键读回 读取动态首次形成UTC键(const 基础持久视图&) noexcept;

    // 组合根启动线程前一次装配；借用者寿命覆盖所有真实动作调用。
    void 设置动作方法定义提供者(const 动作方法定义只读提供者&,
        const 新_特征类&) noexcept;

    void 装配词条读取(const 新_词类&, 稳定编码 词条范围概念) noexcept;
    新动态建立结果 建立词条动作动态(const 新词条动作动态建立请求&) noexcept;
    void 装配语言范围读取(const 新_语言类&, 稳定编码 参数结构范围) noexcept;
    新动态建立结果 建立语言范围动作动态(const 新语言范围动作动态建立请求&) noexcept;

    // 定义级初始化：不建立动作实例，也不产生发生或经验统计。
    动态概念建立结果 确保动作定义概念(const 动作方法投影请求&) noexcept;

    // 建立恰好由前、后两个状态组成的原子动态，并立即建立实例动态概念。
    新动态建立结果 建立原子动态(
        稳定编码 主题存在节点,
        稳定编码 前状态节点,
        稳定编码 后状态节点) noexcept;

    // 兼容调用形状，但不再允许任意多状态动态；状态组必须恰好为两个。
    新动态建立结果 建立动态(
        稳定编码 主题存在节点,
        const std::vector<稳定编码>& 状态节点组) noexcept;

    // 建立一个存在在同一时间段内的多特征复合动态。成员只能是原子动态，
    // 使用外部父子关系保存；成员集合不表达统一顺序。同特征成员按状态时间
    // 串行，跨特征成员并行，主题可为本存在或其任意层子存在。
    新动态建立结果 建立复合动态(
        稳定编码 主题存在节点,
        const std::vector<稳定编码>& 成员动态组) noexcept;

    // 动作动态先于真实动作建立。动作来源是本次执行或治理事实身份；
    // 相同来源和相同内容精确重放时复用，异义重放拒绝。
    新动态建立结果 建立动作动态(
        const 新动作动态建立请求& 请求) noexcept;
    新动态建立结果 建立动作动态(
        const 新动作动态建立请求&, 新事实追加保护增量&) noexcept;

    新动态建立结果 建立内部治理动作动态(
        const 新内部治理动作动态建立请求& 请求,
        const 新内部治理对象读取接口& 目标读取服务) noexcept;

    新动态建立结果 建立内部治理特征动作动态(
        const 新内部治理特征动作动态建立请求& 请求,
        const 新内部治理对象读取接口& 目标读取服务) noexcept;

    // METHOD-LEARN-STATE：学习记录、定义与目标特征由方法owner核验（动态锁外回调）。
    新动态建立结果 建立内部治理方法动作动态(
        const 新内部治理方法动作动态建立请求& 请求,
        const 新方法治理对象读取接口& 目标读取服务) noexcept;

    // 调用方必须显式给出动作节点。实现只校验目标和时间关系，不扫描
    // 场景动态列表猜测“最近动作”。
    新动态操作状态 关联动作结果(
        稳定编码 动作动态节点,
        稳定编码 结果动态节点,
        新动作结果关系类型 关系类型) noexcept;

    std::optional<新动态信息> 获取动态(
        稳定编码 动态节点) const noexcept;
    新动态动作来源查询结果 按来源查询动作(
        稳定编码 来源节点) const noexcept;
    bool 是动态节点(稳定编码 节点) const noexcept;

    std::vector<稳定编码> 按主题查询动态(
        稳定编码 主题存在节点) const noexcept;
    std::vector<稳定编码> 按状态查询动态(
        稳定编码 状态节点) const noexcept;
    std::vector<稳定编码> 按概念查询动态(
        稳定编码 动态概念节点) const noexcept;

    // 只在上层已经确认聚合结果稳定后调用。成功后动态改为引用共享聚合
    // 概念，并删除原来的实例动态概念节点。
    新动态操作状态 采用聚合动态概念(
        稳定编码 动态节点,
        稳定编码 聚合动态概念节点) noexcept;

    新动态操作状态 删除动态(稳定编码 动态节点) noexcept;

    // 上层组织者通过这些中立入口维护自己的动态引用；动态类不知道引用
    // 来自哪个场景树或其它组合结构。
    新动态操作状态 增加引用(稳定编码 动态节点) noexcept;
    新动态操作状态 增加引用(稳定编码 动态节点, 新事实追加保护增量&) noexcept;
    新动态操作状态 撤销增加引用(稳定编码 动态节点) noexcept;
    新动态操作状态 减少引用(稳定编码 动态节点) noexcept;

    // 组合锁序：动态→状态→特征；场景读取须在取得任何计数准备之前完成。
    // 同owner只能有一份活动准备，批内同节点增量先合并；不可重入独立计数写口。
    新动态计数准备结果 准备引用计数参与(const std::vector<新引用计数变化>&) noexcept;
    基础封存追加片段 封存计数参与(新动态计数准备&) const;
    void 登记计数发表(新动态计数准备&, const 基础片段发布回执&) noexcept;
    void 完成计数参与(新动态计数准备&) noexcept;
    void 取消计数参与(新动态计数准备&) noexcept;

private:
    friend class 新_内部治理世界类;
    static 基础持久状态 恢复当前权威(const 基础持久视图&, bool& 首次装入) noexcept;
    static void 撤销首次恢复结构() noexcept;
    friend class 新_场景类;
    std::pair<基础持久状态, std::optional<新候选首次数量动态结构>> 读取候选首次数量动态结构(
        const std::shared_ptr<const 基础持久视图>&, const 基础持久追加候选&) const noexcept;
    std::pair<基础持久状态, std::optional<新候选首次数量动态草案>> 准备候选首次数量动态(
        const std::shared_ptr<const 基础持久视图>&, const 基础持久追加候选&,
        const 新候选首次数量动态结构&, const 新候选首次数量状态输入&,
        const 新候选首次数量状态草案&, 基础节点组追加请求&) const noexcept;
    基础持久状态 确认候选首次数量动态挂接(
        const std::shared_ptr<const 基础持久视图>&, const 基础持久追加候选&,
        const 新候选首次数量动态结构&, const 新候选首次数量状态输入&,
        const 新候选首次数量状态草案&, const 新候选首次数量动态草案&,
        稳定编码 动态列表键, 基础节点组追加请求&) const noexcept;
    基础持久状态 读取候选首次数量动态(
        const std::shared_ptr<const 基础持久视图>&, const 基础持久追加候选&,
        const 新候选首次数量动态结构&, const 新候选首次数量状态输入&,
        const 新候选首次数量状态草案&, const 新候选首次数量动态草案&,
        const 基础候选节点凭据& 后状态, const 基础候选节点凭据& 动态,
        const std::array<基础候选节点凭据, 2>& 状态项,
        std::optional<稳定编码> 实例概念 = std::nullopt, 稳定编码 动态列表键 = {}) const noexcept;
    std::pair<基础持久状态, std::optional<基础候选节点凭据>> 绑定候选首次数量实例动态概念(
        const std::shared_ptr<const 基础持久视图>&, 基础持久追加候选&,
        const 新候选首次数量动态结构&, const 新候选首次数量状态输入&,
        const 新候选首次数量状态草案&, const 新候选首次数量动态草案&,
        const 基础候选节点凭据& 后状态, const 基础候选节点凭据& 动态,
        const std::array<基础候选节点凭据, 2>& 状态项, 稳定编码 动态列表键) const noexcept;

    新动态建立结果 建立已核验动作动态(
        const 新动作动态建立请求& 请求,
        const std::optional<新任务虚拟存在引用>& 内部目标,
        新事实追加保护增量* 增量 = nullptr,
        const std::optional<新方法虚拟存在引用>& 方法目标 = std::nullopt,
        std::optional<稳定编码> 词条目标 = std::nullopt,
        bool 语言范围目标 = false,
        std::optional<稳定编码> 语言输入材料 = std::nullopt) noexcept;
    新动态操作状态 减少组成引用(稳定编码 动态节点) noexcept;

    新_状态类& 状态服务_;
    概念_动态类& 动态概念服务_;
    const 概念_特征类& 特征概念服务_;
    新_存在类* 存在服务_ = nullptr;
    新_二次特征类* 二次特征服务_ = nullptr;
    const 动作方法定义只读提供者* 动作方法定义提供者_ = nullptr;
    const 新_特征类* 动作特征读取_ = nullptr;
    const 新_词类* 词条读取_ = nullptr;
    稳定编码 词条范围概念_{};
    const 新_语言类* 语言范围读取_ = nullptr;
    稳定编码 语言参数结构范围_{};
};

} // namespace 海中鱼巣
