#pragma once
#include "新_任务类.h"
#include "任务.学习来源.h"
#include "字段询问.数据.h"
#include <atomic>
#include <array>

namespace 海中鱼巣 {

enum class 新学习查找用途 : std::uint8_t { 准派, 等待复核, 实际查找, 检查条件 };
class 新学习材料检查票 final {
    friend class 新_任务管理线程类;
    friend class 新_任务类;
    mutable std::atomic_flag 已用{};
    新学习材料检查票(std::uint64_t n, std::shared_ptr<const 新学习查找回执> r)
        : 工作号(n), 查找(std::move(r)) {}
public:
    const std::uint64_t 工作号;
    const std::shared_ptr<const 新学习查找回执> 查找;
};
// 只有管理在正式查找已消费后签发。票随检查请求存活，不能作本能执行许可。
class 新方向组织票 final {
    friend class 新_任务管理线程类;
    friend class 新_任务类;
    mutable std::atomic_flag 已用{};
    新方向组织票(std::uint64_t n,std::shared_ptr<const 新学习查找回执> r)
        : 工作号(n),查找(std::move(r)) {}
public:
    const std::uint64_t 工作号;
    const std::shared_ptr<const 新学习查找回执> 查找;
};
struct 新方向比较读回;
class 新字段询问登记端口;
struct 新名称方向答据;
struct 新学习问答定位 final {
    稳定编码 执行{},表达{};
    std::uint64_t 交付工作号{};
    friend bool operator==(const 新学习问答定位&,const 新学习问答定位&)=default;
};
struct 新学习查找定位 final {
    新学习激活定位 来源;
    新学习查找用途 用途 = 新学习查找用途::准派;
    std::optional<稳定编码> 当前材料;
    std::uint64_t 原查找号 = 0;
    std::shared_ptr<const 新学习材料检查票> 检查票;
    std::shared_ptr<const 新学习查找回执> 等待依据;
    // 只传回子任务及实际执行的定位，父任务重新读正式查阅回执。
    std::optional<std::pair<稳定编码,稳定编码>> 查无子任务与执行;
    // 不改变原查找回执的来源身份。新增承接只用于同 T 复查方向依据。
    std::optional<新学习激活定位> 方向复核;
    std::optional<新学习问答定位> 问答;
    const 新学习激活定位& 本次来源() const noexcept { return 方向复核 ? *方向复核 : 来源; }
    // 零动作归还仅保留组织归属。发表可换材料，当前节点按发表后的资格读据核同。
    bool 是子项重新查找(const 新学习激活读据& 据) const noexcept {
        return 当前材料 && 据.当前材料 && 据.需求.子项 && 据.父需求
            && 来源.子项==据.需求.子项 && 来源.T==据.任务
            && 来源.D==据.需求.需求 && 来源.Vt==据.虚拟存在
            && (用途==新学习查找用途::准派 || 用途==新学习查找用途::实际查找)
            && 据.当前状态==新任务状态::待查找方法 && !检查票 && !等待依据 && !原查找号
            && !方向复核 && !问答 && !查无子任务与执行;
    }
    friend bool operator==(const 新学习查找定位&, const 新学习查找定位&) = default;
};
enum class 新学习查找判断 : std::uint8_t {
    不适用, 未活动, 已满足, 可查, 仍等知识, 知识已变化, 已发表, 条件已核, 等待本问回答, 已核本问回答
};
// 缺口只供后续判断是否需要取材。语言行观察不能代替词典所有者的来源核证。
enum class 新学习条件判断 : std::uint8_t {
    分支未确定, 参数特征未形成, 参数当前值未取得, 未见归类依据, 词条不符,
    归类未明确, 明确行待核, 材料查阅条件已核, 本次来源查无, 待取方向比较, 待方向原窗, 方向比较已核, 同窗已有方向陈述, 同窗方向陈述冲突
};
enum class 新学习配对判断 : std::uint8_t { 无配对, 结果不合, 适用性待核 };
struct 新方向询问准备 final {
    std::array<新方法有序参数引用,3> 参数;
    稳定编码 分支;
    std::vector<稳定编码> 来源配对;
    std::optional<稳定编码> 组织来源;
};
struct 新学习条件读据 final {
    新学习条件判断 判断=新学习条件判断::分支未确定;
    新学习配对判断 配对判断=新学习配对判断::无配对;
    稳定编码 词条{},名称特征{},方法{},分支{},材料类型{};
    std::optional<稳定编码> 材料特征,当前引用;
    std::vector<稳定编码> 配对,观察行;
    std::shared_ptr<const 新词典材料信息> 词典材料;
    std::optional<新词典学习发现> 查阅发现;
    新方法初始必要条件定义 必要条件;
    std::vector<基础联合节点快照> 保护;
    std::shared_ptr<const 新方向比较读回> 比较;
    std::optional<新方向询问准备> 询问准备;
    稳定编码 第三方指代{},第三方别名{},语言{};
    // 仅供本次条件核验。陈述含义不等于原名称关系已经写回。
    std::vector<std::shared_ptr<const 新方向比较读回>> 方向陈述;
    bool 可提交定向学习() const noexcept {
        return 查阅发现 && 查阅发现->处置==新词典学习处置::可提交学习;
    }
    bool 唯一查阅配对() const noexcept {
        if (!查阅发现 || 配对.size()!=1 || 查阅发现->适用配对节点组!=配对) return false;
        return 查阅发现->处置==新词典学习处置::已有覆盖知识
            || 查阅发现->处置==新词典学习处置::已有空结果配对;
    }
};
class 新学习查找回执 final {
    friend class 新_任务类;
    std::weak_ptr<const 新字段询问登记端口> 方向读取_;
    稳定编码 原消费记录_{};
    新学习查找回执() = default;
    新学习查找回执(const 新学习查找回执&) = delete;
public:
    std::uint64_t 工作号 = 0;
    新学习查找定位 定位;
    新学习激活读取状态 状态 = 新学习激活读取状态::依赖未就绪;
    新学习查找判断 判断 = 新学习查找判断::不适用;
    std::shared_ptr<const 新学习激活回执> 依据;
    std::optional<新任务候选方法材料> 当前;
    std::vector<新方法信息> 闭包;
    新任务治理方法召回结果 召回;
    std::optional<新学习条件读据> 条件;
    bool 原候选已核() const noexcept {
        return 有效(原消费记录_) && 工作号 && 定位.用途==新学习查找用途::准派
            && 状态==新学习激活读取状态::已读取 && 判断==新学习查找判断::已发表
            && 当前 && 当前->节点==定位.当前材料 && !当前->候选方法节点组.empty()
            && 召回.候选材料节点==定位.当前材料 && !召回.发布已尝试;
    }
    const 新方法信息* 条件方法() const noexcept;
    bool 核同子项查找定义(const 新学习查找回执& 前) const;
    std::shared_ptr<const 新名称方向答据> 本问答据;
    bool 核同方向取材() const noexcept;
    bool 可学方向询问() const noexcept;
    bool 同一询问来源(const 新学习查找回执&) const;
    bool 可建方向询问组织() const noexcept;
    bool 核同方向组织(const 新任务方法执行组织&) const noexcept;
    bool 核同方向筹办(const 新任务方法执行组织&,const 新任务治理条件筹办结果&,
        const 新任务方法选择结果&) const noexcept;
    std::optional<正式表达需求> 拟定方向询问(const 新任务方法执行组织&,
        const 新任务治理条件筹办结果&,const 新任务方法选择结果&,
        std::optional<新任务结果获取方案>&) const;
    std::optional<正式表达需求> 方向询问定义() const noexcept;
    bool 核同方向询问(const 正式表达需求&,const 新任务本能采用材料&) const noexcept;
    新方向比较读回 复查方向比较() const;
    bool 核同方向等待(const 新学习查找定位&) const noexcept;
};
// 只有管理线程核收工作后才向自我公开。来源是本次不可变回执，不接受调用者拼装字段。
class 新学习材料核收 final {
    friend class 新_任务管理线程类;
    explicit 新学习材料核收(std::shared_ptr<const 新学习查找回执> r) : 原工作(std::move(r)) {}
public:
    const std::shared_ptr<const 新学习查找回执> 原工作;
    static bool 可提议(const 新学习查找回执&) noexcept;
};

struct 新学习查找采用结果 final {
    新学习激活读取状态 状态 = 新学习激活读取状态::输入不合法;
    bool 重排 = false;
    std::optional<新任务治理候选消费结果> 消费;
    std::optional<新学习迁移结果> 迁移;
};

} // namespace 海中鱼巣
