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

#include "../核心/基础数据集.持久运行包.h"
#include "新_特征值类.h"
#include "概念_特征类.h"
#include "信息内容.数据.h"

namespace 海中鱼巣 {

class 概念_存在类;
class 新_特征类;
class 基础持久视图;
enum class 基础持久状态;

using 新特征准确值 = 特征概念准确值;

struct 新特征值命中信息 final {
    新特征准确值 值;
    std::int64_t 命中次数 = 0;
    friend bool operator==(const 新特征值命中信息&,
        const 新特征值命中信息&) = default;
};

class 新持久自我顶层特征材料 final {
    friend class 新_特征类;
    const 基础持久视图* 视图_ = nullptr;
    const 新_特征类* 所有者_ = nullptr;
    稳定编码 自我_{};
    std::vector<基础联合节点快照> 特征组_;
};

struct 新持久服务对象特征信息 final {
    稳定编码 特征, 类型根;
    std::optional<稳定编码> 当前;
    std::vector<新特征值命中信息> 历史;
};

struct 新持久外设特征头 final {
    稳定编码 特征, 类型根;
    std::optional<稳定编码> 文本值;
};

struct 新开窗候选首值 final {
    基础组内节点引用 特征, 持有者;
    std::variant<std::int64_t, 稳定编码, 基础组内节点引用> 准确值;
};

struct 新持久状态来源特征 final {
    稳定编码 存在, 当前概念, 类型根;
    特征概念材料物理类型 材料类型{};
    std::optional<新特征准确值> 当前值;
};

struct 新候选接收顶层特征项 final { 稳定编码 特征, 类型根; };
using 新候选接收值引用 = std::variant<稳定编码, 基础候选节点凭据>;

struct 新候选窗EC投影项 final { 稳定编码 特征, 类型根, 原具体概念, 最终具体概念; };
struct 新候选首收集合F证明 final {
    稳定编码 特征, 类型根, 原概念;
    基础字段关系 原概念字段;
    基础联合节点快照 实际特征;
};
struct 新候选窗EC顶层投影 final {
    稳定编码 窗口;
    std::array<新候选窗EC投影项, 7> 项;
};

struct 新候选接收顶层特征输入 final {
    稳定编码 窗口, 原消息;
    std::array<新候选接收顶层特征项, 3> 特征组;
    新候选接收值引用 正文值, 接收集合值;
    稳定编码 原集合值;
    std::string_view 正文;
    std::span<const 稳定编码> 完整集合成员;
};

struct 新候选接收顶层命中 final {
    稳定编码 记录;
    新特征准确值 值;
    std::int64_t 次数;
    friend bool operator==(const 新候选接收顶层命中&, const 新候选接收顶层命中&) = default;
};

struct 新候选接收顶层特征读回 final {
    稳定编码 特征, 类型根, 原特征概念;
    std::optional<新特征准确值> 原当前值;
    新特征准确值 当前值, 标准值;
    bool 当前值变化;
    稳定编码 本次命中记录;
    std::vector<新候选接收顶层命中> 历史命中;
    特征概念值域 历史聚合;
    std::optional<std::size_t> 本次新增命中局部槽;
    std::optional<基础候选节点凭据> 本次新增命中凭据;
};

struct 新候选接收顶层特征材料 final {
    稳定编码 窗口, 原消息;
    std::array<新候选接收顶层特征读回, 3> 特征组;
    基础候选封存片段 原片段;
    std::size_t 数量命中局部槽;
    基础候选节点凭据 数量命中凭据;
};

struct 新候选接收顶层特征结果 final {
    基础持久状态 状态;
    std::optional<新候选接收顶层特征材料> 材料;
};

enum class 新候选接收归组状态 : std::uint8_t { 保持父实例, 已裁决子组, 归组用途待裁决 };

struct 新候选接收归组子项 final {
    std::optional<稳定编码> 既有子特征, 原子特征概念;
    新特征准确值 当前值, 标准值;
    std::vector<新候选接收顶层命中> 历史命中;
    特征概念值域 预期聚合;
};

struct 新候选接收归组父项 final {
    稳定编码 父特征, 类型根, 原特征概念;
    新候选接收归组状态 状态;
    特征概念值域 父聚合;
    std::vector<新候选接收归组子项> 子项;
    std::optional<std::size_t> 本次接收子项;
};

struct 新候选接收归组材料 final {
    稳定编码 窗口, 原消息;
    std::array<新候选接收归组父项, 3> 父项;
};

struct 新候选接收归组结果 final {
    基础持久状态 状态;
    std::optional<新候选接收归组材料> 材料;
};

struct 新候选首次数量子特征材料 final {
    稳定编码 父特征, 最终父概念;
    std::array<基础候选节点凭据, 2> 子特征凭据;
};
struct 新候选首次数量子特征结果 final {
    基础持久状态 状态;
    std::optional<新候选首次数量子特征材料> 材料;
};

struct 新特征信息 final {
    稳定编码 节点;
    // 顶层实例特征没有上级特征；归组形成的子特征才记录上级特征节点。
    // 存在、场景等业务持有关系由对应数据类通过内部字段维护。
    std::optional<稳定编码> 上级特征节点;
    稳定编码 特征概念节点;
    // 调用者只掌握区间材料、尚无准确当前值时使用；它不是历史聚合结果。
    std::optional<特征概念值域> 实例区间值;
    std::optional<特征概念值域> 实例历史聚合值域;
    std::optional<稳定编码> 实例单位;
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
    std::vector<稳定编码> 需补节点组;
    std::vector<稳定编码> 概念节点组;
};

// 本次匹配采用的值式定义，不携带名称、统计或可变概念树引用视图。
struct 新特征匹配定义快照 final {
    稳定编码 概念节点;
    稳定编码 特征类型根;
    特征概念材料物理类型 材料类型 = 特征概念材料物理类型::I64标量;
    std::optional<稳定编码> 单位;
    特征概念比较规则 比较规则 = 特征概念比较规则::I64数值;
    特征概念值域 值域;
    std::optional<新信息引用范围投影> 信息对象范围;
    std::optional<概念身份范围投影> 概念身份范围;
    friend bool operator==(const 新特征匹配定义快照&,
        const 新特征匹配定义快照&) = default;
};

struct 新特征匹配实例快照 final {
    稳定编码 特征节点;
    std::optional<稳定编码> 上级特征节点;
    新特征匹配定义快照 定义;
    std::optional<稳定编码> 实例单位;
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
    std::optional<稳定编码> 接收子特征节点;
    std::optional<特征概念聚合结果> 聚合结果;
};
class 新空特征持有参与接口 {
public:
    virtual ~新空特征持有参与接口() = default;
    virtual 基础节点组追加请求 构造空特征持有(基础组内节点引用 特征端点) const = 0;
};

struct 新特征建立结果 final {
    新特征写入状态 状态 = 新特征写入状态::入口拒绝;
    std::optional<稳定编码> 特征节点;
};
struct 新宿主空信息特征建立结果 final {
    新特征写入状态 状态 = 新特征写入状态::入口拒绝;
    std::optional<稳定编码> 宿主节点, 特征节点;
};

enum class 新特征I64准备状态 : std::uint8_t {
    已准备 = 1, 入口拒绝, 特征不存在, 概念不存在,
    材料类型不相容, 预期已变化, 联合更新占用, 资源失败
};

// 同线程、同owner的一次更新凭据；不暴露锁或可独立提交的自有片段。
class 新特征I64更新准备 final {
public:
    新特征I64更新准备(新特征I64更新准备&&) noexcept;
    新特征I64更新准备& operator=(新特征I64更新准备&&) noexcept;
    ~新特征I64更新准备() noexcept;
    新特征I64更新准备(const 新特征I64更新准备&) = delete;
    新特征I64更新准备& operator=(const 新特征I64更新准备&) = delete;
    稳定编码 特征节点() const noexcept;
    std::optional<std::int64_t> 原当前值() const noexcept;
    std::int64_t 新当前值() const noexcept;
    bool 核心有变化() const noexcept;
private:
    struct 实现;
    explicit 新特征I64更新准备(std::unique_ptr<实现>) noexcept;
    std::unique_ptr<实现> 实现_;
    friend class 新_特征类;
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
    std::optional<稳定编码> 特征类型根;
};

struct 新特征直接引用值读取结果 final {
    新特征类型读取状态 状态 = 新特征类型读取状态::依赖未就绪;
    std::optional<稳定编码> 特征概念节点, 当前引用;
    std::optional<基础节点结构> 同批节点;
    基础只读预期 特征当前预期;
};

enum class 新特征头保护状态 : std::uint8_t {
    已读取 = 1, 特征不存在, 前提已变化, 依赖未就绪, 资源失败
};
struct 新特征头信息 final {
    稳定编码 特征节点, 特征概念节点, 特征类型根;
    std::optional<稳定编码> 上级特征节点;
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
    稳定编码 特征类型根;
    std::vector<基础联合节点快照> 完整保护组;
};
struct 新特征完整读取结果 final {
    新特征完整读取状态 状态=新特征完整读取状态::依赖未就绪;
    std::optional<新特征完整保护信息> 信息;
};
struct 新特征当前值设置项 final {
    稳定编码 特征节点;
    std::optional<新特征准确值> 新当前值;
    // 新一次真实Q采用或概念添加即使同值也计命中，重复回执由调用owner提前复用。
    bool 计入本次实际采用 = false;
};
struct 新特征当前值组完成结果 final {
    std::vector<std::pair<稳定编码,新特征值添加结果>> 项结果组;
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
    friend class 新_特征类;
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
    稳定编码 特征_, 概念_, 类型根_;
    std::optional<新特征准确值> 当前值_;
    bool 已改变_ = false;
    friend class 新_特征类;
    friend class 新_状态类;
    friend class 新_词类;
    friend class 新_语言类;
    friend class 新_模拟世界类;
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
    friend class 新_特征类;
};

enum class 新特征引用集合保护状态 : std::uint8_t {
    已读取=1, 前提已变化, 目标不合法, 结构不一致, 资源失败
};
struct 新特征引用集合保护信息 final {
    新特征信息 顶层特征;
    稳定编码 特征类型根, 当前准确材料节点;
    std::vector<稳定编码> 当前需求节点组;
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
    新消息待发表凭据(std::vector<稳定编码> 消息节点组, std::vector<基础联合节点快照> 完整前提,
        基础封存追加片段 身份及来源片段)
        : 消息节点组(std::move(消息节点组)), 完整前提(std::move(完整前提)),
          身份及来源片段(std::move(身份及来源片段)) {}
    std::vector<稳定编码> 消息节点组;
    std::vector<基础联合节点快照> 完整前提;
    基础封存追加片段 身份及来源片段;
    bool 已采用 = false;
    friend class 新_外设世界树类;
    friend class 外设词典记录类;
    friend class 新_模拟世界类;
    friend class 概念_特征类;
    friend class 新_特征类;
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
    friend class 新_特征类;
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
    friend class 新_特征类;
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
    friend class 新_特征类;
};
struct 新特征概念引用准备结果 final {
    新特征I64准备状态 状态 = 新特征I64准备状态::入口拒绝;
    std::optional<新特征概念引用更新准备> 准备;
};
struct 新特征需求历史恢复请求 final {
    稳定编码 特征节点, 当前需求节点, 标准需求节点;
    std::vector<新特征值命中信息> 历史值命中信息;
    std::vector<基础联合节点快照> 来源保护组;
};
struct 新特征需求历史恢复准备读回 final {
    新特征写入状态 状态 = 新特征写入状态::入口拒绝;
    稳定编码 特征节点, 当前需求节点;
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
    std::optional<稳定编码> 抽象共同上位;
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
    稳定编码 概念节点;
};

struct 新特征准确值比较材料 final { 新特征准确值 值; };
struct 新特征直接值域比较材料 final { 特征概念值域 值域; };

struct 新特征值域比较输入 final {
    // 根或同树子概念提供类型语义，不限制实际材料必须落在该概念域内。
    稳定编码 特征类型概念节点;
    // 空表示无单位，不表示继承或通配。
    std::optional<稳定编码> 单位;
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
    friend class 新_特征类;
};
struct 新特征清理准备结果 final {
    新特征清理准备状态 状态 = 新特征清理准备状态::入口拒绝;
    std::optional<新特征清理准备> 准备;
};

struct 正式I64特征类型信息 final {
    稳定编码 节点;
    稳定编码 规范来源;
    特征概念定义 完整域;
};
enum class 关系特征读取范围 : std::uint8_t { 身份, 正式I64类型, 直接I64当前 };
struct 关系特征保护信息 final {
    稳定编码 特征, 特征概念, 类型根, 正式类型, 单位;
    std::optional<std::int64_t> 当前值;
};
struct 关系特征保护结果 final {
    特征概念规则状态 状态 = 特征概念规则状态::读取接口未装配;
    std::optional<关系特征保护信息> 信息;
    std::vector<基础联合节点快照> 保护;
};
struct 正式I64特征类型保护结果 final {
    特征概念规则状态 状态 = 特征概念规则状态::读取接口未装配;
    std::optional<正式I64特征类型信息> 信息;
    std::vector<基础联合节点快照> 保护;
    稳定编码 完整域根;
};

struct 正式I64特征类型结果 final {
    特征概念规则状态 状态 = 特征概念规则状态::入口拒绝;
    std::optional<正式I64特征类型信息> 信息;
};

// 经原所有者验证的引用保护；它只携带发布预期，不代表已经建立引用。
class 新指代目标保护 final {
public:
    稳定编码 目标() const noexcept { return 目标_; }
    const std::vector<稳定编码>& 成员() const noexcept { return 成员_; }
    const std::vector<基础联合节点快照>& 联合预期() const noexcept { return 联合预期_; }
    const 基础只读预期& 材料预期() const noexcept { return 材料预期_; }
private:
    新指代目标保护() = default;
    稳定编码 目标_{};
    std::vector<稳定编码> 成员_;
    std::vector<基础联合节点快照> 联合预期_;
    基础只读预期 材料预期_;
    friend class 指代目标保护读取服务;
};

struct 新指代关系初建项 final {
    基础组内节点引用 宿主;
    稳定编码 宿主持有键;
    std::optional<新指代目标保护> 值;
};

struct 新指代关系更新项 final {
    稳定编码 宿主, 特征, 宿主持有键;
    std::optional<新指代目标保护> 值;
};

class 新指代关系初建准备 final {
public:
    新指代关系初建准备(新指代关系初建准备&&) noexcept = default;
    新指代关系初建准备& operator=(新指代关系初建准备&&) noexcept = default;
    新指代关系初建准备(const 新指代关系初建准备&) = delete;
    新指代关系初建准备& operator=(const 新指代关系初建准备&) = delete;
private:
    新指代关系初建准备() = default;
    struct 项 final {
        std::variant<稳定编码, 基础组内节点引用> 宿主, 特征;
        std::optional<稳定编码> 值;
        bool 值已改变 = false;
    };
    const 新_特征类* owner_ = nullptr;
    稳定编码 概念_{};
    基础节点组追加请求 请求_;
    std::vector<项> 项组_;
    std::vector<基础组内节点引用> 状态槽组_;
    std::optional<基础封存追加片段> 计数片段_, 业务片段_;
    bool 状态已准备_ = false;
    bool 提交已尝试_ = false;
    friend class 新_特征类;
    friend class 新_状态类;
    friend class 新_场景类;
};

struct 新指代关系初建准备结果 final {
    基础节点组追加状态 状态 = 基础节点组追加状态::入口拒绝;
    std::optional<新指代关系初建准备> 准备;
};

struct 正式指代关系特征类型结果 final {
    特征概念规则状态 状态 = 特征概念规则状态::入口拒绝;
    std::optional<正式指代关系特征类型信息> 信息;
};

struct 新语言场景方向实例 final {
    稳定编码 场景, 类型, 主体, 参照, 值, 消息, 解释定义, 构式;
    std::uint64_t 起始标量 = 0, 结束标量 = 0;
    稳定编码 特征, 采用;
    friend bool operator==(const 新语言场景方向实例&, const 新语言场景方向实例&) = default;
};
struct 新语言场景方向实例读取 final {
    基础结构操作状态 状态 = 基础结构操作状态::入口拒绝;
    std::vector<新语言场景方向实例> 实例组;
};

class 新_自然语言世界树类;
class 新_特征类 final {
public:
    bool 装配正式概念引用读取接口(const 概念_存在类* 范围读取,
        std::span<const 正式概念身份读取接口* const> 身份组) noexcept;
    新特征概念引用准备结果 准备顶层概念引用更新(稳定编码 特征节点, 稳定编码 概念节点) noexcept;
    新特征I64提交结果 提交顶层概念引用更新(新特征概念引用更新准备&,
        const std::vector<基础封存追加片段>&) noexcept;
    新特征值添加结果 完成顶层概念引用更新(新特征概念引用更新准备&) noexcept;
    void 结束顶层概念引用更新(新特征概念引用更新准备&) noexcept;
    void 取消顶层概念引用更新(新特征概念引用更新准备&) noexcept;
    void 装配存在成员身份读取接口(const 特征存在成员读取接口&) noexcept;
    void 装配信息对象身份读取接口(const 新信息对象身份读取接口*) noexcept;
    新特征存在引用准备结果 准备顶层存在引用更新(稳定编码 特征节点, 稳定编码 存在节点, bool 同组状态 = false) noexcept;
    新特征当前值候选 读取准备当前值候选(const 新特征存在引用更新准备&) const;
    std::optional<新特征准确值> 读取准备原当前值(const 新特征存在引用更新准备&) const;
    新特征I64提交结果 提交顶层存在引用更新(新特征存在引用更新准备&,
        const std::vector<基础封存追加片段>&) noexcept;
    // 具名编排在取材前固定当前视图，提交前释放业务写锁。仅已提交可进入完成与结束。
    基础持久追加结果 提交持久顶层存在引用更新(
        新特征存在引用更新准备& 准备,
        const 基础持久运行包::视图& 预期,
        const std::vector<基础封存追加片段>& 附加片段组) noexcept;
    新特征值添加结果 完成顶层存在引用更新(新特征存在引用更新准备&) noexcept;
    void 结束顶层存在引用更新(新特征存在引用更新准备&) noexcept;
    void 取消顶层存在引用更新(新特征存在引用更新准备&) noexcept;
    void 装配需求引用读取接口(const 特征需求成员读取接口*) noexcept;
    新特征需求引用准备结果 准备顶层需求引用更新(稳定编码 特征节点, 稳定编码 需求节点) noexcept;
    新特征需求引用准备结果 准备顶层需求引用历史恢复(const 新特征需求历史恢复请求&) noexcept;
    新特征值添加结果 完成顶层需求引用历史恢复(新特征需求引用更新准备&) noexcept;
    新特征需求历史恢复准备读回 读取需求引用历史恢复准备(const 新特征需求引用更新准备&) const noexcept;
    新特征I64提交结果 提交顶层需求引用更新(新特征需求引用更新准备&,
        const std::vector<基础封存追加片段>&) noexcept;
    新特征值添加结果 完成顶层需求引用更新(新特征需求引用更新准备&) noexcept;
    void 结束顶层需求引用更新(新特征需求引用更新准备&) noexcept;
    void 取消顶层需求引用更新(新特征需求引用更新准备&) noexcept;
    新特征引用集合保护结果 捕获引用集合更新保护(稳定编码) const noexcept;
    新特征引用集合准备结果 准备顶层引用集合更新(稳定编码 特征节点, 稳定编码 新准确材料节点) noexcept;
    新特征引用集合准备结果 准备顶层消息集合更新(稳定编码 特征节点,
        稳定编码 新准确材料节点, 新消息待发表凭据&&) noexcept;
    新特征引用集合提交结果 提交顶层引用集合更新(新特征引用集合更新准备&,
        const std::vector<基础封存追加片段>&) noexcept;
    新特征值添加结果 完成顶层引用集合更新(新特征引用集合更新准备&) noexcept;
    void 结束顶层引用集合更新(新特征引用集合更新准备&) noexcept;
    void 取消顶层引用集合更新(新特征引用集合更新准备&) noexcept;
    // 两个依赖服务必须操作全局基础数据集，并且比本对象存活更久。
    新_特征类(
        新_特征值类& 特征值服务,
        概念_特征类& 特征概念服务) noexcept;
    ~新_特征类() noexcept;
    基础持久状态 恢复当前权威(const 基础持久视图&, 稳定编码 自我,
        std::span<const 稳定编码> 顶层特征, 新持久自我顶层特征材料&,
        bool 核同冷建实例 = false) noexcept;
    std::pair<基础持久状态, std::optional<新持久服务对象特征信息>>
        读取当前权威服务对象特征(const 基础持久视图&, 稳定编码 自我, 稳定编码 H,
            const 新持久自我顶层特征材料&) const noexcept;
    std::pair<基础持久状态, std::optional<std::pair<稳定编码, std::uint64_t>>>
        读取当前权威服务对象权限(const 基础持久视图&, 稳定编码 对端,
            std::span<const 稳定编码> 对端顶层, 稳定编码 服务权限类型根) const noexcept;
    std::pair<基础持久状态, std::vector<新持久外设特征头>>
        读取当前权威外设顶层特征(const 基础持久视图&, 稳定编码 持有者,
            std::span<const 稳定编码> 顶层, std::span<const 稳定编码> 文本类型根) const noexcept;

