#include "学习.未决记录.h"
#include "结构键.绑定.h"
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

namespace {
稳定编码 登记属队列, 学习权重, 号界, 记录属队列, 所求定位, 给定角色键, 待求角色键, 来源及进度;
using 记录数组 = std::vector<std::uint64_t>;

template<class T>
const T* 唯一材料(const 基础节点结构& 节点, 稳定编码 键, 稳定编码* 位置 = nullptr) {
    const T* 值 = nullptr;
    for (const auto& f : 节点.字段组) if (f.字段节点 == 键) {
        if (f.所属节点 != 节点.节点.编码 || 值) return nullptr;
        if constexpr (std::is_same_v<T, 稳定编码>) 值 = std::get_if<T>(&f.内容);
        else if (const auto* v = std::get_if<基础值>(&f.内容)) 值 = std::get_if<T>(&v->材料);
        if (!值) return nullptr;
        if (位置) *位置 = f.编码;
    }
    return 值;
}

记录数组 编所求(const 新学习记录& r) {
    const auto& q = r.所求;
    return {r.标识.号, static_cast<std::uint64_t>(q.种类), q.对象.值, q.特征类型.值, q.适用范围.值};
}

// 来源序号由原顺序给出。可选项带存在位，列表逐个带长度。只记依据身份，不复制知识。
记录数组 编进度(const 新学习记录& r) {
    记录数组 v{r.修订, r.来源组.size()};
    const auto 列 = [&](const auto& a) {
        v.push_back(a.size());
        for (auto n : a) v.push_back(n.值);
    };
    for (const auto& p : r.来源组) {
        const auto& s = p.来源;
        v.insert(v.end(), {s.材料.值, s.原消息.值, s.原窗.值, s.说话者.值, s.受话者.值,
            s.阶段.值, s.起始标量, s.结束标量, s.整句});
        列(s.查验依据);
        v.push_back(s.方向.has_value());
        if (const auto& d = s.方向) v.insert(v.end(), {d->比较概念.值, d->词条.值, d->语言.值});
        v.push_back(s.教学.has_value());
        if (const auto& t = s.教学) v.insert(v.end(), {t->定义说明.值, t->定义消息.值,
            t->定义含义.值, t->起点, t->终点, t->入口步骤.值});
        v.insert(v.end(), {static_cast<std::uint64_t>(p.进度), p.步骤, p.交接号, p.交接步骤,
            p.需求.值, p.任务.值, p.解决依据.值});
        列(p.压力依据);
        列(p.反证组);
        列(p.历次解决依据);
    }
    return v;
}

bool 解记录(const 基础节点结构& n, const 新学习队列结果& q, 新学习记录& r) {
    const auto* owner = 唯一材料<稳定编码>(n, 记录属队列);
    const auto* k = 唯一材料<记录数组>(n, 所求定位);
    const auto* g = 唯一材料<std::string>(n, 给定角色键);
    const auto* a = 唯一材料<std::string>(n, 待求角色键);
    const auto* v = 唯一材料<记录数组>(n, 来源及进度);
    if (n.字段组.size() != 5 || !owner || *owner != q.队列 || !k || k->size() != 5
        || !(*k)[0] || (*k)[1] > static_cast<unsigned>(新学习缺口::本次词义)
        || !g || !a || !v || v->size() < 2 || (*v)[0] < 2 || !(*v)[1]) return false;
    r.标识 = {q.队列, (*k)[0]};
    r.所求 = {static_cast<新学习缺口>((*k)[1]), {(*k)[2]}, {(*k)[3]}, {(*k)[4]}, *g, *a};
    r.修订 = (*v)[0];
    std::size_t i = 2;
    const auto 取 = [&]() {
        if (i >= v->size()) throw 状态::结构不一致;
        return (*v)[i++];
    };
    const auto 标志 = [&]() {
        const auto x = 取();
        if (x > 1) throw 状态::结构不一致;
        return x != 0;
    };
    const auto 列 = [&](auto& x) {
        const auto len = 取();
        if (len > v->size() - i) throw 状态::结构不一致;
        for (std::uint64_t j = 0; j < len; ++j) {
            const auto id = 取();
            if (!id) throw 状态::结构不一致;
            x.push_back(稳定编码{id});
        }
    };
    for (std::uint64_t j = 0; j < (*v)[1]; ++j) {
        新学习来源进度 p;
        auto& s = p.来源;
        s.材料 = {取()}; s.原消息 = {取()}; s.原窗 = {取()};
        s.说话者 = {取()}; s.受话者 = {取()}; s.阶段 = {取()};
        s.起始标量 = 取(); s.结束标量 = 取(); s.整句 = 标志();
        列(s.查验依据);
        if (标志()) s.方向 = 新学习方向定位{{取()}, {取()}, {取()}};
        if (标志()) s.教学 = 新学习教学定位{{取()}, {取()}, {取()}, 取(), 取(), {取()}};
        const auto 进度 = 取();
        if (进度 > static_cast<unsigned>(新学习进度::已解决)) return false;
        p.进度 = static_cast<新学习进度>(进度);
        p.步骤 = 取(); p.交接号 = 取(); p.交接步骤 = 取();
        p.需求 = {取()}; p.任务 = {取()}; p.解决依据 = {取()};
        列(p.压力依据); 列(p.反证组); 列(p.历次解决依据);
        if (!p.步骤 || (p.交接号 == 0) != (p.交接步骤 == 0) || p.交接步骤 > p.步骤
            || 有效(p.需求) != 有效(p.任务)
            || ((p.进度 == 新学习进度::已解决) != 有效(p.解决依据))
            || ((p.进度 == 新学习进度::已承接 || p.进度 == 新学习进度::已解决) && !有效(p.需求))
            || (p.进度 == 新学习进度::已认领 && (!p.交接号 || p.步骤 != p.交接步骤))
            || !合法提交({q.自我, q.队列, r.所求, s, p.压力依据, true, q.实例号})) return false;
        for (const auto& other : r.来源组)
            if (other.来源 == s || (有效(p.需求) && 有效(other.需求)
                && (p.需求 != other.需求 || p.任务 != other.任务))) return false;
        r.来源组.push_back(std::move(p));
    }
    return i == v->size();
}
} // namespace

