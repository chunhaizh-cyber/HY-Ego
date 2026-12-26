#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <variant>
#include <vector>

#include "新_存在类.h"
#include "新_动态类.h"

namespace 海中鱼巣 {

class 新_场景类;
class 新场景状态参与绑定 final {
private:
    新场景状态参与绑定() = default;
    新_场景类* owner_ = nullptr;
    稳定编码 场景_, 状态列表键_, 动态列表键_;
    基础联合节点快照 本轮宿主_;
    friend class 新_场景类;
    friend class 新_自然语言世界树类;
    friend class 新_词类;
};

struct 新场景状态封存结果 final {
    基础片段封存结果 封存;
    std::size_t 状态槽 = 0;
};
enum class 新词条场景记录读取状态 : std::uint8_t {
    已读取 = 1, 场景不存在 = 2, 资源失败 = 3
};
struct 新词条场景记录读取结果 final {
    新词条场景记录读取状态 状态 = 新词条场景记录读取状态::场景不存在;
    稳定编码 场景;
    std::vector<稳定编码> 状态节点组, 动态节点组;
};

enum class 新场景树用途 : std::uint8_t { 普通 = 1, 内部治理 = 2 };

struct 新场景信息 final {
    稳定编码 节点;
    std::optional<稳定编码> 父场景节点;
    // 当前概念引用。零特征场景可引用存在根，不能据此认定已派生专属概念。
    稳定编码 专属存在概念节点;
    std::vector<稳定编码> 特征节点组;
    std::vector<稳定编码> 直接成员存在组;
    // 纯引用：边界存在不要求直接归属于本场景。
    std::vector<稳定编码> 边界存在组;
    std::vector<稳定编码> 直接子场景组;
    std::vector<稳定编码> 状态节点组;
    // 纯引用：实例动态的内容仍由动态类唯一维护。
    std::vector<稳定编码> 动态节点组;
    friend bool operator==(const 新场景信息&, const 新场景信息&) = default;
};

enum class 新场景范围成员读取状态 : std::uint8_t {
    已完成 = 1, 根不可读, 读取已变化, 结构不一致, 资源失败,
    起点不可读, 不属本树
};
struct 新临时交互场景来源 final {
    稳定编码 外设场景, 外设窗口, 确认, 外设对端;
    friend bool operator==(const 新临时交互场景来源&, const 新临时交互场景来源&) = default;
};
struct 新临时交互场景信息 final {
    新临时交互场景来源 来源;
    稳定编码 场景, 父场景, 窗口副本, 自我, 本窗对端;
    std::optional<稳定编码> 参与交互者特征;
};
struct 新临时交互场景保护读取 final {
    新场景范围成员读取状态 状态 = 新场景范围成员读取状态::根不可读;
    std::optional<新临时交互场景信息> 信息;
    std::vector<基础联合节点快照> 保护;
};
struct 新本窗目标描述来源 final {
    稳定编码 语言存在, 声明消息, 需求消息, 需求角色事实;
    std::uint64_t 声明始, 声明末, 需求始, 需求末, 目标始, 目标末;
    std::string 描述;
    friend bool operator==(const 新本窗目标描述来源&, const 新本窗目标描述来源&) = default;
};
struct 新本窗目标对应 final {
    稳定编码 杯, 子水, 特征类型;
    std::string 验收选择;
    friend bool operator==(const 新本窗目标对应&, const 新本窗目标对应&) = default;
};
struct 新本窗目标描述副本 final {
    稳定编码 场景, 存在;
    新本窗目标描述来源 来源;
};

struct 新临时交互场景结果 final {
    新场景范围成员读取状态 状态 = 新场景范围成员读取状态::起点不可读;
    std::optional<新临时交互场景信息> 信息;
};
struct 新场景范围成员项 final {
    稳定编码 场景节点;
    std::vector<稳定编码> 直接成员存在组;
};
struct 新场景范围成员读取结果 final {
    新场景范围成员读取状态 状态 = 新场景范围成员读取状态::根不可读;
    std::optional<稳定编码> 根场景节点;
    std::vector<新场景范围成员项> 场景成员组;
    std::vector<稳定编码> 范围成员存在组;
};

struct 新指定场景范围读取结果 final {
    新场景范围成员读取状态 状态 = 新场景范围成员读取状态::根不可读;
    std::optional<稳定编码> 根场景节点, 起始场景节点, 直接父场景节点;
    std::vector<新场景范围成员项> 场景成员组;
    std::vector<稳定编码> 范围成员存在组;
};
enum class 新场景引用组种类 : std::uint8_t { 边界 = 1, 状态, 动态 };
struct 新指定场景范围保护结果 final {
    新指定场景范围读取结果 范围;
    std::vector<基础联合节点快照> 完整保护;
};
struct 新来源子场景信息 final {
    稳定编码 父场景节点, 场景节点, 来源节点;
};
enum class 新来源子场景状态 : std::uint8_t {
    已建立=1, 已存在, 未建立, 输入不合法, 前提已变化, 资源失败, 结构不一致
};
struct 新来源子场景结果 final {
    新来源子场景状态 状态 = 新来源子场景状态::输入不合法;
    std::optional<新来源子场景信息> 信息;
    std::vector<基础联合节点快照> 完整保护;
};

struct 新接收局部对象声明 final {
    稳定编码 前置来源, 构式;
    std::uint64_t 起始标量 = 0, 结束标量 = 0;
};
struct 新接收局部对象信息 final {
    稳定编码 场景, 存在, 当前概念;
    std::optional<稳定编码> 专属概念;
    新接收局部对象声明 声明;
};
struct 新局部具名特征来源 final {
    稳定编码 消息, 解释定义;
    std::uint64_t 起始标量, 结束标量;
};
struct 新局部具名特征信息 final {
    稳定编码 对象, 概念, 特征;
    新局部具名特征来源 来源;
    bool 当前值未知;
};
struct 新局部组成信息 final {
    稳定编码 场景, 父, 子, 类型, 特征, 专属概念, 状态;
    新局部具名特征来源 来源;
    新状态强时间 采用时间;
};
struct 新接收局部对象结果 final {
    新来源子场景状态 状态 = 新来源子场景状态::输入不合法;
    std::optional<新接收局部对象信息> 信息;
};
struct 新接收局部对象组结果 final {
    新来源子场景状态 状态 = 新来源子场景状态::输入不合法;
    std::vector<新接收局部对象信息> 对象组;
    std::vector<基础联合节点快照> 完整保护{};
};

class 新接收语言解释场景绑定 final {
public:
    稳定编码 场景() const noexcept { return 场景_; }
    std::optional<稳定编码> 记录() const noexcept { return 记录_; }
    const 基础只读预期& 绑定预期() const noexcept { return 预期_; }
    const std::vector<稳定编码>& 指代实例组() const noexcept { return 指代实例组_; }
    const 基础只读字段集合预期& 指代成员预期() const noexcept { return 指代成员预期_; }

private:
    friend class 新_场景类;
    稳定编码 场景_{};
    std::optional<稳定编码> 记录_;
    基础只读预期 预期_;
    std::vector<稳定编码> 指代实例组_;
    基础只读字段集合预期 指代成员预期_;
};
struct 新接收语言解释场景结果 final {
    新来源子场景状态 状态 = 新来源子场景状态::输入不合法;
    std::optional<新接收语言解释场景绑定> 绑定;
};

enum class 新场景操作状态 : std::uint8_t {
    已完成 = 1,
    无变化 = 2,
    入口拒绝 = 3,
    场景不存在 = 4,
    父场景不合法 = 5,
    存在不存在 = 6,
    存在已属于其它场景 = 7,
    存在建立失败 = 8,
    存在仍有子存在 = 9,
    会形成环 = 10,
    根场景不可操作 = 11,
    场景非空 = 12,
    结构不一致 = 13,
    资源失败 = 14,
    存在仍被边界引用 = 15,
    状态不存在 = 16,
    状态与场景不一致 = 17,
    特征已改变但状态挂接未完成 = 18,
    存在已建立但状态挂接未完成 = 19,
    状态已挂接但专属概念未完成 = 20,
    存在仍被状态引用 = 21,
    动态不存在 = 22,
    动态与场景不一致 = 23,
    存在仍被动态引用 = 24,
    状态仍被动态引用 = 25,
    存在仍被存在集合引用 = 26,
    存在清理前提已变化 = 27,
    存在特征联合更新占用 = 28,
    存在特征仍被外部引用 = 29,
    存在前提已变化 = 30
};

struct 新场景建立结果 final {
    新场景操作状态 状态 = 新场景操作状态::入口拒绝;
    std::optional<稳定编码> 场景节点;
    std::optional<稳定编码> 专属存在概念节点;
};

struct 新场景成员建立结果 final {
    新场景操作状态 状态 = 新场景操作状态::入口拒绝;
    std::optional<稳定编码> 存在节点;
    std::optional<稳定编码> 专属存在概念节点;
    std::vector<稳定编码> 初始状态节点组;
};

struct 新场景初始区间特征 final {
    稳定编码 特征概念节点;
    特征概念值域 区间值;
    friend bool operator==(const 新场景初始区间特征&,
        const 新场景初始区间特征&) = default;
};

struct 新场景区间成员建立请求 final {
    std::optional<稳定编码> 父存在节点;
    std::vector<新场景初始区间特征> 初始特征组;
};

struct 新场景特征添加结果 final {
    新场景操作状态 状态 = 新场景操作状态::入口拒绝;
    std::optional<新存在特征添加结果> 存在结果;
    std::optional<稳定编码> 状态节点;
};

struct 新场景特征值更新结果 final {
    新场景操作状态 状态 = 新场景操作状态::入口拒绝;
    std::optional<新存在特征值更新结果> 存在结果;
    std::optional<稳定编码> 状态节点;
};

struct 三维毫米坐标 final {
    std::int64_t X = 0;
    std::int64_t Y = 0;
    std::int64_t Z = 0;
    friend bool operator==(const 三维毫米坐标&, const 三维毫米坐标&) = default;
};

struct 二维毫米坐标 final {
    std::int64_t X = 0;
    std::int64_t Y = 0;
    friend bool operator==(const 二维毫米坐标&, const 二维毫米坐标&) = default;
};

// 行主序；将自我局部坐标旋转到场景定位坐标系。
struct 三维朝向矩阵 final {
    std::array<double, 9> 分量{};
    friend bool operator==(const 三维朝向矩阵&, const 三维朝向矩阵&) = default;
};

struct 场景定位坐标读回 final {
    稳定编码 存在节点;
    三维毫米坐标 定位坐标;
    std::uint64_t 定位序号 = 0;
    std::uint64_t 形成时刻 = 0;
    std::uint64_t 有效截止时刻 = 0;
};

// 后继定位/状态服务实现此只读边界；场景类不在刷新过程中修改定位事实。
class 场景定位坐标读取接口 {
public:
    virtual ~场景定位坐标读取接口() = default;
    virtual std::optional<场景定位坐标读回> 读取存在定位坐标(
        稳定编码 场景节点,
        稳定编码 存在节点) const noexcept = 0;
};

struct 自我场景姿态 final {
    稳定编码 自我节点;
    稳定编码 场景节点;
    std::optional<三维毫米坐标> 定位坐标;
    std::optional<三维朝向矩阵> 朝向矩阵;
    std::uint64_t 定位序号 = 0;
    std::uint64_t 姿态序号 = 0;
    std::uint64_t 边界定义序号 = 0;
    std::uint64_t 形成时刻 = 0;
    std::uint64_t 有效截止时刻 = 0;
};

struct 场景存在相对坐标 final {
    稳定编码 存在节点;
    三维毫米坐标 相对坐标;
    std::uint64_t 来源定位序号 = 0;
    std::uint64_t 自我姿态序号 = 0;
    std::uint64_t 边界定义序号 = 0;
    std::uint64_t 形成时刻 = 0;
    std::uint64_t 有效截止时刻 = 0;
    friend bool operator==(const 场景存在相对坐标&, const 场景存在相对坐标&) = default;
};

enum class 场景相对坐标刷新状态 : std::uint8_t {
    已完成 = 1,
    部分完成 = 2,
    场景不存在 = 3,
    存在不属于场景 = 4,
    需要自我定位坐标 = 5,
    需要自我朝向 = 6,
    自我姿态已失效 = 7,
    朝向矩阵不合法 = 8,
    坐标超出范围 = 9,
    结构不一致 = 10,
    资源失败 = 11
};

struct 场景相对坐标刷新结果 final {
    场景相对坐标刷新状态 状态 = 场景相对坐标刷新状态::资源失败;
    std::vector<场景存在相对坐标> 相对坐标组;
    std::vector<稳定编码> 需要获取定位坐标的存在组;
};

struct 场景二维边界候选线段 final {
    std::uint64_t 线段序号 = 0;
    二维毫米坐标 起点;
    二维毫米坐标 终点;
    friend bool operator==(const 场景二维边界候选线段&,
        const 场景二维边界候选线段&) = default;
};

class 场景二维边界几何读取接口 {
public:
    virtual ~场景二维边界几何读取接口() = default;
    virtual std::vector<场景二维边界候选线段> 读取二维边界候选线段(
        稳定编码 场景节点,
        稳定编码 边界存在节点) const noexcept = 0;
};

// 候选面已经位于目标场景的定位坐标系中。面序号只要求在同一存在内
// 稳定且非零，用于把计算结果对应回提供者的具体面。
struct 场景三维边界候选面 final {
    std::uint64_t 面序号 = 0;
    std::vector<三维毫米坐标> 顶点组;
    friend bool operator==(const 场景三维边界候选面&,
        const 场景三维边界候选面&) = default;
};

class 场景三维边界几何读取接口 {
public:
    virtual ~场景三维边界几何读取接口() = default;
    virtual std::vector<场景三维边界候选面> 读取三维边界候选面(
        稳定编码 场景节点,
        稳定编码 边界存在节点) const noexcept = 0;
};

struct 场景二维边界线段 final {
    稳定编码 边界存在节点;
    std::uint64_t 线段序号 = 0;
    bool 边界存在属于当前场景范围 = false;
    二维毫米坐标 起点;
    二维毫米坐标 终点;
    friend bool operator==(const 场景二维边界线段&,
        const 场景二维边界线段&) = default;
};

struct 场景二维边界闭合环 final {
    std::vector<二维毫米坐标> 顶点组;
    std::vector<稳定编码> 来源边界存在组;
    friend bool operator==(const 场景二维边界闭合环&,
        const 场景二维边界闭合环&) = default;
};

struct 场景三维边界线段 final {
    三维毫米坐标 起点;
    三维毫米坐标 终点;
    friend bool operator==(const 场景三维边界线段&,
        const 场景三维边界线段&) = default;
};

struct 场景三维边界面 final {
    稳定编码 边界存在节点;
    std::uint64_t 面序号 = 0;
    bool 边界存在属于当前场景范围 = false;
    std::vector<三维毫米坐标> 顶点组;
    friend bool operator==(const 场景三维边界面&,
        const 场景三维边界面&) = default;
};

enum class 场景边界计算状态 : std::uint8_t {
    已完成 = 1,
    部分完成 = 2,
    场景不存在 = 3,
    边界存在组为空 = 4,
    边界存在不存在 = 5,
    边界几何缺失 = 6,
    边界几何不合法 = 7,
    边界面无法唯一确定 = 8,
    边界线段无法唯一确定 = 9,
    边界未闭合 = 10,
    结构不一致 = 11,
    资源失败 = 12
};

struct 场景二维边界计算结果 final {
    场景边界计算状态 状态 = 场景边界计算状态::资源失败;
    std::vector<场景二维边界线段> 边界线段组;
    std::vector<场景二维边界闭合环> 闭合环组;
    std::vector<稳定编码> 需要获取边界几何的存在组;
};

struct 场景三维边界计算结果 final {
    场景边界计算状态 状态 = 场景边界计算状态::资源失败;
    std::vector<场景三维边界面> 边界面组;
    std::vector<场景三维边界线段> 边界线段组;
    std::vector<稳定编码> 需要获取边界几何的存在组;
};

class 新任务治理场景发布准备 final {
public:
    新任务治理场景发布准备(const 新任务治理场景发布准备&) noexcept = default;
    新任务治理场景发布准备& operator=(const 新任务治理场景发布准备&) noexcept = default;
    稳定编码 候选场景节点() const noexcept;
    const 基础封存追加片段& 场景片段() const noexcept;
private:
    struct 内容;
    explicit 新任务治理场景发布准备(std::shared_ptr<const 内容>) noexcept;
    std::shared_ptr<const 内容> 内容_;
    friend class 新_场景类;
};

class 新方法治理场景发布准备 final {
public:
    新方法治理场景发布准备(const 新方法治理场景发布准备&) noexcept = default;
    新方法治理场景发布准备& operator=(const 新方法治理场景发布准备&) noexcept = default;
    稳定编码 候选场景节点() const noexcept;
    const 基础封存追加片段& 场景片段() const noexcept;
private:
    struct 内容;
    explicit 新方法治理场景发布准备(std::shared_ptr<const 内容>) noexcept;
    std::shared_ptr<const 内容> 内容_;
    friend class 新_场景类;
};

struct 新持久外设场景结构 final {
    基础联合节点快照 场景快照;
    std::vector<稳定编码> 子场景, 成员存在;
};

// 4202 §3.2 本次读取投影。总数和计量依据只从受保护的原前提取得。
enum class 抽象整体状态 : std::uint8_t {
    未绑定, 已读取, 已发表, 已满足, 拒绝, 前提变化, 资源失败, 结构不一致, 发布待核
};
struct 抽象整体读回 final {
    抽象整体状态 状态 = 抽象整体状态::拒绝;
    稳定编码 整体{}, 引用特征{}, 首状态{}, 首次调用{};
    std::vector<稳定编码> 成员;
};

class 新_场景类 final {
public:
    新_场景类(
        稳定编码& 场景树根节点,
        新_存在类& 存在服务,
        新_状态类& 状态服务,
        新_动态类& 动态服务,
        新场景树用途 用途 = 新场景树用途::普通) noexcept;