    void 装配存在引用读取接口(
        const 特征存在引用读取接口& 读取接口) noexcept;

    // 建立本类共享的类型节点与字段节点；重复调用不会重复建立。
    bool 初始化() noexcept;

    // 建立独立的实例特征节点。业务持有者由存在类、场景类等上层数据类
    // 通过自己的内部字段引用该节点，本类不建立业务外部父子关系。
    // 提供实际值时，会在同一特征类型概念图中选择包含该值的最具体概念
    // 作为模板；本函数只建立节点，不写入实际值。
    // 信息节点引用型仅支持未知值空实例；非空值仍拒绝，不省略实例身份。
    稳定编码 建立特征(
        稳定编码 特征概念节点,
        std::optional<新特征准确值> 实际值 = std::nullopt) noexcept;
    新特征建立结果 建立并挂接空信息引用特征(
        稳定编码 特征概念, const 新空特征持有参与接口&) noexcept;
    新宿主空信息特征建立结果 建立新宿主及空信息引用特征(
        稳定编码 特征概念, 基础节点组追加请求, 基础组内节点引用 宿主,
        稳定编码 宿主持有字段) noexcept;
    新特征建立结果 建立并挂接待完善空特征(
        稳定编码 特征概念, const 新空特征持有参与接口&) noexcept;
    新特征建立结果 建立特征强类型(
        稳定编码 特征概念节点,
        std::optional<新特征准确值> 实际值 = std::nullopt) noexcept;
    新特征写入状态 准备特征初值保护(
        稳定编码 特征概念节点,
        std::optional<新特征准确值> 实际值 = std::nullopt) noexcept;

