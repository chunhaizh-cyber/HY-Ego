#pragma once

#include <cstdint>
#include <array>
#include <memory>
#include <optional>
#include <span>
#include <string_view>
#include <variant>
#include <utility>
#include <vector>

#include "特征值.材料.h"
#include "特征概念.定义材料.h"
#include "信息内容.数据.h"

namespace 海中鱼巣 {


using 新特征准确值 = 特征概念准确值;

struct 新特征值命中信息 final {
    新特征准确值 值;
    std::int64_t 命中次数 = 0;
    friend bool operator==(const 新特征值命中信息&,
        const 新特征值命中信息&) = default;
};

struct 新外设顶层特征头 final {
    基础数据::稳定码 特征, 类型根;
    std::optional<基础数据::稳定码> 文本值;
};

struct 新特征信息 final {
    基础数据::稳定码 节点;
    // 顶层实例特征没有上级特征；归组形成的子特征才记录上级特征节点。
    // 存在、场景等业务持有关系由对应数据类通过内部字段维护。
    std::optional<基础数据::稳定码> 上级特征节点;
    基础数据::稳定码 特征概念节点;
    // 调用者只掌握区间材料、尚无准确当前值时使用；它不是历史聚合结果。
    std::optional<特征概念值域> 实例区间值;
    std::optional<特征概念值域> 实例历史聚合值域;
    std::optional<基础数据::稳定码> 实例单位;
    std::optional<新特征准确值> 当前值;
    std::optional<新特征准确值> 标准值;
    std::vector<新特征准确值> 历史不同值;
    std::vector<新特征值命中信息> 历史值命中信息;
    friend bool operator==(const 新特征信息&, const 新特征信息&) = default;
};

enum class 新名称挂接特征快照状态 : std::uint8_t {
    已解码 = 1, 未初始化, 信息不存在, 非本类节点, 结构不可解码, 需补快照, 能力未支持
};
struct 新名称挂接特征快照结果 final {
    新名称挂接特征快照状态 状态=新名称挂接特征快照状态::未初始化;
    std::optional<新特征信息> 信息;
    std::vector<基础数据::稳定码> 需补节点组;
    std::vector<基础数据::稳定码> 概念节点组;
};

// 本次匹配采用的值式定义，不携带名称、统计或可变概念树引用视图。
struct 新特征匹配定义快照 final {
    基础数据::稳定码 概念节点;
    基础数据::稳定码 特征类型根;
    特征概念材料物理类型 材料类型 = 特征概念材料物理类型::I64标量;
    std::optional<基础数据::稳定码> 单位;
    特征概念比较规则 比较规则 = 特征概念比较规则::I64数值;
    特征概念值域 值域;
    std::optional<新信息引用范围投影> 信息对象范围;
    std::optional<概念身份范围投影> 概念身份范围;
    friend bool operator==(const 新特征匹配定义快照&,
        const 新特征匹配定义快照&) = default;
};

struct 新特征匹配实例快照 final {
    基础数据::稳定码 特征节点;
    std::optional<基础数据::稳定码> 上级特征节点;
    新特征匹配定义快照 定义;
    std::optional<基础数据::稳定码> 实例单位;
    std::optional<新特征准确值> 当前值;
    // 非存在引用的编码准确值携带不可变完整材料；I64和存在引用不携带。
    std::optional<新特征值信息> 当前完整材料;
    std::optional<特征概念值域> 实例区间值;
    std::optional<新信息对象身份投影> 当前信息对象身份;
    friend bool operator==(const 新特征匹配实例快照&,
        const 新特征匹配实例快照&) = default;
};

enum class 新特征写入状态 : std::uint8_t {
    已完成 = 1,
    无变化 = 2,
    入口拒绝 = 3,
    特征不存在 = 4,
    概念不存在 = 5,
    材料类型不相容 = 6,
    结构不一致 = 7,
    值已更新但聚合未完成 = 8,
    资源失败 = 9,
    联合更新占用 = 10,
    前提已变化 = 11
};

struct 新特征值添加结果 final {
    新特征写入状态 状态 = 新特征写入状态::入口拒绝;
    bool 当前值已改变 = false;
    bool 历史集合已增加 = false;
    bool 命中次数已增加 = false;
    bool 标准值已改变 = false;
    std::optional<基础数据::稳定码> 接收子特征节点;
    std::optional<特征概念聚合结果> 聚合结果;
};
class 新空特征持有参与接口 {
public:
    virtual ~新空特征持有参与接口() = default;
    virtual 基础节点组追加请求 构造空特征持有(基础组内节点引用 特征端点) const = 0;
};

struct 新特征建立结果 final {
    新特征写入状态 状态 = 新特征写入状态::入口拒绝;
    std::optional<基础数据::稳定码> 特征节点;
};
struct 新宿主空信息特征建立结果 final {
    新特征写入状态 状态 = 新特征写入状态::入口拒绝;
    std::optional<基础数据::稳定码> 宿主节点, 特征节点;
};

enum class 新特征I64准备状态 : std::uint8_t {
    已准备 = 1, 入口拒绝, 特征不存在, 概念不存在,
    材料类型不相容, 预期已变化, 联合更新占用, 资源失败
};

class 新特征I64更新准备 final {
public:
    新特征I64更新准备(新特征I64更新准备&&) noexcept;
    新特征I64更新准备& operator=(新特征I64更新准备&&) noexcept;
    ~新特征I64更新准备() noexcept;
    新特征I64更新准备(const 新特征I64更新准备&) = delete;
    新特征I64更新准备& operator=(const 新特征I64更新准备&) = delete;
    基础数据::稳定码 特征节点() const noexcept;
    std::optional<std::int64_t> 原当前值() const noexcept;
    std::int64_t 新当前值() const noexcept;
    bool 核心有变化() const noexcept;
private:
    struct 实现;
    explicit 新特征I64更新准备(std::unique_ptr<实现>) noexcept;
    std::unique_ptr<实现> 实现_;
};

struct 新特征I64准备结果 final {
    新特征I64准备状态 状态 = 新特征I64准备状态::入口拒绝;
    std::optional<新特征I64更新准备> 准备;
};

struct 新特征I64提交结果 final {
    基础节点组追加状态 状态 = 基础节点组追加状态::入口拒绝;
    std::vector<基础片段发布回执> 附加片段回执组;
};

enum class 新特征类型读取状态 : std::uint8_t {
    已读取 = 1, 特征不存在, 依赖未就绪, 资源失败
};
struct 新特征类型读取结果 final {
    新特征类型读取状态 状态 = 新特征类型读取状态::依赖未就绪;
    std::optional<基础数据::稳定码> 特征类型根;
};

struct 新特征直接引用值读取结果 final {
    新特征类型读取状态 状态 = 新特征类型读取状态::依赖未就绪;
    std::optional<基础数据::稳定码> 特征概念节点, 当前引用;
    std::optional<基础节点结构> 同批节点;
    基础只读预期 特征当前预期;
};

enum class 新特征头保护状态 : std::uint8_t {
    已读取 = 1, 特征不存在, 前提已变化, 依赖未就绪, 资源失败
};
struct 新特征头信息 final {
    基础数据::稳定码 特征节点, 特征概念节点, 特征类型根;
    std::optional<基础数据::稳定码> 上级特征节点;
    friend bool operator==(const 新特征头信息&, const 新特征头信息&) = default;
};
struct 新特征头保护结果 final {
    新特征头保护状态 状态 = 新特征头保护状态::依赖未就绪;
    std::optional<新特征头信息> 信息;
    std::vector<基础联合节点快照> 完整保护;
};

enum class 新特征完整读取状态 : std::uint8_t {
    已读取=1, 特征不存在, 依赖未就绪, 类型未支持, 前提已变化, 资源失败
};
struct 新特征完整保护信息 final {
    新特征信息 特征;
    基础数据::稳定码 特征类型根;
    std::vector<基础联合节点快照> 完整保护组;
};
struct 新特征完整读取结果 final {
    新特征完整读取状态 状态=新特征完整读取状态::依赖未就绪;
    std::optional<新特征完整保护信息> 信息;
};
struct 新特征当前值设置项 final {
    基础数据::稳定码 特征节点;
    std::optional<新特征准确值> 新当前值;
    // 新一次真实Q采用或概念添加即使同值也计命中，重复回执由调用owner提前复用。
    bool 计入本次实际采用 = false;
};
struct 新特征当前值组完成结果 final {
    std::vector<std::pair<基础数据::稳定码,新特征值添加结果>> 项结果组;
};
class 新特征当前值组准备 final {
public:
    新特征当前值组准备(新特征当前值组准备&&) noexcept;
    新特征当前值组准备& operator=(新特征当前值组准备&&) noexcept;
    ~新特征当前值组准备() noexcept;
    新特征当前值组准备(const 新特征当前值组准备&)=delete;
    新特征当前值组准备& operator=(const 新特征当前值组准备&)=delete;
private:
    struct 实现;
    explicit 新特征当前值组准备(std::unique_ptr<实现>) noexcept;
    std::unique_ptr<实现> 实现_;
};
struct 新特征当前值组准备结果 final {
    新特征I64准备状态 状态=新特征I64准备状态::入口拒绝;
    std::optional<新特征当前值组准备> 准备;
};

// WORD-NAME-F：仅在准备句柄作用域内消费；不是已发布的当前事实。
class 新特征当前值候选 final {
private:
    新特征当前值候选() = default;
    const void* 准备_ = nullptr; // 由特征owner从两种实际准备签发，只作候选来源标识。
    基础数据::稳定码 特征_, 概念_, 类型根_;
    std::optional<新特征准确值> 当前值_;
    bool 已改变_ = false;
    friend class 新_状态类;
};

class 新特征引用集合更新准备 final {
public:
    新特征引用集合更新准备(新特征引用集合更新准备&&) noexcept;
    新特征引用集合更新准备& operator=(新特征引用集合更新准备&&) noexcept;
    ~新特征引用集合更新准备() noexcept;
    新特征引用集合更新准备(const 新特征引用集合更新准备&) = delete;
    新特征引用集合更新准备& operator=(const 新特征引用集合更新准备&) = delete;
private:
    struct 实现;
    explicit 新特征引用集合更新准备(std::unique_ptr<实现>) noexcept;
    std::unique_ptr<实现> 实现_;
};

enum class 新特征引用集合保护状态 : std::uint8_t {
    已读取=1, 前提已变化, 目标不合法, 结构不一致, 资源失败
};
struct 新特征引用集合保护信息 final {
    新特征信息 顶层特征;
    基础数据::稳定码 特征类型根, 当前准确材料节点;
    std::vector<基础数据::稳定码> 当前需求节点组;
    std::vector<基础联合节点快照> 完整保护组;
};
struct 新特征引用集合保护结果 final {
    新特征引用集合保护状态 状态 = 新特征引用集合保护状态::目标不合法;
    std::optional<新特征引用集合保护信息> 信息;
};
struct 新特征引用集合准备结果 final {
    新特征I64准备状态 状态 = 新特征I64准备状态::入口拒绝;
    std::optional<新特征引用集合更新准备> 准备;
};

// 仅外设owner可签发；空白私有节点身份与集合在同一次组合发布中生效。
class 新消息待发表凭据 final {
public:
    新消息待发表凭据(新消息待发表凭据&&) noexcept = default;
    新消息待发表凭据& operator=(新消息待发表凭据&&) noexcept = default;
    新消息待发表凭据(const 新消息待发表凭据&) = delete;
    新消息待发表凭据& operator=(const 新消息待发表凭据&) = delete;
private:
    新消息待发表凭据(std::vector<基础数据::稳定码> 消息节点组, std::vector<基础联合节点快照> 完整前提,
        基础封存追加片段 身份及来源片段)
        : 消息节点组(std::move(消息节点组)), 完整前提(std::move(完整前提)),
          身份及来源片段(std::move(身份及来源片段)) {}
    std::vector<基础数据::稳定码> 消息节点组;
    std::vector<基础联合节点快照> 完整前提;
    基础封存追加片段 身份及来源片段;
    bool 已采用 = false;
};

struct 新特征引用集合提交结果 final {
    基础节点组追加状态 状态 = 基础节点组追加状态::入口拒绝;
    std::vector<基础片段发布回执> 附加片段回执组;
};

class 新特征存在引用更新准备 final {
public:
    新特征存在引用更新准备(新特征存在引用更新准备&&) noexcept;
    新特征存在引用更新准备& operator=(新特征存在引用更新准备&&) noexcept;
    ~新特征存在引用更新准备() noexcept;
    新特征存在引用更新准备(const 新特征存在引用更新准备&) = delete;
    新特征存在引用更新准备& operator=(const 新特征存在引用更新准备&) = delete;
private:
    struct 实现;
    explicit 新特征存在引用更新准备(std::unique_ptr<实现>) noexcept;
    std::unique_ptr<实现> 实现_;
};
struct 新特征存在引用准备结果 final {
    新特征I64准备状态 状态 = 新特征I64准备状态::入口拒绝;
    std::optional<新特征存在引用更新准备> 准备;
};
class 新特征需求引用更新准备 final {
public:
    新特征需求引用更新准备(新特征需求引用更新准备&&) noexcept;
    新特征需求引用更新准备& operator=(新特征需求引用更新准备&&) noexcept;
    ~新特征需求引用更新准备() noexcept;
    新特征需求引用更新准备(const 新特征需求引用更新准备&) = delete;
    新特征需求引用更新准备& operator=(const 新特征需求引用更新准备&) = delete;
private:
    struct 实现;
    explicit 新特征需求引用更新准备(std::unique_ptr<实现>) noexcept;
    std::unique_ptr<实现> 实现_;
};
struct 新特征需求引用准备结果 final {
    新特征I64准备状态 状态 = 新特征I64准备状态::入口拒绝;
    std::optional<新特征需求引用更新准备> 准备;
};
class 新特征概念引用更新准备 final {
public:
    新特征概念引用更新准备(新特征概念引用更新准备&&) noexcept;
    新特征概念引用更新准备& operator=(新特征概念引用更新准备&&) noexcept;
    ~新特征概念引用更新准备() noexcept;
    新特征概念引用更新准备(const 新特征概念引用更新准备&) = delete;
    新特征概念引用更新准备& operator=(const 新特征概念引用更新准备&) = delete;
private:
    struct 实现;
    explicit 新特征概念引用更新准备(std::unique_ptr<实现>) noexcept;
    std::unique_ptr<实现> 实现_;
};
struct 新特征概念引用准备结果 final {
    新特征I64准备状态 状态 = 新特征I64准备状态::入口拒绝;
    std::optional<新特征概念引用更新准备> 准备;
};
struct 新特征需求历史恢复请求 final {
    基础数据::稳定码 特征节点, 当前需求节点, 标准需求节点;
    std::vector<新特征值命中信息> 历史值命中信息;
    std::vector<基础联合节点快照> 来源保护组;
};
struct 新特征需求历史恢复准备读回 final {
    新特征写入状态 状态 = 新特征写入状态::入口拒绝;
    基础数据::稳定码 特征节点, 当前需求节点;
    bool 核心已提交 = false, 恢复已完成 = false;
};

enum class 新特征比较状态 : std::uint8_t {
    已完成 = 1,
    入口拒绝 = 2,
    特征不存在 = 3,
    概念不存在 = 4,
    概念不相容 = 5,
    单位不相容 = 6,
    材料类型不相容 = 7,
    值不存在 = 8,
    结构不一致 = 9,
    资源失败 = 10,
    规则不支持 = 11,
    前提已变化 = 12,
    // R102：集合成员概念归属未知，比较无法定论（不等于不满足）。
    材料不足 = 13
};

enum class 新特征比较材料 : std::uint8_t {
    双准确值 = 1,
    左准确值与右历史域 = 2,
    左历史域与右准确值 = 3,
    双历史聚合值域 = 4,
    仅特征概念 = 5
};

enum class 新特征比较数值类型 : std::uint8_t {
    有向差值 = 1,
    相似度 = 2,
    精确判等 = 3
};

struct 新特征比较结果 final {
    新特征比较状态 状态 = 新特征比较状态::入口拒绝;
    std::optional<新特征比较材料> 材料;
    std::optional<新特征比较数值类型> 数值类型;
    // 有向差值采用饱和I64；相似度为0～10000，-1表示没有适用算法。
    // 精确判等仅为10000（相同）或0（不同），不表示大小或接近程度。
    std::optional<std::int64_t> 比较值;
    // 仅用于“一个准确值与另一方历史聚合值域”的比较。
    std::optional<bool> 准确值命中值域;
    // 仅用于双历史聚合值域比较。
    std::optional<特征概念值域关系> 值域关系;
    // 双准确值比较会先尝试形成这一单特征概念关系，再给出数值兜底。
    std::optional<单特征概念关系> 抽象概念关系;
    std::optional<基础数据::稳定码> 抽象共同上位;
};

struct 新特征概念值域关系结果 final {
    新特征比较状态 状态 = 新特征比较状态::入口拒绝;
    std::optional<特征概念值域关系> 关系;
};

struct 新特征准确I64比较材料 final {
    std::int64_t 值 = 0;
};

struct 新特征直接I64值域比较材料 final {
    特征概念I64闭区间 值域;
};

struct 新特征概念值域比较材料 final {
    基础数据::稳定码 概念节点;
};

struct 新特征准确值比较材料 final { 新特征准确值 值; };
struct 新特征直接值域比较材料 final { 特征概念值域 值域; };

struct 新特征值域比较输入 final {
    // 根或同树子概念提供类型语义，不限制实际材料必须落在该概念域内。
    基础数据::稳定码 特征类型概念节点;
    // 空表示无单位，不表示继承或通配。
    std::optional<基础数据::稳定码> 单位;
    std::variant<std::monostate, 新特征准确I64比较材料,
        新特征直接I64值域比较材料, 新特征概念值域比较材料,
        新特征准确值比较材料, 新特征直接值域比较材料> 材料;
};

struct 新特征值域关系比较结果 final {
    新特征比较状态 状态 = 新特征比较状态::入口拒绝;
    // 沿用特征概念值域关系：1相等、2左包含右、3右包含左、4相交、5分离。
    // 这是关系身份，不是有向差值或相似度；非成功不携带数值。
    std::optional<std::int64_t> 关系编码;
};

struct 新特征概念相似度结果 final {
    新特征比较状态 状态 = 新特征比较状态::入口拒绝;
    // 0～10000；不支持的材料或无法形成代表材料时不返回数值。
    std::optional<std::int64_t> 相似度;
};

enum class 新特征清理准备状态 : std::uint8_t {
    已准备 = 1, 联合更新占用, 仍被外部引用, 入口拒绝, 结构不一致, 资源失败
};
class 新特征清理准备 final {
public:
    ~新特征清理准备();
    新特征清理准备(新特征清理准备&&) noexcept;
    新特征清理准备& operator=(新特征清理准备&&) noexcept;
    新特征清理准备(const 新特征清理准备&) = delete;
    新特征清理准备& operator=(const 新特征清理准备&) = delete;
private:
    struct 实现;
    explicit 新特征清理准备(std::unique_ptr<实现>);
    std::unique_ptr<实现> 实现_;
};
struct 新特征清理准备结果 final {
    新特征清理准备状态 状态 = 新特征清理准备状态::入口拒绝;
    std::optional<新特征清理准备> 准备;
};

struct 正式特征类型信息 final {
    基础数据::稳定码 节点;
    基础数据::稳定码 规范来源;
    特征概念定义 完整域;
};
enum class 关系特征读取范围 : std::uint8_t { 身份, 正式I64类型, 直接I64当前 };
struct 关系特征保护信息 final {
    基础数据::稳定码 特征, 特征概念, 类型根, 正式类型, 单位;
    std::optional<std::int64_t> 当前值;
};
struct 关系特征保护结果 final {
    特征概念规则状态 状态 = 特征概念规则状态::读取接口未装配;
    std::optional<关系特征保护信息> 信息;
    std::vector<基础联合节点快照> 保护;
};
struct 正式特征类型保护结果 final {
    特征概念规则状态 状态 = 特征概念规则状态::读取接口未装配;
    std::optional<正式特征类型信息> 信息;
    std::vector<基础联合节点快照> 保护;
};

struct 正式特征类型结果 final {
    特征概念规则状态 状态 = 特征概念规则状态::入口拒绝;
    std::optional<正式特征类型信息> 信息;
};

// 经原所有者验证的引用保护；它只携带发布预期，不代表已经建立引用。
class 新指代目标保护 final {
public:
    基础数据::稳定码 目标() const noexcept { return 目标_; }
    const std::vector<基础数据::稳定码>& 成员() const noexcept { return 成员_; }
    const std::vector<基础联合节点快照>& 联合预期() const noexcept { return 联合预期_; }
    const 基础只读预期& 材料预期() const noexcept { return 材料预期_; }
private:
    新指代目标保护() = default;
    基础数据::稳定码 目标_{};
    std::vector<基础数据::稳定码> 成员_;
    std::vector<基础联合节点快照> 联合预期_;
    基础只读预期 材料预期_;
    friend class 指代目标保护读取服务;
};

struct 新指代关系初建项 final {
    基础组内节点引用 宿主;
    基础数据::稳定码 宿主持有键;
    std::optional<新指代目标保护> 值;
};

struct 新指代关系更新项 final {
    基础数据::稳定码 宿主, 特征, 宿主持有键;
    std::optional<新指代目标保护> 值;
};



struct 新语言场景方向实例 final {
    基础数据::稳定码 场景, 类型, 主体, 参照, 值, 消息, 解释定义, 构式;
    std::uint64_t 起始标量 = 0, 结束标量 = 0;
    基础数据::稳定码 特征, 采用;
    friend bool operator==(const 新语言场景方向实例&, const 新语言场景方向实例&) = default;
};
struct 新语言场景方向实例读取 final {
    基础结构操作状态 状态 = 基础结构操作状态::入口拒绝;
    std::vector<新语言场景方向实例> 实例组;
};

class 新_自然语言世界树类;
} // namespace 海中鱼巣
