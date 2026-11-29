#pragma once

#include "核心/基础数据集.持久存储.h"
#include "领域/新_自然语言世界树类.h"
#include "领域/新_方法公共类型.h"
#include "业务/新_世界树类.h"
#include "业务/治理二次特征.应用服务.h"
#include "业务/初始化.概念名称.h"
#include "业务/初始化.结构化子概念.h"
#include "业务/初始化.语言知识.h"
#include "业务/初始化.指代种子.h"
#include "业务/初始化.关系概念.h"
#include "业务/关系陈述.语言服务.h"
#include "业务/表达.基础语言.h"
#include "线程/新_自我线程类.h"
#include "线程/新_任务管理线程类.h"
#include "界面/宿主.网页对话.h"

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <thread>

namespace 海中鱼巣 {

inline constexpr std::uint64_t 普通应用默认邮箱容量 = 256;
inline constexpr std::uint64_t 普通应用默认资源重试间隔毫秒 = 100;
inline constexpr std::uint64_t 普通应用默认线程进入等待毫秒 = 5000;
// 默认停止窗口覆盖正常在途筹办/采集的收束；仍以真实停止见证决定成功。
inline constexpr std::uint64_t 普通应用默认线程停止回收等待毫秒 = 120000;

struct 普通应用配置 final {
    bool 持久空仓形成自我 = false;
    std::uint64_t 自我线程邮箱容量 = 普通应用默认邮箱容量;
    std::uint64_t 任务管理线程邮箱容量 = 普通应用默认邮箱容量;
    std::uint64_t 资源重试间隔毫秒 = 普通应用默认资源重试间隔毫秒;
    std::uint64_t 线程进入等待毫秒 = 普通应用默认线程进入等待毫秒;
    std::uint64_t 线程停止回收等待毫秒 =
        普通应用默认线程停止回收等待毫秒;
    // 双根权重来自具名运行配置；普通应用默认让两根等权。
    std::int64_t 安全根初始权重 = 1;
    std::int64_t 服务根初始权重 = 1;
    std::string 第一权限人登录名 = "zch2005";
    std::string 第一权限人姓名 = "周春海";
    // 仅可信本机启动者设置；空字符串保留匿名文本会话。
    std::string 本次网页会话服务对象登录名;

    friend bool operator==(const 普通应用配置&, const 普通应用配置&) = default;
};

enum class 普通应用装配状态 : std::uint8_t {
    已装配 = 1,
    入口拒绝,
    世界树初始化失败,
    第一权限人初始化失败,
    自我治理基础初始化失败,
    自我初始化失败,
    本能函数登记失败,
    交互窗口初始化失败,
    本能函数端口装配失败,
    线程绑定失败,
    消息配置失败,
    资源失败,
    内部不一致,
    人类概念初始化失败,
    自然语言世界初始化失败,
    确认概念初始化失败,
    治理二次特征初始化失败,
    服务要求初始化失败,
    服务对象绑定失败,
    连接本能装配失败
};

struct 普通应用装配结果 final {
    普通应用装配状态 状态 = 普通应用装配状态::入口拒绝;
    std::optional<新世界初始化结果> 世界树;
    std::optional<新世界初始化结果> 外设世界树;
    std::optional<新方法建立结果> 旧服务对象退役;
    std::optional<新自然语言世界初始化结果> 自然语言世界树;
    std::optional<初始化概念名称结果> 初始概念名称;
    std::optional<初始化结构化子概念结果> 结构化子概念;
    std::optional<初始化语言知识结果> 语言知识;
    std::optional<初始化指代种子结果> 指代种子;
    std::optional<初始化关系概念结果> 世界关系概念;
    std::optional<稳定编码> 自然语言世界树根节点;
    std::optional<稳定编码> 内部治理世界树根节点;
    std::optional<稳定编码> 第一权限人存在节点;
    std::optional<稳定编码> 第一权限人专属存在概念节点;
    std::optional<稳定编码> 人类存在概念节点;
    std::optional<稳定编码> 登录名特征概念节点;
    std::optional<稳定编码> 姓名特征概念节点;
    std::optional<稳定编码> 权限角色特征概念节点;
    std::optional<新自我治理基础结果> 自我治理基础;
    std::optional<新自我线程初始化结果> 自我;
    std::optional<新自我线程操作结果> 任务管理绑定;
    std::optional<新自我线程操作结果> 消息配置;
    std::optional<稳定编码> 交互窗口节点;
    std::optional<稳定编码> 交互窗口消息数量特征节点;
    std::optional<稳定编码> 交互窗口最新消息特征节点;
    std::optional<稳定编码> 是否收到消息二次特征类型根;
    std::optional<稳定编码> 未收到消息结果概念;
    std::optional<稳定编码> 已收到消息结果概念;
    std::optional<稳定编码> 语言语义差异二次特征类型根;
    std::optional<稳定编码> 无法确认结果概念;
    std::optional<稳定编码> 无法确认词条;
    std::optional<稳定编码> 无法确认名称关系;
    std::optional<稳定编码> 确认结果概念;
    std::optional<稳定编码> 确认词条;
    std::optional<稳定编码> 确认名称关系;
    std::optional<治理时间概念集合> 治理时间概念;
    std::optional<稳定编码> 服务任务特征概念节点;
    std::optional<稳定编码> 服务任务特征节点;