    // 使用既有特征概念和显式区间值建立实例特征。当前值、标准值、
    // 历史命中和历史聚合值域均保持为空；本函数不生成状态。
    稳定编码 建立区间值特征(
        稳定编码 特征概念节点,
        const 特征概念值域& 区间值) noexcept;

    新名称挂接特征快照结果 解码顶层名称挂接特征快照(
        稳定编码, std::span<const 基础联合节点读取项>) const;
    std::optional<新特征信息> 获取特征(
        稳定编码 特征节点) const noexcept;

    // 只沿当次F→FC→FT定位，不读取值域/历史或核验旧整组快照。
    新特征类型读取结果 读取当前特征类型(稳定编码) const noexcept;
    // 读取正式引用型F当前字段，不展开目标或核对历史。
    新特征直接引用值读取结果 读取特征直接引用当前值(
        稳定编码 特征节点, 稳定编码 所需概念, 稳定编码 同批节点, bool 供联合发布 = false) const;
    正式指代关系特征类型结果 建立或取得正式指代关系特征类型(稳定编码 内容范围);
    static 正式指代关系特征类型结果 读取正式指代关系特征类型(稳定编码);
    新指代关系初建准备结果 准备指代关系实例初建组(
        稳定编码 概念, 基础节点组追加请求, const std::vector<新指代关系初建项>&);
    基础节点组追加状态 准备指代关系当前值组(
        新指代关系初建准备&, const std::vector<新指代关系更新项>&);
    基础片段组合结果 提交指代关系初建组(新指代关系初建准备&);
    正式I64特征类型结果 建立或取得先天温度特征类型() noexcept;
    正式I64特征类型结果 读取正式I64特征类型(稳定编码 FT) const noexcept;
    正式I64特征类型保护结果 读取正式I64特征类型保护(
        const 基础持久视图&, 稳定编码 FT) const noexcept;
    关系特征保护结果 读取关系特征保护(
        const 基础持久视图&, 稳定编码 F, 关系特征读取范围) const noexcept;

