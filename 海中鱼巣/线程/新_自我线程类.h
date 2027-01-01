#pragma once
#include <array>

#include <cstddef>
#include <cstdint>
#include <functional>
#include <future>
#include <memory>
#include <optional>
#include <stop_token>
#include <string_view>

#include "../业务/新_世界树类.h"
#include "../核心/新_基础数据集.服务.h"
namespace 海中鱼巣 { class 新_外设世界树类; class 服务对象本能运行服务; struct 新窗口服务观察; }
#include "新_自我工作线程类.h"
#include "../领域/学习.未决记录.h"
#include "新_学习线程类.h"
#include "新_任务管理线程类.h"
#include "../领域/服务值结算.本能合同.h"

namespace 海中鱼巣 {
class 新_学习类;
struct 新学习交接上下文;
using 自主知识巡查口=std::function<void(新学习交接上下文&,std::stop_token)>;
class 接收需求认知服务;
class 字段询问本能运行服务;
class 词典语言学习服务;
enum class 场景后答现实目标状态 : std::uint8_t;

// 只缓存进程内已经正式建立并读回的世界事实身份；稳定编码本身就是
// self 身份，不再建立运行代次、逻辑线程身份或第二份 self 事实。
extern 稳定编码 新版自我所在场景节点;
extern 稳定编码 新版自我节点;

struct 新自我本能根目标定义 final {
    // 用特征类型根定位自我内部唯一实例特征；实例特征可以采用该根下
    // 更具体的特征概念。
    稳定编码 特征类型根概念节点;
    稳定编码 目标值域概念节点;
    稳定编码 目标比较关系概念节点;
    std::int64_t 初始权重 = 0;
    friend bool operator==(
        const 新自我本能根目标定义&,
        const 新自我本能根目标定义&) = default;
};

struct 新自我本能双根定义 final {
    新自我本能根目标定义 安全根;
    新自我本能根目标定义 服务根;
    friend bool operator==(
        const 新自我本能双根定义&,
        const 新自我本能双根定义&) = default;
};

enum class 新自我本能双根初始化状态 : std::uint8_t {
    已建立 = 1,
    已复用 = 2,
    入口拒绝 = 3,
    世界树未初始化 = 4,
    自我不存在 = 5,
    特征类型根不合法 = 6,
    安全特征不存在 = 7,
    服务特征不存在 = 8,
    安全特征不唯一 = 9,
    服务特征不唯一 = 10,
    双根定义冲突 = 11,
    需求双根建立失败 = 12,
    结构不一致 = 13,
    资源失败 = 14,
    根目标不是I64最大值 = 15,
    根当前值不合法 = 16
};

struct 新自我本能双根初始化结果 final {
    新自我本能双根初始化状态 状态 =
        新自我本能双根初始化状态::入口拒绝;
    std::optional<稳定编码> 安全实际特征节点;
    std::optional<稳定编码> 服务实际特征节点;
    std::optional<新需求双根初始化结果> 需求双根结果;

    bool 成功() const noexcept;
};

enum class 新自我治理基础状态 : std::uint8_t {
    已建立 = 1,
    已复用 = 2,
    世界树未初始化 = 3,
    特征类型建立失败 = 4,
    目标值域建立失败 = 5,
    比较关系建立失败 = 6,
    结构不一致 = 7,
    资源失败 = 8
};

// 冷启动 self 所需的两类根特征、I64_MAX 目标和值域命中比较关系。
// 这些节点都属于同一个全局基础数据集；本结果只交付稳定身份，不保存
// 第二份值域或比较定义。
struct 新自我治理基础结果 final {
    新自我治理基础状态 状态 =
        新自我治理基础状态::世界树未初始化;
    std::optional<稳定编码> 安全值特征类型根;
    std::optional<稳定编码> 服务值特征类型根;
    std::optional<稳定编码> 安全值目标概念;
    std::optional<稳定编码> 服务值目标概念;
    std::optional<稳定编码> 安全值比较类型根;
    std::optional<稳定编码> 服务值比较类型根;
    std::optional<稳定编码> 安全值目标比较关系;
    std::optional<稳定编码> 服务值目标比较关系;

