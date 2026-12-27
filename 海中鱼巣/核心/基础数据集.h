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
// 容许变化比较（与 容许新增入向预期组 的发布核验同一判据）：本体字段相同；原外部关系（含类型、角色或顺序）
// 全部仍在，新增外部关系的另一端不属于读取组；原入向字段引用中来源属于读取组者须仍在，其它入向引用增删不算变化。依据：推导用到引用 S→N 必然读取了 S（S 在同组内，S 本体改变即被发现）；来源不在组内
// 的入向引用未被本步读取，其新增或删除都不是本步依据的变化（变化分类①③，2026-11-08用户裁决）。
bool 联合快照容许变化判定(const 基础联合节点快照& 当前, const 基础联合节点快照& 预期,
    const std::set<稳定编码>& 读取组节点);
std::set<稳定编码> 联合快照组节点(const std::vector<基础联合节点快照>& 组);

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
    friend class 基础数据集;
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
    friend class 基础数据集;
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
struct 基础互引节点建立请求 final {
    基础节点建立请求 新节点;
    稳定编码 反向引用所属节点, 反向引用字段节点;
    std::vector<基础联合节点快照> 预期节点组;
};
struct 基础互引节点建立结果 final {
    基础互引节点操作状态 状态 = 基础互引节点操作状态::入口拒绝;
    std::optional<稳定编码> 节点, 反向字段关系, 组织关系;
};
struct 基础互引节点删除请求 final {
    稳定编码 节点, 上级节点, 反向字段关系;
    std::vector<基础联合节点快照> 预期节点组;
};

class 基础数据集;

struct 基础自键定义 final {
    std::string_view 标记;
    稳定编码 节点;
};

struct 基础结构自键读回 final {
    基础结构操作状态 状态 = 基础结构操作状态::入口拒绝;
    std::vector<稳定编码> 节点组;
};

// 结构所有者提供本域的固定标记与物理节点。底座只校验和发表直接字段。
基础结构操作状态 发表基础结构自键(
    基础数据集& 数据, std::span<const 基础自键定义> 定义组);
基础结构自键读回 读取基础结构自键(
    const 基础数据集&, std::span<const std::string_view> 标记组);


// 宿主生命周期专用。技术身份只用于核同存储，不能作为业务编码。
using 基础数据集标识 = std::array<std::uint8_t, 16>;
enum class 数据集打开意图 : std::uint8_t { 首建 = 1, 重开 };
struct 数据集打开请求 final {
    数据集打开意图 意图{};
    std::wstring 绝对目录;
    // 首建前由宿主分配并保全。重开必须提供同一标识，禁止空标识认领目录。
    基础数据集标识 预期标识{};
    std::uint64_t 文件字节上限 = 512ULL * 1024 * 1024;
    std::uint64_t 检查点间隔字节 = 32ULL * 1024 * 1024;
};
enum class 数据集存储状态 : std::uint8_t {
    已完成 = 1, 入口拒绝, 资源失败, 身份不符, 资料损坏, 结构冲突, 提交未定
};
enum class 数据集存储阶段 : std::uint8_t {
    准入 = 1, 目录, 存储头, 快照, 增量, 索引, 引导核收, 检查点, 关闭
};
struct 数据集存储结果 final {
    数据集存储状态 状态 = 数据集存储状态::入口拒绝;
    数据集存储阶段 阶段 = 数据集存储阶段::准入;
    int 系统错误 = 0;
    std::uint64_t 文件位置 = 0;
    bool 可重试 = false;
};
struct 数据集打开结果 final {
    数据集存储结果 结果;
    基础数据集标识 标识{};
    bool 已核收 = false;
    std::uint64_t 预留上界 = 0;
};

class 基础数据集 final {
    friend 基础结构操作状态 发表基础结构自键(
        基础数据集&, std::span<const 基础自键定义>);
    friend 基础结构自键读回 读取基础结构自键(
        const 基础数据集&, std::span<const std::string_view>);
public:
    基础数据集() = default;
    数据集打开结果 打开(const 数据集打开请求& 请求) noexcept;
    数据集存储结果 核收首次引导() noexcept;
    数据集存储结果 形成检查点() noexcept;
    数据集存储结果 关闭() noexcept;
    基础数据集(const 基础数据集&) = delete;
    基础数据集& operator=(const 基础数据集&) = delete;