    // 只读取身份、类型根和父定位；完整快照不代表已解释实例值或历史。
    新特征头保护结果 读取特征头保护(稳定编码) const noexcept;
    新特征完整读取结果 读取特征完整保护(稳定编码) const noexcept;
    新特征当前值组准备结果 准备特征当前值组(
        const std::vector<新特征当前值设置项>&) noexcept;
    新特征I64提交结果 提交特征当前值组(新特征当前值组准备&,
        const std::vector<基础封存追加片段>& 附加片段组) noexcept;
    新特征当前值组完成结果 完成特征当前值组(新特征当前值组准备&) noexcept;
    void 结束特征当前值组(新特征当前值组准备&) noexcept;
    void 取消特征当前值组(新特征当前值组准备&) noexcept;

    // 捕获只读物理投影，不调用普通getter的当前/历史归属验证。
    // 顶层请求不存在返回空；已声明引用或物理结构损坏走工程终止。
    新特征值域关系比较结果 比较捕获特征历史值域(
        const 新特征信息&, const 新特征匹配定义快照& 来源定义,
        const 新特征匹配定义快照& 目标) const noexcept;
    新特征匹配定义快照 形成特征匹配定义投影(const 特征概念信息&, 稳定编码 类型根) const;
    新特征匹配实例快照 形成特征匹配实例投影(
        const 新特征信息&, const 新特征匹配定义快照&) const;
    std::optional<新特征匹配定义快照> 捕获特征匹配定义(
        稳定编码 特征概念节点) const noexcept;
    std::optional<新特征匹配实例快照> 捕获特征匹配实例(
        稳定编码 特征节点) const noexcept;
    // 只用传入快照，不读取当前E/F/EC/FC或调用业务归属/集合提供者。
    新特征值域关系比较结果 比较捕获特征值域(
        const 新特征匹配实例快照& 实例,
        const 新特征匹配定义快照& 目标) const noexcept;

