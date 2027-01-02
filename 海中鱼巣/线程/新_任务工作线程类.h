#pragma once

#include <cstdint>
#include "../核心/新_基础数据集.服务.h"
#include <chrono>
#include <functional>
#include <future>
#include <memory>
#include <optional>

#include "../领域/新_任务类.h"
#include "../领域/任务.学习查找.h"
#include "../领域/服务值结算.本能合同.h"
#include "../领域/字段询问.数据.h"
#include <stop_token>
#include "../领域/新_本能函数集.h"

namespace 海中鱼巣 {

inline constexpr std::uint64_t 新任务工作并发上限 = 10;

struct 新任务工作运行配置 final {
    std::uint64_t 邮箱容量 = 0;
    friend bool operator==(const 新任务工作运行配置&,
        const 新任务工作运行配置&) = default;
};

enum class 新任务工作生命周期 : std::uint8_t {
    未启动, 启动中, 等待工作, 处理工作, 停止中, 已停止, 启动失败, 内部错误
};

enum class 新任务工作操作状态 : std::uint8_t {
    已完成 = 1, 无变化, 入口拒绝, 已在运行, 尚未启动,
    等待超时, 不能等待自身, 所有者冲突, 资源失败, 内部错误
};

struct 新任务工作操作结果 final {
    新任务工作操作状态 状态 = 新任务工作操作状态::入口拒绝;
    新任务工作生命周期 生命周期 = 新任务工作生命周期::未启动;
};

enum class 新任务工作种类 : std::uint8_t {
    查找方法 = 1,
    检查条件 = 2,
    执行本能动作 = 3,
    获取本能结果 = 4,
    读取任务调度材料 = 5,
    检测本能结果 = 6,
    执行最终服务消费 = 7,
    执行任务贡献治理 = 8,
    筹办前置语言输入 = 9,
    续接本能执行 = 10,
    筹办来话模式段 = 11,
    办理服务反馈 = 12, 因果只读计算 = 13
};

struct 新任务结果检测请求 final {
    稳定编码 任务节点;
    稳定编码 执行实例节点;
    friend bool operator==(const 新任务结果检测请求&,
        const 新任务结果检测请求&) = default;
};

enum class 新任务结果检测状态 : std::uint8_t {
    等待结果材料 = 1,
    已完成影响评估,
    定位已变化,
    正式记录不存在
};

struct 新任务结果检测结果 final {
    新任务结果检测请求 原请求;
    新任务结果检测状态 状态;
    新任务治理执行读回结果 正式读回;
    std::optional<新任务治理结果材料核验结果> 材料核验;
    std::optional<新任务治理结果获取结果> 结果获取;
};

struct 新服务反馈授权 final {
    稳定编码 任务, 服务需求, 原需求, 材料;
    std::uint64_t 原工作号{};
    稳定编码 缺失方法头{};
    friend bool operator==(const 新服务反馈授权&,const 新服务反馈授权&)=default;
};
struct 新服务反馈执行 final {
    稳定编码 表达需求, 表达任务, 执行实例, 方法, 窗口;
    friend bool operator==(const 新服务反馈执行&,const 新服务反馈执行&)=default;
};
struct 新服务反馈工作 final {
    // 仅外部服务告知携带额外的原服务裁决。普通表达必须持已经批准并建立的执行实例。
    std::optional<新服务反馈授权> 授权;
    std::optional<新服务反馈执行> 执行;
    friend bool operator==(const 新服务反馈工作&,const 新服务反馈工作&)=default;
};
enum class 新服务反馈状态 { 已发表, 已提交, 暂缺, 已失效, 已停止, 依据齐备 };
struct 新服务反馈回执 final {
    新服务反馈状态 状态;
    稳定编码 表达需求{};
    std::optional<新正式表达提交回执> 提交;
};
using 新服务反馈端口=std::function<新服务反馈回执(const 新服务反馈工作&,std::stop_token)>;

enum class 新因果计算用途 { 等待复核, 反馈取材, 空项核收, 来源核收, 裁决复核 };
struct 新因果计算请求 final {
    新因果计算用途 用途;
    std::uint64_t 原工作号{}, 取材代次{};
    std::vector<新因果任务等待边> 边;
    新任务筹办排除集 排除;
    std::optional<新任务因果等待依据> 等待;
    // 仅定时复核可持有同一等待上次核收的实际读据，不是采用依据或执行许可。
    std::shared_ptr<const 新任务因果子需求提议> 定时前读{};
};
struct 新因果计算回执 final {
    std::optional<新任务因果复核结果> 复核;
    std::optional<新任务因果子需求提议> 提议;
    // 仅供管理线程按既有复核节奏安排无事件的下一次轮询。
    std::chrono::steady_clock::duration 复核用时{};
};

struct 新任务工作请求 final {
    std::uint64_t 工作编号 = 0;
    新任务工作种类 种类 = 新任务工作种类::查找方法;
    稳定编码 任务节点;
    // 两个W3工作分别只携带自己的强类型材料；W3-B不得携带动作请求。
    std::optional<新任务治理本能执行请求> 本能执行请求;
    std::optional<新任务治理结果获取请求> 本能结果获取请求;
    std::optional<新任务结果检测请求> 本能结果检测请求;
    std::optional<新服务值最终来源定位> 最终来源;
    std::optional<新任务贡献反馈定位> 贡献来源;
    std::optional<新任务前置语言输入请求> 前置语言输入;
    // R111：筹办工作（查找方法、检查条件）携带的排除集，由任务管理线程按挂起依据填写；默认空。
    新任务筹办排除集 筹办排除{};
    std::optional<新任务本能续接定位> 本能续接;
    std::optional<新任务来话模式请求> 来话模式段{};
    std::optional<新服务反馈工作> 服务反馈{};
    std::optional<新学习激活定位> 学习复核;
    std::optional<新学习查找定位> 学习查找;
    std::shared_ptr<const 新方向组织票> 方向组织票;
    std::shared_ptr<const 新因果计算请求> 因果计算;
    friend bool operator==(const 新任务工作请求&,
        const 新任务工作请求&) = default;
};

enum class 新任务工作处理状态 : std::uint8_t {
    已发布有候选 = 1,
    已发布完整无候选,
    已完成条件筹办,
    任务状态已变化,
    服务未就绪,
    查找未完成,
    候选发布未完成,
    本能动作已返回,
    本能结果获取已返回,
    需核查,
    停止取消,
    内部错误,
    调度材料已返回,
    组织能力暂不支持,
    本能结果检测已返回,
    最终服务消费已返回,
    任务贡献治理已返回,
    执行组织定义前提已变化, 复合目标需自我确认, 内容结果定位未支持, 未执行目标已满足, 前置语言输入已返回,
    // 领域入口返回运行期结构依赖未就绪（装配缺陷）：独立工程状态，由任务管理线程消费边界判定。
    结构依赖未就绪,
    本能推进已返回,
    来话模式段已返回, 服务反馈已返回, 因果计算已返回
};

struct 新任务工作处理结果 final {
    新任务工作请求 原请求;
    新任务工作处理状态 状态 = 新任务工作处理状态::内部错误;
    std::optional<新任务治理方法召回结果> 方法召回;
    std::optional<新任务治理条件筹办结果> 条件筹办;
    std::optional<新任务条件子需求提议> 条件子需求提议;
    std::optional<新任务治理本能执行结果> 本能执行;
    std::optional<新任务治理结果获取结果> 本能结果获取;
    std::optional<新任务调度材料读取结果> 调度材料;
    std::optional<新任务执行组织结果> 执行组织交付;
    std::optional<新任务结果检测结果> 本能结果检测;
    std::optional<新服务值最终消费结果> 最终消费;
    std::optional<新本能函数本次条件结果对> 贡献治理;
    std::optional<新任务复合目标分解提议> 复合目标提议;
    std::optional<新任务执行前目标收束结果> 执行前目标收束;
    std::optional<新任务前置语言输入结果> 前置语言输入;
    std::optional<新任务本能推进结果> 本能推进;
    std::optional<新任务来话模式结果> 来话模式段{};
    std::optional<新服务反馈回执> 告知回执{};
    std::shared_ptr<const 新学习激活回执> 学习复核;
    bool 学习回执资源失败 = false;
    std::shared_ptr<const 新学习查找回执> 学习查找;
    std::optional<新任务方法选择结果> 方向选择;
    std::optional<新任务结果获取方案> 方向询问方案;
    std::optional<新任务治理执行方向核验结果> 方向许可依据;
    std::shared_ptr<const 正式表达需求> 方向询问定义; // 仅筹办值，未登记、未发出。
    std::shared_ptr<const 新_任务类::条件核收依据> 本次条件依据;
    std::shared_ptr<const 新因果计算回执> 因果回执;
    // 只供耗时诊断，不参与请求身份和业务判断。
    static std::int64_t 单调微秒() noexcept {
        return std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
    }
    std::int64_t 开工时{},取材时{},组织时{},筹办时{},方向时{},交回时{};
};

enum class 新任务工作接收状态 : std::uint8_t {
    已接收 = 1, 精确重复, 身份冲突, 任务已占用, 邮箱已满,
    尚未启动, 已停止接收, 入口拒绝, 资源失败, 内部错误
};

struct 新任务工作接收结果 final {
    新任务工作接收状态 状态 = 新任务工作接收状态::入口拒绝;
    std::shared_future<新任务工作处理结果> 处理结果;
};

struct 新任务工作快照 final {
    新任务工作生命周期 生命周期 = 新任务工作生命周期::未启动;
    std::uint64_t 活动工作数 = 0;
    bool 停止已请求 = false;
    bool 线程已完成 = false;
    std::uint64_t 物理线程数 = 0;
    std::uint64_t 执行中工作数 = 0;
    std::uint64_t 待处理工作数 = 0;
    std::uint64_t 待确认工作数 = 0;
};

// 单owner固定10线程池，承载W0调度读取、查找方法、条件核验及W3工作。
// 注入的任务服务必须比本对象存活更久；
// 完成通知只用于唤醒manager读取共享结果，不携带业务事实。
struct 重构_结构回执;
struct 重构_承接输入;
struct 重构_任务现态;
struct 重构_调度读取;
struct 重构_调度工作域;
struct 重构_表达条件结果;
struct 重构_方法登记环境;
struct 重构_表达配对;
struct 重构_窗口出站环境;
struct 重构_窗口消息结果;
struct 重构_取得工作结果;
struct 重构_前驱环境;
struct 重构_引述成文;
struct 重构_询问筹办据;
class 新_任务工作线程类 final {
    static 重构_结构回执 运行查词(const 重构_承接输入&,struct 重构_执行事实&,
        struct 重构_查词调用&,std::int64_t,struct 重构_查阅回执&) noexcept;
    static 重构_结构回执 运行询问(struct 重构_询问调用&);
    static 重构_结构回执 交付询问筹办(const 重构_承接输入&,重构_调度工作域&,const 重构_调度读取&,
        const 重构_方法登记环境&,const 重构_引述成文&,重构_询问筹办据&) noexcept;
    static 重构_取得工作结果 读取取得候选(const 重构_前驱环境&,const 重构_方法登记环境&,
        重构_调度工作域&,const 重构_调度读取&,const 重构_任务现态&) noexcept;
    static 重构_表达条件结果 核表达直接条件(const 重构_方法登记环境&,const struct 重构_候选方法材料&,
        const 重构_窗口出站环境&,const struct 重构_内窗参与&,基础数据::变化组&) noexcept;
    static 重构_窗口消息结果 独读表达设备结果(const 重构_窗口出站环境&,
        基础数据::稳定码 表达需求,基础数据::稳定码 输出) noexcept;
    static 重构_结构回执 核调度现态(const 重构_承接输入&,const 重构_任务现态&,重构_任务现态&) noexcept;
    static 重构_结构回执 读取调度工作(const 重构_承接输入&,重构_调度工作域&,const 重构_调度读取&,重构_任务现态&) noexcept;
public:
    explicit 新_任务工作线程类(
        新_任务类& 任务服务,
        std::function<void()> 完成通知 = {}) noexcept;
    ~新_任务工作线程类() noexcept;
    新_任务工作线程类(const 新_任务工作线程类&) = delete;
    新_任务工作线程类& operator=(const 新_任务工作线程类&) = delete;
    新_任务工作线程类(新_任务工作线程类&&) = delete;
    新_任务工作线程类& operator=(新_任务工作线程类&&) = delete;

    新任务工作操作结果 启动(
        const 新任务工作运行配置& 配置, std::uint64_t 等待毫秒) noexcept;
    bool 装配服务反馈(新服务反馈端口);
    新任务工作操作状态 绑定最终服务消费端口(
        新服务值结算确认接口& 端口) noexcept;
    新任务工作接收结果 提交工作(const 新任务工作请求& 请求) noexcept;
    // 结束即释放激活槽；manager独立读回并确认后才释放邮箱及同T占用。
    新任务工作操作状态 确认结果已接收(
        std::uint64_t 工作编号, 稳定编码 任务节点) noexcept;
    新任务工作操作结果 请求停止() noexcept;
    新任务工作操作结果 等待停止(std::uint64_t 等待毫秒) noexcept;
    新任务工作快照 读取快照() const noexcept;

private:
    friend class 新_任务管理线程类;
    bool 提交阅读(std::function<void()>);
    // 调度归属仅随本次入池工作传递，领域请求、执行身份与回执均不保存优先级。
    新任务工作接收结果 提交分层工作(const 新任务工作请求& 请求, bool 学习工作) noexcept;
    struct 实现;
    std::unique_ptr<实现> 实现_;
};

} // namespace 海中鱼巣