bool 新学习未决记录集::准备记录结构() {
    constexpr std::array<结构键内部::键定义, 8> 定义{{
        {"HY-Ego/5170/记录/登记属队列/v1", &登记属队列},
        {"HY-Ego/5170/记录/学习权重/v1", &学习权重},
        {"HY-Ego/5170/记录/号界/v1", &号界},
        {"HY-Ego/5170/记录/记录属队列/v1", &记录属队列},
        {"HY-Ego/5170/记录/所求定位/v1", &所求定位},
        {"HY-Ego/5170/记录/给定角色键/v1", &给定角色键},
        {"HY-Ego/5170/记录/待求角色键/v1", &待求角色键},
        {"HY-Ego/5170/记录/来源及进度/v1", &来源及进度},
    }};
    return 结构键内部::绑定字段键(全局基础数据集, 定义);
}

void 新学习未决记录集::编入编号登记(基础节点组追加请求& 请求, std::int64_t 权重) {
    请求.新节点组.push_back({{{登记属队列, 基础组内节点引用{0}},
        {学习权重, 基础值{权重}}, {号界, 基础值{记录数组{0}}}}});
}

新学习治理状态 新学习未决记录集::恢复记录(const 新学习队列结果& q) try {
    using B = 基础结构操作状态;
    const auto 登记 = 全局基础数据集.查询字段引用节点结构(q.队列, 登记属队列);
    if (登记.状态 == B::资源失败) return 状态::资源失败;
    if (登记.状态 != B::已完成 || 登记.来源节点组.size() != 1 || 登记.引用字段组.size() != 1)
        return 状态::结构不一致;
    const auto& 根 = 登记.来源节点组.front();
    const auto* w = 唯一材料<std::int64_t>(根, 学习权重);
    const auto* end = 唯一材料<记录数组>(根, 号界);
    if (根.字段组.size() != 3 || !w || *w != q.基础权重 || !end || end->size() != 1)
        return 状态::结构不一致;
    const auto 全集 = 全局基础数据集.查询字段引用节点结构(q.队列, 记录属队列);
    if (全集.状态 == B::资源失败) return 状态::资源失败;
    if (全集.状态 != B::已完成 || 全集.来源节点组.size() != 全集.引用字段组.size())
        return 状态::结构不一致;
    decltype(记录组_) 记录;
    decltype(记录节点_) 节点;
    decltype(待推进_) 待推;
    std::set<std::uint64_t> 版本{1};
    for (const auto& n : 全集.来源节点组) {
        新学习记录 r;
        if (!解记录(n, q, r) || r.标识.号 > end->front() || !版本.insert(r.修订).second
            || !节点.emplace(r.标识.号, n.节点.编码).second) return 状态::结构不一致;
        for (const auto& [_, other] : 记录) {
            if (other.所求 != r.所求) continue;
            if (有效(r.所求.对象)) return 状态::结构不一致;
            for (const auto& p : r.来源组)
                if (std::ranges::find(other.来源组, p.来源, &新学习来源进度::来源) != other.来源组.end())
                    return 状态::结构不一致;
        }
        std::uint64_t 序 = 0;
        for (const auto& p : r.来源组) {
            ++序;
            if (p.进度 == 新学习进度::未决) 待推.emplace(r.标识.号, 序);
        }
        记录.emplace(r.标识.号, std::move(r));
    }
    记录组_.swap(记录); 记录节点_.swap(节点); 待推进_.swap(待推);
    编号登记_ = 根.节点.编码;
    末号_ = end->front();
    修订_ = *版本.rbegin();
    return 状态::已读取;
} catch (状态 s) { return s; }

