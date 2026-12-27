#include "学习.未决记录.h"
#include "../核心/容错检查.h"

#include <algorithm>
#include <atomic>
#include <limits>
#include <new>
#include <type_traits>

namespace 海中鱼巣 {
namespace {
using 状态 = 新学习治理状态;
constexpr auto 上限 = (std::numeric_limits<std::uint64_t>::max)();

bool 合法提交(const 新学习提交& 请求) {
    const auto& 源 = 请求.来源;
    const auto& 求 = 请求.所求;
    if (!请求.已查全且确实未知 || !有效(请求.自我) || !有效(请求.队列)
        || !有效(求.适用范围) || !有效(源.材料) || !有效(源.阶段) || 源.查验依据.empty()
        || !std::ranges::all_of(源.查验依据, [](稳定编码 n) { return 有效(n); })
        || !std::ranges::all_of(请求.压力依据, [](稳定编码 n) { return 有效(n); }))
        return false;
    if (有效(源.原消息)) {
        if (!有效(源.原窗) || !有效(源.说话者) || 源.受话者 != 请求.自我
            || 源.起始标量 >= 源.结束标量) return false;
    } else if (源.起始标量 || 源.结束标量 || 有效(源.原窗) || 有效(源.说话者) || 有效(源.受话者)) return false;
    if (源.整句 != (求.种类==新学习缺口::句式)) return false;
    if (源.教学 && 求.种类!=新学习缺口::方法) return false;
    if (源.方向.has_value() != (求.种类 == 新学习缺口::名称方向)) return false;
    if (求.种类!=新学习缺口::复合关系 && (!求.给定角色.empty() || !求.待求角色.empty())) return false;
    switch (求.种类) {
    case 新学习缺口::复合关系:
        return 有效(求.对象) && 有效(求.特征类型) && 有效(源.原消息)
            && !求.给定角色.empty() && !求.待求角色.empty() && 求.给定角色!=求.待求角色
            && 源.查验依据.front()==求.对象;
    case 新学习缺口::本次词义:
        return 有效(求.对象) && 有效(求.特征类型) && 有效(源.原消息)
            && 源.阶段==求.对象 && 求.对象!=求.适用范围 && 有效(求.适用范围)
            && 源.查验依据.size()==8 && 源.查验依据[4]==求.适用范围 && 源.查验依据[5]==求.对象;
    case 新学习缺口::首次名称:
        return 有效(求.对象) && 有效(求.特征类型) && (有效(源.原消息) || 是知识巡查来源(源,求));
    case 新学习缺口::名称方向:
        // 同一词条在不同比较语义下分别学习。
        return 有效(求.对象) && 求.对象 != 求.适用范围 && 有效(求.特征类型)
            && 有效(源.原消息) && 有效(源.方向->语言) && 有效(源.方向->词条)
            && 源.方向->词条 == 求.对象
            && 源.方向->比较概念 == 求.适用范围
            && std::ranges::find(源.查验依据, 求.对象) != 源.查验依据.end()
            && std::ranges::find(源.查验依据, 求.适用范围) != 源.查验依据.end();
    case 新学习缺口::词条:
    case 新学习缺口::句型: return 有效(源.原消息);
    case 新学习缺口::句式:
        return 有效(求.对象) && 有效(求.特征类型) && 有效(求.适用范围) && 有效(源.原消息)
            && 源.阶段==求.对象 && 源.起始标量==0 && 源.结束标量>0 && 源.查验依据.size()==4
            && 源.查验依据[1]==源.材料 && 源.查验依据[2]==求.对象 && 源.查验依据[3]==求.适用范围;
    case 新学习缺口::方法:
        if (const auto& x=源.教学; x && 有效(x->入口步骤))
            return 有效(求.对象) && 有效(求.特征类型) && 有效(求.适用范围) && 有效(源.原消息)
                && x->定义消息==源.原消息 && x->定义说明==求.对象 && x->定义含义==源.阶段
                && x->起点==源.起始标量 && x->终点==源.结束标量 && 源.材料==x->入口步骤
                && 源.材料!=求.对象 && 源.查验依据==std::vector<稳定编码>{求.对象,请求.自我,求.适用范围,源.材料};
        if (const auto& x=源.教学)
            return 有效(求.对象) && 有效(求.特征类型) && 有效(源.原消息)
                && x->定义消息!=源.原消息 && x->定义说明!=源.材料 && x->定义含义!=源.阶段
                && 有效(x->定义消息) && 有效(x->定义含义) && 有效(x->定义说明) && x->起点<x->终点
                && 源.查验依据.front()==求.对象 && 求.对象!=源.材料;
        return 有效(求.对象) && 有效(求.特征类型) && 求.对象 == 源.材料 && !有效(源.原消息)
            && 源.查验依据.size() == 3 && 源.查验依据.back() == 源.阶段;
    case 新学习缺口::其他: return 有效(求.对象);
    }
    return false;
}
} // namespace

std::uint64_t 新学习未决记录集::分配编号() noexcept {
    static std::atomic<std::uint64_t> 末号{0};
    auto 值 = 末号.load(std::memory_order_relaxed);
    while (值 != 上限) {
        if (末号.compare_exchange_weak(值, 值 + 1, std::memory_order_relaxed)) return 值 + 1;
    }
    return 0;
}

新学习登记结果 新学习未决记录集::登记或补充(const 新学习提交& 请求) noexcept try {
    if (!合法提交(请求)) return {状态::输入不合法};
    std::lock_guard 锁(记录锁_);
    if (停止_) return {状态::已停止};
    if (!有效(绑定_.队列)) return {状态::未就绪};
    if (请求.自我 != 绑定_.自我 || 请求.队列 != 绑定_.队列) return {状态::输入不合法};
    if (请求.实例号 != 绑定_.实例号) return {状态::前提已变化};

    for (auto& [号, 记录] : 记录组_) {
        if (记录.所求 != 请求.所求) continue;
        if (请求.来源.方向 && (记录.来源组.empty()
            || 记录.来源组.front().来源.方向 != 请求.来源.方向)) return {状态::输入不合法};
        const auto it = std::ranges::find(记录.来源组, 请求.来源, &新学习来源进度::来源);
        // 没有正式对象时不根据相同文本或种类合并不同出现。
        if (it == 记录.来源组.end() && !有效(请求.所求.对象)) continue;
        const bool 新源 = it == 记录.来源组.end();
        const auto 序 = static_cast<std::uint64_t>(it - 记录.来源组.begin()) + 1;
        新学习来源进度 项 = 新源 ? 新学习来源进度{请求.来源} : *it;
        bool 变化 = 新源;
        if (项.进度 == 新学习进度::已归档) {
            if (项.步骤 == 上限) return {状态::编号耗尽};
            ++项.步骤;
            项.进度 = 新学习进度::未决;
            变化 = true;
        }
        for (auto 依据 : 请求.压力依据) {
            if (std::ranges::find(项.压力依据, 依据) != 项.压力依据.end()) continue;
            项.压力依据.push_back(依据);
            变化 = true;
        }
        if (!变化) return {状态::已复用, 记录.标识, 序, 记录.修订};
        if (修订_ == 上限) return {状态::编号耗尽};
        static_assert(std::is_nothrow_move_constructible_v<新学习来源进度>
            && std::is_nothrow_move_assignable_v<新学习来源进度>);
        if (新源) 记录.来源组.reserve(记录.来源组.size() + 1);
        if (项.进度 == 新学习进度::未决) 待推进_.emplace(号, 序);
        if (新源) 记录.来源组.push_back(std::move(项));
        else *it = std::move(项);
        记录.修订 = ++修订_;
        return {状态::已补充, 记录.标识, 序, 记录.修订};
    }
    if (修订_ == 上限) return {状态::编号耗尽};
    const auto 号 = 分配编号();
    if (!号) return {状态::编号耗尽};
    新学习来源进度 项{请求.来源};
    for (auto 依据 : 请求.压力依据)
        if (std::ranges::find(项.压力依据, 依据) == 项.压力依据.end()) 项.压力依据.push_back(依据);
    新学习记录 新项{{绑定_.队列, 号}, 请求.所求, 修订_ + 1, {}};
    新项.来源组.push_back(std::move(项));
    // 两个容器的分配均在发表前完成，锁内仅转移节点。
    decltype(记录组_) 准备;
    准备.emplace(号, std::move(新项));
    待推进_.emplace(号, 1);
    记录组_.insert(准备.extract(准备.begin()));
    return {状态::已建立, {绑定_.队列, 号}, 1, ++修订_};
} catch (const std::bad_alloc&) { return {状态::资源失败}; }
catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"登记或补充", L"学习治理发生未预期工程异常。"); }