    bool 是特征节点(稳定编码 节点) const noexcept;

    // 仅供同次私有创建或明确未采用回收：核验初始单值I64完整私有闭包。
    // 只读；不符时工程终止，不授予删除权限，也不保留跨调用锁。
    void 核验初建I64特征可回收(
        稳定编码 特征节点, 稳定编码 预期特征概念节点,
        std::int64_t 初始值,
        const std::vector<稳定编码>& 允许外部入向字段关系组) const noexcept;

    // 调用方必须先解除业务持有者对该特征节点的内部字段引用。
    // 本函数递归删除归组子特征，并同步减少正式特征概念引用。
    bool 删除特征(稳定编码 特征节点) noexcept;
    新特征清理准备结果 准备特征组清理(
        const std::vector<稳定编码>& 根特征组,
        const std::vector<稳定编码>& 允许解除入向字段关系组) noexcept;
    void 执行已准备特征组清理(新特征清理准备&) noexcept;

    // 更新当前值；每次调用给该准确值增加一次命中次数，首次出现时加入历史集合。
    // 标准值首次出现时建立；以后只有候选命中次数严格超过当前标准值时才替换。
    // 每次调用都尝试使历史聚合值域与完整历史集合一致，并以实际历史值域
    // 持续修正正式所属概念；概念值域不限制实际值写入。
    新特征值添加结果 添加特征值(
        稳定编码 特征节点,
        const 新特征准确值& 新值) noexcept;

