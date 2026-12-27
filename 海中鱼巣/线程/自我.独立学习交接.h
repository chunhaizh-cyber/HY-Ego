#pragma once

#include "新_自我线程类.h"
#include "../领域/任务.学习查找.h"
#include "../领域/概念_存在类.h"
#include "../领域/学习.需求治理.h"
#include "../领域/学习.正式需求.h"
#include <functional>

namespace 海中鱼巣 {

class 新_语言类;
class 新_因果类;
class 离线词典数据源;
自主知识巡查口 装配自主知识巡查(新_语言类&,const 新_因果类&,稳定编码,
    std::vector<稳定编码>,std::shared_ptr<const 离线词典数据源>,const std::atomic<std::uint64_t>&);

// 上下文只借用当前装配的正式所有者。双根的读取与准入决定分属两个线程。
struct 新学习交接上下文 final {
    新_学习类& 学习;
    新学习读据服务 服务;
    新_任务类& 任务;
    新学习队列结果 队列;
    新需求目标定义 目标;
    std::function<新自我本能需求复核结果()> 读双根;
    std::function<新自我消息处理状态(稳定编码, 稳定编码, 稳定编码,
        const 新自我本能需求复核结果&)> 准入;
    std::uint64_t (*取号)() noexcept;
    const 概念_存在类* 存在概念 = nullptr;
    std::optional<新需求目标定义> 材料目标;
    bool 材料任务=false;
    std::optional<新需求目标定义> 方向目标;
    std::optional<新需求目标定义> 方法目标;
    std::function<void(新学习记录标识, 新自我消息处理状态)> 交还来源;
    std::optional<新需求目标定义> 词义目标;
    std::optional<新需求目标定义> 句式目标;
};

enum class 新学习取材阶段 : std::uint8_t {
    来源, 出生, 核需求, 等管理, 核关联, 核入账, 核退还, 已结束, 核查找缺口, 准备材料子项, 核材料子项, 核材料任务
};

struct 新学习取材请求 final {
    static constexpr auto 种类 = 新自我工作种类::独立学习交接取材;
    std::uint64_t 工作编号 = 0;
    const 新学习交接上下文* 上下文 = nullptr;
    新学习记录标识 记录;
    std::uint64_t 来源序号 = 1, 步骤 = 0, 修订 = 0, 交接号 = 0;
    新学习取材阶段 阶段 = 新学习取材阶段::来源;
    稳定编码 D, T, Vt;
    std::optional<新学习查找定位> 查找;
    std::shared_ptr<const 新学习材料核收> 材料核收;
    friend bool operator==(const 新学习取材请求&, const 新学习取材请求&) = default;
};

struct 新学习取材结果 final {
    新学习取材请求 原请求;
    新学习治理状态 状态 = 新学习治理状态::未就绪;
    新学习读取结果 原记录{};
    新自我本能需求复核结果 双根;
    std::shared_ptr<新学习提交凭据> 凭据;
    新正式学习结果 正式{};
    新任务建立结果 关联{};
    bool 反查一致 = false;
    bool 需复查原认领 = false; // 出生读据变化，同一来源尚无已满足材料。
    std::shared_ptr<const 新学习查找回执> 查找;
    正式结构概念保护结果 词条范围;
};
std::shared_ptr<const 新学习取材结果> 读取独立学习交接(const 新学习取材请求&);

struct 新学习来源交接 final {
    新学习取材请求 请求;
    新任务承接消息 管理请求;
    std::shared_future<新任务承接处理结果> 回执;
    bool 管理成功 = false, 明确未办 = false, 待核 = false;
    std::optional<新学习激活定位> 待投;
    bool 待投时收到提醒 = false;
    std::shared_future<std::shared_ptr<const 新学习取材结果>> 子项取材;
};
void 核收学习承接回执(新学习来源交接&);

// 只随原邮箱项存在。旧交接、消息号、取材工作号各自核同。
struct 新独立学习交接 final {
    新独立学习交接(const 新学习交接上下文&, 新学习记录标识);
    std::optional<新自我消息处理状态> 推进(新_自我工作线程类&, 新_任务管理线程类&, std::stop_token);
    bool 退出核收(新_自我工作线程类&);
    std::atomic<bool> 再提醒{false};
    bool 等新依据 = false;
    std::shared_ptr<新独立学习交接> 退出下一项;
private:
    const 新学习交接上下文& 域;
    新学习记录标识 标识;
    std::vector<新学习来源交接> 来源;
    std::size_t 当前 = 0;
    std::shared_future<std::shared_ptr<const 新学习取材结果>> 取材;
    新自我消息处理状态 结论 = 新自我消息处理状态::已复核;
    void 消费(新学习来源交接&, const 新学习取材结果&, 新_任务管理线程类*, bool);

};
} // namespace 海中鱼巣