    // 诊断责任：向上送出。空编码表示参数无效、引用不存在或资源失败。
    稳定编码 新建节点() noexcept;
    稳定编码 新建节点(稳定编码 上级节点) noexcept;
    bool 删除节点(稳定编码 节点) noexcept;
    bool 有入向字段引用(稳定编码 节点) const noexcept;
    bool 有入向字段引用(稳定编码 节点, 稳定编码 忽略所属节点) const noexcept;
    // 显式完整删除集一次校验、一次移除；集合外引用阻止全部拆除。
    基础结构操作状态 原子删除节点结构(
        const std::vector<稳定编码>& 节点组,
        const std::vector<稳定编码>& 字段关系组,
        const std::vector<稳定编码>& 外部关系组) noexcept;
    // 零写入；允许组只豁免精确内容入边，不豁免任何字段键消费。
    // 已完成不是删除许可，也不持有跨调用保留锁。
    基础结构操作状态 检查节点结构引用闭包(
        const std::vector<稳定编码>& 节点组,
        const std::vector<稳定编码>& 自有字段关系组,
        const std::vector<稳定编码>& 结构外部关系组,
        const std::vector<稳定编码>& 允许外部入向字段关系组) const noexcept;
    std::optional<基础节点> 查询节点(稳定编码 节点) const noexcept;

    // 新节点及初始结构一次发布；失败无公开半结构，已分配编码不回退。
    基础节点建立结果 原子建立节点(const 基础节点建立请求& 请求) noexcept;
    基础节点组建立结果 原子建立节点组(
        const std::vector<基础组内新节点>& 请求) noexcept;
    // 诊断责任：结构/资源状态向上送出；内部不变量异常进入工程终止链。
    基础节点组追加结果 原子追加节点组(
        const 基础节点组追加请求& 请求) noexcept;
    // 独立只读检查使用共享锁；不取得跨调用的提交许可。
    基础节点组追加状态 核验只读预期(const 基础只读预期& 预期) const noexcept;
    基础节点组追加状态 核验联合节点预期(
        const std::vector<基础联合节点快照>& 预期) const noexcept;
    // 封存零事实写入；组合只调用一次既有原子追加，回执在发布前预分配。
    基础片段封存结果 封存原子追加片段(
        const 基础节点组追加请求& 请求) noexcept;
    基础片段组合结果 原子追加封存片段组(
        const std::vector<基础封存追加片段>& 片段组) noexcept;
    基础组合发表结果 提交结构变化(const 基础节点组追加请求& 请求) noexcept;
    基础组合发表结果 提交结构变化(const std::vector<基础封存追加片段>& 片段组) noexcept;
    基础节点结构结果 查询完整节点结构(稳定编码 节点) const noexcept;
    基础引用节点结构结果 查询字段引用节点结构(
        稳定编码 目标节点, 稳定编码 字段节点) const noexcept;
    // 仅返回一次共享读下的节点和自有字段副本，不能据此判断入向引用或外部关系。
    // 成功按编码升序逐项返回，缺节点保留请求编码和空值；批失败清空结果。
    基础结构操作状态 查询节点组自有结构(const std::vector<稳定编码>& 节点组,
        std::vector<std::pair<稳定编码, std::optional<基础节点结构>>>& 结果) const noexcept;
    基础联合节点查询结果 查询节点组完整结构(
        const std::vector<稳定编码>& 节点组) const noexcept;
    基础字段组合变化结果 原子比较变更字段组(
        const 基础字段组合变化请求& 请求) noexcept;
    基础互引节点建立结果 原子建立互引节点(
        const 基础互引节点建立请求& 请求) noexcept;
    基础互引节点操作状态 原子删除互引节点(
        const 基础互引节点删除请求& 请求) noexcept;

    // 诊断责任：向上送出。空编码或 false 表示参数无效、引用不存在或资源失败。
    稳定编码 添加关系(稳定编码 源节点, 稳定编码 目标节点,
        基础外部关系类型 类型, std::int64_t 角色或顺序 = 0) noexcept;
    bool 修改关系(稳定编码 关系, 稳定编码 源节点, 稳定编码 目标节点,
        基础外部关系类型 类型, std::int64_t 角色或顺序 = 0) noexcept;
    bool 删除关系(稳定编码 关系) noexcept;
    std::optional<基础外部关系> 查询关系(稳定编码 关系) const noexcept;
    std::vector<基础外部关系> 查询源关系(
        稳定编码 源节点, 基础外部关系类型 类型) const;
    std::vector<基础外部关系> 查询目标关系(
        稳定编码 目标节点, 基础外部关系类型 类型) const;

