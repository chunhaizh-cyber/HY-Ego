#pragma once

#include <array>
#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <set>
#include <utility>
#include <vector>

#include "../领域/新_场景类.h"
#include "../领域/关系处理服务.h"
#include "../领域/新_特征值类.h"
#include "../领域/概念_特征类.h"
#include "../领域/新_特征类.h"
#include "../领域/概念_二次特征类.h"
#include "../领域/二次特征.材料.h"
#include "../领域/概念_存在类.h"
#include "../领域/新_语言类.h"
#include "../领域/新_词类.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/概念_动态类.h"
#include "../领域/新_因果公共类型.h"
#include "../领域/新_需求类.h"
#include "新_动态特征抽取类.h"
#include "新_动态概念抽象类.h"

namespace 海中鱼巣 {

enum class 新外设消息方向 : std::int64_t;

struct 新原消息角色来源 final {
    稳定编码 M, 外设场景, 外设窗口, 外设正文;
    新外设消息方向 方向;
};

enum class 新原消息角色状态 : std::uint8_t {
    已完成 = 1, 未配置, 未找到, 输入拒绝, 前提已变化, 资源失败, 结构不一致
};

struct 新原消息场景角色事实 final {
    稳定编码 事实节点, 场景, 窗口副本;
    std::optional<稳定编码> 说话者, 受话者;
};

struct 新原消息角色准备结果 final {
    新原消息角色状态 状态;
    std::optional<新原消息场景角色事实> 事实{};
    std::optional<基础封存追加片段> 片段{};
};

struct 新原消息角色读取结果 final {
    新原消息角色状态 状态;
    std::optional<新原消息场景角色事实> 事实{};
};

struct 新本窗身份认知 final {
    稳定编码 采用节点, 场景, 原对端, 已知存在, 原消息, 原角色, 语言定义, 名称关系;
};
struct 新本窗身份认知材料 final {
    新本窗身份认知 对应;
    新临时交互场景来源 外设来源;
    std::vector<基础联合节点快照> 完整保护;
};

class 新自我场景资源接收接口 {
public:
    virtual ~新自我场景资源接收接口() = default;
    virtual void 接收自我场景就绪() noexcept = 0;
};

enum class 新世界初始化状态 : std::uint8_t {
    已完成 = 1,
    无变化 = 2,
    依赖初始化失败 = 3,
    根场景建立失败 = 4,
    结构不一致 = 5,
    资源失败 = 6
};

struct 新世界初始化结果 final {
    新世界初始化状态 状态 = 新世界初始化状态::依赖初始化失败;
    std::optional<稳定编码> 世界树根场景;
    std::optional<稳定编码> 根场景专属存在概念;
};

enum class 新世界动态发布状态 : std::uint8_t {
    已完成并保留实例概念 = 1,
    已完成并采用已有概念 = 2,
    已完成并形成上位概念 = 3,
    已完成且已有聚合概念 = 4,
    入口拒绝 = 5,
    世界树未初始化 = 6,
    动态建立失败 = 7,
    动态挂接失败 = 8,
    动态挂接失败且回滚失败 = 9,
    已登记但概念识别冲突 = 10,
    动态已登记但概念处理未完成 = 11,
    资源失败 = 12
};

struct 新世界动态发布结果 final {
    新世界动态发布状态 状态 = 新世界动态发布状态::入口拒绝;
    std::optional<新动态建立结果> 动态建立结果;
    std::optional<新场景操作状态> 场景挂接结果;
    std::optional<新动态操作状态> 失败回滚结果;
    std::optional<新动态概念自动抽象结果> 概念处理结果;

    bool 成功() const noexcept;
};

enum class 新世界动作发布状态 : std::uint8_t {
    已完成 = 1,
    精确重复 = 2,
    入口拒绝 = 3,
    世界树未初始化 = 4,
    动作建立失败 = 5,
    动作挂接失败 = 6,
    动作挂接失败且回滚失败 = 7,
    资源失败 = 8
};

struct 新世界动作发布结果 final {
    新世界动作发布状态 状态 = 新世界动作发布状态::入口拒绝;
    std::optional<新动态建立结果> 动作建立结果;
    std::optional<新场景操作状态> 场景挂接结果;
    std::optional<新动态操作状态> 失败回滚结果;