    新特征I64准备结果 准备顶层I64更新(
        稳定编码 特征节点, std::int64_t 新值) noexcept;
    新特征I64准备结果 准备顶层I64更新(
        稳定编码 特征节点, std::int64_t 新值,
        const std::vector<基础联合节点快照>& 附加完整预期) noexcept;
    新特征I64提交结果 提交顶层I64更新(
        新特征I64更新准备& 准备,
        const std::vector<基础封存追加片段>& 附加片段组) noexcept;
    新特征值添加结果 完成顶层I64更新(新特征I64更新准备& 准备) noexcept;
    void 结束顶层I64更新(新特征I64更新准备& 准备) noexcept;
    void 取消顶层I64更新(新特征I64更新准备& 准备) noexcept;

    // 使用给定特征节点的材料类型、单位和比较规则比较两个准确值。
    新特征比较结果 比较特征值(
        稳定编码 特征节点,
        const 新特征准确值& 左值,
        const 新特征准确值& 右值) const noexcept;

    // 不要求先建立实例特征。二次特征等派生计算在已经明确特征概念时，
    // 可直接复用该概念的材料类型、单位和比较规则。
    新特征比较结果 按概念比较特征值(
        稳定编码 特征概念节点,
        const 新特征准确值& 左值,
        const 新特征准确值& 右值) const noexcept;

    // 完整读回两个实例特征；只使用准确值、历史聚合值域或概念作比较材料。
    新特征比较结果 比较特征(
        稳定编码 左特征节点,
        稳定编码 右特征节点) const noexcept;

    // 只读比较：准确I64、直接I64闭区间或概念引用；不建立或修改概念。
    // 不建立跨公开读取入口的原子快照；不进行单位换算。
    新特征值域关系比较结果 比较特征值域(
        const 新特征值域比较输入& 左,
        const 新特征值域比较输入& 右) const noexcept;

    // 集合满足与完整材料判等分离；这里只核验类型，成员算法由概念owner唯一提供。
    特征任务集合条件比较结果 比较任务集合条件(
        稳定编码 特征类型概念节点,
        const 新特征准确值& 当前值,
        const 特征概念任务集合值域& 目标) const noexcept;