    bool 初始化() noexcept;
    std::optional<稳定编码> 获取根场景() const noexcept;
    // 根场景没有父场景；重复调用返回同一个根场景。
    新场景建立结果 建立根场景() noexcept;
    // 普通场景只需确认直接父场景即可建立为空场景。
    新场景建立结果 建立场景(稳定编码 父场景节点) noexcept;
    新临时交互场景结果 建立或取得临时交互场景(
        const 新临时交互场景来源&, 稳定编码 父场景, 稳定编码 自我,
        稳定编码 参与类型, 稳定编码 窗口标识类型,
        const 新状态强时间& 时间, const 新_特征类& 特征);
    新临时交互场景保护读取 读取本树临时场景来源保护(稳定编码, bool 按窗口) const noexcept;
    std::vector<新临时交互场景信息> 读取本树正式临时交互场景(
        std::optional<稳定编码> 参与类型 = {}, const 新_特征类* 特征 = nullptr) const;
    新来源子场景结果 建立或取得来源子场景(
        稳定编码 父场景节点, 稳定编码 来源节点) noexcept;
    新来源子场景结果 读取来源子场景(
        稳定编码 父场景节点, 稳定编码 来源节点) const noexcept;
    新场景操作状态 迁移子场景(
        稳定编码 场景节点,
        稳定编码 新父场景节点) noexcept;
    // 只删除没有直接子场景、成员存在、状态和动态的非根场景；
    // 场景自身特征和专属存在概念由本调用同步清理。
    新场景操作状态 删除空场景(
        稳定编码 场景节点) noexcept;