    // 字段允许同一“所属节点 + 字段节点”存在多项；数量约束由上层数据类决定。
    稳定编码 添加字段值(稳定编码 节点, 稳定编码 字段节点,
        基础值 值) noexcept;
    稳定编码 添加字段节点(稳定编码 节点, 稳定编码 字段节点,
        稳定编码 目标节点) noexcept;
    bool 修改字段值(稳定编码 字段关系, 基础值 值) noexcept;
    bool 修改字段节点(稳定编码 字段关系, 稳定编码 目标节点) noexcept;
    bool 删除字段(稳定编码 字段关系) noexcept;
    std::optional<基础字段关系> 查询字段关系(稳定编码 字段关系) const noexcept;
    std::vector<基础字段关系> 查询字段(
        稳定编码 节点, 稳定编码 字段节点) const;
    // 反向查询某个字段节点中指向目标节点的全部字段关系。
    std::vector<基础字段关系> 查询目标字段(
        稳定编码 目标节点, 稳定编码 字段节点) const;

private:
    // 调用者已持本对象共享/独占锁；追加事务在同一独占锁内复用。
    基础节点组追加状态 核验只读预期已加锁(const 基础只读预期& 预期) const;
    基础结构操作状态 检查节点结构引用闭包已加锁(
        const std::vector<稳定编码>& 节点组,
        const std::vector<稳定编码>& 自有字段关系组,
        const std::vector<稳定编码>& 结构外部关系组,
        const std::vector<稳定编码>& 允许外部入向字段关系组,
        bool 拒绝全部字段键消费) const;
    struct 写入守卫;
    基础节点组追加结果 追加并核自键(
        const 基础节点组追加请求& 请求, std::span<const 基础自键定义> 新自键) noexcept;

    // 仅由持有本对象独占锁的原子建立入口调用，不重入公开函数。
    基础节点组建立结果 原子建立节点组已加锁(
        const std::vector<基础组内新节点>& 请求,
        std::optional<稳定编码> 上级节点);
    稳定编码 分配编码();
    bool 节点存在(稳定编码 节点) const noexcept;
    bool 节点被引用(稳定编码 节点) const noexcept;
    // 只在本对象锁内使用；索引存编码而不是字段副本或跨发布迭代器。
    using 字段索引键 = std::tuple<std::uint64_t, std::uint64_t, std::uint64_t>;
    void 插入字段已加锁(基础字段关系 字段);
    void 插入关系已加锁(基础外部关系 关系);
    基础结构操作状态 修改关系受检(稳定编码 关系, 稳定编码 源节点, 稳定编码 目标节点,
        基础外部关系类型 类型, std::int64_t 角色或顺序) noexcept;
    void 删除关系已加锁(const 基础外部关系& 关系) noexcept;
    void 读取节点关系已加锁(稳定编码 节点, bool 出向,
        std::optional<基础外部关系类型> 类型, std::vector<基础外部关系>& 结果) const;
    void 核验字段索引已加锁(const 基础字段关系& 字段) const;
    void 删除字段已加锁(const 基础字段关系& 字段) noexcept;
    template<class 项>
    基础结构操作状态 读取节点组已加锁(const std::vector<稳定编码>& 节点组, std::vector<项>& 结果) const;
    void 读取节点字段已加锁(稳定编码 节点, std::vector<基础字段关系>& 结果) const;
    基础联合节点快照 读取联合快照已加锁(稳定编码 节点) const;
    基础互引节点操作状态 复核联合预期已加锁(
        const std::vector<基础联合节点快照>& 预期,
        const std::set<std::uint64_t>& 必需) const;

    struct 持久会话;
    struct 结构写集;
    std::shared_ptr<持久会话> 持久_;
    bool 禁止访问_ = false;
    数据集存储结果 关闭结果_{数据集存储状态::入口拒绝, 数据集存储阶段::关闭};
    void 核验可用已加锁() const noexcept;
    void 预留编码已加锁(std::uint64_t 必需界);
    void 提交写集已加锁(const 结构写集& 写集, std::uint64_t 下一编码);
    void 安装恢复候选已加锁(基础数据集& 候选) noexcept;
    void 准备恢复索引();
    void 发布新增已加锁(基础数据集& 新增);
    mutable std::shared_mutex 互斥_;
    // 仅启动绑定。绑定后本实例没有本地事实、旧写入口关闭。
    // 首次封存时在锁内生成，之后不变；旧句柄不能用于地址复用后的新数据集。
    std::shared_ptr<const int> 封存实例身份_;
    std::uint64_t 下一个编码_ = 1;
    std::map<std::uint64_t, 基础节点> 节点_;
    std::map<std::uint64_t, 基础外部关系> 外部关系_;
    std::map<std::uint64_t, 基础字段关系> 字段关系_;
    std::set<字段索引键> 所属字段索引_; // 所属节点、字段节点、字段关系编码
    std::set<字段索引键> 目标字段索引_; // 字段节点、引用目标、字段关系编码
    using 节点编码索引键 = std::pair<std::uint64_t, std::uint64_t>;
    std::set<节点编码索引键> 入向字段索引_; // 引用目标、字段关系编码
    std::set<节点编码索引键> 字段节点索引_; // 字段节点、字段关系编码（含直接值）
    std::set<字段索引键> 源关系索引_; // 源节点、关系类型、关系编码
    std::set<字段索引键> 目标关系索引_; // 目标节点、关系类型、关系编码
};

// 新数据架构共用唯一基础数据集；各类数据树以其中的根节点区分。
extern 基础数据集 全局基础数据集;

} // namespace 海中鱼巣