std::uint64_t 新学习未决记录集::分配记录号() {
    if (末号_ == 上限) return 0;
    const auto r = 全局基础数据集.查询节点组完整结构({编号登记_});
    if (r.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    稳定编码 位置;
    if (r.状态 != 基础结构操作状态::已完成 || r.节点组.size() != 1 || !r.节点组[0].快照)
        throw 状态::结构不一致;
    const auto& 根 = *r.节点组[0].快照;
    const auto* p = 唯一材料<记录数组>(根.结构, 号界, &位置);
    if (!p || p->size() != 1 || p->front() != 末号_) throw 状态::结构不一致;
    基础节点组追加请求 请求;
    请求.预期联合节点组.push_back(根);
    请求.替换字段组.push_back({位置, 基础值{记录数组{末号_ + 1}}});
    const auto 提交 = 全局基础数据集.原子追加节点组(请求);
    if (提交.状态 == 基础节点组追加状态::资源失败) throw std::bad_alloc{};
    if (提交.状态 != 基础节点组追加状态::已完成) throw 状态::结构不一致;
    return ++末号_;
}

新学习治理状态 新学习未决记录集::保存记录(const 新学习记录& r, const 新学习记录* 原) try {
    using A = 基础节点组追加状态;
    const auto 号 = r.标识.号;
    if (r.标识.队列 != 绑定_.队列 || !号 || 号 > 末号_ || r.修订 != 修订_ + 1)
        return 状态::结构不一致;
    基础节点组追加请求 请求;
    decltype(记录节点_) 准备;
    if (!原) {
        if (记录节点_.contains(号)) return 状态::结构不一致;
        准备.emplace(号, 稳定编码{});
        请求.新节点组.push_back({{{记录属队列, 绑定_.队列}, {所求定位, 基础值{编所求(r)}},
            {给定角色键, 基础值{r.所求.给定角色}}, {待求角色键, 基础值{r.所求.待求角色}},
            {来源及进度, 基础值{编进度(r)}}}});
        请求.只读预期.节点组.push_back({绑定_.队列});
    } else {
        const auto it = 记录节点_.find(号);
        if (it == 记录节点_.end() || 原->标识 != r.标识 || 原->所求 != r.所求) return 状态::结构不一致;
        auto 读 = 全局基础数据集.查询节点组完整结构({it->second});
        if (读.状态 == 基础结构操作状态::资源失败) return 状态::资源失败;
        if (读.状态 != 基础结构操作状态::已完成 || 读.节点组.size() != 1 || !读.节点组.front().快照)
            return 状态::结构不一致;
        auto& 快照 = *读.节点组.front().快照;
        新学习记录 现;
        稳定编码 位置;
        if (!解记录(快照.结构, 绑定_, 现) || 现.标识 != 原->标识 || 现.所求 != 原->所求
            || !唯一材料<记录数组>(快照.结构, 来源及进度, &位置) || 编进度(现) != 编进度(*原))
            return 状态::结构不一致;
        请求.预期联合节点组.push_back(std::move(快照));
        请求.替换字段组.push_back({位置, 基础值{编进度(r)}});
    }
    const auto 提交 = 全局基础数据集.原子追加节点组(请求);
    if (提交.状态 == A::资源失败) return 状态::资源失败;
    if (提交.状态 == A::预期不符) return 状态::前提已变化;
    if (提交.状态 != A::已完成) return 状态::结构不一致;
    if (!原) {
        if (提交.新节点组.size() != 1 || !有效(提交.新节点组.front()))
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"保存记录", L"已发表记录没有唯一身份。");
        准备.begin()->second = 提交.新节点组.front();
        记录节点_.insert(准备.extract(准备.begin()));
    }
    return 状态::已更新;
} catch (状态 s) { return s; }
catch (const std::bad_alloc&) { return 状态::资源失败; }