    std::optional<新场景信息> 获取场景(
        稳定编码 场景节点) const noexcept;
    bool 是场景节点(稳定编码 节点) const noexcept;

    // 治理引用不改变普通存在的场景归属；任务owner回调在场景锁外执行。
    std::optional<新任务治理场景发布准备> 准备任务治理场景(
        稳定编码 父场景节点, const 新任务虚拟存在引用&) noexcept;
    void 撤销未发布任务治理场景(const 新任务治理场景发布准备&) noexcept;
    std::optional<新任务治理场景信息> 读取任务治理场景(稳定编码 任务节点) const noexcept;
    特征概念规则状态 判断治理虚拟参与保护(稳定编码,新治理参与者种类,稳定编码,bool&,
        std::vector<基础联合节点快照>&) const noexcept;
    特征概念规则状态 判断治理场景归属保护(稳定编码,稳定编码,bool 方法场景,bool&,
        std::vector<基础联合节点快照>&) const noexcept;
    std::optional<新方法治理场景发布准备> 准备方法治理场景(
        稳定编码 父场景节点, const 新方法虚拟存在引用&) noexcept;
    void 撤销未发布方法治理场景(const 新方法治理场景发布准备&) noexcept;
    // 同时读回本场景C到启用F的精确归属字段关系，供未采用回收核验。
    std::optional<新方法治理场景信息> 读取方法治理场景(稳定编码 方法节点) const noexcept;
    新场景操作状态 添加治理方法引用(稳定编码 场景节点,
        const 新方法虚拟存在引用&, const 新方法治理对象读取接口&) noexcept;
    std::optional<新治理场景参与者> 读取治理参与者(稳定编码 场景节点,
        稳定编码 参与节点, const 新方法治理对象读取接口&) const noexcept;
    新场景操作状态 添加治理状态(稳定编码 场景节点, 稳定编码 状态节点,
        const 新方法治理对象读取接口&, const 概念_特征类&) noexcept;
    新场景操作状态 添加治理动态(稳定编码 场景节点, 稳定编码 动态节点,
        const 新方法治理对象读取接口&, const 概念_特征类&) noexcept;
    void 回收未消费方法治理场景(const 新方法虚拟存在引用&,
        const 新方法治理对象读取接口&) noexcept;
    // METHOD-LEARN-STATE：只读核验单个方法治理状态的来源特征、值域与类型根；不一致返回状态，读取失败工程终止。
    新场景操作状态 核验方法治理状态(const 新方法虚拟存在读回&, const 新状态信息&,
        const 概念_特征类&) const;
    std::vector<稳定编码> 查询治理参与节点(稳定编码 场景节点) const noexcept;
    新场景操作状态 原子迁移治理状态动态(稳定编码 原场景节点, 稳定编码 目标场景节点,
        const std::vector<稳定编码>& 状态节点组, const std::vector<稳定编码>& 动态节点组,
        const 新内部治理对象读取接口&) noexcept;
    新场景操作状态 添加治理任务引用(稳定编码 场景节点,
        const 新任务虚拟存在引用&, const 新内部治理对象读取接口&) noexcept;
    新场景操作状态 添加治理执行主体引用(稳定编码 场景节点,
        稳定编码 执行主体节点, 稳定编码 现实场景节点,
        const 新_场景类& 现实场景) noexcept;
    std::optional<新治理场景参与者> 读取治理参与者(稳定编码 场景节点,
        稳定编码 参与节点, const 新内部治理对象读取接口&) const noexcept;
    新场景操作状态 添加治理状态(稳定编码 场景节点, 稳定编码 状态节点,
        const 新内部治理对象读取接口&) noexcept;
    新场景操作状态 添加治理动态(稳定编码 场景节点, 稳定编码 动态节点,
        const 新内部治理对象读取接口&) noexcept;
    // 只识别实例组织类别，不读取或屏蔽共享概念。
    bool 属于内部治理组织(稳定编码 节点) const noexcept;