    bool 成功() const noexcept;
};

enum class 新自我需求复核状态 : std::uint8_t {
    已复核 = 1,
    世界树未初始化,
    来源状态不存在,
    自我或根关系不一致,
    需求材料未就绪,
    需求比较失败,
    资源失败
};

struct 新自我本能需求复核结果 final {
    新自我需求复核状态 状态 = 新自我需求复核状态::自我或根关系不一致;
    稳定编码 自我存在;
    稳定编码 安全需求;
    稳定编码 服务需求;
    std::optional<稳定编码> 来源状态;
    std::optional<新需求当前满足结果> 安全结果;
    std::optional<新需求当前满足结果> 服务结果;
};

struct 新自我线程初始化请求 final {
    // 指定时直接使用既有场景；未指定时在“新场景父节点”或世界根下
    // 建立一个新的自我所在场景。两个字段不能同时有值。
    std::optional<稳定编码> 既有自我所在场景;
    std::optional<稳定编码> 新场景父节点;
    新存在建立请求 自我建立请求;
    新状态强时间 初始状态时间;
    新自我本能双根定义 本能双根;
    // “服务对象”是自我的存在引用特征；其目标值域为“人类”概念。
    // 冷启动不预置服务对象（2026-11-10用户裁决），由获取服务对象本能写入。
    稳定编码 人类存在概念节点;