新学习读取结果 新学习未决记录集::读取(新学习记录标识 标识) const noexcept try {
    std::lock_guard 锁(记录锁_);
    if (!有效(绑定_.队列)) return {状态::未就绪};
    if (!标识.号 || 标识.队列 != 绑定_.队列) return {状态::输入不合法};
    const auto it = 记录组_.find(标识.号);
    if (it == 记录组_.end()) return {状态::未找到};
    return {状态::已读取, it->second};
} catch (const std::bad_alloc&) { return {状态::资源失败}; }
catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取", L"学习治理发生未预期工程异常。"); }

新学习投影结果 新学习未决记录集::读取待推进项(新学习续读位置 起点, std::size_t 页长) const noexcept try {
    if (!页长) return {状态::输入不合法};
    std::lock_guard 锁(记录锁_);
    if (停止_) return {状态::已停止};
    if (!有效(绑定_.队列)) return {状态::未就绪};
    if ((!起点.修订 && (有效(起点.队列) || 起点.记录号 || 起点.来源序号 || 起点.实例号))
        || (起点.修订 && 绑定_.队列 != 起点.队列)) return {状态::输入不合法};
    if (起点.修订 && (起点.修订 != 修订_ || 起点.实例号 != 绑定_.实例号)) return {状态::前提已变化};
    auto it = 待推进_.upper_bound({起点.记录号, 起点.来源序号});
    新学习投影结果 页{状态::已读取};
    页.续读 = {绑定_.队列, 修订_, 起点.记录号, 起点.来源序号, 绑定_.实例号};
    for (; it != 待推进_.end() && 页.项组.size() < 页长; ++it) {
        const auto [号, 序] = *it;
        const auto& 记录 = 记录组_.at(号);
        const auto& 项 = 记录.来源组.at(static_cast<std::size_t>(序 - 1));
        if (项.进度 != 新学习进度::未决) return {状态::结构不一致};
        页.项组.push_back({记录.标识, 序, 项.步骤, 记录.修订});
        页.续读 = {绑定_.队列, 修订_, 号, 序, 绑定_.实例号};
    }
    页.还有 = it != 待推进_.end();
    return 页;
} catch (const std::bad_alloc&) { return {状态::资源失败}; }
catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"读取待推进项", L"学习治理发生未预期工程异常。"); }