std::uint64_t 新学习未决记录集::分配实例号() noexcept {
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
        新学习记录 新记 = 记录;
        if (新源) 新记.来源组.push_back(std::move(项));
        else 新记.来源组[序 - 1] = std::move(项);
        新记.修订 = 修订_ + 1;
        decltype(待推进_) 新推;
        if (新记.来源组[序 - 1].进度 == 新学习进度::未决) 新推.emplace(号, 序);
        const auto 保存 = 保存记录(新记, &记录);
        if (保存 != 状态::已更新) return {保存};
        待推进_.merge(新推);
        记录 = std::move(新记);
        ++修订_;
        return {状态::已补充, 记录.标识, 序, 记录.修订};
    }
    if (修订_ == 上限) return {状态::编号耗尽};
    const auto 号 = 分配记录号();
    if (!号) return {状态::编号耗尽};
    新学习来源进度 项{请求.来源};
    for (auto 依据 : 请求.压力依据)
        if (std::ranges::find(项.压力依据, 依据) == 项.压力依据.end()) 项.压力依据.push_back(依据);
    新学习记录 新项{{绑定_.队列, 号}, 请求.所求, 修订_ + 1, {}};
    新项.来源组.push_back(std::move(项));
    // 两个容器的分配均在发表前完成，锁内仅转移节点。
    decltype(记录组_) 准备;
    准备.emplace(号, std::move(新项));
    decltype(待推进_) 新推;
    新推.emplace(号, 1);
    const auto 保存 = 保存记录(准备.begin()->second, nullptr);
    if (保存 != 状态::已更新) return {保存};
    待推进_.insert(新推.extract(新推.begin()));
    记录组_.insert(准备.extract(准备.begin()));
    return {状态::已建立, {绑定_.队列, 号}, 1, ++修订_};
} catch (状态 s) { return {s}; }
catch (const std::bad_alloc&) { return {状态::资源失败}; }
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
    新学习记录 新记 = 记录;
    新记.来源组[请求.来源序号 - 1] = std::move(项);
    新记.修订 = 修订_ + 1;
    decltype(待推进_) 新推;
    if (新记.来源组[请求.来源序号 - 1].进度 == 进度::未决) 新推.insert(键);
    const auto 保存 = 保存记录(新记, &记录);
    if (保存 != 状态::已更新) return {保存};
    if (!新推.empty()) 待推进_.insert(新推.extract(新推.begin()));
    else 待推进_.erase(键);
    记录 = std::move(新记);
    ++修订_;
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