    bool 完整() const noexcept;
    friend bool operator==(
        const 新自我线程初始化请求&,
        const 新自我线程初始化请求&) noexcept;
};

enum class 新自我线程生命周期 : std::uint8_t {
    未初始化 = 0,
    已初始化 = 1,
    启动中 = 2,
    等待治理消息 = 3,
    正在停止 = 4,
    已停止 = 5,
    启动失败 = 6,
    内部错误 = 7,
    正在处理消息 = 8
};

enum class 新自我需求扫描阶段 : std::uint8_t {
    未启动 = 0,
    等待扫描结果,
    处理扫描结果,
    等待任务承接,
    空闲,
    失败,
    已停止
};

enum class 新自我线程操作状态 : std::uint8_t {
    已完成 = 1,
    无变化 = 2,
    入口拒绝 = 3,
    初始化请求不完整 = 4,
    世界树初始化失败 = 5,
    自我所在场景失败 = 6,
    自我建立失败 = 7,
    唯一自我冲突 = 8,
    尚未初始化 = 9,
    尚未启动 = 10,
    已在运行 = 11,
    等待超时 = 12,
    不能等待自身 = 13,
    结构不一致 = 14,
    资源失败 = 15,
    内部错误 = 16,
    本能双根初始化失败 = 17,
    需求树初始化失败 = 18,
    方法根初始化失败 = 19,
    消息配置不合法 = 20,
    服务一级需求初始化失败 = 21,
    服务对象需求初始化失败 = 22
};

struct 新自我消息运行配置 final {
    // 由宿主具名配置提供；没有配置时只保留生命周期和首次需求复核。
    std::uint64_t 邮箱容量 = 0;
    std::uint64_t 资源重试间隔毫秒 = 0;
    friend bool operator==(const 新自我消息运行配置&,
        const 新自我消息运行配置&) = default;
};

enum class 新自我消息类型 : std::uint8_t {
    事实变化 = 1,
    需求承接 = 2,
    任务筹办反馈 = 3,
    任务结果反馈 = 4,
    学习后需求复核 = 5,  // METHOD-LEARN-STATE 已退役：学习复核删除，保留编号不重排。
    等待任务复核 = 6,
    完整服务需求材料 = 8,
    任务完成贡献复核 = 9,
    行动请求承接 = 10,
    前置语言输入材料 = 11,
    同源需求内容就绪 = 12,
    学习需求待处理 = 14
};

struct 新自我治理消息 final {
    // 发送方为世界事实更新的上层调用者。编号仅关联进程内交接，
    // 来源状态节点取真实更新结果；这里没有 self 代次或第二业务身份。
    std::uint64_t 消息编号 = 0;
    新自我消息类型 类型 = 新自我消息类型::事实变化;
    稳定编码 来源状态节点;
    // 需求承接时来源状态必须为空；M1只接纳安全根。服务根已经分解为
    // “完成服务需求”，由manager长期结算任务处理；服务根唯一T只接受
    // 前置输入只读材料治理，不进入普通承接。
    稳定编码 需求节点;
    // manager反馈只携带定位；self必须重新读取manager当前筹办结果。
    std::optional<新任务筹办反馈定位> 筹办反馈;
    std::optional<新任务结果反馈定位> 结果反馈;
    std::optional<新任务等待复核定位> 等待复核;
    std::optional<新完整服务需求材料包> 完整服务需求材料;
    std::optional<新任务贡献反馈定位> 完成贡献复核;
    std::optional<新行动请求承接来源> 行动请求来源{};
    std::optional<新前置语言输入定位> 前置语言输入{};
    std::optional<新学习记录标识> 学习记录;
    friend bool operator==(const 新自我治理消息&,
        const 新自我治理消息&) = default;
};

enum class 新自我消息处理状态 : std::uint8_t {
    // 等待材料是本次尝试的终结反馈，不表示原消息仍在邮箱内等待。
    // 当前尚未接通依赖就绪通知；材料补齐后由发送方提交真实变化通知。
    已复核 = 1, 入口拒绝, 等待材料, 比较失败, 内部不一致,
    停止取消, 内部错误, 任务已承接, 既有终结任务, 任务管理未就绪,
    任务承接需核查, 已交接未收回, 任务筹办已裁决,
    任务筹办定位已变化, 任务筹办需核查
    , 任务结果已裁决, 任务结果定位已变化, 任务结果需核查, 工程停止,
    学习复核已裁决, 学习复核定位已变化, 学习复核需核查, // METHOD-LEARN-STATE 已退役，保留位置不重排。
    等待复核已裁决, 等待复核定位已变化, 等待复核需核查,
    任务完成贡献待归集,
    // R111：自我判定需求不合法，不发送承接消息、任务管理线程不为它建立任务；本消息终结，不重试。
    需求不合法未承接
};

// 只保留交接信封和终结状态。不得用历史替代领域读回或恢复任务。
struct 新自我历史消息 final {
    新自我治理消息 原消息;
    bool 外设接收 = false;
    新自我消息处理状态 状态 = 新自我消息处理状态::内部错误;
};

struct 新自我消息处理结果 final {
    新自我治理消息 原消息;
    新自我消息处理状态 状态 = 新自我消息处理状态::内部错误;
    std::optional<新自我本能需求复核结果> 需求复核;
    std::optional<新任务承接接收状态> 管理接收状态;
    std::optional<新任务承接处理结果> 任务承接;
    std::optional<新任务治理承接结果> 任务独立读回;
    std::optional<新任务筹办处理结果> 筹办独立读回;
    std::optional<新自我筹办裁决> 筹办裁决;
    std::optional<新任务治理执行方向核验结果> 执行方向核验;
    std::optional<新自我筹办裁决接收状态> 筹办裁决接收状态;
    std::optional<新任务结果状态接收状态> 结果状态接收状态;
    std::optional<新任务治理执行读回结果> 执行独立读回;
    // 正式读取的对方需求，仅认知；不表示已承接或已建立自我任务。
    std::optional<新本能已发布需求结果> 已认知需求;
    std::optional<新需求当前满足结果> 任务需求当前复核;
    std::optional<新自我任务后继决议> 任务后继决议;
    std::optional<新自我任务后继接收状态> 任务后继接收状态;
    std::optional<新任务完成结算结果> 任务完成结算;
    std::optional<新任务完成结算确认状态> 任务完成结算确认状态;
    // self停止并不取消manager已接纳的请求；本句柄仍可取得最终结果。
    std::shared_future<新任务承接处理结果> 未收回任务结果;
    std::optional<新任务工作请求> 未收回最终消费工作;
    std::shared_future<新任务工作处理结果> 未收回最终消费结果;
    std::optional<新任务工作请求> 未收回贡献治理工作;
    std::shared_future<新任务工作处理结果> 未收回贡献治理结果;
    std::optional<新自我等待复核决议> 等待复核决议;
    std::optional<新自我等待复核接收状态> 等待复核接收状态;
    std::optional<新外部服务需求采用结果> 外部服务需求采用;
    std::optional<新任务贡献治理返回材料> 未确认直接贡献治理;
    std::optional<新服务值最终消费结果> 未确认直接最终消费;
    // 工程停止仅移交本消息已发生的因果发布进度，不表示manager已采用。
    std::optional<新自我筹办裁决::因果采用回执> 停止时因果采用进度;
    std::optional<新行动请求采用结果> 行动请求采用{};
    std::optional<新任务前置语言输入结果> 前置语言输入{};
};

enum class 新自我消息接收状态 : std::uint8_t {
    已接收 = 1, 精确重复, 身份冲突, 邮箱已满, 尚未配置,
    尚未启动, 已停止接收, 入口拒绝, 资源失败, 内部错误
};

struct 新自我消息接收结果 final {
    新自我消息接收状态 状态 = 新自我消息接收状态::入口拒绝;
    // 接收回执不代表处理完成。已接收/精确重复返回同一共享结果；
    // 完成后由接收者持有，不在 self 累积第二份结果账。
    std::shared_future<新自我消息处理结果> 处理结果;
};

struct 新自我线程初始化结果 final {
    新自我线程操作状态 状态 = 新自我线程操作状态::入口拒绝;
    std::optional<新世界初始化结果> 世界树结果;
    std::optional<新场景建立结果> 场景建立结果;
    std::optional<新场景成员建立结果> 自我建立结果;
    std::optional<新自我本能双根初始化结果> 本能双根结果;
    std::optional<新需求建立结果> 完成服务需求建立结果;
    std::optional<新服务值治理初始化结果> 服务结算治理;
    std::optional<新需求建立结果> 需要服务对象需求建立结果;
    std::optional<稳定编码> 自我所在场景;
    std::optional<稳定编码> 自我存在;
    std::optional<稳定编码> 需求树根;
    std::optional<稳定编码> 安全根需求;
    std::optional<稳定编码> 服务根需求;
    std::optional<稳定编码> 完成服务需求;
    std::optional<稳定编码> 服务对象特征类型根;
    std::optional<稳定编码> 服务对象特征节点;
    std::optional<稳定编码> 服务对象比较类型根;
    std::optional<稳定编码> 服务对象目标比较关系;
    std::optional<稳定编码> 需要服务对象需求;
    std::optional<稳定编码> 方法组织根;