    // 普通存在只能通过场景类建立并立即写入一个最小场景的成员字段。
    新场景成员建立结果 建立成员存在(
        稳定编码 场景节点,
        const 新存在建立请求& 请求,
        const 新状态强时间& 初始状态时间) noexcept;
    // 使用概念值域建立场景成员；允许空特征组，全部特征都没有当前值，
    // 因而不要求强时间也不生成状态。任一特征失败时撤销整个成员。
    新场景成员建立结果 建立区间成员存在(
        稳定编码 场景节点,
        const 新场景区间成员建立请求& 请求) noexcept;
    新场景操作状态 迁移成员存在(
        稳定编码 存在节点,
        稳定编码 目标场景节点) noexcept;
    新场景操作状态 删除成员存在(
        稳定编码 场景节点,
        稳定编码 存在节点) noexcept;

    std::optional<稳定编码> 查询所属场景(
        稳定编码 存在节点) const noexcept;
    std::optional<稳定编码> 查询父场景(
        稳定编码 场景节点) const noexcept;
    std::vector<稳定编码> 查询直接子场景(
        稳定编码 场景节点) const noexcept;
    std::vector<稳定编码> 查询直接成员存在(
        稳定编码 场景节点) const noexcept;
    // 当前服务根及其全部子场景的普通成员；非成功不交付部分候选。
    新场景范围成员读取结果 读取本树范围成员完整() const noexcept;
    新指定场景范围读取结果 读取指定场景范围完整(稳定编码 起始场景) const noexcept;
    新指定场景范围保护结果 读取指定场景范围保护(稳定编码 起始场景) const noexcept;
    新场景范围成员读取状态 判断场景正式引用组保护(
        稳定编码 场景, 新场景引用组种类, 稳定编码 引用, bool& 匹配,
        std::vector<基础联合节点快照>& 保护) const noexcept;
    // 返回当前场景及全部下级场景直接成员的并集，不包含场景节点本身。
    std::vector<稳定编码> 查询场景范围存在(
        稳定编码 场景节点) const noexcept;
    // 场景节点按场景树判断；普通存在按其唯一直接所属场景判断。
    bool 存在属于场景范围(
        稳定编码 场景节点,
        稳定编码 存在节点) const noexcept;