    // 只读计算后集合中不属于前集合的成员数；不解释任务来源或修改集合。
    // 仅接受先天服务任务集合类型，顺序和重复成员不改变结果。
    新特征比较结果 计算任务集合新增数(稳定编码 特征类型根,
        const 新特征准确值& 前, const 新特征准确值& 后) const noexcept;

    // 三个入口都只接受同一特征类型根内的概念，不处理存在概念组合。
    新特征概念值域关系结果 比较特征概念值域关系(
        稳定编码 左概念节点,
        稳定编码 右概念节点) const noexcept;

    新特征概念相似度结果 计算特征概念值域重叠度(
        稳定编码 左概念节点,
        稳定编码 右概念节点) const noexcept;

    新特征概念相似度结果 计算特征概念材料接近度(
        稳定编码 左概念节点,
        稳定编码 右概念节点) const noexcept;

private:
    friend class 概念_特征类;
    static 特征概念规则状态 附入待完善实例补全字段(
        基础节点组追加请求&, const 基础联合节点快照& 概念, std::optional<稳定编码> 单位,
        稳定编码 整树根, 稳定编码 适用存在概念, std::span<const 稳定编码> 候选持有者,
        const 新_存在类&, const 概念_特征类&, std::int64_t& 实例数);
    struct 普通存在引用完整读取批;
    std::optional<新信息引用范围投影> 读取信息对象范围投影(const 特征概念信息&) const;
    新特征信息 读取信息对象引用实例(稳定编码, const 特征概念信息&) const;
    新特征完整读取结果 读取信息对象引用当前结构(稳定编码, const 特征概念信息&) const;
    const 新信息对象身份读取接口* 信息对象身份读取接口_ = nullptr;
    friend class 新_词类;
    friend class 新_状态类;
public:
    新特征当前值候选 读取准备当前值候选(
        const 新特征当前值组准备&, 稳定编码 特征) const;
    新特征当前值候选 读取准备当前值候选(const 新特征引用集合更新准备&) const;
    std::optional<新特征准确值> 读取准备原当前值(const 新特征引用集合更新准备&) const;
    std::optional<新特征准确值> 读取准备原当前值(
        const 新特征当前值组准备&, 稳定编码 特征) const;
private:
    friend class 新_存在类;
    先天特征类型槽结果 读取所属整体类型() const noexcept;
    friend class 新_存在类;
    基础片段封存结果 准备服务权限首值追加(基础节点组追加请求&,
        稳定编码, const std::variant<稳定编码, 基础组内节点引用>&, 基础组内节点引用&) const;
    friend class 新_外设世界树类;
    friend class 新_任务类;
    struct 任务初建特征准备材料 final {
        std::array<基础组内节点引用, 2> 首值特征;
        std::array<std::variant<稳定编码, 基础组内节点引用>, 2> 最终概念;
        std::vector<基础组内节点引用> 因素特征;
        std::vector<基础封存追加片段> 既有计数片段组;
    };
    基础持久状态 准备任务初建特征组(const 基础持久视图& 视图,
        const std::array<稳定编码, 2>& 首值类型, std::int64_t 初始状态,
        std::span<const 稳定编码> 因素类型, 基础节点组追加请求& 请求,
        任务初建特征准备材料& 材料) const;
    新开窗特征概念准备状态 准备开窗实例特征(const 基础持久视图&,
        基础组内节点引用 场景, 基础组内节点引用 窗口, const 新开窗值准备材料&,
        const 新开窗特征概念准备材料&, 基础节点组追加请求&,
        std::array<基础组内节点引用, 9>&) const;
    基础持久状态 读取开窗候选首值(const 基础持久视图&, const 基础节点组追加请求&,
        const std::array<基础组内节点引用, 2>&, const std::array<基础组内节点引用, 9>&,
        std::array<新开窗候选首值, 7>&) const;
    基础持久状态 读取持久状态来源特征(const 基础持久视图&, 稳定编码, 新持久状态来源特征&) const noexcept;
    std::pair<基础持久状态, std::optional<新候选窗EC顶层投影>> 读取候选窗EC顶层投影(
        const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
        稳定编码 窗口, const std::array<新候选接收顶层特征项, 7>& 窗口角色) const noexcept;
    新候选接收顶层特征结果 采用候选接收顶层特征(
        const std::shared_ptr<const 基础持久视图>& 原视图,
        基础持久追加候选& 候选, const 新候选接收顶层特征输入& 输入) const noexcept;
    std::pair<基础持久状态, std::optional<新候选首收集合F证明>> 读取候选首收集合F(
        const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
        const 新候选首收集合事实& 事实, const 新候选接收顶层特征材料& 顶层) const noexcept;
    基础持久状态 准备候选首收集合F改挂(
        const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
        const 新候选首收集合事实& 事实, const 新候选首收集合F证明& 特征,
        const 新候选首收集合FC材料& 概念, 基础节点组追加请求& 请求) const noexcept;
    基础持久状态 读取候选首收集合F改挂(
        const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
        const 新候选首收集合事实& 事实, const 新候选首收集合F证明& 特征,
        const 新候选首收集合FC材料& 概念) const noexcept;
    基础持久状态 核验候选首收集合F改挂(
        const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
        const 新候选首收集合事实& 事实, const 新候选首收集合F证明& 特征,
        const 新候选首收集合FC材料& 概念, 基础节点组追加请求* 准备请求) const noexcept;
    新候选接收归组结果 准备候选接收特征归组(
        const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
        const 新候选接收顶层特征材料& 顶层) const noexcept;
    std::pair<基础持久状态, std::optional<稳定编码>> 读取候选首次接收数量原概念关系(
        const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
        const 新候选接收顶层特征材料& 顶层, const 新候选接收归组材料& 归组) const noexcept;
    新候选首次数量子特征结果 采用候选首次接收数量子特征(
        const std::shared_ptr<const 基础持久视图>& 原视图, 基础持久追加候选& 候选,
        const 新候选接收顶层特征材料& 顶层, const 新候选接收归组材料& 归组,
        const 新候选首次数量概念材料& 概念) const noexcept;
    新候选首次正文封存结果 封存候选首次正文特征概念绑定(
        const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
        const 新候选接收顶层特征材料& 顶层, const 新候选首次正文具体概念材料& 概念) const noexcept;
    基础持久状态 读取候选首次正文特征概念绑定(
        const std::shared_ptr<const 基础持久视图>& 原视图, const 基础持久追加候选& 候选,
        const 新候选接收顶层特征材料& 顶层, const 新候选首次正文具体概念材料& 概念) const noexcept;
    基础持久状态 枚举持久状态来源特征(const 基础持久视图&, 稳定编码, std::vector<稳定编码>&) const noexcept;
    基础片段封存结果 准备所属整体首值追加(基础节点组追加请求&,
        稳定编码 类型, 稳定编码 父, 基础组内节点引用& 特征) const;
    friend class 新_自然语言世界树类;
    新语言场景方向实例读取 读取语言场景方向实例(稳定编码) const;
    基础节点组追加状态 建立首批语言场景方向实例(稳定编码,
        const std::vector<新语言场景方向实例>&, std::vector<基础联合节点快照>,
        基础只读预期);
    新宿主空信息特征建立结果 发布空信息引用特征组合(
        稳定编码 特征概念, 基础节点组追加请求&, std::optional<基础组内节点引用> 宿主,
        bool& 已发表);
    新特征引用集合保护结果 捕获引用集合更新保护内部(稳定编码, bool 允许未知消息) const noexcept;
    std::optional<新特征信息> 获取特征可抛内部(
        稳定编码 特征节点, const 普通存在引用完整读取批* 本次批) const;
    特征概念规则状态 读取信息存在引用定义保护(const 特征概念信息&,
        std::vector<基础联合节点快照>&) const;
    特征概念规则状态 读取信息存在引用值保护(const 特征概念信息&, const 新特征准确值&,
        std::vector<基础联合节点快照>&) const;
    新特征信息 读取信息存在引用实例(稳定编码 特征节点, const 特征概念信息&) const;
    特征概念规则状态 读取概念引用值保护(const 特征概念信息&, const 新特征准确值&,
        std::vector<基础联合节点快照>&) const;
    // 只取值：获取路径不判定所读值的引用保护是否并发变化，读到即返回；结构损坏仍终止。
    新特征信息 读取正式概念引用实例(稳定编码 特征节点, const 特征概念信息&, bool 只取值 = false) const;
    const 概念_存在类* 概念范围读取接口_ = nullptr;
    std::vector<const 正式概念身份读取接口*> 概念身份读取接口组_;
    新特征I64准备结果 准备顶层准确值更新(
        稳定编码 特征节点, const 新特征准确值& 新值, bool 引用集合,
        新消息待发表凭据* 待发表消息 = nullptr, bool 单存在引用 = false,
        bool 单需求引用 = false,
        const std::vector<基础联合节点快照>* 附加完整预期 = nullptr,
        bool 单概念引用 = false, bool 单信息对象引用 = false) noexcept;
    const 特征需求成员读取接口* 需求引用读取接口_ = nullptr;
    const 特征存在成员读取接口* 存在成员身份读取接口_ = nullptr;
    新特征值添加结果 完成添加值归组(
        const 新特征信息& 原特征, const 新特征准确值& 新值,
        稳定编码 活动记录节点, 新特征值添加结果 结果,
        const void* 联合凭据 = nullptr) noexcept;
    // 只完成已经确定的“子值域概念 -> 子实例特征”建立链。
    // 何时判定需要形成子值域、哪些历史值进入子特征，由后续策略决定。
    稳定编码 建立或取得子特征节点(
        稳定编码 父特征节点,
        const 特征概念值域& 子值域) noexcept;

    新_特征值类& 特征值服务_;
    概念_特征类& 特征概念服务_;
    // 只缓存当前正式不可变视图内已经证明的 FT；无持久材料或写资格。
    mutable std::weak_ptr<const 基础持久视图> 正式I64保护视图_;
    mutable std::map<稳定编码, 正式I64特征类型保护结果> 正式I64保护组_;
    const 特征存在引用读取接口* 存在引用读取接口_ = nullptr;
};

} // namespace 海中鱼巣