新学习更新结果 新学习未决记录集::核对并更新(const 新学习变更& 请求) noexcept try {
    using 操作 = 新学习操作;
    using 进度 = 新学习进度;
    std::lock_guard 锁(记录锁_);
    if (!有效(绑定_.队列)) return {状态::未就绪};
    if (请求.记录.队列 != 绑定_.队列 || !请求.来源序号 || !请求.预期修订)
        return {状态::输入不合法};
    const auto it = 记录组_.find(请求.记录.号);
    if (it == 记录组_.end()) return {状态::未找到};
    auto& 记录 = it->second;
    if (请求.来源序号 > 记录.来源组.size()) return {状态::输入不合法};
    auto& 原 = 记录.来源组[static_cast<std::size_t>(请求.来源序号 - 1)];
    if (请求.步骤 != 原.步骤) return {状态::前提已变化};
    const bool 同交接 = 请求.交接号 && 原.交接号 == 请求.交接号 && 原.交接步骤 == 原.步骤;
    const bool 同承接 = 同交接 && 原.需求 == 请求.需求 && 原.任务 == 请求.任务;
    if ((请求.操作 == 操作::承接 && 同承接 && 原.进度 == 进度::已承接)
        || (请求.操作 == 操作::认领 && 同交接 && 原.进度 == 进度::已认领)
        || (请求.操作 == 操作::明确拒收 && 同交接 && 原.进度 == 进度::未决)
        || (请求.操作 == 操作::解决 && 同承接 && 原.进度 == 进度::已解决 && 原.解决依据 == 请求.依据))
        return {状态::已复用, 记录.修订};
    if (请求.预期修订 != 记录.修订) return {状态::前提已变化};
    if (停止_ && 请求.操作 != 操作::明确拒收 && 请求.操作 != 操作::承接
        && 请求.操作 != 操作::解决) return {状态::已停止};
    if (修订_ == 上限) return {状态::编号耗尽};
    auto 项 = 原;
    switch (请求.操作) {
    case 操作::认领:
        if (原.进度 != 进度::未决 || 请求.交接号 <= 原.交接号) return {状态::前提已变化};
        项.进度 = 进度::已认领;
        项.交接号 = 请求.交接号;
        项.交接步骤 = 项.步骤;
        break;
    case 操作::明确拒收:
        if (原.进度 != 进度::已认领 || !同交接) return {状态::前提已变化};
        项.进度 = 进度::未决;
        break;
    case 操作::承接:
        if (原.进度 != 进度::已认领 || !同交接) return {状态::前提已变化};
        if (!有效(请求.需求) || !有效(请求.任务)) return {状态::输入不合法};
        for (const auto& 他 : 记录.来源组) {
            if (有效(他.需求) && (他.需求 != 请求.需求 || 他.任务 != 请求.任务))
                return {状态::前提已变化};
        }
        项.需求 = 请求.需求;
        项.任务 = 请求.任务;
        项.进度 = 进度::已承接;
        break;
    case 操作::归档:
        if (原.进度 != 进度::未决) return {状态::前提已变化};
        项.进度 = 进度::已归档;
        break;
    case 操作::解决:
        if (原.进度 != 进度::已承接 || !同承接) return {状态::前提已变化};
        if (!有效(请求.依据)) return {状态::输入不合法};
        if (std::ranges::find(项.历次解决依据, 请求.依据) != 项.历次解决依据.end()
            || std::ranges::find(项.反证组, 请求.依据) != 项.反证组.end()) return {状态::前提已变化};
        项.解决依据 = 请求.依据;
        项.进度 = 进度::已解决;
        break;
    case 操作::反证重开:
        if (原.进度 != 进度::已解决 || !同承接 || !有效(请求.依据)
            || 请求.依据 == 原.解决依据 || std::ranges::find(项.反证组, 请求.依据) != 项.反证组.end()
            || std::ranges::find(项.历次解决依据, 请求.依据) != 项.历次解决依据.end())
            return {状态::前提已变化};
        if (项.步骤 == 上限) return {状态::编号耗尽};
        项.反证组.push_back(请求.依据);
        项.历次解决依据.push_back(项.解决依据);
        项.解决依据 = {};
        ++项.步骤;
        项.进度 = 进度::未决;
        break;
    default: return {状态::输入不合法};
    }
    const 推进键 键{请求.记录.号, 请求.来源序号};
    if (项.进度 == 进度::未决) 待推进_.insert(键);
    else 待推进_.erase(键);
    原 = std::move(项);
    记录.修订 = ++修订_;
    return {状态::已更新, 记录.修订};
} catch (const std::bad_alloc&) { return {状态::资源失败}; }
catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"核对并更新", L"学习治理发生未预期工程异常。"); }