    bool 成功() const noexcept;
};

struct 新自我线程操作结果 final {
    新自我线程操作状态 状态 = 新自我线程操作状态::入口拒绝;
    新自我线程生命周期 生命周期 = 新自我线程生命周期::未初始化;
    bool 成功() const noexcept;
};

struct 新自我场景需求取用观察 final {
    稳定编码 原消息, 场景需求, 内部交互场景, 角色事实, 说话者, 受话自我;
    bool 缺目标值, 缺正式目标类型;
    std::optional<稳定编码> 被认知需求;
    struct 后答材料 final {
        稳定编码 原提问, 发送, 所求项, 答复, 原消息, 关系, 单位;
        std::int64_t 准确整数;
        std::optional<场景后答现实目标状态> 现实目标状态{};
        struct 目标身份 final {
            稳定编码 容器, 持有者, 组成关系, 正式特征类型;
        };
        std::optional<目标身份> 现实目标{};
    };
    std::optional<后答材料> 后答;
};

struct 新自我线程快照 final {
    新自我线程生命周期 生命周期 = 新自我线程生命周期::未初始化;
    std::optional<稳定编码> 自我所在场景;
    std::optional<稳定编码> 自我存在;
    std::optional<稳定编码> 需求树根;
    std::optional<稳定编码> 安全根需求;
    std::optional<稳定编码> 服务根需求;
    std::optional<稳定编码> 完成服务需求;
    std::optional<稳定编码> 服务对象特征节点;
    std::optional<稳定编码> 需要服务对象需求;
    std::optional<稳定编码> 方法组织根;
    // 只表示已到达消息线程入口，不代表首次业务复核完成。
    bool 线程已进入 = false;
    bool 停止已请求 = false;
    bool 线程已完成 = false;
    std::uint64_t 活动消息数 = 0;
    // 仅在首次复核实际返回后有值；有值仍需按结果状态判断。
    std::optional<新自我本能需求复核结果> 首次需求复核;
    新自我需求扫描阶段 需求扫描阶段 = 新自我需求扫描阶段::未启动;
    std::optional<std::uint64_t> 最近需求数量;
    std::optional<std::uint64_t> 最近任务数量;
    std::uint64_t 待承接需求数 = 0;
    std::uint64_t 待学习方法数 = 0;
    std::optional<新学习结束通知> 最近学习结束;
    std::optional<新学习运行异常记录> 最近学习运行异常;
    std::shared_future<新自我需求树扫描结果> 最近已消费检查结果;
    std::optional<新自我场景需求取用观察> 最近场景需求取用;
};

// 当前复核本能需求、异步交接安全根任务，裁决W1/W2筹办与执行前判断，
// 消费W3正式结果并形成任务后继决议；方法知识和任务事实仍由各自owner持有。
struct 重构_结算数据;
struct 重构_双根;
struct 重构_完成服务;
class 新_自我线程类 final {
    friend class 重构_停门装配;
    friend class 新_任务管理线程类;
    friend class 网页外设运行模块;
    static struct 重构_内窗结果 办理新库本窗(const struct 重构_窗口出站环境&,const struct 重构_承接输入&,
        const struct 重构_方法登记环境&,struct 重构_传输凭据*,const struct 重构_交互确认*) noexcept;
    static struct 重构_内窗结果 采用新库确认事件(class 网页外设运行模块&,const struct 网页对话框目标&,
        const struct 重构_承接输入&,const struct 重构_方法登记环境&) noexcept;
    static struct 重构_结构回执 判断原需求(const struct 重构_原句结果&,const struct 重构_完成服务&,
        const struct 重构_结算数据&,const struct 重构_任务现态&,struct 重构_完善候选&) noexcept;
    static struct 重构_结构回执 核原来话(const struct 重构_窗口出站环境&,const struct 重构_承接输入&,
        const struct 重构_方法登记环境&,基础数据::稳定码,基础数据::稳定码,struct 重构_交往内容&) noexcept;
    static struct 重构_取得承接结果 确认取得目标(const struct 重构_前驱环境&,struct 重构_调度工作域&,
        const struct 重构_调度读取&,const struct 重构_取得提议&) noexcept;
    static struct 重构_逆推结果 复核取得提议(const struct 重构_前驱环境&,struct 重构_调度工作域&,
        const struct 重构_调度读取&,const struct 重构_取得提议&) noexcept;
    static 重构_结构结论 复核本问等待(const 重构_完成服务&,const struct 重构_执行事实&,const struct 重构_任务现态&) noexcept;
    static 重构_结构结论 复核交付完成(const 重构_完成服务&,const struct 重构_执行事实&,const struct 重构_任务现态&) noexcept;
    static 重构_结构结论 复核同窗执行(const 重构_完成服务&,const 重构_执行冻结&,const struct 重构_引述成文&,
        const struct 重构_表达条件结果&,const struct 重构_执行事实*) noexcept;
    static 重构_结构结论 裁决内部询问(const 重构_完成服务&,const 重构_执行冻结&) noexcept;
    static bool 核双根当前(const 重构_双根&,const 重构_完成服务&,std::array<std::uint64_t,2>&) noexcept;
    static bool 签交结算数据(const 重构_双根&,const 重构_完成服务&,重构_结算数据&) noexcept;
public:
    bool 绑定模拟学习(模拟学习服务&) noexcept;
    bool 绑定方法问题学习(方法问题学习服务&) noexcept;
    bool 绑定词典语言学习(词典语言学习服务&) noexcept;
    // 注入的世界事实、需求、方法和任务服务必须比本对象存活更久。
    新_自我线程类(
        新_世界树类& 世界树服务,
        新_需求类& 需求服务,
        新_方法类& 方法服务,
        新_任务类& 任务服务) noexcept;
    ~新_自我线程类() noexcept;

