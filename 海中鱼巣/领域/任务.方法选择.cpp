#include "新_本能函数管理类.h"
#include "任务.方法选择.h"

#include <algorithm>
#include <array>
#include <random>
#include <stdexcept>

namespace 海中鱼巣 {

std::optional<std::uint64_t> 新任务执行信息::方法完成耗时纳秒() const noexcept {
    if (状态 == 新任务执行状态::执行中 || !结束时间
        || 开始时间.语义 != 新状态时间语义::实例绝对UTC || 开始时间.纳秒 < 0
        || 结束时间->语义 != 开始时间.语义
        || 结束时间->纳秒 < 开始时间.纳秒) return std::nullopt;
    // 仅使用同一执行的正式起止时间，不计后续表达任务与等待答复。
    return static_cast<std::uint64_t>(结束时间->纳秒) - static_cast<std::uint64_t>(开始时间.纳秒);
}

namespace 任务方法选择 {

bool 本次未取得目标(const 新任务执行信息& 执行, const 新任务影响评估信息& 评估) noexcept {
    using V = 新任务影响验证状态;
    using S = 新需求当前满足状态;
    if (执行.状态 != 新任务执行状态::已评估 || !执行.普通动作节点
        || 执行.结果获取方案.方向询问需求节点 || 执行.方向询问结果节点
        || 执行.结果获取方案.被动达成需求节点
        || 执行.影响评估节点 != 评估.节点 || 评估.执行实例节点 != 执行.节点
        || 评估.任务节点 != 执行.任务节点 || 评估.方法节点 != 执行.方法节点
        || 评估.需求节点 != 执行.执行服务需求) return false;
    switch (评估.目标需求结果.状态) {
    case S::需增加: case S::需减少: case S::未满足但无有向差值:
    case S::当前值不存在: case S::目标特征尚未形成: break;
    default: return false;
    }
    // 等待、证据冲突或仅仅还差一点，均不能证明本方法未取得所求结果。
    if (评估.多渠道验证 != V::不适用 && 评估.多渠道验证 != V::已验证通过) return false;
    if (评估.禁止结果验证 != V::不适用 && 评估.禁止结果验证 != V::已验证通过) return false;
    if (评估.副作用验证 != V::已验证通过 || 评估.归因验证 == V::冲突
        || 评估.方向验证 == V::冲突 || 评估.幅度验证 == V::冲突 || 评估.值域验证 == V::冲突)
        return false;
    if (auto 无材料=新_本能函数管理类::本次来源无材料(执行)) return *无材料;
    if (评估.归因验证 == V::未验证 || 评估.归因验证 == V::不适用) return false;
    if (!评估.预计但未发生项组.empty() && 评估.符合预测状态组.empty()) return true;
    return 评估.归因验证 == V::已验证通过 && (评估.方向验证 == V::已验证不通过
        || 评估.幅度验证 == V::已验证不通过 || 评估.值域验证 == V::已验证不通过);
}

std::optional<稳定编码> 按目标选择(const 新任务信息& 任务,稳定编码 D,
    const std::vector<可用项>& 候选,int 上级方向,const std::optional<新方法信息>& S,
    新方法选择条件& 条件,std::optional<稳定编码>& 命中) {
    for(const auto& x:候选) {
        if(上级方向 && x.效果方向==-上级方向)continue;
        条件.候选配对.push_back(x.配对);
        if(上级方向 && x.效果方向==上级方向)条件.同向配对.push_back(x.配对);
    }
    std::ranges::sort(条件.候选配对,std::less<>{});
    std::ranges::sort(条件.同向配对,std::less<>{});
    const auto& 范围=条件.同向配对.empty()?条件.候选配对:条件.同向配对;
    if(范围.empty())return {};
    std::vector<稳定编码> available;
    for(const auto& x:候选)if(std::ranges::binary_search(范围,x.配对,std::less<>{}))available.push_back(x.方法);
    std::optional<稳定编码> 推荐;
    if(S && S->启用状态==新方法启用状态::启用) {
        for(const auto& p:S->条件结果组) {
            const auto& e=p.选择经验.value();
            if(!同一选择情形(e.条件,条件)||std::ranges::find(available,e.选定方法)==available.end())continue;
            if(命中)throw std::logic_error("ambiguous selection experience");
            推荐=e.选定方法;
            命中=p.配对节点;
        }
    }
    if(推荐)return 推荐;
    return 抽取(任务,D,std::move(available));
}

稳定编码 抽取(const 新任务信息& 任务, 稳定编码 需求, std::vector<稳定编码> 方法) {
    if (方法.empty()) throw std::logic_error("empty set of eligible methods");
    std::sort(方法.begin(), 方法.end());
    方法.erase(std::unique(方法.begin(), 方法.end()), 方法.end());
    if (方法.size() == 1) return 方法.front();

    // 工作者和自我会分别重读。以进程随机种子和正式决定范围复现同一次抽选，
    // 不以候选遍历顺序加权，也不维护另一个已选方法表。
    static const auto 种子 = [] {
        std::random_device 源;
        return std::array{源(), 源(), 源(), 源()};
    }();
    std::vector<std::uint32_t> 输入(种子.begin(), 种子.end());
    const auto 纳入 = [&](稳定编码 n) {
        输入.push_back(static_cast<std::uint32_t>(n.值));
        输入.push_back(static_cast<std::uint32_t>(n.值 >> 32));
    };
    纳入(任务.节点);
    纳入(需求);
    纳入(任务.当前候选方法材料节点.value_or(稳定编码{}));
    纳入(任务.方法执行组织节点.value_or(稳定编码{}));
    纳入(任务.最近执行实例节点.value_or(稳定编码{}));
    for (auto m : 方法) 纳入(m);
    std::seed_seq 序列(输入.begin(), 输入.end());
    std::mt19937_64 引擎(序列);
    return 方法[std::uniform_int_distribution<std::size_t>(0, 方法.size() - 1)(引擎)];
}

} // namespace 任务方法选择
} // namespace 海中鱼巣