新学习队列重建结果 新学习未决记录集::重建待推进项(std::stop_token 停止) noexcept try {
    std::vector<推进键> 项组;
    std::uint64_t 版本 = 0;
    {
        std::lock_guard 锁(记录锁_);
        if (停止_ || 停止.stop_requested()) return {状态::已停止};
        if (!有效(绑定_.队列)) return {状态::未就绪};
        版本 = 修订_;
        for (const auto& [号, 记录] : 记录组_) {
            if (停止.stop_requested()) return {状态::已停止};
            std::uint64_t 序 = 0;
            for (const auto& 项 : 记录.来源组) {
                ++序;
                if (项.进度 == 新学习进度::未决) 项组.emplace_back(号, 序);
            }
        }
    }
    decltype(待推进_) 候选;
    for (const auto& 键 : 项组) {
        if (停止.stop_requested()) return {状态::已停止};
        候选.insert(候选.end(), 键);
    }
    std::lock_guard 锁(记录锁_);
    if (停止_ || 停止.stop_requested()) return {状态::已停止};
    if (版本 != 修订_) return {状态::前提已变化};
    待推进_.swap(候选);
    return {状态::已更新, 修订_};
} catch (const std::bad_alloc&) { return {状态::资源失败}; }
catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"重建待推进项", L"学习治理发生未预期工程异常。"); }

} // namespace 海中鱼巣