    // 边界存在组只保存引用，不改变存在原有的场景归属。
    新场景操作状态 添加边界存在(
        稳定编码 场景节点,
        稳定编码 边界存在节点) noexcept;
    新场景操作状态 移除边界存在(
        稳定编码 场景节点,
        稳定编码 边界存在节点) noexcept;
    std::vector<稳定编码> 查询边界存在(
        稳定编码 场景节点) const noexcept;

    // 状态列表只保存状态节点引用。状态内容仍由状态类唯一维护。
    新场景操作状态 添加状态(
        稳定编码 场景节点,
        稳定编码 状态节点) noexcept;
    新场景操作状态 添加状态(稳定编码, 稳定编码, 新事实追加保护增量&) noexcept;
    新场景操作状态 移除状态(
        稳定编码 场景节点,
        稳定编码 状态节点) noexcept;
    std::vector<稳定编码> 查询状态列表(
        稳定编码 场景节点) const noexcept;

    // 动态列表是实例动态的场景组织位置。动态内容仍由动态类唯一维护；
    // 一个实例动态只能挂入一个发生场景。结果动态的全部状态必须已在
    // 该场景；动作动态没有状态端点，改为校验执行主体和目标属于场景范围。
    新场景操作状态 添加动态(
        稳定编码 场景节点,
        稳定编码 动态节点) noexcept;
    新场景操作状态 添加动态(稳定编码, 稳定编码, 新事实追加保护增量&) noexcept;
    新场景操作状态 移除动态(
        稳定编码 场景节点,
        稳定编码 动态节点) noexcept;
    // 只读已发表的发生场景，用于动作重入；执行主体当前位置可能已经变化。
    std::optional<稳定编码> 查询动态所属场景(稳定编码 动态节点) const;
    std::vector<稳定编码> 查询动态列表(
        稳定编码 场景节点) const noexcept;