    新_自我线程类(const 新_自我线程类&) = delete;
    新_自我线程类& operator=(const 新_自我线程类&) = delete;
    新_自我线程类(新_自我线程类&&) = delete;
    新_自我线程类& operator=(新_自我线程类&&) = delete;

    // 本函数在调用线程中依次完成世界树、自我所在场景、唯一自我存在、
    // 需求双根、服务一级需求“完成服务需求”、其子需求“自我需要服务对象”
    // 和方法根的建立及读回；
    // 不会在内部创建 OS 线程。
    新自我线程初始化结果 初始化(
        const 新自我线程初始化请求& 请求) noexcept;

    // 在self初始化前建立或读回安全/服务根所需的特征和比较概念。
    新自我治理基础结果 建立或取得治理基础() noexcept;

    // 创建 OS 线程并等待其到达运行入口，不等待首次需求复核或扫描完成。
    // 首次准备期间消息仅入队；停止采用独立进程内信号，不伪装成治理消息。
    新自我线程操作结果 启动(std::uint64_t 等待毫秒) noexcept;
    // 启动前配置，启动后不可变。全树扫描结果必须经消息线程交接，
    // 因此启动治理线程前必须完成配置并绑定manager。
    新自我线程操作结果 配置消息处理(
        const 新自我消息运行配置& 配置) noexcept;
    // 启动前绑定，manager必须存活到self回收后；world须同时覆盖两者。
    新自我线程操作结果 绑定任务管理(新_任务管理线程类& 任务管理) noexcept;
    新自我线程操作结果 绑定服务需求开放询问(字段询问本能运行服务&) noexcept;
    新自我线程操作结果 绑定接收需求认知(接收需求认知服务&) noexcept;
    void 通知接收认知变化() noexcept;
    // 启动前绑定；两服务保活至自我归并。明确确认后由本能按窗取材。
    新自我线程操作结果 绑定外设世界树(
        const 新_外设世界树类& 外设世界, const 服务对象本能运行服务& 交互取材, 稳定编码 外设场景标识类型,
        稳定编码 外设存在标识类型) noexcept;
    void 通知外设交互场景变化(稳定编码 场景) noexcept;
    void 通知窗口来源会话结束(std::string_view) noexcept;
    std::vector<新窗口服务观察> 读取窗口服务观察() const;
    void 通知同窗明确交互确认(std::string_view 会话, std::string_view 对话框) noexcept;
    新自我线程操作结果 绑定服务值结算确认端口(
        新服务值结算确认接口& 端口) noexcept;
    新自我消息接收结果 提交消息(
        const 新自我治理消息& 消息) noexcept;
    // DEP-READY-WAKE B（设计4.3②）：外部输入owner形成状态后投递“事实变化”（带来源状态节点）。
    // 自我线程自行编号并在邮箱有容量时转为事实变化消息，转交任务管理线程匹配依赖等待；邮箱暂满时
    // 留在转交队列不丢弃。只提示重读，不携带结论。装配阶段经投递端口绑定。
    新自我消息接收结果 提交事实变化(稳定编码 来源状态节点, bool 外设接收 = false) noexcept;
    // 正式需求所有者发布字段后提示self重读原来源及完整性。
    bool 绑定独立学习交接(新_学习类&, bool 材料子项=false, bool 材料任务=false, 自主知识巡查口 巡查={}) noexcept;
    bool 核收停止前学习交接(新_任务管理线程类&) noexcept;
    void 通知同源需求内容就绪(稳定编码 需求节点) noexcept;
    // 仅提交完整且明确确认的R/U/C定位；处理时独立读回，不同步等待建任务。
    新自我消息接收结果 提交完整服务需求材料(const 新完整服务需求材料包&) noexcept;
    新自我消息接收结果 提交前置语言输入材料(const 新前置语言输入定位&) noexcept;
    新自我消息接收结果 提交行动请求承接(const 新行动请求承接来源&) noexcept;
    新自我线程操作结果 请求停止() noexcept;
    std::stop_token 读取停止令牌() const noexcept;
    新自我线程操作结果 等待停止(std::uint64_t 等待毫秒) noexcept;
    // 本实例按终结顺序从 0 计，越界返回空。读者只取得不可变记录。
    std::shared_ptr<const 新自我历史消息> 读取历史消息(std::size_t 序号) const;
    新自我线程快照 读取快照() const noexcept;
    新学习工作快照 读取学习工作快照() const noexcept;

private:
    struct 实现;
    std::unique_ptr<实现> 实现_;
};

} // namespace 海中鱼巣