    bool 成功() const noexcept;
};

enum class 新世界特征变化状态 : std::uint8_t {
    已完成 = 1,
    无变化 = 2,
    已生成状态但无可连接前状态 = 3,
    入口拒绝 = 4,
    世界树未初始化 = 5,
    场景不存在 = 6,
    存在不属于场景 = 7,
    特征不属于存在 = 8,
    时间不合法 = 9,
    时间非递增 = 10,
    特征更新未完成 = 11,
    动态发布未完成 = 12,
    结构不一致 = 13,
    资源失败 = 14,
    动作不匹配 = 15,
    已改变但动作关联未完成 = 16,
    前提已变化 = 17
};

struct 新世界特征变化结果 final {
    新世界特征变化状态 状态 = 新世界特征变化状态::入口拒绝;
    std::optional<稳定编码> 前状态节点;
    std::optional<稳定编码> 新状态节点;
    std::optional<新场景特征值更新结果> 特征更新结果;
    std::optional<新世界动态发布结果> 动态发布结果;
    std::optional<新动态操作状态> 动作关联结果;
};

struct 新世界I64组合请求 final {
    稳定编码 场景节点, 存在节点, 特征节点;
    std::int64_t 增量;
    稳定编码 动作定义节点, 动作来源节点, 执行主体节点;
};

struct 新世界I64组合准备材料 final {
    稳定编码 场景节点, 存在节点, 特征节点;
    std::int64_t 前值, 后值;
    新状态强时间 核心时间;
    std::optional<稳定编码> 普通动作节点, 前状态节点;
    基础联合节点快照 特征保护;
};

// 同线程、同world owner的单次准备；不跨入口持锁，也不保存上层回调。
class 新世界I64组合准备 final {
public:
    ~新世界I64组合准备() noexcept;
    新世界I64组合准备(新世界I64组合准备&&) noexcept;
    新世界I64组合准备& operator=(新世界I64组合准备&&) noexcept;
    新世界I64组合准备(const 新世界I64组合准备&) = delete;
    新世界I64组合准备& operator=(const 新世界I64组合准备&) = delete;
private:
    struct 实现;
    std::unique_ptr<实现> 实现_;
    explicit 新世界I64组合准备(std::unique_ptr<实现>) noexcept;
    friend class 新_世界树类;
};

struct 新世界I64组合结果 final {
    bool 零增量;
    std::optional<新世界特征变化结果> 变化;
    基础片段发布回执 附加片段回执;
};

struct 新世界引用集合更新依据 final {
    稳定编码 场景节点, 存在节点, 特征节点, 类型根, 旧准确材料节点;
    std::vector<稳定编码> 旧成员组;
    基础联合节点快照 特征保护;
    std::vector<基础联合节点快照> 定位保护组;
    std::vector<基础联合节点快照> 特征完整保护组;
};
struct 新世界引用集合组合请求 final {
    新世界引用集合更新依据 预期依据;
    稳定编码 新准确材料节点, 动作定义节点, 动作来源节点, 执行主体节点;
    std::optional<稳定编码> 既有动作节点;
};
struct 新世界引用集合组合准备材料 final {
    稳定编码 场景节点, 存在节点, 特征节点, 前准确材料节点, 后准确材料节点;
    新状态强时间 核心时间;
    稳定编码 动作节点, 前状态节点;
    基础联合节点快照 特征保护;
};
enum class 新世界引用集合组合状态 : std::uint8_t {
    已读取, 已准备, 已完成, 前提已变化, 目标不合法
};
class 新世界引用集合组合准备 final {
public:
    新世界引用集合组合准备(新世界引用集合组合准备&&) noexcept;
    新世界引用集合组合准备& operator=(新世界引用集合组合准备&&) noexcept;
    ~新世界引用集合组合准备() noexcept;
    新世界引用集合组合准备(const 新世界引用集合组合准备&) = delete;
    新世界引用集合组合准备& operator=(const 新世界引用集合组合准备&) = delete;
private:
    struct 实现;
    std::unique_ptr<实现> 实现_;
    explicit 新世界引用集合组合准备(std::unique_ptr<实现>) noexcept;
    friend class 新_世界树类;
};
struct 新世界引用集合依据读取结果 final {
    新世界引用集合组合状态 状态 = 新世界引用集合组合状态::目标不合法;
    std::optional<新世界引用集合更新依据> 依据;
};
struct 新世界引用集合准备结果 final {
    新世界引用集合组合状态 状态 = 新世界引用集合组合状态::目标不合法;
    std::optional<新世界引用集合组合准备> 准备;
    std::optional<稳定编码> 已发生动作节点, 已取样前状态节点;
};
struct 新世界引用集合组合结果 final {
    新世界引用集合组合状态 状态 = 新世界引用集合组合状态::目标不合法;
    std::optional<新世界特征变化结果> 变化;
    std::optional<基础片段发布回执> 附加片段回执;
};

enum class 新世界需求引用组合状态 : std::uint8_t { 已读取, 已准备, 已完成, 前提已变化, 目标不合法 };
struct 新世界需求引用更新依据 final {
    稳定编码 场景节点, 存在节点, 特征节点, 类型根;
    std::optional<稳定编码> 原需求节点, 前状态节点;
    基础联合节点快照 特征保护;
    std::vector<基础联合节点快照> 定位保护组;
};
struct 新世界需求引用组合请求 final {
    新世界需求引用更新依据 预期依据;
    稳定编码 新需求节点, 动作定义节点, 动作来源节点, 执行主体节点;
    std::optional<稳定编码> 既有动作节点;
    新需求发生方式 发生方式=新需求发生方式::新需求;
};
struct 新世界需求引用准备材料 final {
    新世界需求引用更新依据 依据;
    稳定编码 新需求节点, 动作节点;
    基础联合节点快照 特征保护;
};
class 新世界需求引用组合准备 final {
public:
    新世界需求引用组合准备(新世界需求引用组合准备&&) noexcept;
    新世界需求引用组合准备& operator=(新世界需求引用组合准备&&) noexcept;
    ~新世界需求引用组合准备() noexcept;
    新世界需求引用组合准备(const 新世界需求引用组合准备&) = delete;
    新世界需求引用组合准备& operator=(const 新世界需求引用组合准备&) = delete;
private:
    struct 实现;
    explicit 新世界需求引用组合准备(std::unique_ptr<实现>) noexcept;
    std::unique_ptr<实现> 实现_;
    friend class 新_世界树类;
};
struct 新世界需求引用依据读取结果 final {
    新世界需求引用组合状态 状态 = 新世界需求引用组合状态::目标不合法;
    std::optional<新世界需求引用更新依据> 依据;
};
struct 新世界需求引用准备结果 final {
    新世界需求引用组合状态 状态 = 新世界需求引用组合状态::目标不合法;
    std::optional<新世界需求引用组合准备> 准备;
    std::optional<稳定编码> 已发生动作节点;
};
struct 新世界需求引用组合结果 final {
    新世界需求引用组合状态 状态 = 新世界需求引用组合状态::目标不合法;
    std::optional<新世界特征变化结果> 变化;
    std::optional<基础片段发布回执> 附加片段回执;
};

// 只用于普通应用组合根装配独立领域服务；不提供任务、方法或治理入口。
struct 新世界事实服务引用 final {
    新_特征值类& 特征值服务;
    概念_特征类& 特征概念服务;
    新_特征类& 特征服务;
    概念_二次特征类& 二次特征概念服务;
    概念_存在类& 存在概念服务;
    新_语言类& 语言服务;
    新_词类& 词服务;
    概念_名称关系类& 名称关系服务;
    新_状态类& 状态服务;
    新_存在类& 存在服务;
    新_动态类& 动态服务;
    新_场景类& 场景服务;
    const 概念_动态类& 动态概念服务;
};

// ARCH-L3 / DATA-L3 综合语义编排层。它只组合新版领域类的公开入口，
// 不直接写基础节点、字段或关系，也不建立第二份场景、状态、动态或概念事实。
std::optional<std::uint64_t> 选择下一个服务权限(std::optional<std::uint64_t> 最大) noexcept;

enum class 新活动服务登记状态 : std::uint8_t {
    入口拒绝, 前提已变化, 资格待定, 资格排除, 权限已满, 资源失败, 已是当前, 已登记, 已处理
};
struct 新活动服务登记结果 final {
    新活动服务登记状态 状态;
    std::optional<std::uint64_t> 权限;
    std::optional<稳定编码> 服务状态节点;
    std::optional<稳定编码> 被动动作, 认知来源, 认知存在;
};

struct 新自我关注交互场景保护 final {
    bool 已配置 = false;
    bool 前提已变化 = false;
    std::optional<新临时交互场景信息> 场景;
    std::vector<基础联合节点快照> 完整保护;
    std::shared_ptr<const std::atomic<std::uint64_t>> 版本;
    std::uint64_t 读到版本 = 0;
};

class 新_世界树类;

} // namespace 海中鱼巣
