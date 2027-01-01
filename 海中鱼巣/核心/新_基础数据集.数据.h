#pragma once

#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace 海中鱼巣 { class 新_基础数据集; }

namespace 海中鱼巣::基础数据 {
class 编码器;
class 发布器;
enum class 结论 : std::uint16_t;

// 正数短码内联。长码保存除最低字外的全部高字，最高字在前。
class 稳定码 final {
    friend class 编码器;
    std::uint64_t 低字{};
    std::shared_ptr<const std::vector<std::uint64_t>> 高字;
public:
    稳定码() noexcept = default;
    稳定码(const 稳定码&) noexcept = default;
    稳定码& operator=(const 稳定码&) noexcept = default;
    std::strong_ordering operator<=>(const 稳定码&) const noexcept;
    bool operator==(const 稳定码&) const noexcept;

    // 只转换数值，使用前须按原库核对对象与资格。预算以 ASCII 字符计。
    [[nodiscard]] std::variant<std::string, 结论> 转十进制(std::size_t 字符预算 = SIZE_MAX) const noexcept;
    [[nodiscard]] static std::variant<稳定码, 结论> 解析十进制(std::string_view 文本, std::size_t 字符预算 = SIZE_MAX) noexcept;
};

using 库标识 = std::array<std::uint8_t, 16>;
using 直接值 = std::variant<std::int64_t, std::vector<std::int64_t>, std::vector<std::uint64_t>, std::string>;
using 字段内容 = std::variant<直接值, 稳定码>;
enum class 边类 : std::uint8_t { 父子 = 1, 兄弟 = 2 };
enum class 种类 : std::uint8_t { 节点 = 1, 边 = 2, 字段 = 3 };
enum class 方向 : std::uint8_t { 出向 = 1, 入向 = 2 };
enum class 结论 : std::uint16_t {
    已打开 = 1,
    已核收 = 2,
    完整已读 = 3,
    批已推进 = 4,
    批已到末端 = 5,
    已计数 = 6,
    核对成立 = 7,
    核对不成立 = 8,
    已封存 = 9,
    零变化 = 10,
    已发表 = 11,
    保存已确认 = 12,
    检查点已生效 = 13,
    已关闭 = 14,
    入口非法 = 101,
    空编码 = 102,
    对象未找到 = 103,
    对象类别不符 = 104,
    关系类型不支持 = 105,
    引用目标未找到 = 106,
    仍被引用 = 107,
    重复或基数冲突 = 108,
    必要前提变化 = 109,
    并发冲突 = 110,
    资源失败 = 111,
    未开放或已停门 = 112,
    屏障超时未确认 = 113,
    内部不一致 = 201,
    保存故障 = 202,
    提交未定 = 203,
    库身份不符 = 204,
    格式不支持 = 205,
    已占用 = 206,
    材料不完整 = 207,
    恢复证据冲突 = 208
};
enum class 阶段 : std::uint8_t {
    无, 打开定位, 取材, 预检, 预留, 加锁, 重验, 分配, 构页, 发表, 增量, 确认, 检查点, 重开校验, 核收, 关闭
};
enum class 确定性 : std::uint8_t { 未发表, 已发表, 未定 };
enum class 保存结论 : std::uint8_t { 不适用, 尚未确认, 已确认 };
struct 回执 {
    结论 结果状态{};
    阶段 失败阶段{};
    std::optional<std::uint64_t> 位置;
    std::string 诊断;
};

struct 节点 {
    稳定码 编码;
    bool operator==(const 节点&) const = default;
};
struct 外部关系 {
    稳定码 编码, 源, 目标;
    边类 类型{};
    std::int64_t 角色{};
    bool operator==(const 外部关系&) const = default;
};
struct 字段关系 {
    稳定码 编码, 宿主, 键;
    字段内容 内容;
    bool operator==(const 字段关系&) const = default;
};
using 记录 = std::variant<节点, 外部关系, 字段关系>;

enum class 意图 : std::uint8_t { 首建 = 1, 重开 = 2, 独立临时 = 3 };
struct 打开请求 {
    std::string 受控路径;
    意图 用途{};
    库标识 预期库{};
    std::uint64_t 页框字节 = 256ull << 20, 队列字节 = 64ull << 20, 队列组数 = 4096;
};
struct 打开结果 : 回执 {
    库标识 原库{};
    意图 用途{};
    bool 已核收{};
    std::optional<稳定码> 入口根;
};
struct 核收引导请求 { 库标识 预期库{}; bool 装配已核对{}; 稳定码 入口根; };
struct 核收引导结果 : 回执 {};
struct 保存屏障请求 { std::uint64_t 等待毫秒{}; };
struct 保存屏障结果 : 回执 {};
struct 形成检查点请求 {};
struct 形成检查点结果 : 回执 {};
struct 关闭请求 {};
struct 关闭结果 : 回执 {
    确定性 收尾{};
    保存结论 末次保存{}, 检查点核收{};
};

struct 整数区间 {
    std::optional<std::int64_t> 下界, 上界;
    bool 包含下界 = true, 包含上界 = false;
    bool operator==(const 整数区间&) const = default;
};
using 限定 = std::variant<字段内容, 整数区间>;
struct 同项条件 {
    稳定码 键;
    限定 条件;
    bool operator==(const 同项条件&) const = default;
};
struct 按码项 {
    种类 类别{};
    稳定码 编码;
    bool operator==(const 按码项&) const = default;
};
struct 邻接项 {
    稳定码 起点;
    方向 朝向{};
    边类 类型{};
    std::optional<std::int64_t> 角色;
    std::optional<稳定码> 对端;
    bool operator==(const 邻接项&) const = default;
};
struct 宿主字段项 {
    稳定码 宿主, 键;
    std::optional<限定> 条件;
    bool operator==(const 宿主字段项&) const = default;
};
struct 目标引用项 {
    稳定码 目标;
    std::optional<稳定码> 键;
    bool operator==(const 目标引用项&) const = default;
};
struct 闭包项 {
    稳定码 目标;
    bool operator==(const 闭包项&) const = default;
};
struct 自键项 {
    直接值 标记;
    bool operator==(const 自键项&) const = default;
};
struct 逆查项 {
    稳定码 键;
    限定 条件;
    bool 要求有序定位{};
    bool operator==(const 逆查项&) const = default;
};
struct 固定投影项 {
    std::vector<稳定码> 必须节点, 首跳起点;
    边类 类型{};
    std::int64_t 角色{};
    稳定码 目标键;
    bool operator==(const 固定投影项&) const = default;
};
using 驱动项 = std::variant<按码项, 邻接项, 宿主字段项, 目标引用项, 闭包项, 自键项, 逆查项, 固定投影项>;
struct 读取项 {
    驱动项 范围;
    std::vector<同项条件> 同宿主;
    std::vector<稳定码> 附带键;
    bool 只取身份{};
    bool operator==(const 读取项&) const = default;
};
struct 续键 {
    读取项 原范围;
    std::optional<稳定码> 下界, 上界;
    std::uint8_t 次序{};
    std::vector<稳定码> 最后完成键;
};
struct 窗口 {
    std::uint64_t 检查项{}, 检查页{}, 读取字节{}, 返回项{}, 返回字节{};
    std::optional<稳定码> 下界, 上界;
    std::optional<续键> 上次;
};
struct 读取请求 {
    std::vector<读取项> 项;
    std::optional<窗口> 分批;
};
enum class 来源 : std::uint8_t { 本项, 宿主, 字段键, 引用, 源, 目标, 首跳, 中间, 投影 };
struct 命中 {
    稳定码 编码;
    来源 依据{};
    std::optional<稳定码> 对应节点;
    std::optional<记录> 全项;
    std::vector<字段关系> 条件项, 附带;
};
struct 进度 {
    std::uint64_t 已查{}, 页数{}, 读字节{}, 已交{}, 交付字节{};
    std::optional<续键> 末键;
    bool 到末端{};
};
struct 读取结果 : 回执 {
    std::vector<std::vector<命中>> 逐项;
    std::optional<进度> 批;
};
struct 计数项 { 读取项 目标; bool 相邻去重{}; };
enum class 比较口径 : std::uint8_t { 身份 = 1, 完整记录 = 2, 内容 = 3 };
struct 相等项 {
    读取项 左;
    std::variant<读取项, std::vector<记录>, std::vector<稳定码>, std::vector<字段内容>> 右;
    比较口径 口径 = 比较口径::身份;
};
struct 被引用项 { 稳定码 目标; };
struct 核对请求 { std::variant<计数项, 相等项, 被引用项> 项; };
struct 核对结果 : 回执 {
    std::vector<std::uint64_t> 数量高字在前;
    std::optional<命中> 见证;
};

// 槽位只在一个片段内解释，指向该片段的新节点项。
struct 本片位置 { std::uint64_t 序位{}; };
using 端点 = std::variant<稳定码, 本片位置>;
using 写入内容 = std::variant<直接值, 端点>;
struct 新节点 { std::optional<端点> 父; std::int64_t 角色{}; bool 启用等值索引{}; };
struct 新边 { 端点 源, 目标; 边类 类型{}; std::int64_t 角色{}; };
struct 改边 { 稳定码 原码; 新边 新值; };
struct 新字段 { 端点 宿主, 键; 写入内容 内容; };
struct 改字段 { 稳定码 原码; 写入内容 内容; };
struct 删除项 { 按码项 原项; };
struct 变化项 {
    std::variant<新节点, 新边, 改边, 新字段, 改字段, 删除项> 操作;
    bool 取前值{}, 取后值{};
};
struct 集合要求 {
    读取项 范围;
    std::variant<std::vector<std::uint64_t>, std::vector<记录>, std::vector<稳定码>> 预期;
    bool 最终唯一{};
};
using 必要前提 = std::variant<按码项, 记录, 集合要求>;
struct 变化组 {
    std::vector<变化项> 项;
    std::vector<必要前提> 前提;
};
class 片段 final {
    friend class 发布器;
    friend class 海中鱼巣::新_基础数据集;
    std::shared_ptr<const 变化组> 内容;
    std::weak_ptr<const void> 归属;
    片段() = default;
public:
    片段(const 片段&) = default;
    片段(片段&&) noexcept = default;
    片段& operator=(const 片段&) = default;
    片段& operator=(片段&&) noexcept = default;
};
struct 封存请求 { 变化组 输入; };
struct 封存结果 : 回执 { std::optional<片段> 已封; };
struct 发布请求 { std::variant<变化组, std::vector<片段>> 输入; };
struct 回填 {
    std::uint64_t 片序{}, 项序{};
    稳定码 编码;
    std::optional<稳定码> 父边;
    bool 有变化{};
    std::optional<记录> 前值, 后值;
};
struct 发布结果 : 回执 {
    确定性 发表情况{};
    保存结论 保存情况{};
    std::vector<回填> 映射;
};
}