    // 二维：点连接为线段，线段必须形成一个或多个精确闭合环。
    场景二维边界计算结果 计算二维场景边界(
        const 场景二维边界几何读取接口& 几何读取,
        稳定编码 场景节点,
        const 二维毫米坐标& 场景内部参考点) const noexcept;

    // 三维：候选面顶点依序连线；闭合空间中的每条无向边必须恰好由
    // 两个边界面共享。两个函数都不写入边界结果或补造缺失几何。
    场景三维边界计算结果 计算三维场景边界(
        const 场景三维边界几何读取接口& 几何读取,
        稳定编码 场景节点,
        const 三维毫米坐标& 场景内部参考点) const noexcept;

    // 场景本身具有存在身份；特征操作复用存在类，并持续更新同一个
    // 专属存在概念节点。相对坐标矩阵不进入这里。
    新场景特征添加结果 添加场景特征(
        稳定编码 场景节点,
        稳定编码 特征概念节点,
        const 新特征准确值& 初始值,
        const 新状态强时间& 强时间) noexcept;
    // 只用概念和区间值建立场景自身特征；当前值为空且不生成状态。
    新场景特征添加结果 添加场景特征区间值(
        稳定编码 场景节点,
        稳定编码 特征概念节点,
        const 特征概念值域& 区间值) noexcept;
    新场景特征值更新结果 更新场景特征值(
        稳定编码 场景节点,
        稳定编码 特征节点,
        const 新特征准确值& 新值,
        const 新状态强时间& 强时间) noexcept;
    新场景特征添加结果 添加场景内存在特征(
        稳定编码 场景节点,
        稳定编码 存在节点,
        稳定编码 特征概念节点,
        const 新特征准确值& 初始值,
        const 新状态强时间& 强时间) noexcept;
    // 只用概念和区间值建立场景直接成员的特征；当前值为空且不生成状态。
    新场景特征添加结果 添加场景内存在特征区间值(
        稳定编码 场景节点,
        稳定编码 存在节点,
        稳定编码 特征概念节点,
        const 特征概念值域& 区间值) noexcept;
    新场景特征值更新结果 更新场景内存在特征值(
        稳定编码 场景节点,
        稳定编码 存在节点,
        稳定编码 特征节点,
        const 新特征准确值& 新值,
        const 新状态强时间& 强时间) noexcept;
    std::vector<稳定编码> 查询场景全部特征(
        稳定编码 场景节点) const noexcept;

