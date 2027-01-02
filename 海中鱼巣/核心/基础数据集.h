#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <shared_mutex>
#include <span>
#include <string_view>
#include <string>
#include <tuple>
#include <utility>
#include <variant>
#include <vector>


namespace 海中鱼巣 {

// 仅供尚未迁完的旧材料及参数声明。无数据集对象、读写或持久化入口。
// 新库身份与发布合同只使用新_基础数据集。

struct 稳定编码 final {
    std::uint64_t 值 = 0;
    friend bool operator==(const 稳定编码&, const 稳定编码&) = default;
    friend bool operator<(const 稳定编码& 左, const 稳定编码& 右) noexcept {
        return 左.值 < 右.值;
    }
};

inline bool 有效(稳定编码 编码) noexcept { return 编码.值 != 0; }

// 直接值只是字段末端的原始材料，不取得独立稳定编码或业务语义。
using 基础原始值 = std::variant<std::int64_t,
    std::vector<std::int64_t>, std::vector<std::uint64_t>, std::string>;

struct 基础值 final {
    基础原始值 材料;
    friend bool operator==(const 基础值&, const 基础值&) = default;
};

struct 基础节点 final {
    稳定编码 编码;
    friend bool operator==(const 基础节点&, const 基础节点&) = default;
};

enum class 基础外部关系类型 : std::uint8_t {
    父子 = 1,
    兄弟 = 2
};

struct 基础外部关系 final {
    稳定编码 编码;
    稳定编码 源节点;
    稳定编码 目标节点;
    基础外部关系类型 类型 = 基础外部关系类型::父子;
    std::int64_t 角色或顺序 = 0;
    friend bool operator==(const 基础外部关系&, const 基础外部关系&) = default;
};

// 稳定编码内容表示字段指向另一个节点；基础值内容表示字段直接保存原始材料。
using 基础字段内容 = std::variant<基础值, 稳定编码>;

struct 基础字段关系 final {
    稳定编码 编码;
    稳定编码 所属节点;
    稳定编码 字段节点;
    基础字段内容 内容;
    friend bool operator==(const 基础字段关系&, const 基础字段关系&) = default;
};

enum class 基础结构操作状态 : std::uint8_t {
    已完成 = 1, 入口拒绝, 节点不存在, 引用不存在, 资源失败, 内部不一致,
    引用仍存在
};

struct 基础节点初始字段 final {
    稳定编码 字段节点;
    基础字段内容 内容;
};

struct 基础节点建立请求 final {
    std::optional<稳定编码> 上级节点;
    std::vector<基础节点初始字段> 字段组;
};

struct 基础节点建立结果 final {
    基础结构操作状态 状态 = 基础结构操作状态::入口拒绝;
    std::optional<稳定编码> 节点;
};

// 组内索引仅用于本次调用，发布时转换为正式节点引用。
struct 基础组内节点引用 final {
    std::size_t 索引 = 0;
};

using 基础组内字段内容 = std::variant<基础值, 稳定编码, 基础组内节点引用>;

struct 基础组内初始字段 final {
    稳定编码 字段节点;
    基础组内字段内容 内容;
};

struct 基础组内U64初始字段 final {
    稳定编码 字段节点;
    std::vector<std::variant<std::uint64_t, 稳定编码, 基础组内节点引用>> 元素组;
};

struct 基础组内新节点 final {
    std::vector<基础组内初始字段> 字段组;
    // 仅组合追加支持。节点正式编码同时作为这个初始字段的宿主和字段键。
    std::optional<std::string> 自键标记 = std::nullopt;
    // 仅组合追加支持。发布时将组内槽解析成普通 U64 数组元素。
    std::optional<基础组内U64初始字段> 待解析U64字段 = std::nullopt;
};

struct 基础节点组建立结果 final {
    基础结构操作状态 状态 = 基础结构操作状态::入口拒绝;
    std::vector<稳定编码> 节点组;
};

struct 基础节点结构 final {
    基础节点 节点;
    std::vector<基础字段关系> 字段组;
};

struct 基础联合节点快照 final {
    基础节点结构 结构;
    std::vector<基础外部关系> 入向外部关系组, 出向外部关系组;
    std::vector<基础字段关系> 入向字段组;
};
// 只读集合保护不授予追加、替换、删除或外部关系写入资格。
struct 基础只读字段集合预期 final {
    稳定编码 节点;
    std::optional<稳定编码> 字段节点;
    std::vector<稳定编码> 排除字段键组;
    std::vector<基础字段关系> 字段组;
};
struct 基础只读外部关系集合预期 final {
    稳定编码 节点;
    bool 出向 = false;
    基础外部关系类型 类型 = 基础外部关系类型::父子;
    std::optional<std::int64_t> 角色或顺序;
    std::optional<稳定编码> 对端节点;
    std::vector<基础外部关系> 关系组;
};
struct 基础只读预期 final {
    std::vector<基础节点> 节点组;
    std::vector<基础只读字段集合预期> 字段集合组;
    std::vector<基础只读外部关系集合预期> 外部关系集合组;
};
struct 基础字段组合替换 final {
    稳定编码 字段关系;
    基础字段内容 新内容;
};
struct 基础组内外部关系 final {
    std::variant<稳定编码, 基础组内节点引用> 源节点, 目标节点;
    基础外部关系类型 类型 = 基础外部关系类型::父子;
    std::int64_t 角色或顺序 = 0;
};

// 追加可与具备完整联合预期的字段替换/删除、外部边共同发布。
struct 基础既有节点追加字段 final {
    稳定编码 所属节点, 字段节点;
    基础组内字段内容 内容;
};
struct 基础窄写字段键 final {
    稳定编码 所属节点,字段节点;
};
// 对写入时的当前单值字段操作，不比较调用方的旧快照。
struct 基础当前字段赋值 final {
    稳定编码 所属节点, 字段节点;
    基础组内字段内容 内容;
};
struct 基础当前整数递增 final { 稳定编码 所属节点, 字段节点; };
struct 基础当前字段变化 final {
    std::optional<基础字段关系> 前;
    基础字段关系 后;
};
struct 基础节点组追加请求 final {
    std::vector<基础组内新节点> 新节点组;
    std::vector<基础既有节点追加字段> 追加字段组;
    std::vector<基础节点结构> 预期既有节点组;
    std::vector<基础联合节点快照> 预期联合节点组;
    // 容许新增入向的联合预期（2026-11-08用户裁决：内部世界信息允许随时变化，按变化种类应对）：
    // 节点本体字段须与快照相同；原外部关系须全部仍在，新增外部关系另一端须在本组外；原入向字段引用中来源属于本组者
    // 须仍在。来源在本组外的入向字段引用（状态/动态历史、新成员、他节点改值等）增删不判预期不符。只用于发布时核验，不授予写入宿主资格。
    std::vector<基础联合节点快照> 容许新增入向预期组;
    std::vector<基础字段组合替换> 替换字段组;
    std::vector<基础组内外部关系> 追加外部关系组;
    std::vector<稳定编码> 删除字段关系组;
    基础只读预期 只读预期;
    // 精确物理删除；不级联，提交时在整个候选变化集上检查剩余引用。
    std::vector<稳定编码> 删除节点组;
    std::vector<稳定编码> 删除外部关系组;
    // 各写键须有相同宿主/字段键的精确只读集合预期；端点须有只读节点身份。
    std::vector<基础窄写字段键> 窄写字段键组;
    std::vector<稳定编码> 窄关系端点组;
    // 当前赋值允许字段缺失时建立；递增要求已有唯一整数，达到上限时保持上限。
    std::vector<基础当前字段赋值> 当前字段赋值组;
    std::vector<基础当前整数递增> 当前整数递增组;
    // 仅授权向指定既有节点的字段追加，不依赖调用方的旧字段集合。
    std::vector<基础窄写字段键> 当前追加字段键组;
};
enum class 基础节点组追加状态 : std::uint8_t {
    已完成 = 1, 入口拒绝, 节点不存在, 引用不存在,
    预期不符, 资源失败, 内部不一致, 引用仍存在
};
struct 基础节点组追加结果 final {
    基础节点组追加状态 状态 = 基础节点组追加状态::入口拒绝;
    std::vector<稳定编码> 新节点组;
    std::vector<稳定编码> 追加字段关系组;
    std::vector<稳定编码> 追加外部关系组;
    std::vector<std::vector<稳定编码>> 新节点初始字段关系组;
    // 与请求顺序一致：先赋值组，后递增组；保留锁内实际前后事实。
    std::vector<基础当前字段变化> 当前字段变化组;
    bool 有变化 = false;
};

// 同一数据集内的不可变技术材料；不开放owner的原始写集。
class 基础封存追加片段 final {
public:
    基础封存追加片段(const 基础封存追加片段&) noexcept = default;
    基础封存追加片段(基础封存追加片段&&) noexcept = default;
    基础封存追加片段& operator=(const 基础封存追加片段&) noexcept = default;
    基础封存追加片段& operator=(基础封存追加片段&&) noexcept = default;
private:
    struct 内容;
    explicit 基础封存追加片段(std::shared_ptr<const 内容>) noexcept;
    std::shared_ptr<const 内容> 内容_;
    friend class 基础片段发布回执;
};

struct 基础片段封存结果 final {
    基础节点组追加状态 状态 = 基础节点组追加状态::入口拒绝;
    std::optional<基础封存追加片段> 片段;
};

// 回执与封存内容身份绑定；复制只共享已发布的只读结果，不复制编码数组。
class 基础片段发布回执 final {
public:
    基础片段发布回执(const 基础片段发布回执&) noexcept = default;
    基础片段发布回执(基础片段发布回执&&) noexcept = default;
    基础片段发布回执& operator=(const 基础片段发布回执&) noexcept = default;
    基础片段发布回执& operator=(基础片段发布回执&&) noexcept = default;
    bool 对应片段(const 基础封存追加片段&) const noexcept;
    const std::vector<稳定编码>& 新节点组() const noexcept;
    const std::vector<稳定编码>& 追加字段关系组() const noexcept;
    const std::vector<稳定编码>& 追加外部关系组() const noexcept;
    const std::vector<std::vector<稳定编码>>& 新节点初始字段关系组() const noexcept;
    const std::vector<基础当前字段变化>& 当前字段变化组() const noexcept;
private:
    struct 内容;
    explicit 基础片段发布回执(std::shared_ptr<const 内容>) noexcept;
    std::shared_ptr<const 内容> 内容_;
};

struct 基础片段组合结果 final {
    基础节点组追加状态 状态 = 基础节点组追加状态::入口拒绝;
    std::vector<基础片段发布回执> 片段回执组;
    bool 有变化 = false;
};

enum class 基础组合发表状态 : std::uint8_t {
    已发表, 无变化, 入口拒绝, 前提已变化, 资源失败, 内部不一致 = 7
};
struct 基础组合发表结果 final {
    基础组合发表状态 状态 = 基础组合发表状态::入口拒绝;
    std::optional<基础节点组追加状态> 结构状态;
    std::vector<基础片段发布回执> 回执组;
};

struct 基础节点结构结果 final {
    基础结构操作状态 状态 = 基础结构操作状态::入口拒绝;
    std::optional<基础节点结构> 结构;
};

struct 基础引用节点结构结果 final {
    基础结构操作状态 状态 = 基础结构操作状态::入口拒绝;
    std::vector<基础字段关系> 引用字段组;
    std::vector<基础节点结构> 来源节点组;
};

struct 基础联合节点读取项 final {
    稳定编码 查询节点;
    std::optional<基础联合节点快照> 快照;
};
struct 基础联合节点查询结果 final {
    基础结构操作状态 状态 = 基础结构操作状态::入口拒绝;
    std::vector<基础联合节点读取项> 节点组;
};
struct 基础字段组合追加 final {
    稳定编码 所属节点, 字段节点;
    基础字段内容 内容;
};
struct 基础字段组合变化请求 final {
    std::vector<基础联合节点快照> 预期节点组;
    std::vector<稳定编码> 删除字段关系组;
    std::vector<基础字段组合替换> 替换字段组;
    std::vector<基础字段组合追加> 追加字段组;
};
enum class 基础字段组合变化状态 : std::uint8_t {
    已完成 = 1, 入口拒绝, 节点不存在, 引用不存在,
    预期不符, 编码耗尽, 资源失败
};
struct 基础字段组合变化结果 final {
    基础字段组合变化状态 状态 = 基础字段组合变化状态::入口拒绝;
    std::vector<稳定编码> 追加字段关系组;
};
enum class 基础互引节点操作状态 : std::uint8_t {
    已完成 = 1, 入口拒绝, 节点不存在, 引用不存在,
    资源失败, 内部不一致, 引用仍存在, 预期不符
};

} // namespace 海中鱼巣