    bool 成功() const noexcept;
};

enum class 普通应用治理操作状态 : std::uint8_t {
    已完成 = 1,
    无变化,
    上下文不存在,
    任务管理启动失败,
    自我线程启动失败,
    自我线程停止失败,
    任务管理停止失败,
    内部不一致
};

struct 普通应用治理操作结果 final {
    普通应用治理操作状态 状态 = 普通应用治理操作状态::上下文不存在;
    std::optional<新任务管理操作结果> 任务管理;
    std::optional<新自我线程操作结果> 自我线程;

    bool 成功() const noexcept;
};

struct 普通应用网页自我归类表达请求 final {
    std::string 公开会话标识;
    稳定编码 归类概念节点{};
    std::optional<稳定编码> 选用归类名称关系;
    std::size_t 最大知识条目数 = 0;
    std::size_t 最大名称条目数 = 0;
    std::size_t 最大输出标量数 = 0;
};
enum class 普通应用网页自我归类表达状态 : std::uint8_t {
    已生成 = 1, 上下文不存在, 会话失效, 来源不可用,
    输入拒绝, 表达未完成, 工程未完成, 内部不一致
};
struct 普通应用网页自我归类表达结果 final {
    普通应用网页自我归类表达状态 状态 =
        普通应用网页自我归类表达状态::输入拒绝;
    std::optional<基础表达状态> 表达状态;
    std::optional<基础表达结果> 表达;
    std::optional<基础表达角色来源快照> 已核验来源;
};

普通应用网页自我归类表达结果 生成普通应用网页自我归类表达(
    const 普通应用网页自我归类表达请求&) noexcept;

// 建立新版世界树、自我所在场景、唯一自我、需求双根、方法根和线程绑定；
// 本函数不创建OS线程。
struct 普通应用恢复基础事实结果 final {
    新特征值运行恢复状态 值 = 新特征值运行恢复状态::未绑定;
    特征概念规则状态 概念 = 特征概念规则状态::读取接口未装配;
    新状态持久读取状态 状态 = 新状态持久读取状态::未绑定;
    基础持久状态 存在概念 = 基础持久状态::入口拒绝;
    基础持久状态 存在与特征 = 基础持久状态::入口拒绝;
    基础持久状态 语言词条 = 基础持久状态::入口拒绝;
    基础持久状态 名称与人类 = 基础持久状态::入口拒绝;
    基础持久状态 服务对象特征 = 基础持久状态::入口拒绝;
    std::optional<新持久服务对象特征信息> 服务对象信息;
    基础持久状态 外设读取 = 基础持久状态::入口拒绝;
    基础持久状态 场景 = 基础持久状态::入口拒绝;
    基础持久状态 世界树 = 基础持久状态::入口拒绝;
    新场景操作状态 自我登记 = 新场景操作状态::入口拒绝;
    基础持久状态 自然语言世界 = 基础持久状态::入口拒绝;
    基础持久状态 内部治理世界 = 基础持久状态::入口拒绝;
};
普通应用恢复基础事实结果 恢复普通应用基础事实(const 普通应用配置&,
    const 基础持久视图&, const 新特征值信息& 空集合, 稳定编码 自我, 稳定编码 自我场景,
    稳定编码 现实根, 稳定编码 服务权限类型根,
    稳定编码 原外设根, 稳定编码 词典批次类型根,
    稳定编码 自然语言根, 稳定编码 内部治理根) noexcept;
bool 普通应用上下文已成功装配() noexcept;

普通应用装配结果 构造普通应用上下文(
    const 普通应用配置& 配置) noexcept;
普通应用装配结果 构造普通应用上下文() noexcept;

// 只解释调用方提交的时间合同投影，不执行任务或生成时间事实。
治理时序解释结果 计算普通应用时序语义(
    const 需求时序可达性裁决请求& 请求) noexcept;

// 先启动manager（其内部启动worker），再启动self；self启动后立即执行首次
// 双根复核、需求树全局扫描和缺失任务关联交接。
普通应用治理操作结果 启动普通应用治理线程() noexcept;

// 先停止并join self，再停止并join manager及其内部worker。
普通应用治理操作结果 停止并回收普通应用治理线程() noexcept;

// 普通程序运行作用域的最终收尾；宿主及其回调已结束，且无并发构造/启动。
// 先停止并join治理，再销毁上下文；必须在进程全局服务静态析构之前调用。
// 不替代可复用的“停止治理线程”入口；无上下文时无操作。
void 回收普通应用上下文() noexcept;

// 取得独立外设模块闭包；实际回调不借用普通上下文，不依赖业务装配结果。
std::optional<网页原文分界引文> 读取普通应用原文分界引文(
    const 网页对话框目标&, std::uint64_t 输出编码) noexcept;
网页外设运行回调组 取得普通应用网页外设运行回调() noexcept;
std::optional<网页外设运行回调组> 取得普通应用持久开窗确认回调() noexcept;

// 普通控制面板专用；回调只读取共享不可变缓存，不触碰业务owner。
网页控制面板回调组 取得普通应用控制面板回调() noexcept;


网页服务输入状态 开始普通应用网页会话(std::string_view 公开会话标识) noexcept;
void 结束普通应用网页会话(std::string_view 公开会话标识) noexcept;
void 通知普通应用接收事实已记录(std::string_view,std::string_view,std::uint64_t) noexcept;
// 外设类新建外设交互场景后在模块锁外调用；只唤醒self补建现实交互场景，不传载荷。
void 通知普通应用外设交互场景已建立(稳定编码 场景) noexcept;
网页服务目标选项结果 查询普通应用服务目标选项(std::string_view 公开会话标识) noexcept;
// 来源主体由活跃会话绑定；目标存在必须显式提交并核验现实范围。
网页服务要求结果 预览普通应用服务要求(std::string_view 公开会话标识,
    const 网页服务目标提交& 目标) noexcept;
网页服务要求结果 读取普通应用服务要求预览(std::string_view 公开会话标识,
    std::uint64_t 理解编码) noexcept;
网页服务要求结果 确认普通应用服务要求(std::string_view 公开会话标识,
    std::uint64_t 理解编码) noexcept;
网页部分服务要求结果 提交普通应用部分服务要求(std::string_view 公开会话标识,
    const 网页部分服务要求提交&) noexcept;
// 纯读不投递消息；确认内容和后续材料投递结果分别返回。
网页部分服务要求结果 读取普通应用部分服务要求(std::string_view 公开会话标识,
    std::uint64_t 要求编码) noexcept;

// 生产可达：装配后的关系陈述统一入口（世界树正式端点 + 目标语言）。
关系陈述结果 生成普通应用关系陈述(const 关系陈述请求&) noexcept;

// 装配后功能自检；返回是否全部强制项通过（未验证项不计入强制失败）。
bool 运行普通应用关系概念出站验证() noexcept;
bool 准备同窗需求水温隔离验证() noexcept;
std::jthread 启动同窗需求主体隔离验证() noexcept;

} // namespace 海中鱼巣