    // 返回当前场景直接成员的完整替换结果；结果容器随成员数量扩展。
    // 缺少定位坐标的成员不计算，并进入“需要获取定位坐标”集合。
    场景相对坐标刷新结果 刷新场景存在相对坐标(
        const 场景定位坐标读取接口& 定位读取,
        const 自我场景姿态& 自我姿态,
        std::uint64_t 当前时刻) const noexcept;
    场景相对坐标刷新结果 刷新单个存在相对坐标(
        const 场景定位坐标读取接口& 定位读取,
        const 自我场景姿态& 自我姿态,
        稳定编码 存在节点,
        std::uint64_t 当前时刻) const noexcept;

private:
    friend class 新_世界树类;
    friend class 新_外设世界树类;
    friend class 新_状态类;
    std::optional<新本窗目标描述副本> 读取本窗目标描述副本(稳定编码, 稳定编码) const;
    std::optional<新本窗目标对应> 读取本窗目标对应(稳定编码 场景, 稳定编码 语言存在) const;
    std::optional<新本窗目标对应> 采用本窗目标对应(
        const 新本窗目标描述副本&, const 新本窗目标对应&, 基础只读预期,
        std::vector<基础联合节点快照>);
    std::optional<新本窗目标描述副本> 采用本窗目标描述(
        稳定编码, const 新本窗目标描述来源&, 基础只读预期, std::vector<基础联合节点快照>);
    bool 场景属于临时交互范围(稳定编码 场景) const;
    // 仅投影冻结范围内的整体定位。构造前提、工作存在与首次调用仍由各自所有者核对。
    struct 整体来源定位 final {
        稳定编码 整体,工作,消息,前提,首次调用;
    };
    抽象整体状态 读取计量范围来源(稳定编码 场景,稳定编码 范围,稳定编码 工作,
        std::vector<整体来源定位>&,std::vector<基础联合节点快照>&) const;
    static bool 核对直属整体范围(稳定编码 场景, const std::vector<稳定编码>& 已选,
        const std::vector<基础联合节点快照>& 保护);
    struct 整体依据 final {
        稳定编码 场景, 工作, 结果类型, 消息, 前提, 类别, 存在根;
        std::int64_t 假设, 量化, 归类, 总数;
        稳定编码 已冻结引用{};
    };
    抽象整体读回 读取抽象整体(const 整体依据&, std::optional<稳定编码> 续用, std::int64_t 需分辨,
        std::vector<基础联合节点快照>&) const;
    抽象整体读回 发表抽象整体(const 整体依据&, 稳定编码 调用, const 新状态强时间&,
        std::optional<稳定编码> 续用, std::int64_t 需分辨,
        std::vector<基础联合节点快照> 保护) const;
    新指定场景范围读取结果 读取指定场景范围实现(
        稳定编码, std::vector<基础联合节点快照>*) const noexcept;
    friend class 新_词类;
    friend class 新_自然语言世界树类;
    // 普通对象按原词段定位，具有内部范围的整体按同组采用根定位。只准备，不发表。
    新存在操作状态 准备接收角色节点(基础节点组追加请求&, 稳定编码 父场景,
        const std::variant<新接收局部对象声明, 基础组内节点引用>& 来源) const;
    新接收语言解释场景结果 读取接收语言解释场景(
        const 新来源子场景结果&) const;
    新接收局部对象组结果 读取接收局部对象组(const 新来源子场景结果&, bool 带保护 = false) const;
    新接收局部对象组结果 读取接收局部对象组按场景保护(稳定编码 根,稳定编码 场景,稳定编码& 来源消息) const;
    新接收局部对象结果 建立或取得接收局部对象(
        const 新来源子场景结果&, const 新接收局部对象声明&);
    std::optional<新局部组成信息> 读取接收局部组成(稳定编码 子, const 新_特征类&) const;
    新来源子场景状态 读取接收局部组成保护(稳定编码 根, 稳定编码 整体, 稳定编码 部分,
        const 新_特征类&, std::optional<新局部组成信息>&, std::vector<基础联合节点快照>&) const;
    新特征建立结果 采用接收局部具名特征(const 新来源子场景结果&,
        稳定编码, 稳定编码, const 新局部具名特征来源&, 基础只读预期, 新_特征类&);
    std::optional<新局部具名特征信息> 读取接收局部具名特征(稳定编码, const 新_特征类&) const;
    新来源子场景状态 读取接收局部具名特征保护(稳定编码 根, 稳定编码 对象, const 新_特征类&,
        稳定编码& 场景, std::optional<新局部具名特征信息>&, std::vector<基础联合节点快照>&) const;
    bool 合并接收指代实例挂接(const 新接收语言解释场景绑定&,
        基础节点组追加请求&, 基础组内节点引用) const;
public:
    // 只读既有本窗目标对应，证据不授予写入资格。
    新场景范围成员读取状态 读取本窗目标对应保护(稳定编码 场景, 稳定编码 语言存在,
        std::optional<新本窗目标描述副本>&, std::optional<新本窗目标对应>&,
        std::vector<基础联合节点快照>&) const;
    // 每轮写入前取得；F准备期间只消费本轮宿主材料，不再次读取场景。
    新场景状态参与绑定 取得场景状态参与绑定(稳定编码 场景);
    基础节点组追加状态 封存指代关系状态组挂接(
        const 新场景状态参与绑定&, 新指代关系初建准备&) const;
    void 合并服务权限状态挂接(const 新场景状态参与绑定&, 基础节点组追加请求&,
        基础组内节点引用, bool 同服务场景) const;
    新场景状态封存结果 封存场景状态挂接(
        const 新场景状态参与绑定&, 新特征状态参与材料) const;
private:
    新词条场景记录读取结果 读取词条场景记录(
        const 新场景状态参与绑定&) const;
    // 治理方法特征：方法治理场景中实际来源特征（启用或配对数特征）；缺省为启用特征。
    新场景操作状态 添加已核验状态(稳定编码, 稳定编码, bool 治理,
        std::optional<新任务虚拟存在特征引用> 治理特征 = std::nullopt,
        std::optional<新方法虚拟存在引用> 治理方法 = std::nullopt,
        新事实追加保护增量* 增量 = nullptr,
        std::optional<稳定编码> 治理方法特征 = std::nullopt) noexcept;
    新场景操作状态 添加已核验动态(稳定编码, 稳定编码, bool 治理,
        std::optional<新任务虚拟存在特征引用> 治理特征 = std::nullopt,
        std::optional<新方法虚拟存在引用> 治理方法 = std::nullopt,
        新事实追加保护增量* 增量 = nullptr,
        std::optional<稳定编码> 治理方法特征 = std::nullopt) noexcept;
    // 根身份由上层世界对象持有；场景类只在该根链内组织场景事实。
    稳定编码& 场景树根节点_;
    新场景树用途 用途_;
    新_存在类& 存在服务_;
    新_状态类& 状态服务_;
    新_动态类& 动态服务_;
};

} // namespace 海中鱼巣
