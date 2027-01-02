#pragma once
// 世界树组织架构的关系概念（非 7270 语言构式）：端点角色约束 + 已有边/字段连接描述。
#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>
#include "../核心/新_基础数据集.数据.h"
#include "语言.表达材料.h"

namespace 海中鱼巣 {

enum class 关系连接种类 : std::uint8_t { 外部边 = 1, 字段引用 = 2 };

enum class 关系端点对象种类 : std::uint8_t {
    存在 = 1,
    需求 = 2,
    语言所求项 = 3,
    语言答复 = 4
};

struct 关系端点约束 final {
    std::string 角色键; // 如 整体/部分、父/子
    关系端点对象种类 对象种类 = 关系端点对象种类::存在;
    friend bool operator==(const 关系端点约束&, const 关系端点约束&) = default;
};

// 外部边：业务语义 = owner 标识 + 边类型 + 角色或顺序 + 方向（源/目标角色键）。
struct 关系外部边连接 final {
    std::string owner标识; // 如 新_存在类 / 新_需求类
    基础数据::边类 边类型 = 基础数据::边类::父子;
    std::int64_t 角色或顺序 = 0;
    std::string 源角色键;
    std::string 目标角色键;
    friend bool operator==(const 关系外部边连接&, const 关系外部边连接&) = default;
};

// 字段引用连接：统一可扩展槽；本切片生成路径可返回未接线。
struct 关系字段引用连接 final {
    std::string owner标识;
    std::string 字段键名;
    std::string 宿主角色键;
    std::string 目标角色键;
    friend bool operator==(const 关系字段引用连接&, const 关系字段引用连接&) = default;
};

using 关系连接描述 = std::variant<关系外部边连接, 关系字段引用连接>;

struct 关系概念语言名称 final {
    基础数据::稳定码 语言节点{};
    基础数据::稳定码 词条节点{}; // 词组织根下词条；词面不在本登记项上存字符串
    bool 预置 = true;
    friend bool operator==(const 关系概念语言名称&, const 关系概念语言名称&) = default;
};

// 成文取材：把关系端点节点投影为语言图「存在」槽材料。
enum class 关系表达取材投影 : std::uint8_t {
    端点身份 = 1,     // 端点本身须为存在节点
    需求目标存在 = 2, // 端点为需求，取正式 目标存在节点
    需求主体存在 = 3  // 端点为需求，取正式 需求主体存在节点
};

// 表达槽：关系端点角色 → 语言含义参数；差异由知识数据提供，非每关系专用构图函数。
struct 关系表达角色槽 final {
    std::string 端点角色键;
    // 与 新语言知识参数角色 对齐（整体/部分/上级/下级等）。
    std::int64_t 参数角色码 = 0;
    关系表达取材投影 投影 = 关系表达取材投影::端点身份;
    friend bool operator==(const 关系表达角色槽&, const 关系表达角色槽&) = default;
};

// 组合陈述中的一段：各自绑定语言知识与槽；由统一入口逐段成文再连接，无关系专用构图。
struct 关系表达陈述段 final {
    std::int64_t 含义操作码 = 0;
    std::string 预置知识尾词;
    std::vector<基础数据::稳定码> 表达知识节点组;
    std::vector<关系表达角色槽> 角色槽组;
    friend bool operator==(const 关系表达陈述段&, const 关系表达陈述段&) = default;
};

struct 关系概念表达关联 final {
    基础数据::稳定码 语言节点{};
    // 单段快捷：含义操作；组合时可为 0，改由 陈述段组 提供。
    std::int64_t 含义操作码 = 0;
    bool 预置 = true;
    // 单段快捷槽/尾词/知识；当 陈述段组 非空时忽略（改用各段）。
    std::vector<关系表达角色槽> 角色槽组;
    std::string 预置知识尾词;
    std::vector<基础数据::稳定码> 表达知识节点组;
    // 组合陈述：每段是需表达的关系内容（非子适用条件）；空=单段快捷。
    std::vector<关系表达陈述段> 陈述段组;
    friend bool operator==(const 关系概念表达关联&, const 关系概念表达关联&) = default;
};

struct 关系概念定义 final {
    std::string 稳定种子键;
    std::vector<关系端点约束> 端点组;
    // 主连接：边或字段引用；世界事实成立判定。
    关系连接描述 连接;
    // 附加连接：适用条件（须成立，默认不单独成句）；组合成句内容由 陈述段组 承担。
    std::vector<关系连接描述> 附加连接组;
    std::vector<关系概念语言名称> 名称组;
    std::vector<关系概念表达关联> 表达关联组;
    friend bool operator==(const 关系概念定义&, const 关系概念定义&) = default;
};

struct 关系概念信息 final {
    基础数据::稳定码 节点{};
    关系概念定义 定义;
    friend bool operator==(const 关系概念信息&, const 关系概念信息&) = default;
};

enum class 关系概念操作状态 : std::uint8_t {
    已建立 = 1,
    已复用,
    已读取,
    未找到,
    输入不合法,
    依赖未就绪,
    结构不一致,
    定义冲突,
    资源失败
};

struct 关系概念读取结果 final {
    关系概念操作状态 状态 = 关系概念操作状态::输入不合法;
    std::optional<关系概念信息> 信息;
};

struct 关系概念列表结果 final {
    关系概念操作状态 状态 = 关系概念操作状态::输入不合法;
    std::vector<关系概念信息> 信息组;
};


enum class 统一关系状态 : std::uint8_t {
    已读取, 已建立, 已复用, 已完整枚举, 成立, 不成立,
    未绑定, 输入不合法, 类型不适用, 身份不存在, 定义未登记,
    依赖未就绪, 未支持, 定义冲突, 结构不一致, 范围未完成,
    写入拒绝, 前提已变化, 资源失败, 当前值未知, 单位不适用, 无对应特征, 候选多义, 目标未知, 确认未采用, 需求无服务任务
};

enum class 统一关系选择器 : std::uint8_t {
    存在直接组成 = 1, 顶层特征持有, 实例正式类型, 直接I64当前准确值,
    语言问题实际答复消息 = 5, 需求目标存在, 确认正式采用需求, 任务服务需求集, 实例专属存在概念
};
enum class 统一关系信息类型 : std::int64_t {
    存在 = 1, 特征实例 = 2, 正式特征类型 = 3, 带单位I64 = 4,
    语言问题 = 5, 消息 = 6, 声明材料 = 7, 需求 = 8, 存在概念 = 9
};
enum class 统一关系可见性 : std::int64_t { 对外 = 1, 内部 = 2 };

struct 统一关系角色规格 final {
    std::int64_t 逻辑位置;
    统一关系信息类型 类型;
    统一关系可见性 可见性;
    std::int64_t 最小, 最大;
    std::string 声明角色名{}, 声明类型{};
    friend bool operator==(const 统一关系角色规格&, const 统一关系角色规格&) = default;
};

struct 统一关系基础体 final {
    统一关系选择器 选择器;
    std::int64_t 源位, 目标位;
    friend bool operator==(const 统一关系基础体&, const 统一关系基础体&) = default;
};

struct 统一关系参数映射 final {
    std::int64_t 子位, 本位;
    friend bool operator==(const 统一关系参数映射&, const 统一关系参数映射&) = default;
    friend auto operator<=>(const 统一关系参数映射&, const 统一关系参数映射&) = default;
};

struct 统一关系子项 final {
    基础数据::稳定码 子关系;
    std::vector<统一关系参数映射> 映射;
    friend bool operator==(const 统一关系子项&, const 统一关系子项&) = default;
};

// 已登记的定义不等同于已经开放领域求值；依据不得解释成脚本。
struct 统一关系声明体 final {
    std::string 底册编号, 正式依据;
    std::vector<统一关系子项> 子项;
    std::optional<std::int64_t> 存在见证位;
    std::optional<统一关系选择器> 基础读口;
    std::optional<std::int64_t> 合取共享输出位;
    friend bool operator==(const 统一关系声明体&, const 统一关系声明体&) = default;
};

struct 统一关系定义 final {
    std::vector<统一关系角色规格> 角色;
    std::variant<统一关系基础体, std::vector<统一关系子项>, 统一关系声明体> 体;
    std::optional<std::int64_t> 唯一见证位;
    friend bool operator==(const 统一关系定义&, const 统一关系定义&) = default;
};

struct 统一关系定义项 final {
    基础数据::稳定码 身份;
    统一关系定义 定义;
    std::int64_t 输入位, 输出位;
    // 复合执行次序为闭包校验后的派生结果，不保存到定义。
    std::vector<std::size_t> 执行次序;
};

struct 统一关系定义读取 final {
    统一关系状态 状态 = 统一关系状态::依赖未就绪;
    std::vector<统一关系定义项> 闭包;
    std::vector<基础数据::必要前提> 读据;
};

// 这里只描述先天句型，不含语种、词面及基础数据处理入口。
struct 先天关系句型项 final {
    基础数据::稳定码 身份;
    基础数据::稳定码 关系;
    新表达用途 用途{};
    std::vector<std::int64_t> 待求角色位;
    std::vector<统一关系角色规格> 对外角色组;
    std::vector<std::int64_t> 输入角色位; // 由正式对外角色减去待求角色，无持久副本。
    friend bool operator==(const 先天关系句型项&, const 先天关系句型项&) = default;
};

struct 先天关系句型读取结果 final {
    统一关系状态 状态 = 统一关系状态::定义未登记;
    std::vector<先天关系句型项> 句型组;
    std::vector<基础数据::必要前提> 读据;
};

struct 统一关系登记结果 final {
    统一关系状态 状态 = 统一关系状态::写入拒绝;
    std::optional<基础数据::稳定码> 身份;
};

} // namespace 海中鱼巣
