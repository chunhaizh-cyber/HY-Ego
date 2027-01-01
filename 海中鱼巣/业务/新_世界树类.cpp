#include "世界树.引用组合.h"
#include "../领域/服务对象.材料合同.h"
#include "新_世界树类.h"
#include "../领域/结构.窗口消息.h"
#include "../核心/日志系统.h"
#include "../领域/抽象材料.操作.h"
#include "接收需求认知.服务.h"
#include "../领域/语言含义图.数据.h"
#include "../领域/新_本能函数管理类.h"
#include "../领域/新_任务类.h"
#include "../领域/新_方法类.h"
#include "../领域/数据操作.执行结果参与.h"
#include "../领域/消息交互.数据.h"
#include "../核心/容错检查.h"
#include "../领域/世界挂接.全局根.h"
#include "../领域/结构键.绑定.h"
#include "../适配/适配器.UTC时钟.h"

#include <array>
#include <algorithm>
#include <chrono>
#include <limits>
#include <mutex>
#include <set>
#include <thread>
#include <utility>

namespace 海中鱼巣 {
namespace {

std::recursive_mutex 新世界树互斥;
// B017-2 登记时的原场景只写一次，现址始终由场景成员关系给出。
稳定编码 自我原场景字段{};

bool 动态概念处理成功(
    新动态概念自动抽象状态 状态) noexcept {
    return 状态 == 新动态概念自动抽象状态::已采用已有概念
        || 状态 == 新动态概念自动抽象状态::已形成并采用上位概念
        || 状态 == 新动态概念自动抽象状态::已是聚合概念
        || 状态 == 新动态概念自动抽象状态::无同结构候选;
}

// 以下组合入口及凭据生命周期是工程错误的最终责任边界，不交付业务失败值。
[[noreturn]] void 世界I64组合故障(const wchar_t* 原因) noexcept {
    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"世界I64组合更新", 原因);
}

新状态强时间 读取组合真实时间() noexcept {
    const auto 时间 = UTC时钟适配器{}.读取当前UTC时间证据_v1({});
    if (!时间.成功()) 世界I64组合故障(L"无法取得真实UTC时间，已发生事实保留。");
    return {新状态时间语义::实例绝对UTC, 时间.证据->UTC纳秒};
}

bool 组合快照相同(const 基础联合节点快照& 左, const 基础联合节点快照& 右) noexcept {
    return 左.结构.节点 == 右.结构.节点 && 左.结构.字段组 == 右.结构.字段组
        && 左.入向外部关系组 == 右.入向外部关系组
        && 左.出向外部关系组 == 右.出向外部关系组 && 左.入向字段组 == 右.入向字段组;
}

基础联合节点快照 读取组合完整保护(稳定编码 节点) {
    const auto 读取 = 全局基础数据集.查询节点组完整结构({节点});
    if (读取.状态 != 基础结构操作状态::已完成 || 读取.节点组.size() != 1
        || 读取.节点组.front().查询节点 != 节点 || !读取.节点组.front().快照)
        世界I64组合故障(L"组合目标完整联合保护不可读。");
    return *读取.节点组.front().快照;
}

std::pair<新特征信息, 稳定编码> 读取组合目标(
    新_场景类& 场景服务, 新_存在类& 存在服务, 新_特征类& 特征服务,
    稳定编码 根场景, const 新世界I64组合请求& 请求) {
    if (!有效(请求.场景节点) || !有效(请求.存在节点) || !有效(请求.特征节点)
        || !有效(请求.动作定义节点) || !有效(请求.动作来源节点) || !有效(请求.执行主体节点)
        || !全局基础数据集.查询节点(请求.动作定义节点)
        || !全局基础数据集.查询节点(请求.动作来源节点)
        || !场景服务.是场景节点(请求.场景节点)
        || !场景服务.存在属于场景范围(根场景, 请求.场景节点)
        || !场景服务.存在属于场景范围(请求.场景节点, 请求.执行主体节点))
        世界I64组合故障(L"组合请求身份或world场景归属不合法。");
    if (请求.存在节点 != 请求.场景节点
        && 场景服务.查询所属场景(请求.存在节点) != std::optional<稳定编码>{请求.场景节点})
        世界I64组合故障(L"组合目标存在不属于指定场景。");
    const auto 存在 = 存在服务.获取存在(请求.存在节点);
    const auto 特征 = 特征服务.获取特征(请求.特征节点);
    if (!存在 || !特征 || 特征->上级特征节点 || !特征->当前值
        || !std::holds_alternative<std::int64_t>(*特征->当前值)
        || std::find(存在->特征节点组.begin(), 存在->特征节点组.end(), 请求.特征节点)
            == 存在->特征节点组.end())
        世界I64组合故障(L"组合目标不是该存在持有的准确I64顶层特征。");
    const auto 定义 = 特征服务.捕获特征匹配定义(特征->特征概念节点);
    if (!定义 || 定义->材料类型 != 特征概念材料物理类型::I64标量)
        世界I64组合故障(L"组合目标正式特征类型不可读或不是I64。");
    return {*特征, 定义->特征类型根};
}

bool 组合场景挂接成功(新场景操作状态 状态) noexcept {
    return 状态 == 新场景操作状态::已完成 || 状态 == 新场景操作状态::无变化;
}

bool 应用需求动作增量(基础联合节点快照& s, const 新事实追加保护增量& d) {
    const auto n = s.结构.节点.编码;
    const auto 加入 = [](auto& v, const auto& x) {
        const auto p = std::find_if(v.begin(), v.end(), [&](const auto& a) { return a.编码 == x.编码; });
        if (p == v.end()) v.push_back(x);
        else if (*p != x) 世界I64组合故障(L"需求动作追加回执冲突");
        std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.编码 < b.编码; });
    };
    for (const auto& f : d.新增字段组) {
        if (f.所属节点 == n) 加入(s.结构.字段组, f);
        const auto* r = std::get_if<稳定编码>(&f.内容);
        if (r && *r == n) 加入(s.入向字段组, f);
    }
    for (const auto& r : d.新增外部关系组) {
        if (r.源节点 == n) 加入(s.出向外部关系组, r);
        if (r.目标节点 == n) 加入(s.入向外部关系组, r);
    }
    for (const auto& f : d.字段变化组) {
        if (f.修改前.所属节点 != n) continue;
        auto p = std::find(s.结构.字段组.begin(), s.结构.字段组.end(), f.修改前);
        if (p == s.结构.字段组.end()) return false;
        *p = f.修改后;
    }
    return true;
}

// 需求的结果留在C；显式动作只在C的一个合法祖先CA挂接，不搬移动作。
bool 捕获需求动作位置(const 新_场景类& scenes, 稳定编码 root, 稳定编码 C,
    稳定编码 H, 稳定编码 actor, 稳定编码 A, 稳定编码& CA,
    std::vector<基础联合节点快照>& protections) {
    const auto capture = [&](稳定编码 n) {
        if (std::none_of(protections.begin(), protections.end(), [&](const auto& x) { return x.结构.节点.编码 == n; }))
            protections.push_back(读取组合完整保护(n));
    };
    const auto unchanged = [&] {
        for (const auto& x : protections)
            if (!组合快照相同(x, 读取组合完整保护(x.结构.节点.编码))) return false;
        return true;
    };
    capture(A); capture(H); capture(actor);
    std::vector<稳定编码> chain;
    const auto path = [&](稳定编码 start, std::vector<稳定编码>& nodes) {
        std::set<稳定编码> seen;
        auto current = start;
        for (;;) {
            if (!seen.insert(current).second) {
                if (!unchanged()) return false;
                世界I64组合故障(L"需求动作场景父链循环");
            }
            capture(current);
            const auto scene = scenes.获取场景(current);
            if (!scene) { if (!unchanged()) return false; 世界I64组合故障(L"需求动作场景父链损坏"); }
            nodes.push_back(current);
            if (current == root) {
                if (scene->父场景节点) 世界I64组合故障(L"需求动作世界根具有父场景");
                return true;
            }
            if (!scene->父场景节点) return false;
            const auto parent = *scene->父场景节点;
            capture(parent);
            const auto p = scenes.获取场景(parent);
            if (!p || std::count(p->直接子场景组.begin(), p->直接子场景组.end(), current) != 1) {
                if (!unchanged()) return false;
                世界I64组合故障(L"需求动作场景父子关系不一致");
            }
            current = parent;
        }
    };
    if (!path(C, chain)) return false;
    std::optional<稳定编码> found;
    for (const auto n : chain) {
        const auto ds = scenes.查询动态列表(n);
        if (std::find(ds.begin(), ds.end(), A) == ds.end()) continue;
        if (found) {
            if (!unchanged()) return false;
            世界I64组合故障(L"需求动作在多个祖先场景重复挂接");
        }
        found = n;
    }
    if (!found) return false;
    // 动作的入向联合结构同时保护挂接唯一性，不把其它业务引用当作挂接。
    const auto action = 读取组合完整保护(A);
    for (const auto& field : action.入向字段组) {
        if (!scenes.是场景节点(field.所属节点)) continue;
        capture(field.所属节点);
        const auto scene = scenes.获取场景(field.所属节点);
        if (!scene) 世界I64组合故障(L"需求动作挂接场景损坏");
        if (std::find(scene->动态节点组.begin(), scene->动态节点组.end(), A) != scene->动态节点组.end()
            && field.所属节点 != *found) {
            if (!unchanged()) return false;
            世界I64组合故障(L"需求动作具有跨场景重复挂接");
        }
    }
    const auto actorScene = scenes.是场景节点(actor) ? std::optional<稳定编码>{actor} : scenes.查询所属场景(actor);
    if (!actorScene) return false;
    std::vector<稳定编码> actorPath;
    if (!path(*actorScene, actorPath)) return false;
    if ((H != C && scenes.查询所属场景(H) != std::optional<稳定编码>{C})
        || !scenes.存在属于场景范围(*found, H) || !scenes.存在属于场景范围(*found, actor)) return false;
    if (!unchanged()) return false;
    CA = *found;
    return true;
}

} // namespace

struct 新世界需求引用组合准备::实现 final {
    const 新_世界树类* 所有者 = nullptr;
    新_特征类* 特征服务 = nullptr;
    std::thread::id 线程 = std::this_thread::get_id();
    新世界需求引用准备材料 材料;
    新需求发生方式 发生方式=新需求发生方式::新需求;
    std::optional<新特征需求引用更新准备> 特征准备;
    std::optional<基础封存追加片段> 保护片段;
    新状态强时间 动作时间;
    稳定编码 动作场景, 执行主体;
    bool 核心已发表 = false, 已结束 = false;
    void 核对() const noexcept {
        if (线程 != std::this_thread::get_id()) 世界I64组合故障(L"需求组合准备不可跨线程使用");
    }
    ~实现() noexcept {
        核对();
        if (!已结束 && 特征准备) {
            if (核心已发表) 世界I64组合故障(L"需求核心已发表但派生未完成");
            特征服务->取消顶层需求引用更新(*特征准备);
        }
    }
};
新世界需求引用组合准备::新世界需求引用组合准备(std::unique_ptr<实现> p) noexcept : 实现_(std::move(p)) {}
新世界需求引用组合准备::~新世界需求引用组合准备() noexcept = default;
新世界需求引用组合准备::新世界需求引用组合准备(新世界需求引用组合准备&& p) noexcept {
    if (p.实现_) p.实现_->核对();
    实现_ = std::move(p.实现_);
}
新世界需求引用组合准备& 新世界需求引用组合准备::operator=(新世界需求引用组合准备&& p) noexcept {
    if (实现_) 实现_->核对();
    if (p.实现_) p.实现_->核对();
    if (this != &p) 实现_ = std::move(p.实现_);
    return *this;
}

新世界需求引用依据读取结果 新_世界树类::读取需求引用更新依据(
    稳定编码 C, 稳定编码 E, 稳定编码 F) const noexcept {
    using S = 新世界需求引用组合状态;
    try {
        if (!已初始化_ || !有效(C) || !有效(E) || !有效(F)) return {};
        新世界需求引用更新依据 a;
        a.场景节点 = C; a.存在节点 = E; a.特征节点 = F;
        for (const auto n : {C, E})
            if (std::none_of(a.定位保护组.begin(), a.定位保护组.end(), [&](const auto& s) { return s.结构.节点.编码 == n; }))
                a.定位保护组.push_back(读取组合完整保护(n));
        a.特征保护 = 读取组合完整保护(F);
        if (!场景服务_.是场景节点(C) || !场景服务_.存在属于场景范围(世界树根场景_, C)) return {};
        if (C != E && 场景服务_.查询所属场景(E) != std::optional<稳定编码>{C}) return {S::前提已变化, {}};
        const auto e = 存在服务_.获取存在(E);
        const auto f = 特征服务_.获取特征(F);
        if (!e || !f || f->上级特征节点 || std::count(e->特征节点组.begin(), e->特征节点组.end(), F) != 1) return {};
        const auto t = 特征服务_.捕获特征匹配定义(f->特征概念节点);
        if (!t || t->材料类型 != 特征概念材料物理类型::需求节点引用
            || t->比较规则 != 特征概念比较规则::需求身份精确 || t->单位 || f->实例单位) return {};
        a.类型根 = t->特征类型根;
        for (const auto other : e->特征节点组) {
            if (other == F) continue;
            const auto of = 特征服务_.获取特征(other);
            const auto ot = of ? 特征服务_.捕获特征匹配定义(of->特征概念节点) : std::nullopt;
            if (!of || !ot) 世界I64组合故障(L"需求更新存在特征不完整");
            if (ot->特征类型根 == a.类型根) return {};
        }
        for (const auto& v : f->历史不同值) {
            if (!std::holds_alternative<稳定编码>(v)) 世界I64组合故障(L"需求历史值物理类型错误");
            const auto q = 特征服务_.按概念比较特征值(a.类型根, v, v);
            if (q.状态 != 新特征比较状态::已完成 || q.比较值 != 10000) 世界I64组合故障(L"需求历史身份不可读");
        }
        bool valid = false;
        const auto s = 查找最近同类型状态(C, E, a.类型根, valid);
        if (!valid) 世界I64组合故障(L"需求前状态查询失败：状态、概念、时间或结构不合法");
        if (f->当前值) {
            const auto* d = std::get_if<稳定编码>(&*f->当前值);
            if (!d) 世界I64组合故障(L"需求当前值不是节点引用");
            const auto q = 特征服务_.按概念比较特征值(a.类型根, *f->当前值, *f->当前值);
            if (q.状态 != 新特征比较状态::已完成 || q.比较值 != 10000) 世界I64组合故障(L"需求当前身份不可读");
            if (!s || s->来源实例特征节点 != F || s->固定准确值 != f->当前值) return {S::前提已变化, {}};
            a.原需求节点 = *d; a.前状态节点 = s->节点;
            a.定位保护组.push_back(读取组合完整保护(s->节点));
        } else if (s || !f->历史不同值.empty() || f->标准值) return {S::前提已变化, {}};
        a.定位保护组.push_back(读取组合完整保护(f->特征概念节点));
        if (t->特征类型根 != f->特征概念节点) a.定位保护组.push_back(读取组合完整保护(t->特征类型根));
        for (const auto& x : a.定位保护组)
            if (!组合快照相同(x, 读取组合完整保护(x.结构.节点.编码))) return {S::前提已变化, {}};
        if (!组合快照相同(a.特征保护, 读取组合完整保护(F))) return {S::前提已变化, {}};
        return {S::已读取, std::move(a)};
    } catch (...) { 世界I64组合故障(L"需求引用依据读取工程异常"); }
}

新世界需求引用准备结果 新_世界树类::准备需求引用改变(const 新世界需求引用组合请求& r) noexcept {
    using S = 新世界需求引用组合状态;
    try {
        新世界需求引用准备结果 out;
        auto a = 读取需求引用更新依据(r.预期依据.场景节点, r.预期依据.存在节点, r.预期依据.特征节点);
        const auto 同依据 = [](const auto& x, const auto& y) {
            if (x.场景节点 != y.场景节点 || x.存在节点 != y.存在节点 || x.特征节点 != y.特征节点
                || x.类型根 != y.类型根 || x.原需求节点 != y.原需求节点 || x.前状态节点 != y.前状态节点
                || !组合快照相同(x.特征保护, y.特征保护) || x.定位保护组.size() != y.定位保护组.size()) return false;
            for (std::size_t i = 0; i < x.定位保护组.size(); ++i) if (!组合快照相同(x.定位保护组[i], y.定位保护组[i])) return false;
            return true;
        };
        if (a.状态 != S::已读取 || !a.依据 || !同依据(*a.依据, r.预期依据)) return {S::前提已变化, {}, {}};
        auto basis = *a.依据;
        if(r.发生方式!=新需求发生方式::新需求&&r.发生方式!=新需求发生方式::已满足再次需要)return out;
        if(basis.原需求节点==r.新需求节点&&r.发生方式!=新需求发生方式::已满足再次需要)return out;
        const auto v = 特征服务_.按概念比较特征值(basis.类型根, 新特征准确值{r.新需求节点}, 新特征准确值{r.新需求节点});
        if (v.状态 != 新特征比较状态::已完成 || v.比较值 != 10000) 世界I64组合故障(L"新需求引用身份不合法");
        if (!有效(r.动作定义节点) || !有效(r.动作来源节点) || !有效(r.执行主体节点)
            || (!r.既有动作节点 && !场景服务_.存在属于场景范围(basis.场景节点, r.执行主体节点))) return out;
        std::vector<基础联合节点快照> extra;
        for (const auto n : {r.动作定义节点, r.动作来源节点, r.执行主体节点}) extra.push_back(读取组合完整保护(n));
        auto now = 读取组合真实时间();
        if (basis.前状态节点) {
            const auto s = 状态服务_.获取状态(*basis.前状态节点);
            if (!s) 世界I64组合故障(L"需求前状态丢失");
            if (now.纳秒 <= s->强时间.纳秒) return {S::前提已变化, {}, {}};
        }
        std::vector<新事实追加保护增量> deltas;
        auto 既有动作=r.既有动作节点;
        if(!既有动作) {
            const auto 旧=动态服务_.按来源查询动作(r.动作来源节点);
            if(旧.状态!=新动态操作状态::已完成)世界I64组合故障(L"需求动作来源查询未完成");
            if(旧.动作)既有动作=旧.动作->节点;
        }
        if (既有动作) out.已发生动作节点 = 既有动作;
        else {
            新事实追加保护增量 d, c;
            const auto act = 动态服务_.建立动作动态({r.执行主体节点, r.动作定义节点, r.动作来源节点,
                basis.存在节点, basis.特征节点, now}, d);
            if (act.状态 != 新动态操作状态::已完成 || !act.动态节点) 世界I64组合故障(L"需求发布动作未建立");
            out.已发生动作节点 = *act.动态节点;
            if (!组合场景挂接成功(场景服务_.添加动态(basis.场景节点, *act.动态节点, c))) 世界I64组合故障(L"需求发布动作未挂接");
            deltas.push_back(std::move(d)); deltas.push_back(std::move(c));
        }
        const auto act = 动态服务_.获取动态(*out.已发生动作节点);
        const auto acts = 场景服务_.查询动态列表(basis.场景节点);
        if (!act || act->种类 != 新动态种类::动作 || act->主题存在节点 != r.执行主体节点
            || act->动作目标种类 != 新动作目标种类::普通存在 || act->动作目标存在节点 != basis.存在节点
            || act->动作目标特征节点 != basis.特征节点 || act->动作定义节点 != r.动作定义节点
            || act->动作来源节点 != r.动作来源节点 || !act->动作时间 || !act->动作结果组.empty()
            || act->动作时间->语义 != 新状态时间语义::实例绝对UTC || act->动作时间->纳秒 > now.纳秒
            || (!既有动作 && std::count(acts.begin(), acts.end(), *out.已发生动作节点) != 1)) { out.状态 = S::前提已变化; return out; }
        if (basis.前状态节点) {
            const auto pre = 状态服务_.获取状态(*basis.前状态节点);
            if (!pre || act->动作时间->纳秒 <= pre->强时间.纳秒) { out.状态 = S::前提已变化; return out; }
        }
        for (const auto& d : deltas) {
            if (!应用需求动作增量(basis.特征保护, d)) 世界I64组合故障(L"需求F自有回执失配");
            for (auto& x : basis.定位保护组) if (!应用需求动作增量(x, d)) 世界I64组合故障(L"需求定位自有回执失配");
            for (auto& x : extra) if (!应用需求动作增量(x, d)) 世界I64组合故障(L"需求动作来源回执失配");
        }
        auto fresh = 读取需求引用更新依据(basis.场景节点, basis.存在节点, basis.特征节点);
        if (fresh.状态 != S::已读取 || !fresh.依据 || !同依据(*fresh.依据, basis)) { out.状态 = S::前提已变化; return out; }
        auto actionScene = basis.场景节点;
        if (既有动作 && !捕获需求动作位置(场景服务_, 世界树根场景_, basis.场景节点,
            basis.存在节点, r.执行主体节点, *out.已发生动作节点, actionScene, extra)) {
            out.状态 = S::前提已变化; return out;
        }
        基础节点组追加请求 protect;
        protect.预期联合节点组 = basis.定位保护组; protect.预期联合节点组.push_back(basis.特征保护);
        protect.预期联合节点组.insert(protect.预期联合节点组.end(), extra.begin(), extra.end());
        protect.预期联合节点组.push_back(读取组合完整保护(*out.已发生动作节点));
        // 去重时必须同一快照，不以最后一次读取覆盖竞争。
        std::sort(protect.预期联合节点组.begin(), protect.预期联合节点组.end(), [](const auto& x, const auto& y) { return x.结构.节点.编码 < y.结构.节点.编码; });
        for (std::size_t i = 1; i < protect.预期联合节点组.size(); ++i)
            if (protect.预期联合节点组[i-1].结构.节点.编码 == protect.预期联合节点组[i].结构.节点.编码
                && !组合快照相同(protect.预期联合节点组[i-1], protect.预期联合节点组[i])) { out.状态 = S::前提已变化; return out; }
        protect.预期联合节点组.erase(std::unique(protect.预期联合节点组.begin(), protect.预期联合节点组.end(), [](const auto& x, const auto& y) { return x.结构.节点.编码 == y.结构.节点.编码; }), protect.预期联合节点组.end());
        const auto seal = 全局基础数据集.封存原子追加片段(protect);
        if (seal.状态 != 基础节点组追加状态::已完成 || !seal.片段) 世界I64组合故障(L"需求定位保护封存失败");
        auto f = 特征服务_.准备顶层需求引用更新(basis.特征节点, r.新需求节点);
        if (f.状态 == 新特征I64准备状态::预期已变化 || f.状态 == 新特征I64准备状态::联合更新占用) { out.状态 = S::前提已变化; return out; }
        if (f.状态 != 新特征I64准备状态::已准备 || !f.准备) 世界I64组合故障(L"需求特征准备未完成");
        auto p = std::make_unique<新世界需求引用组合准备::实现>();
        p->所有者 = this; p->特征服务 = &特征服务_; p->材料 = {basis, r.新需求节点, *out.已发生动作节点, basis.特征保护};
        p->发生方式=r.发生方式;
        p->动作时间 = *act->动作时间; p->保护片段 = *seal.片段; p->特征准备 = std::move(f.准备);
        p->动作场景 = actionScene; p->执行主体 = r.执行主体节点;
        out.准备 = 新世界需求引用组合准备{std::move(p)}; out.状态 = S::已准备; return out;
    } catch (...) { 世界I64组合故障(L"需求引用准备工程异常"); }
}

新世界需求引用准备材料 新_世界树类::读取需求引用组合准备(const 新世界需求引用组合准备& p) const noexcept {
    if (!p.实现_ || p.实现_->所有者 != this || p.实现_->已结束) 世界I64组合故障(L"需求组合准备owner不符");
    p.实现_->核对(); return p.实现_->材料;
}

新世界需求引用组合结果 新_世界树类::提交需求引用改变并形成状态动态(
    新世界需求引用组合准备& p, const 新需求集合发布准备& 需求准备) noexcept {
    using S = 新世界需求引用组合状态;
    try {
        const auto m = 读取需求引用组合准备(p); auto& x = *p.实现_;
        const 新需求发生核心定位 预期{m.依据.场景节点,m.依据.存在节点,m.依据.特征节点,m.新需求节点,m.动作节点,x.发生方式};
        if(需求准备.发生定位()!=预期)世界I64组合故障(L"需求发生核准准备与世界定位不一致");
        const auto& source=需求准备.片段();
        const bool 同值=m.依据.原需求节点==m.新需求节点;
        if(同值&&x.发生方式!=新需求发生方式::已满足再次需要)世界I64组合故障(L"同值需求发生未经again核准");
        const auto commit = 特征服务_.提交顶层需求引用更新(*x.特征准备, {*x.保护片段, source});
        if (commit.状态 == 基础节点组追加状态::预期不符) {
            特征服务_.取消顶层需求引用更新(*x.特征准备); x.已结束 = true; return {S::前提已变化, {}, {}};
        }
        if (commit.状态 != 基础节点组追加状态::已完成) 世界I64组合故障(L"需求及来源联合提交失败");
        x.核心已发表 = true;
        std::optional<基础片段发布回执> receipt;
        for (const auto& r : commit.附加片段回执组) if (r.对应片段(source)) {
            if (receipt) 世界I64组合故障(L"需求来源片段回执重复"); receipt = r;
        }
        if (!receipt) 世界I64组合故障(L"需求来源片段回执缺失");
        const auto f = 特征服务_.完成顶层需求引用更新(*x.特征准备);
        if (f.状态 != 新特征写入状态::已完成 || !f.命中次数已增加 || f.当前值已改变==同值) 世界I64组合故障(L"需求核心完成不符核准发生");
        auto time = 读取组合真实时间();
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(1);
        while (time.纳秒 <= x.动作时间.纳秒) {
            if (time.纳秒 < x.动作时间.纳秒 || std::chrono::steady_clock::now() >= deadline) 世界I64组合故障(L"需求后状态UTC不推进");
            std::this_thread::yield(); time = 读取组合真实时间();
        }
        const auto e = 同值
            ? 存在服务_.完成已提交同值需求发生(m.依据.存在节点,m.依据.特征节点,f,m.依据.类型根,m.新需求节点,time)
            : 存在服务_.完成已提交需求引用特征变化(m.依据.存在节点, m.依据.特征节点, f, m.依据.类型根, m.新需求节点, time);
        if (e.状态 != 新存在操作状态::已完成 || !e.状态结果 || !e.状态结果->状态节点) 世界I64组合故障(L"需求已发表但EC/S派生失败");
        const auto s = *e.状态结果->状态节点;
        if (!组合场景挂接成功(场景服务_.添加状态(m.依据.场景节点, s))) 世界I64组合故障(L"需求后状态挂接失败");
        新世界特征变化结果 change;
        change.前状态节点 = m.依据.前状态节点; change.新状态节点 = s;
        change.特征更新结果 = 新场景特征值更新结果{新场景操作状态::已完成, e, s};
        if (m.依据.前状态节点&&!同值) {
            change.动态发布结果 = 完成动态发布(m.依据.场景节点, 动态服务_.建立原子动态(m.依据.存在节点, *m.依据.前状态节点, s));
            if (!change.动态发布结果->成功() || !change.动态发布结果->动态建立结果 || !change.动态发布结果->动态建立结果->动态节点) 世界I64组合故障(L"需求变化动态未完成");
            const auto D = *change.动态发布结果->动态建立结果->动态节点;
            std::vector<基础联合节点快照> protection;
            auto CA = x.动作场景;
            if (!捕获需求动作位置(场景服务_, 世界树根场景_, m.依据.场景节点,
                m.依据.存在节点, x.执行主体, m.动作节点, CA, protection) || CA != x.动作场景)
                世界I64组合故障(L"需求核心已发表但动作场景前提变化");
            for (const auto n : {D, s, m.依据.特征节点}) protection.push_back(读取组合完整保护(n));
            const auto dynamic = 动态服务_.获取动态(D);
            const auto post = 状态服务_.获取状态(s);
            const auto act = 动态服务_.获取动态(m.动作节点);
            const auto ds = 场景服务_.查询动态列表(m.依据.场景节点);
            const auto ss = 场景服务_.查询状态列表(m.依据.场景节点);
            if (!dynamic || dynamic->种类 != 新动态种类::原子 || dynamic->主题存在节点 != m.依据.存在节点
                || dynamic->状态节点组 != std::vector<稳定编码>{*m.依据.前状态节点, s}
                || std::count(ds.begin(), ds.end(), D) != 1 || std::count(ss.begin(), ss.end(), s) != 1
                || !post || post->来源实例特征节点 != m.依据.特征节点 || post->被描述存在节点 != m.依据.存在节点
                || post->强时间 != time || !act || act->动作时间 != std::optional<新状态强时间>{x.动作时间}
                || !act->动作定义节点 || !act->动作来源节点
                || act->动作目标存在节点 != m.依据.存在节点 || act->动作目标特征节点 != m.依据.特征节点)
                世界I64组合故障(L"需求动作结果关联前事实不一致");
            protection.push_back(读取组合完整保护(*act->动作定义节点));
            protection.push_back(读取组合完整保护(*act->动作来源节点));
            基础节点组追加请求 expected;
            expected.预期联合节点组 = std::move(protection);
            std::sort(expected.预期联合节点组.begin(), expected.预期联合节点组.end(),
                [](const auto& a, const auto& b) { return a.结构.节点.编码 < b.结构.节点.编码; });
            for (std::size_t i = 1; i < expected.预期联合节点组.size(); ++i)
                if (expected.预期联合节点组[i-1].结构.节点.编码 == expected.预期联合节点组[i].结构.节点.编码
                    && !组合快照相同(expected.预期联合节点组[i-1], expected.预期联合节点组[i]))
                    世界I64组合故障(L"需求已发表但动作结果组合快照冲突");
            expected.预期联合节点组.erase(std::unique(expected.预期联合节点组.begin(), expected.预期联合节点组.end(),
                [](const auto& a, const auto& b) { return a.结构.节点.编码 == b.结构.节点.编码; }), expected.预期联合节点组.end());
            const auto sealed = 全局基础数据集.封存原子追加片段(expected);
            if (sealed.状态 != 基础节点组追加状态::已完成 || !sealed.片段
                || 全局基础数据集.原子追加封存片段组({*sealed.片段}).状态 != 基础节点组追加状态::已完成)
                世界I64组合故障(L"需求已发表但动作结果位置保护变化");
            // 只在本需求专用路径允许合法祖先CA→结果C；公共同场景wrapper保持不变。
            change.动作关联结果 = 动态服务_.关联动作结果(m.动作节点, D, 新动作结果关系类型::导致变化);
            if (*change.动作关联结果 != 新动态操作状态::已完成 && *change.动作关联结果 != 新动态操作状态::无变化) 世界I64组合故障(L"需求动作结果未关联");
            // 正式owner只修改A/D；若位置等其它前提并发漂移，保留已发表事实并工程中止。
            for (const auto& snapshot : expected.预期联合节点组) {
                const auto node = snapshot.结构.节点.编码;
                if (node != m.动作节点 && node != D
                    && !组合快照相同(snapshot, 读取组合完整保护(node)))
                    世界I64组合故障(L"需求动作结果已关联但场景前提变化");
            }
        }
        const auto actual = 状态服务_.获取状态(s);
        if (!actual || actual->来源实例特征节点 != m.依据.特征节点 || actual->被描述存在节点 != m.依据.存在节点
            || actual->固定准确值 != 新特征准确值{m.新需求节点} || actual->强时间 != time) 世界I64组合故障(L"需求后S读回不符");
        change.状态 = 同值 || m.依据.前状态节点 ? 新世界特征变化状态::已完成 : 新世界特征变化状态::已生成状态但无可连接前状态;
        特征服务_.结束顶层需求引用更新(*x.特征准备); x.已结束 = true;
        return {S::已完成, std::move(change), std::move(receipt)};
    } catch (...) { 世界I64组合故障(L"需求引用联合提交派生工程异常"); }
}

新需求特征事实核验结果 新_世界树类::核验需求特征发布事实(const 新需求特征事实核验输入& in) const noexcept {
    using S = 新需求特征事实核验状态;
    try {
        if (!已初始化_ || !有效(in.场景节点) || !有效(in.主体存在节点)
            || !有效(in.新特征节点) || !有效(in.当前需求节点)) return {};
        const bool first = in.用途 == 新需求特征事实用途::首次状态;
        const bool migration = in.用途 == 新需求特征事实用途::旧集合迁移;
        const bool migratedState = in.用途 == 新需求特征事实用途::迁移当前状态;
        if ((!first && !migration && !migratedState)
            || (first && (有效(in.原特征节点) || !in.有序来源组.empty() || !in.动作节点 || !in.实际状态节点))
            || (!first && (!有效(in.原特征节点) || in.有序来源组.empty() || in.动作节点))
            || (migration && in.实际状态节点) || (migratedState && !in.实际状态节点)) return {};
        std::vector<基础联合节点快照> protections;
        const auto capture = [&](稳定编码 n) {
            const auto p = std::find_if(protections.begin(), protections.end(), [&](const auto& s) { return s.结构.节点.编码 == n; });
            if (p == protections.end()) protections.push_back(读取组合完整保护(n));
        };
        for (const auto n : {in.场景节点, in.主体存在节点, in.新特征节点}) capture(n);
        if (!场景服务_.是场景节点(in.场景节点) || !场景服务_.存在属于场景范围(世界树根场景_, in.场景节点)) return {};
        if (in.主体存在节点 != in.场景节点 && 场景服务_.查询所属场景(in.主体存在节点) != in.场景节点) return {S::前提已变化, {}};
        const auto e = 存在服务_.获取存在(in.主体存在节点);
        const auto f = 特征服务_.获取特征(in.新特征节点);
        if (!e || !f || f->上级特征节点 || std::count(e->特征节点组.begin(), e->特征节点组.end(), in.新特征节点) != 1) return {};
        capture(f->特征概念节点);
        const auto ft = 特征服务_.捕获特征匹配定义(f->特征概念节点);
        if (!ft || ft->材料类型 != 特征概念材料物理类型::需求节点引用 || ft->比较规则 != 特征概念比较规则::需求身份精确 || ft->单位 || f->实例单位) return {};
        capture(ft->特征类型根);
        const auto scenes = 场景服务_.查询状态列表(in.场景节点);
        const auto dynamics = 场景服务_.查询动态列表(in.场景节点);
        bool actionLocationChanged = false;
        const auto state = [&](稳定编码 n, 稳定编码 source) -> std::optional<新状态信息> {
            capture(n);
            const auto s = 状态服务_.获取状态(n);
            if (!s || s->被描述存在节点 != in.主体存在节点 || s->来源实例特征节点 != source
                || s->强时间.语义 != 新状态时间语义::实例绝对UTC || std::count(scenes.begin(), scenes.end(), n) != 1) return {};
            return s;
        };
        const auto action = [&](稳定编码 n, 稳定编码 source) -> std::optional<新动态信息> {
            capture(n);
            const auto a = 动态服务_.获取动态(n);
            if (!a || a->种类 != 新动态种类::动作 || a->动作目标种类 != 新动作目标种类::普通存在
                || a->动作目标存在节点 != in.主体存在节点 || a->动作目标特征节点 != source
                || !a->动作定义节点 || !a->动作来源节点 || !a->动作时间
                || a->动作时间->语义 != 新状态时间语义::实例绝对UTC
                || (!first && std::count(dynamics.begin(), dynamics.end(), n) != 1)) return {};
            capture(a->主题存在节点); capture(*a->动作定义节点); capture(*a->动作来源节点);
            if (first) {
                auto CA = in.场景节点;
                if (!捕获需求动作位置(场景服务_, 世界树根场景_, in.场景节点,
                    in.主体存在节点, a->主题存在节点, n, CA, protections)) { actionLocationChanged = true; return {}; }
            } else if (!场景服务_.存在属于场景范围(in.场景节点, a->主题存在节点)) return {};
            return a;
        };
        if (first) {
            const auto s = state(*in.实际状态节点, in.新特征节点);
            const auto a = action(*in.动作节点, in.新特征节点);
            if (actionLocationChanged) return {S::前提已变化, {}};
            if (!s || !a || s->固定准确值 != 新特征准确值{in.当前需求节点}
                || s->强时间.纳秒 <= a->动作时间->纳秒 || !a->动作结果组.empty()) return {};
            // 首值只允许该F的唯一状态，不能拿后来任意状态补首S。
            for (const auto n : scenes) {
                if (n == s->节点) continue;
                capture(n);
                const auto other = 状态服务_.获取状态(n);
                if (!other) 世界I64组合故障(L"首需求状态列表损坏");
                if (other->被描述存在节点 == in.主体存在节点 && other->来源实例特征节点 == in.新特征节点) return {};
            }
            if (f->当前值 != std::optional<新特征准确值>{新特征准确值{in.当前需求节点}}
                || f->历史不同值 != std::vector<新特征准确值>{新特征准确值{in.当前需求节点}}) return {S::前提已变化, {}};
        } else {
            capture(in.原特征节点);
            const auto old = 特征服务_.获取特征(in.原特征节点);
            if (!old || old->上级特征节点 || !old->当前值 || std::count(e->特征节点组.begin(), e->特征节点组.end(), in.原特征节点) != 1) return {};
            capture(old->特征概念节点);
            const auto ot = 特征服务_.捕获特征匹配定义(old->特征概念节点);
            if (!ot || ot->比较规则 != 特征概念比较规则::需求集合身份判等) return {};
            capture(ot->特征类型根);
            const auto members = [&](const 新特征准确值& v) -> std::optional<std::vector<稳定编码>> {
                const auto* id = std::get_if<稳定编码>(&v); if (!id) return {};
                capture(*id);
                const auto material = 特征值服务_.获取特征值(*id);
                if (!material || material->物理类型 != 材料物理类型::U64数组) return {};
                const auto* raw = std::get_if<std::vector<std::uint64_t>>(&material->材料); if (!raw) return {};
                std::vector<稳定编码> result;
                for (const auto n : *raw) { if (!n) return {}; result.push_back(稳定编码{n}); }
                std::sort(result.begin(), result.end());
                if (std::adjacent_find(result.begin(), result.end()) != result.end()) return {};
                return result;
            };
            std::vector<std::vector<稳定编码>> prefixes{{}};
            std::vector<稳定编码> current, seenActions, seenStates;
            std::optional<std::int64_t> lastTime;
            std::optional<新状态信息> last;
            for (const auto& item : in.有序来源组) {
                if (!有效(item.需求节点) || std::find(current.begin(), current.end(), item.需求节点) != current.end()
                    || std::find(seenActions.begin(), seenActions.end(), item.动作节点) != seenActions.end()) return {};
                capture(item.需求节点);
                const auto a = action(item.动作节点, in.原特征节点);
                const auto pre = state(item.前状态节点, in.原特征节点), post = state(item.后状态节点, in.原特征节点);
                if (!a || !pre || !post || a->动作结果组.size() != 1
                    || a->动作结果组.front().类型 != 新动作结果关系类型::导致变化
                    || pre->强时间.纳秒 >= post->强时间.纳秒
                    || a->动作时间->纳秒 < pre->强时间.纳秒 || a->动作时间->纳秒 >= post->强时间.纳秒
                    || (lastTime && (pre->强时间.纳秒 < *lastTime
                        || (pre->强时间.纳秒 == *lastTime && last && pre->节点 != last->节点)))) return {};
                if (!pre->固定准确值 || !post->固定准确值) return {};
                const auto before = members(*pre->固定准确值), after = members(*post->固定准确值);
                if (!before || !after || *before != current) return {};
                auto expected = current; expected.push_back(item.需求节点); std::sort(expected.begin(), expected.end());
                if (*after != expected) return {};
                const auto d = a->动作结果组.front().结果动态节点; capture(d);
                const auto dynamic = 动态服务_.获取动态(d);
                if (!dynamic || dynamic->种类 != 新动态种类::原子 || dynamic->主题存在节点 != in.主体存在节点
                    || dynamic->状态节点组 != std::vector<稳定编码>{item.前状态节点, item.后状态节点}
                    || std::count(dynamics.begin(), dynamics.end(), d) != 1) return {};
                if (pre->特征类型概念节点 != old->特征概念节点 || post->特征类型概念节点 != old->特征概念节点) {
                    const auto ptype = 特征服务_.捕获特征匹配定义(pre->特征类型概念节点);
                    const auto qtype = 特征服务_.捕获特征匹配定义(post->特征类型概念节点);
                    if (!ptype || !qtype || ptype->特征类型根 != ot->特征类型根 || qtype->特征类型根 != ot->特征类型根) return {};
                    capture(pre->特征类型概念节点); capture(post->特征类型概念节点);
                }
                seenActions.push_back(item.动作节点); seenStates.push_back(item.前状态节点); seenStates.push_back(item.后状态节点);
                current = std::move(expected); prefixes.push_back(current); lastTime = post->强时间.纳秒; last = post;
            }
            if (!last || in.有序来源组.back().需求节点 != in.当前需求节点) return {};
            const auto oldCurrent = members(*old->当前值);
            if (!oldCurrent || *oldCurrent != current) return {S::前提已变化, {}};
            std::vector<std::vector<稳定编码>> historicalSets;
            for (const auto& v : old->历史不同值) {
                const auto m = members(v);
                if (!m || std::find(prefixes.begin(), prefixes.end(), *m) == prefixes.end()) return {};
                const auto legal = 特征服务_.按概念比较特征值(ot->特征类型根, v, v);
                if (legal.状态 != 新特征比较状态::已完成 || legal.比较值 != 10000) 世界I64组合故障(L"旧需求集合身份不可读");
                historicalSets.push_back(*m);
            }
            for (const auto& prefix : prefixes)
                if (std::find(historicalSets.begin(), historicalSets.end(), prefix) == historicalSets.end()) return {};
            // 不接受未解释的旧F状态或其他首次发布动作。
            for (const auto n : scenes) {
                capture(n); const auto s = 状态服务_.获取状态(n);
                if (!s) 世界I64组合故障(L"迁移场景状态不完整");
                if (s->被描述存在节点 == in.主体存在节点 && s->来源实例特征节点 == in.原特征节点) {
                    if (std::find(seenStates.begin(), seenStates.end(), n) == seenStates.end()) return {};
                    if (!s->固定准确值) return {};
                    const auto m = members(*s->固定准确值);
                    if (!m || std::find(prefixes.begin(), prefixes.end(), *m) == prefixes.end()) return {};
                }
            }
            for (const auto n : dynamics) {
                capture(n); const auto a = 动态服务_.获取动态(n);
                if (!a) 世界I64组合故障(L"迁移场景动作不完整");
                if (a->种类 == 新动态种类::动作 && a->动作目标存在节点 == in.主体存在节点
                    && a->动作目标特征节点 == in.原特征节点 && !a->动作结果组.empty()
                    && std::find(seenActions.begin(), seenActions.end(), n) == seenActions.end()) return {};
            }
            if (migratedState) {
                const auto s = state(*in.实际状态节点, in.新特征节点);
                if (!s || s->固定准确值 != 新特征准确值{in.当前需求节点} || s->强时间 != last->强时间
                    || f->当前值 != std::optional<新特征准确值>{新特征准确值{in.当前需求节点}}) return {};
            }
        }
        // 联合事实在一次只读快照中复核。封存片段只随消费者的实际写入提交。
        // 批读以编码排序。先按相同身份顺序排列完整快照。
        std::ranges::sort(protections,{},[](const auto& 快照){return 快照.结构.节点.编码.值;});
        std::vector<稳定编码> 保护节点;
        保护节点.reserve(protections.size());
        for (const auto& 快照 : protections) 保护节点.push_back(快照.结构.节点.编码);
        const auto 批读 = 全局基础数据集.查询节点组完整结构(保护节点);
        if (批读.状态 != 基础结构操作状态::已完成 || 批读.节点组.size() != protections.size())
            世界I64组合故障(L"需求事实保护批读失败");
        for (std::size_t i=0; i<protections.size(); ++i) {
            const auto& 当前 = 批读.节点组[i];
            if (当前.查询节点 != 保护节点[i])
                世界I64组合故障(L"需求事实保护批读定位不符");
            if (!当前.快照 || !组合快照相同(*当前.快照, protections[i])) return {S::前提已变化, {}};
        }
        基础节点组追加请求 req; req.预期联合节点组 = protections;
        const auto sealed = 全局基础数据集.封存原子追加片段(req);
        if (sealed.状态 != 基础节点组追加状态::已完成 || !sealed.片段) 世界I64组合故障(L"需求事实保护封存失败");
        新需求特征事实依据 basis{in, std::move(protections), *sealed.片段};
        return {S::已核验, 新需求特征事实凭据{std::move(basis), this}};
    } catch (...) { 世界I64组合故障(L"需求发布事实核验工程异常"); }
}

新世界特征变化结果 新_世界树类::完成需求引用迁移派生(
    const 新需求特征迁移派生凭据& source, 新特征需求引用更新准备& recovery) noexcept {
    try {
        新世界特征变化结果 out;
        const auto& b = source.依据();
        const auto token = 特征服务_.读取需求引用历史恢复准备(recovery);
        if (token.状态 != 新特征写入状态::已完成 || token.特征节点 != b.新特征节点
            || token.当前需求节点 != b.当前需求节点 || !token.核心已提交 || !token.恢复已完成)
            世界I64组合故障(L"需求迁移派生不持有同owner已完成恢复准备");
        if (!已初始化_ || !场景服务_.是场景节点(b.场景节点) || !场景服务_.存在属于场景范围(世界树根场景_, b.场景节点)) return out;
        const auto e = 存在服务_.获取存在(b.主体存在节点);
        const auto f = 特征服务_.获取特征(b.新特征节点);
        const auto t = f ? 特征服务_.捕获特征匹配定义(f->特征概念节点) : std::nullopt;
        if (!e || !f || !t || t->特征类型根 != b.需求类型根 || t->材料类型 != 特征概念材料物理类型::需求节点引用
            || t->比较规则 != 特征概念比较规则::需求身份精确 || t->单位 || f->实例单位
            || f->当前值 != std::optional<新特征准确值>{新特征准确值{b.当前需求节点}}
            || std::count(e->特征节点组.begin(), e->特征节点组.end(), b.新特征节点) != 1
            || (b.主体存在节点 != b.场景节点 && 场景服务_.查询所属场景(b.主体存在节点) != b.场景节点)) return out;
        const auto s = 状态服务_.获取状态(b.原末状态节点);
        const auto ss = 场景服务_.查询状态列表(b.场景节点);
        if (!s || s->被描述存在节点 != b.主体存在节点 || s->来源实例特征节点 != b.原特征节点
            || s->强时间.语义 != 新状态时间语义::实例绝对UTC || std::count(ss.begin(), ss.end(), b.原末状态节点) != 1) return out;
        for (const auto n : ss) {
            const auto previous = 状态服务_.获取状态(n);
            if (!previous) 世界I64组合故障(L"需求迁移已有状态不可读");
            if (previous->被描述存在节点 == b.主体存在节点 && previous->来源实例特征节点 == b.新特征节点)
                世界I64组合故障(L"需求迁移已有状态无本次直接回执，不能重建或猜测");
        }
        if (!组合快照相同(读取组合完整保护(b.新特征节点), b.新特征保护)) { out.状态 = 新世界特征变化状态::前提已变化; return out; }
        const auto checked = 全局基础数据集.原子追加封存片段组({b.来源保护片段});
        if (checked.状态 == 基础节点组追加状态::预期不符) { out.状态 = 新世界特征变化状态::前提已变化; return out; }
        if (checked.状态 != 基础节点组追加状态::已完成) 世界I64组合故障(L"需求迁移来源保护核验失败");
        // 不接受时间参数：只沿凭据指明的真实旧末状态恢复。
        const auto result = 存在服务_.完成已恢复需求引用特征变化(b.主体存在节点, b.新特征节点, b.需求类型根, b.当前需求节点, s->强时间);
        if (result.状态 != 新存在操作状态::已完成 || !result.状态结果 || !result.状态结果->状态节点) 世界I64组合故障(L"需求迁移核心已发表但状态派生失败");
        const auto n = *result.状态结果->状态节点;
        if (!组合场景挂接成功(场景服务_.添加状态(b.场景节点, n))) 世界I64组合故障(L"需求迁移状态挂接失败");
        const auto actual = 状态服务_.获取状态(n);
        if (!actual || actual->固定准确值 != 新特征准确值{b.当前需求节点} || actual->强时间 != s->强时间
            || actual->来源实例特征节点 != b.新特征节点 || actual->被描述存在节点 != b.主体存在节点) 世界I64组合故障(L"需求迁移状态读回不符");
        out.新状态节点 = n; out.特征更新结果 = 新场景特征值更新结果{新场景操作状态::已完成, result, n};
        out.状态 = 新世界特征变化状态::已生成状态但无可连接前状态;
        // publisher完成映射、完整读回后才释放recovery；这里不结束F占用。
        return out;
    } catch (...) { 世界I64组合故障(L"需求迁移派生工程异常"); }
}

struct 新世界I64组合准备::实现 final {
    const 新_世界树类* 所有者 = nullptr;
    std::thread::id 线程 = std::this_thread::get_id();
    新世界I64组合请求 请求;
    新世界I64组合准备材料 材料;
    新特征信息 原特征;
    稳定编码 特征类型根;
    std::optional<新状态信息> 前状态;
    std::optional<新动态信息> 动作;
    bool 已完成 = false;

    void 核对线程() const noexcept {
        if (线程 != std::this_thread::get_id())
            世界I64组合故障(L"世界组合准备不能跨线程移动、读取、提交或析构。");
    }
    void 核对可释放() const noexcept {
        核对线程();
        if (!已完成) 世界I64组合故障(L"组合准备尚未完整提交，不得丢弃或覆盖已发表现场。");
    }
};

新世界I64组合准备::新世界I64组合准备(std::unique_ptr<实现> 内容) noexcept
    : 实现_(std::move(内容)) {}

新世界I64组合准备::~新世界I64组合准备() noexcept {
    if (实现_) 实现_->核对可释放();
}

新世界I64组合准备::新世界I64组合准备(新世界I64组合准备&& 其它) noexcept {
    if (其它.实现_) 其它.实现_->核对线程();
    实现_ = std::move(其它.实现_);
}

新世界I64组合准备& 新世界I64组合准备::operator=(新世界I64组合准备&& 其它) noexcept {
    if (实现_) 实现_->核对线程();
    if (其它.实现_) 其它.实现_->核对线程();
    if (this != &其它) {
        if (实现_) 实现_->核对可释放();
        实现_ = std::move(其它.实现_);
    }
    return *this;
}

struct 新世界引用集合组合准备::实现 final {
    const 新_世界树类* 所有者 = nullptr;
    std::thread::id 线程 = std::this_thread::get_id();
    新世界引用集合组合准备材料 材料;
    新世界引用集合更新依据 依据;
    std::vector<基础联合节点快照> 本次新增保护组;
    新动态信息 动作;
    新状态信息 前状态;
    bool 已消费 = false;
    bool 核心已发布 = false;
    bool 已完成 = false;
    void 核对线程() const noexcept {
        if (线程 != std::this_thread::get_id()) 世界I64组合故障(L"集合组合准备不能跨线程使用");
    }
    void 核对释放() const noexcept {
        核对线程();
        if (核心已发布 && !已完成) 世界I64组合故障(L"集合核心已发布但尚未完成派生");
    }
};
新世界引用集合组合准备::新世界引用集合组合准备(std::unique_ptr<实现> 内容) noexcept
    : 实现_(std::move(内容)) {}
新世界引用集合组合准备::新世界引用集合组合准备(新世界引用集合组合准备&& 其它) noexcept {
    if (其它.实现_) 其它.实现_->核对线程();
    实现_ = std::move(其它.实现_);
}
新世界引用集合组合准备& 新世界引用集合组合准备::operator=(新世界引用集合组合准备&& 其它) noexcept {
    if (实现_) 实现_->核对释放();
    if (其它.实现_) 其它.实现_->核对线程();
    if (this != &其它) 实现_ = std::move(其它.实现_);
    return *this;
}
新世界引用集合组合准备::~新世界引用集合组合准备() noexcept {
    if (实现_) 实现_->核对释放();
}

新世界引用集合依据读取结果 新_世界树类::读取存在引用集合更新依据(
    稳定编码 场景, 稳定编码 存在, 稳定编码 特征) const noexcept {
    try {
        新世界引用集合依据读取结果 结果;
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !场景服务_.是场景节点(场景)
            || !场景服务_.存在属于场景范围(世界树根场景_, 场景)
            || (存在 != 场景 && 场景服务_.查询所属场景(存在) != std::optional<稳定编码>{场景}))
            return 结果;
        const auto E = 存在服务_.获取存在(存在);
        const auto 完整F = 特征服务_.捕获引用集合更新保护(特征);
        if (完整F.状态 == 新特征引用集合保护状态::前提已变化)
            return {新世界引用集合组合状态::前提已变化, {}};
        if (完整F.状态 != 新特征引用集合保护状态::已读取 || !完整F.信息)
            世界I64组合故障(L"集合完整特征依据读取失败");
        const auto F = 特征服务_.获取特征(特征);
        if (!E || !F || F->上级特征节点 || !F->当前值
            || std::find(E->特征节点组.begin(), E->特征节点组.end(), 特征) == E->特征节点组.end())
            return 结果;
        const auto 定义 = 特征服务_.捕获特征匹配定义(F->特征概念节点);
        const auto* 材料节点 = std::get_if<稳定编码>(&*F->当前值);
        if (!定义 || (定义->比较规则 != 特征概念比较规则::需求集合身份判等 && 定义->比较规则 != 特征概念比较规则::存在集合身份判等) || !材料节点)
            return 结果;
        const auto 材料 = 特征值服务_.获取特征值(*材料节点);
        const auto* 数组 = 材料 ? std::get_if<std::vector<std::uint64_t>>(&材料->材料) : nullptr;
        if (!数组) 世界I64组合故障(L"集合当前准确材料不可读");
        const auto 合法 = 特征服务_.按概念比较特征值(定义->特征类型根, *F->当前值, *F->当前值);
        if (合法.状态 != 新特征比较状态::已完成 || 合法.比较值 != 10000)
            世界I64组合故障(L"集合当前值成员不合法");
        std::vector<稳定编码> 节点组{场景, 存在, 特征};
        std::sort(节点组.begin(), 节点组.end());
        节点组.erase(std::unique(节点组.begin(), 节点组.end()), 节点组.end());
        const auto 快照 = 全局基础数据集.查询节点组完整结构(节点组);
        if (快照.状态 != 基础结构操作状态::已完成 || 快照.节点组.size() != 节点组.size())
            世界I64组合故障(L"集合更新依据完整读取失败");
        新世界引用集合更新依据 依据;
        依据.特征完整保护组 = 完整F.信息->完整保护组;
        依据.场景节点 = 场景; 依据.存在节点 = 存在; 依据.特征节点 = 特征;
        依据.类型根 = 定义->特征类型根; 依据.旧准确材料节点 = *材料节点;
        for (const auto n : *数组) 依据.旧成员组.push_back(稳定编码{n});
        std::sort(依据.旧成员组.begin(), 依据.旧成员组.end());
        依据.旧成员组.erase(std::unique(依据.旧成员组.begin(), 依据.旧成员组.end()), 依据.旧成员组.end());
        for (const auto& 项 : 快照.节点组) {
            if (!项.快照) return {新世界引用集合组合状态::前提已变化, {}};
            if (项.查询节点 == 特征) 依据.特征保护 = *项.快照;
            else 依据.定位保护组.push_back(*项.快照);
        }
        if (特征服务_.获取特征(特征) != F || 存在服务_.获取存在(存在) != E
            || 特征服务_.捕获特征匹配定义(F->特征概念节点) != 定义)
            return {新世界引用集合组合状态::前提已变化, {}};
        for (const auto& 项 : 依据.定位保护组)
            if (!组合快照相同(项, 读取组合完整保护(项.结构.节点.编码)))
                return {新世界引用集合组合状态::前提已变化, {}};
        if (!组合快照相同(依据.特征保护, 读取组合完整保护(特征)))
            return {新世界引用集合组合状态::前提已变化, {}};
        for (const auto& 项 : 依据.特征完整保护组)
            if (!组合快照相同(项, 读取组合完整保护(项.结构.节点.编码)))
                return {新世界引用集合组合状态::前提已变化, {}};
        结果.状态 = 新世界引用集合组合状态::已读取; 结果.依据 = std::move(依据);
        return 结果;
    } catch (...) { 世界I64组合故障(L"读取集合更新依据遇到工程异常"); }
}

新世界引用集合准备结果 新_世界树类::准备存在引用集合改变(
    const 新世界引用集合组合请求& 请求) noexcept {
    try {
        using S = 新世界引用集合组合状态;
        新世界引用集合准备结果 结果;
        auto 原 = 请求.预期依据;
        auto 当前 = 读取存在引用集合更新依据(原.场景节点, 原.存在节点, 原.特征节点);
        const auto 同依据 = [&](const 新世界引用集合更新依据& a) {
            if (a.类型根 != 原.类型根 || a.旧准确材料节点 != 原.旧准确材料节点
                || a.旧成员组 != 原.旧成员组 || !组合快照相同(a.特征保护, 原.特征保护)
                || a.定位保护组.size() != 原.定位保护组.size()
                || a.特征完整保护组.size() != 原.特征完整保护组.size()) return false;
            for (std::size_t i = 0; i < a.定位保护组.size(); ++i)
                if (!组合快照相同(a.定位保护组[i], 原.定位保护组[i])) return false;
            for (std::size_t i = 0; i < a.特征完整保护组.size(); ++i)
                if (!组合快照相同(a.特征完整保护组[i], 原.特征完整保护组[i])) return false;
            return true;
        };
        if (当前.状态 != S::已读取 || !当前.依据 || !同依据(*当前.依据)) {
            结果.状态 = S::前提已变化; return 结果;
        }
        if (!有效(请求.动作定义节点) || !有效(请求.动作来源节点)
            || !全局基础数据集.查询节点(请求.动作定义节点)
            || !全局基础数据集.查询节点(请求.动作来源节点)
            || !场景服务_.存在属于场景范围(原.场景节点, 请求.执行主体节点)) return 结果;
        const auto 根定义 = 特征概念服务_.获取特征概念(原.类型根);
        if (根定义 && 根定义->比较规则 == 特征概念比较规则::存在集合身份判等) {
            std::vector<基础联合节点快照> 旧依据;
            const auto 加入依据 = [&](const 基础联合节点快照& 项) {
                const auto 位置 = std::find_if(旧依据.begin(), 旧依据.end(),
                    [&](const auto& 已有) { return 已有.结构.节点.编码 == 项.结构.节点.编码; });
                if (位置 != 旧依据.end()) return 组合快照相同(*位置, 项);
                旧依据.push_back(项);
                return true;
            };
            if (!加入依据(原.特征保护)) return {S::前提已变化, {}};
            for (const auto& 项 : 原.定位保护组)
                if (!加入依据(项)) return {S::前提已变化, {}};
            for (const auto& 项 : 原.特征完整保护组)
                if (!加入依据(项)) return {S::前提已变化, {}};
            auto 保护 = 特征概念服务_.准备存在集合材料保护(
                原.类型根, 请求.新准确材料节点, 特征值服务_, 旧依据);
            if (保护.状态 == 特征概念规则状态::前提已变化)
                return {S::前提已变化, {}};
            if (保护.状态 != 特征概念规则状态::已完成 || !保护.凭据)
                世界I64组合故障(L"集合准备未取得正式成员保护凭据");
            const auto 推进 = 特征概念服务_.消费存在集合保护依据(std::move(*保护.凭据));
            if (推进.状态 == 特征概念规则状态::前提已变化)
                return {S::前提已变化, {}};
            if (推进.状态 != 特征概念规则状态::已完成
                || 推进.推进后依据.size() != 旧依据.size())
                世界I64组合故障(L"集合保护依据推进未返回完整结果");
            // 只接受FC凭据证明的自身增量，不用当前快照替换调用方原依据。
            for (const auto& 旧 : 旧依据) {
                if (std::count_if(推进.推进后依据.begin(), 推进.推进后依据.end(),
                    [&](const auto& 项) { return 项.结构.节点.编码 == 旧.结构.节点.编码; }) != 1)
                    世界I64组合故障(L"集合保护依据推进身份缺失或重复");
            }
            const auto 应用推进 = [&](基础联合节点快照& 项) {
                项 = *std::find_if(推进.推进后依据.begin(), 推进.推进后依据.end(),
                    [&](const auto& 新项) { return 新项.结构.节点.编码 == 项.结构.节点.编码; });
            };
            应用推进(原.特征保护);
            for (auto& 项 : 原.定位保护组) 应用推进(项);
            for (auto& 项 : 原.特征完整保护组) 应用推进(项);
            当前 = 读取存在引用集合更新依据(原.场景节点, 原.存在节点, 原.特征节点);
            if (当前.状态 != S::已读取 || !当前.依据 || !同依据(*当前.依据))
                return {S::前提已变化, {}};
        }
        const auto 比较 = 特征服务_.按概念比较特征值(原.类型根,
            新特征准确值{原.旧准确材料节点}, 新特征准确值{请求.新准确材料节点});
        if (比较.状态 != 新特征比较状态::已完成) 世界I64组合故障(L"集合准备新材料不合法");
        if (比较.比较值 == 10000) return 结果;
        auto 内容 = std::make_unique<新世界引用集合组合准备::实现>();
        内容->所有者 = this;
        auto& m = 内容->材料;
        m.场景节点 = 原.场景节点; m.存在节点 = 原.存在节点; m.特征节点 = 原.特征节点;
        m.前准确材料节点 = 原.旧准确材料节点; m.后准确材料节点 = 请求.新准确材料节点;
        std::vector<新事实追加保护增量> 回执组;
        const auto 应用回执 = [&](基础联合节点快照& 预期) {
            const auto 节点 = 预期.结构.节点.编码;
            const auto 加入 = [](auto& 组, const auto& 项) {
                const auto it = std::find_if(组.begin(), 组.end(), [&](const auto& a) { return a.编码 == 项.编码; });
                if (it != 组.end()) {
                    if (*it != 项) 世界I64组合故障(L"本次追加回执身份冲突");
                } else 组.push_back(项);
                std::sort(组.begin(), 组.end(), [](const auto& a, const auto& b) { return a.编码 < b.编码; });
            };
            for (const auto& 回执 : 回执组) {
                for (const auto& f : 回执.新增字段组) {
                    if (f.所属节点 == 节点) 加入(预期.结构.字段组, f);
                    const auto* 引用 = std::get_if<稳定编码>(&f.内容);
                    if (引用 && *引用 == 节点) 加入(预期.入向字段组, f);
                }
                for (const auto& r : 回执.新增外部关系组) {
                    if (r.源节点 == 节点) 加入(预期.出向外部关系组, r);
                    if (r.目标节点 == 节点) 加入(预期.入向外部关系组, r);
                }
                for (const auto& 修改 : 回执.字段变化组) {
                    if (修改.修改前.所属节点 != 节点) continue;
                    auto it = std::find(预期.结构.字段组.begin(), 预期.结构.字段组.end(), 修改.修改前);
                    if (it == 预期.结构.字段组.end()) return false;
                    *it = 修改.修改后;
                }
            }
            return true;
        };
        const auto 允许自有增量 = [&](const 基础联合节点快照& 新, 基础联合节点快照 预期) {
            if (!应用回执(预期)) return false;
            return 组合快照相同(新, 预期);
        };
        const auto 刷新 = [&]() {
            auto 读 = 读取存在引用集合更新依据(原.场景节点, 原.存在节点, 原.特征节点);
            if (读.状态 != S::已读取 || !读.依据) return false;
            const auto& a = *读.依据;
            if (a.旧准确材料节点 != 原.旧准确材料节点 || a.旧成员组 != 原.旧成员组
                || a.类型根 != 原.类型根 || !允许自有增量(a.特征保护, 原.特征保护)
                || a.定位保护组.size() != 原.定位保护组.size()) return false;
            for (std::size_t i = 0; i < a.定位保护组.size(); ++i)
                if (!允许自有增量(a.定位保护组[i], 原.定位保护组[i])) return false;
            if (a.特征完整保护组.size() != 原.特征完整保护组.size()) return false;
            for (std::size_t i = 0; i < a.特征完整保护组.size(); ++i)
                if (!允许自有增量(a.特征完整保护组[i], 原.特征完整保护组[i])) return false;
            std::vector<基础联合节点快照> 新节点保护;
            for (const auto& 回执 : 回执组) for (const auto n : 回执.新建节点组) {
                基础联合节点快照 预期;
                预期.结构.节点.编码 = n;
                if (!应用回执(预期)) return false;
                if (!组合快照相同(读取组合完整保护(n), 预期)) return false;
                新节点保护.push_back(std::move(预期));
            }
            内容->本次新增保护组 = std::move(新节点保护);
            内容->依据 = std::move(*读.依据); return true;
        };
        bool 有效结构 = false;
        auto 前 = 查找最近同类型状态(原.场景节点, 原.存在节点, 原.类型根, 有效结构);
        if (!有效结构) 世界I64组合故障(L"集合前状态列表不完整");
        if (!前 || 前->固定准确值 != 新特征准确值{原.旧准确材料节点}) {
            新事实追加保护增量 取样增量, 挂接增量;
            const auto 取样 = 存在服务_.建立当前引用集合特征状态(
                原.存在节点, 原.特征节点, 原.类型根, 原.旧准确材料节点, 读取组合真实时间(), 取样增量);
            if (取样.状态结果 && 取样.状态结果->状态节点) {
                结果.已取样前状态节点 = *取样.状态结果->状态节点;
                if (!组合场景挂接成功(场景服务_.添加状态(原.场景节点, *结果.已取样前状态节点, 挂接增量)))
                    世界I64组合故障(L"集合真实前状态挂接失败");
                回执组.push_back(std::move(取样增量));
                回执组.push_back(std::move(挂接增量));
            }
            if (!刷新()) { 结果.状态 = S::前提已变化; return 结果; }
            if (取样.状态 != 新存在操作状态::已完成 || !结果.已取样前状态节点)
                世界I64组合故障(L"集合当前取样未完成");
            前 = 状态服务_.获取状态(*结果.已取样前状态节点);
        }
        if (!前 || 前->来源实例特征节点 != 原.特征节点
            || 前->固定准确值 != 新特征准确值{原.旧准确材料节点})
            世界I64组合故障(L"集合前状态读回不符");
        if (!刷新()) { 结果.状态 = S::前提已变化; return 结果; }
        const auto 时间 = 读取组合真实时间();
        if (时间.纳秒 < 前->强时间.纳秒) 世界I64组合故障(L"集合动作时间倒退");
        if (请求.既有动作节点) {
            const auto& 动作 = *请求.既有动作节点;
            const auto 已有 = 动态服务_.获取动态(动作);
            const auto 场景动态 = 场景服务_.查询动态列表(原.场景节点);
            if (!已有 || 已有->种类 != 新动态种类::动作 || !已有->动作时间
                || 已有->动作时间->语义 != 新状态时间语义::实例绝对UTC
                || 已有->动作时间->纳秒 < 前->强时间.纳秒
                || 已有->动作时间->纳秒 > 时间.纳秒
                || 已有->主题存在节点 != 请求.执行主体节点
                || 已有->动作定义节点 != 请求.动作定义节点
                || 已有->动作来源节点 != 请求.动作来源节点
                || 已有->动作目标种类 != 新动作目标种类::普通存在
                || 已有->动作目标存在节点 != 原.存在节点
                || 已有->动作目标特征节点 != 原.特征节点
                || !已有->动作结果组.empty()
                || std::count(场景动态.begin(), 场景动态.end(), 动作) != 1)
                return {S::前提已变化, {}, {}};
            结果.已发生动作节点 = 动作;
        } else {
            新事实追加保护增量 动作增量, 动作挂接增量;
            const auto 动作 = 动态服务_.建立动作动态({请求.执行主体节点,
                请求.动作定义节点, 请求.动作来源节点, 原.存在节点, 原.特征节点, 时间}, 动作增量);
            if (动作.状态 != 新动态操作状态::已完成 || !动作.动态节点)
                世界I64组合故障(L"集合动作未新建，不能重放旧动作");
            结果.已发生动作节点 = *动作.动态节点;
            if (!组合场景挂接成功(场景服务_.添加动态(原.场景节点, *动作.动态节点, 动作挂接增量)))
                世界I64组合故障(L"集合动作挂接失败");
            回执组.push_back(std::move(动作增量));
            回执组.push_back(std::move(动作挂接增量));
            if (!刷新()) { 结果.状态 = S::前提已变化; return 结果; }
        }
        const auto 动作信息 = 动态服务_.获取动态(*结果.已发生动作节点);
        if (!动作信息 || 动作信息->种类 != 新动态种类::动作
            || 动作信息->主题存在节点 != 请求.执行主体节点
            || 动作信息->动作定义节点 != 请求.动作定义节点
            || 动作信息->动作来源节点 != 请求.动作来源节点
            || !动作信息->动作时间
            || (!请求.既有动作节点 && 动作信息->动作时间 != 时间)
            || 动作信息->动作目标种类 != 新动作目标种类::普通存在
            || 动作信息->动作目标任务虚拟存在
            || 动作信息->动作目标存在节点 != 原.存在节点
            || 动作信息->动作目标特征节点 != 原.特征节点 || !动作信息->动作结果组.empty())
            世界I64组合故障(L"集合动作正式读回不符");
        内容->动作 = *动作信息; 内容->前状态 = *前;
        m.动作节点 = *结果.已发生动作节点; m.前状态节点 = 前->节点;
        m.核心时间 = 读取组合真实时间(); m.特征保护 = 内容->依据.特征保护;
        结果.状态 = S::已准备;
        结果.准备 = 新世界引用集合组合准备{std::move(内容)};
        return 结果;
    } catch (...) { 世界I64组合故障(L"集合准备遇到工程异常，保留真实取样与动作"); }
}

新世界引用集合组合准备材料 新_世界树类::读取存在引用集合组合准备(
    const 新世界引用集合组合准备& 准备) const noexcept {
    if (!准备.实现_) 世界I64组合故障(L"读取集合准备为空");
    准备.实现_->核对线程();
    if (准备.实现_->所有者 != this) 世界I64组合故障(L"集合准备owner不符");
    return 准备.实现_->材料;
}

新世界引用集合组合结果 新_世界树类::提交存在引用集合改变并形成动态(
    新世界引用集合组合准备& 准备, const 基础封存追加片段& 附加) noexcept {
    return 提交引用集合改变内部(准备, &附加);
}
新世界引用集合组合结果 新_世界树类::提交存在引用集合改变并形成动态(
    新世界引用集合组合准备& 准备) noexcept {
    return 提交引用集合改变内部(准备, nullptr);
}
新世界引用集合组合结果 新_世界树类::提交引用集合改变内部(
    新世界引用集合组合准备& 准备, const 基础封存追加片段* 附加) noexcept {
    try {
        using S = 新世界引用集合组合状态;
        if (!准备.实现_) 世界I64组合故障(L"集合提交缺少准备");
        auto& 内容 = *准备.实现_; 内容.核对线程();
        if (内容.所有者 != this || 内容.已消费) 世界I64组合故障(L"集合准备重复消费或owner不符");
        内容.已消费 = true;
        const auto& m = 内容.材料;
        const auto 当前 = 读取存在引用集合更新依据(m.场景节点, m.存在节点, m.特征节点);
        if (当前.状态 != S::已读取 || !当前.依据
            || 当前.依据->旧准确材料节点 != m.前准确材料节点
            || !组合快照相同(当前.依据->特征保护, m.特征保护)
            || 当前.依据->定位保护组.size() != 内容.依据.定位保护组.size())
            return {S::前提已变化, {}, {}};
        for (std::size_t i = 0; i < 内容.依据.定位保护组.size(); ++i)
            if (!组合快照相同(当前.依据->定位保护组[i], 内容.依据.定位保护组[i]))
                return {S::前提已变化, {}, {}};
        if (当前.依据->特征完整保护组.size() != 内容.依据.特征完整保护组.size())
            return {S::前提已变化, {}, {}};
        for (std::size_t i = 0; i < 内容.依据.特征完整保护组.size(); ++i)
            if (!组合快照相同(当前.依据->特征完整保护组[i], 内容.依据.特征完整保护组[i]))
                return {S::前提已变化, {}, {}};
        for (const auto& 项 : 内容.本次新增保护组)
            if (!组合快照相同(读取组合完整保护(项.结构.节点.编码), 项))
                return {S::前提已变化, {}, {}};
        if (动态服务_.获取动态(m.动作节点) != std::optional<新动态信息>{内容.动作}
            || 状态服务_.获取状态(m.前状态节点) != std::optional<新状态信息>{内容.前状态})
            return {S::前提已变化, {}, {}};
        auto F准备 = 特征服务_.准备顶层引用集合更新(m.特征节点, m.后准确材料节点);
        if (F准备.状态 == 新特征I64准备状态::预期已变化
            || F准备.状态 == 新特征I64准备状态::联合更新占用)
            return {S::前提已变化, {}, {}};
        if (F准备.状态 != 新特征I64准备状态::已准备 || !F准备.准备)
            世界I64组合故障(L"集合特征核心准备异常");
        // F准备取得自身完整保护后再次核验调用方旧依据，防止准备窗口覆盖竞争写。
        if (!组合快照相同(读取组合完整保护(m.特征节点), m.特征保护)) {
            特征服务_.取消顶层引用集合更新(*F准备.准备);
            return {S::前提已变化, {}, {}};
        }
        for (const auto& 项 : 内容.依据.特征完整保护组) {
            if (!组合快照相同(读取组合完整保护(项.结构.节点.编码), 项)) {
                特征服务_.取消顶层引用集合更新(*F准备.准备);
                return {S::前提已变化, {}, {}};
            }
        }
        const auto 提交 = 特征服务_.提交顶层引用集合更新(*F准备.准备,
            附加 ? std::vector<基础封存追加片段>{*附加} : std::vector<基础封存追加片段>{});
        if (提交.状态 == 基础节点组追加状态::预期不符) {
            特征服务_.取消顶层引用集合更新(*F准备.准备);
            return {S::前提已变化, {}, {}};
        }
        if (提交.状态 != 基础节点组追加状态::已完成
            || 提交.附加片段回执组.size() != (附加 ? 1u : 0u)
            || (附加 && !提交.附加片段回执组.front().对应片段(*附加)))
            世界I64组合故障(L"集合与需求来源联合发布失败");
        内容.核心已发布 = true;
        const auto F结果 = 特征服务_.完成顶层引用集合更新(*F准备.准备);
        if (F结果.状态 != 新特征写入状态::已完成 || !F结果.当前值已改变)
            世界I64组合故障(L"集合已发布但历史聚合收尾失败");
        auto 后时间 = 读取组合真实时间();
        const auto 截止 = std::chrono::steady_clock::now() + std::chrono::seconds(1);
        for (;;) {
            if (后时间.纳秒 < 内容.前状态.强时间.纳秒
                || 后时间.纳秒 < m.核心时间.纳秒 || 后时间.纳秒 < 内容.动作.动作时间->纳秒)
                世界I64组合故障(L"集合后状态真实时间倒退");
            if (后时间.纳秒 > 内容.前状态.强时间.纳秒
                && 后时间.纳秒 > 内容.动作.动作时间->纳秒) break;
            if (std::chrono::steady_clock::now() >= 截止)
                世界I64组合故障(L"集合后状态真实时钟在一秒内未推进");
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            后时间 = 读取组合真实时间();
        }
        const auto E结果 = 存在服务_.完成已提交引用集合特征变化(
            m.存在节点, m.特征节点, F结果, 内容.依据.类型根, m.后准确材料节点, 后时间);
        if (E结果.状态 != 新存在操作状态::已完成 || !E结果.状态结果 || !E结果.状态结果->状态节点)
            世界I64组合故障(L"集合已发表但存在概念或后状态未完成");
        const auto 后S = *E结果.状态结果->状态节点;
        if (!组合场景挂接成功(场景服务_.添加状态(m.场景节点, 后S)))
            世界I64组合故障(L"集合后状态挂接失败");
        新世界动态发布结果 D结果;
        D结果.动态建立结果 = 动态服务_.建立原子动态(m.存在节点, m.前状态节点, 后S);
        if (D结果.动态建立结果->状态 != 新动态操作状态::已完成 || !D结果.动态建立结果->动态节点)
            世界I64组合故障(L"集合真实变化动态未完成");
        const auto D = *D结果.动态建立结果->动态节点;
        D结果.场景挂接结果 = 场景服务_.添加动态(m.场景节点, D);
        if (!组合场景挂接成功(*D结果.场景挂接结果)) 世界I64组合故障(L"集合动态挂接失败");
        D结果.概念处理结果 = 动态概念抽象服务_.处理新动态(D);
        if (!动态概念处理成功(D结果.概念处理结果->状态)) 世界I64组合故障(L"集合动态概念处理失败");
        switch (D结果.概念处理结果->状态) {
        case 新动态概念自动抽象状态::已采用已有概念:
            D结果.状态 = 新世界动态发布状态::已完成并采用已有概念; break;
        case 新动态概念自动抽象状态::已形成并采用上位概念:
            D结果.状态 = 新世界动态发布状态::已完成并形成上位概念; break;
        case 新动态概念自动抽象状态::已是聚合概念:
            D结果.状态 = 新世界动态发布状态::已完成且已有聚合概念; break;
        default: D结果.状态 = 新世界动态发布状态::已完成并保留实例概念; break;
        }
        const auto 关联 = 动态服务_.关联动作结果(m.动作节点, D, 新动作结果关系类型::导致变化);
        if (关联 != 新动态操作状态::已完成 && 关联 != 新动态操作状态::无变化)
            世界I64组合故障(L"集合动作结果关联失败");
        const auto 动作 = 动态服务_.获取动态(m.动作节点);
        const auto 动态 = 动态服务_.获取动态(D);
        const auto 状态 = 状态服务_.获取状态(后S);
        if (!动作 || 动作->动作结果组 != std::vector<新动作结果关联>{{新动作结果关系类型::导致变化, D}}
            || !动态 || 动态->主题存在节点 != m.存在节点
            || 动态->状态节点组 != std::vector<稳定编码>{m.前状态节点, 后S}
            || !状态 || 状态->来源实例特征节点 != m.特征节点
            || 状态->固定准确值 != 新特征准确值{m.后准确材料节点})
            世界I64组合故障(L"集合动作动态状态完整读回失败");
        const auto D组 = 场景服务_.查询动态列表(m.场景节点);
        const auto S组 = 场景服务_.查询状态列表(m.场景节点);
        if (std::count(D组.begin(), D组.end(), D) != 1 || std::count(D组.begin(), D组.end(), m.动作节点) != 1
            || std::count(S组.begin(), S组.end(), 后S) != 1 || std::count(S组.begin(), S组.end(), m.前状态节点) != 1)
            世界I64组合故障(L"集合场景组织完整读回失败");
        新世界特征变化结果 变化;
        变化.状态 = 新世界特征变化状态::已完成;
        变化.前状态节点 = m.前状态节点; 变化.新状态节点 = 后S;
        变化.特征更新结果 = 新场景特征值更新结果{新场景操作状态::已完成, E结果, 后S};
        变化.动态发布结果 = std::move(D结果); 变化.动作关联结果 = 关联;
        特征服务_.结束顶层引用集合更新(*F准备.准备);
        内容.已完成 = true;
        return {S::已完成, std::move(变化), 附加
            ? std::optional<基础片段发布回执>{提交.附加片段回执组.front()} : std::nullopt};
    } catch (...) { 世界I64组合故障(L"集合组合发布或派生发生工程异常，保留真实事实"); }
}

bool 新世界动态发布结果::成功() const noexcept {
    return 状态 == 新世界动态发布状态::已完成并保留实例概念
        || 状态 == 新世界动态发布状态::已完成并采用已有概念
        || 状态 == 新世界动态发布状态::已完成并形成上位概念
        || 状态 == 新世界动态发布状态::已完成且已有聚合概念;
}

bool 新世界动作发布结果::成功() const noexcept {
    return 状态 == 新世界动作发布状态::已完成
        || 状态 == 新世界动作发布状态::精确重复;
}

新_世界树类::新_世界树类()
    : 特征值服务_(全局基础数据集),
      特征服务_(特征值服务_, 特征概念服务_),
      二次特征概念服务_(特征概念服务_, 特征值服务_),
      二次特征服务_(特征服务_, 二次特征概念服务_),
      存在概念服务_(特征概念服务_),
      词服务_(语言服务_),
      动态概念服务_(
          特征概念服务_, 特征值服务_, 二次特征概念服务_, &存在概念服务_),
      名称关系服务_(词服务_, 特征概念服务_, 存在概念服务_, 动态概念服务_, 二次特征概念服务_),
      状态服务_(特征服务_),
      存在服务_(特征服务_, 存在概念服务_, 状态服务_),
      动态服务_(
          状态服务_, 动态概念服务_, 存在服务_, 二次特征服务_, 特征概念服务_),
      场景服务_(
          世界树根场景_, 存在服务_, 状态服务_, 动态服务_),
      因果服务_(状态服务_,动态服务_,存在服务_,存在概念服务_,特征概念服务_,
          动态概念服务_,特征值服务_,场景服务_,this),
      动态特征抽取服务_(
          动态服务_, 状态服务_, 二次特征服务_, 动态概念服务_, 二次特征概念服务_, 特征概念服务_),
      动态概念抽象服务_(
          动态服务_, 动态概念服务_, 二次特征概念服务_,
          动态特征抽取服务_) {
    特征概念服务_.装配存在引用读取接口(存在服务_);
    特征服务_.装配存在引用读取接口(存在服务_);
    // CONCEPT-INFO-MEMBERSHIP：存在引用值域比较经三态归属判定，需与引用读取同时装配。
    特征服务_.装配存在成员身份读取接口(存在服务_);
}

新_世界树类::~新_世界树类() = default;

namespace {
抽象整体状态 核抽象调用绑定(const 方法参数场景& s,const 新_任务类& 任务,
    稳定编码 x,稳定编码 工作场景,std::vector<基础联合节点快照>& proof) {
    using S=抽象整体状态;
    using R=特征概念规则状态;
    稳定编码 t{},d{};
    std::optional<稳定编码> passive;
    // 普通执行没有表达窗口。由 X 的冻结需求和采用组织核归属，逐层回到 T 的当前执行位。
    const auto owner=任务.读取关系执行冻结需求保护(x,t,d,passive,proof);
    const auto failure=[](R r) {
        if (r==R::资源失败) return S::资源失败;
        if (r==R::内部不一致) return S::结构不一致;
        if (r==R::前提已变化) return S::前提变化;
        return S::拒绝;
    };
    if (owner!=R::已完成) return failure(owner);
    std::set<稳定编码> visited;
    auto current=x;
    std::optional<稳定编码> child;
    for (;;) {
        if (!visited.insert(current).second) return S::结构不一致;
        const auto step=任务.获取执行实例(current);
        if (!step || step->节点!=current || step->状态!=新任务执行状态::执行中 ||
            step->任务节点!=t || step->执行服务需求!=d || !step->本能采用)
            return S::前提变化;
        if (!child && (step->方法节点!=s.方法节点() ||
            step->本能采用->参数绑定组!=s.全部角色绑定() ||
            step->本能采用->执行分支节点!=s.执行分支节点())) return S::前提变化;
        if (child && (step->组合步骤执行组.empty() || step->组合步骤执行组.back()!=child ||
            std::ranges::count(step->组合步骤执行组,*child)!=1)) return S::前提变化;
        if (!step->所属组合执行) break;
        if (!step->冻结调用步骤) return S::结构不一致;
        child=current;
        current=*step->所属组合执行;
        std::vector<基础联合节点快照> p;
        稳定编码 parentT{},parentD{};
        const auto read=任务.读取关系执行冻结需求保护(current,parentT,parentD,passive,p);
        if (read!=R::已完成) return failure(read);
        if (parentT!=t || parentD!=d) return S::拒绝;
        for (auto& n:p) proof.push_back(std::move(n));
    }
    std::optional<稳定编码> latest;
    std::vector<基础联合节点快照> tp;
    const auto read=任务.读取关系任务最近执行保护(t,latest,tp);
    if (read!=R::已完成) return failure(read);
    if (latest!=current) return S::前提变化;
    for (std::uint32_t i=1;i<=s.全部角色绑定().size();++i) {
        const auto* arg=s.查询参数(i);
        if (!arg || !有效(arg->信息节点)) return S::拒绝;
        std::optional<新方法参数角色绑定> frozen;
        const auto status=任务.读取执行参数绑定保护(x,i,{},frozen,proof);
        if (status==R::资源失败) return S::资源失败;
        if (status==R::内部不一致) return S::结构不一致;
        if (status!=R::已完成 || !frozen || frozen->有序引用!=*arg ||
            (i==1 && frozen->世界场景节点!=工作场景)) return S::前提变化;
    }
    return 抽象材料加工::合并保护(proof,std::move(tp));
}
}

// 本次执行之外不能用一组任意节点构造可计材料。授权保护由本次用途提供，
// 整体、成员、类别、计量口径分别回到场景和原前提读取。
抽象整体状态 新_世界树类::合入计量范围(const 接收需求认知服务& 认知,
    const 整体调用依据& 依据,稳定编码 原工作,抽象材料加工& 结果) {
    using S=抽象整体状态;
    using L=新语言含义采用状态;
    if (!依据.原整体 || !有效(原工作) || !有效(依据.场景) || !有效(依据.结果类型)
        || 依据.范围与授权保护.empty()) return S::拒绝;
    for (const auto id:{依据.描述材料,依据.范围材料,*依据.原整体,原工作}) {
        if (!有效(id) || std::ranges::none_of(依据.范围与授权保护,
            [&](const auto& p){return p.结构.节点.编码==id;})) return S::拒绝;
    }
    auto source=认知.读取定量假设构造依据(依据.前提);
    if (source.前提.状态==L::前提已变化) return S::前提变化;
    if (source.前提.状态==L::资源失败) return S::资源失败;
    if (source.前提.状态!=L::已采用 || !source.前提.读据 || !source.零特征存在根
        || !std::holds_alternative<存在概念信息>(source.类别)) return S::拒绝;
    const auto& h=*source.前提.读据;
    const auto* n=std::get_if<std::int64_t>(&h.数量.准确值);
    if (!n || *n<0 || h.来源!=依据.前提 || std::get<存在概念信息>(source.类别).节点!=h.类别
        || 语言服务_.读取离散数量类型(h.数量.单位)!=h.数量.类型) return S::拒绝;
    auto& proof=source.前提.完整保护;
    proof.insert(proof.end(),依据.范围与授权保护.begin(),依据.范围与授权保护.end());
    const 新_场景类::整体依据 q{依据.场景,原工作,依据.结果类型,
        h.来源.键.接收消息节点,h.来源.采用含义节点,h.类别,*source.零特征存在根,
        h.假设出现,h.量化出现,h.归类出现,*n};
    稳定编码 root{};
    {
        std::lock_guard lock(新世界树互斥);
        if (!已初始化_ || !有效(抽象世界根_)) return S::拒绝;
        root=抽象世界根_;
    }
    新_场景类 view(root,存在服务_,状态服务_,动态服务_);
    // 原确数只证明是否已展开齐，不传给计数。部分展开不可作为全体。
    auto check=view.读取抽象整体(q,依据.原整体,q.总数,proof);
    if (check.状态==S::已读取) return S::未绑定;
    if (check.状态!=S::已满足) return check.状态;
    return 结果.合入({q.场景,check.整体,q.消息,q.前提,check.首次调用,q.类别,
        h.数量.类型,h.数量.单位,原工作,依据.描述材料,依据.范围材料,std::move(check.成员)},std::move(proof));
}


// 数量为执行中的临时值。只有调用方在同一读据下交付并独读目标特征，才形成正式结果。
抽象整体状态 新_世界树类::核取本次对象数(const 方法参数场景& s,const 新_任务类& 任务,
    稳定编码 动作,抽象材料加工& 材料,std::optional<std::int64_t>& 值,bool& 跨范围重叠) {
    using S=抽象整体状态;
    using R=特征概念规则状态;
    using T=新方法参数信息类型;
    值.reset();
    跨范围重叠=false;
    if (!有效(动作) || 材料.来源_.empty() ||
        s.用途()!=新方法参数场景用途::执行 || s.全部角色绑定().size()!=4) return S::拒绝;
    const auto x=新_本能函数管理类::读取本次执行实例(s);
    if (!x || !有效(*x)) return S::拒绝;
    const auto& head=材料.来源_.front();

    std::vector<基础联合节点快照> proof;
    const auto bound=核抽象调用绑定(s,任务,*x,head.工作场景,proof);
    if (bound!=S::已读取) return bound;
    const auto* w=s.查询参数(1);
    const auto* f=s.查询参数(2);
    const auto* group=s.查询参数(3);
    const auto* actor=s.查询参数(4);
    if (w->信息类型!=T::存在 || f->信息类型!=T::特征 || group->信息类型!=T::存在 ||
        actor->信息类型!=T::存在 || w->信息节点==group->信息节点 || w->信息节点==actor->信息节点)
        return S::拒绝;
    const auto 已绑定范围=group->信息节点;
    if (已绑定范围!=head.整体 || 材料.来源_.size()!=1) {
        // 只接受冻结执行明确选择的共同范围，且每组原构造必须确实引用此范围。
        if (已绑定范围!=head.工作场景) return S::未绑定;
        std::vector<稳定编码> 已选;
        for (const auto& part:材料.来源_) {
            if (part.范围材料!=已绑定范围) return S::未绑定;
            const 稳定编码 原参[]={part.原工作,part.描述材料,part.范围材料};
            for (std::uint32_t i=1;i<=3;++i) {
                std::optional<新方法参数角色绑定> 绑定;
                const auto r=任务.读取执行参数绑定保护(part.首次调用,i,{},绑定,proof);
                if (r==R::资源失败) return S::资源失败;
                if (r==R::内部不一致) return S::结构不一致;
                if (r==R::前提已变化) return S::前提变化;
                if (r!=R::已完成 || !绑定 || !绑定->有序引用 ||
                    绑定->有序引用->信息节点!=原参[i-1] ||
                    (i==1 && 绑定->世界场景节点!=part.工作场景)) return S::拒绝;
            }
            已选.push_back(part.整体);
        }
        if (!新_场景类::核对直属整体范围(已绑定范围,已选,材料.保护_)) return S::未绑定;
    }
    const auto feature=s.读取绑定特征(f->信息节点);
    if (!feature || feature->节点!=f->信息节点 || feature->上级特征节点 ||
        feature->特征概念节点!=head.数量类型 || (feature->实例单位 && *feature->实例单位!=head.单位))
        return S::拒绝;
    const auto owner=存在服务_.获取存在(w->信息节点);
    if (!owner || std::ranges::count(owner->特征节点组,f->信息节点)!=1) return S::拒绝;
    新动态信息 a;
    std::vector<基础联合节点快照> actionProof;
    const auto read=动态服务_.读取动作身份字段保护(动作,a,actionProof);
    if (read==R::资源失败) return S::资源失败;
    if (read==R::内部不一致) return S::结构不一致;
    if (read!=R::已完成 || a.动作来源节点!=*x || a.动作定义节点!=s.方法节点() ||
        a.主题存在节点!=actor->信息节点 || a.动作目标存在节点!=w->信息节点 ||
        a.动作目标特征节点!=f->信息节点 || a.动作目标种类!=新动作目标种类::普通存在) return S::拒绝;
    auto& guards=材料.保护_;
    for (const auto id:{w->信息节点,f->信息节点,已绑定范围})
        if (std::ranges::none_of(guards,[&](const auto& p){return p.结构.节点.编码==id;})) return S::拒绝;
    for (auto& p:actionProof) proof.push_back(std::move(p));
    const auto verified=抽象材料加工::合并保护(guards,std::move(proof));
    if (verified!=S::已读取) return verified;
    return 材料.按对象计数(值,跨范围重叠);
}


bool 新_世界树类::核验抽象工作位置(稳定编码 场景,稳定编码 工作,稳定编码 F,
    std::vector<基础联合节点快照>& proof) {
    // 执行所有者已核实执行主体所在场景。这里只读核对结果位置，不移动执行主体。
    std::vector<基础联合节点快照> p;
    const auto roots=新_全局根类::完整读回(&p);
    if (roots.状态==全局根操作状态::资源失败) throw std::bad_alloc{};
    if (roots.状态!=全局根操作状态::已完成) return false;
    稳定编码 root{};
    for (const auto& entry:roots.挂接组) {
        if (entry.登记键!=static_cast<std::int64_t>(世界类型登记键::抽象)) continue;
        if (有效(root)) return false;
        root=entry.世界根节点;
    }
    if (!有效(root)||场景==root||工作==场景) return false;
    新_场景类 view(root,存在服务_,状态服务_,动态服务_);
    auto batch=view.读取指定场景范围保护(场景);
    if (batch.范围.状态==新场景范围成员读取状态::资源失败) throw std::bad_alloc{};
    if (batch.范围.状态!=新场景范围成员读取状态::已完成 || batch.范围.根场景节点!=root ||
        !batch.范围.直接父场景节点) return false;
    const auto& rows=batch.范围.场景成员组;
    const auto home=std::ranges::find(rows,场景,&新场景范围成员项::场景节点);
    if (home==rows.end() || std::ranges::count(home->直接成员存在组,工作)!=1) return false;
    const auto owner=存在服务_.获取存在(工作);
    if (!owner || std::ranges::count(owner->特征节点组,F)!=1) return false;
    const auto status=抽象材料加工::合并保护(p,std::move(batch.完整保护));
    if (status==抽象整体状态::资源失败) throw std::bad_alloc{};
    if (status!=抽象整体状态::已读取) return false;
    proof.insert(proof.end(),p.begin(),p.end());
    return true;
}

namespace {
// 由同一动作声明派生方法角色，不创建尚未通过学习验证的配对。
新方法知识建立请求 计数规格(新_世界树类& world) {
    auto owners=world.获取事实服务引用();
    新方法知识建立请求 q;
    q.行为=新方法行为::改变;
    抽象材料加工::声明计数(owners,[&](const char*,const char*,const 动作概念定义& d){
        const auto E=*d.作用目标.存在概念节点;
        const auto F=*d.目标特征类型概念节点;
        q.方法头.作用存在概念组={E};
        q.方法头.涉及特征类型概念组={F};
        q.方法头.可能结果概念组={F};
        q.登记结果组={{1,std::nullopt,F}};
        auto& cond=q.初始必要条件.emplace().条件;
        cond.关系规则=新方法项关系规则::全部成立;
        for (const auto& role:d.参数规格组) {
            const auto& spec=*role.有序规格;
            q.参数规格组.emplace_back().有序规格=spec;
            if (spec.信息类型==新方法参数信息类型::特征) continue;
            auto& obj=cond.条件项组.emplace_back();
            obj.参数序号=spec.序号;
            obj.存在概念节点=spec.范围概念节点;
            for (const auto type:spec.必需特征类型组) {
                auto& ft=cond.条件项组.emplace_back();
                ft.参数序号=spec.序号;
                ft.特征类型概念节点=type;
            }
        }
    });
    return q;
}
}

抽象整体状态 新_世界树类::取得计数范围(const 方法参数场景& s,const 新_任务类& tasks,
    const 接收需求认知服务& cogn,稳定编码 x,新_场景类& view,稳定编码 scene,抽象材料加工& material) {
    using S=抽象整体状态;
    using R=特征概念规则状态;
    const auto W=s.查询参数(1)->信息节点;
    const auto F=s.查询参数(2)->信息节点;
    const auto source=s.查询参数(3)->信息节点;
    std::vector<基础联合节点快照> proof;
    const auto b=核抽象调用绑定(s,tasks,x,scene,proof);
    if (b!=S::已读取) return b;
    const auto run=tasks.获取执行实例(x);
    if (!run || run->结果获取方案.目标组.size()!=1) return S::未绑定;
    const auto& goal=run->结果获取方案.目标组.front();
    if (goal.作用对象节点!=W || goal.实际特征节点!=F || !goal.动作前明确无值 ||
        goal.动作前准确值 || !goal.必须出现 || goal.特征类型根概念节点!=语言服务_.读取共同离散数量类型())
        return S::拒绝;
    auto dest=特征服务_.读取特征完整保护(F);
    if (dest.状态==新特征完整读取状态::资源失败) return S::资源失败;
    if (!dest.信息 || dest.信息->特征类型根!=goal.特征类型根概念节点 ||
        dest.信息->特征.上级特征节点 || dest.信息->特征.当前值) return S::前提变化;
    // 不自动聚合的首值只能写在已持有的类型根上，专属投影不得因计数改型。
    using P=新存在顶层特征定位状态;
    auto owner=存在服务_.读取存在顶层特征定位保护(W);
    if (owner.状态==P::资源失败) return S::资源失败;
    if (owner.状态==P::前提已变化 || owner.状态==P::存在不存在) return S::前提变化;
    if (owner.状态==P::结构不一致) return S::结构不一致;
    if (owner.状态!=P::已读取 || !owner.信息 ||
        std::ranges::count(owner.信息->顶层特征节点组,F)!=1 ||
        dest.信息->特征.特征概念节点!=dest.信息->特征类型根) return S::拒绝;
    const auto projection=存在概念服务_.获取存在概念(owner.信息->专属存在概念节点);
    if (!projection || projection->对应存在节点!=W ||
        std::ranges::count(projection->特征组,存在概念特征项{dest.信息->特征类型根,dest.信息->特征类型根})!=1)
        return S::前提变化;
    auto complete=抽象材料加工::合并保护(proof,std::move(owner.完整保护));
    if (complete!=S::已读取) return complete;
    complete=抽象材料加工::合并保护(proof,std::move(dest.信息->完整保护组));
    if (complete!=S::已读取) return complete;
    std::vector<新_场景类::整体来源定位> rows;
    complete=view.读取计量范围来源(scene,source,W,rows,proof);
    if (complete!=S::已读取) return complete;
    for (const auto& row:rows) {
        // 正式首次构造执行给出描述和范围。当前调用不能自行选择另一个来源。
        std::array<稳定编码,3> ids{};
        for (std::uint32_t i=1;i<=3;++i) {
            std::optional<新方法参数角色绑定> role;
            const auto read=tasks.读取执行参数绑定保护(row.首次调用,i,{},role,proof);
            if (read==R::资源失败) return S::资源失败;
            if (read==R::内部不一致) return S::结构不一致;
            if (read!=R::已完成 || !role || !role->有序引用 ||
                (i==1 && role->世界场景节点!=scene)) return S::未绑定;
            ids[i-1]=role->有序引用->信息节点;
        }
        if (ids[0]!=row.工作 || (source==scene && ids[2]!=scene)) return S::拒绝;
        const auto birth=tasks.获取执行实例(row.首次调用);
        if (!birth || birth->结果获取方案.目标组.size()!=1) return S::未绑定;
        const auto& origin=birth->结果获取方案.目标组.front();
        if (origin.作用对象节点!=row.工作) return S::拒绝;
        auto ref=特征服务_.读取特征完整保护(origin.实际特征节点);
        if (ref.状态==新特征完整读取状态::资源失败) return S::资源失败;
        if (!ref.信息 || ref.信息->特征类型根!=origin.特征类型根概念节点 ||
            ref.信息->特征.当前值!=新特征准确值{row.整体}) return S::前提变化;
        complete=抽象材料加工::合并保护(proof,std::move(ref.信息->完整保护组));
        if (complete!=S::已读取) return complete;
        const auto read=语言服务_.读取采用含义(row.前提,特征服务_);
        if (read.状态==新语言含义采用状态::资源失败) return S::资源失败;
        if (read.状态!=新语言含义采用状态::已采用 || !read.信息 ||
            read.信息->来源.接收消息节点!=row.消息) return S::未绑定;
        const auto inputs=全局基础数据集.查询节点组完整结构({ids[1],ids[2]});
        if (inputs.状态==基础结构操作状态::资源失败) return S::资源失败;
        if (inputs.状态!=基础结构操作状态::已完成) return S::前提变化;
        for (const auto& n:inputs.节点组) {
            if (!n.快照) return S::前提变化;
            proof.push_back(*n.快照);
        }
        整体调用依据 q{};
        q.场景=scene;
        q.原整体=row.整体;
        q.结果类型=origin.特征类型根概念节点;
        q.描述材料=ids[1];
        q.范围材料=ids[2];
        q.前提={read.信息->来源,row.前提};
        q.范围与授权保护=proof;
        const auto joined=合入计量范围(cogn,q,row.工作,material);
        if (joined!=S::已读取) return joined;
    }
    return S::已读取;
}

抽象整体状态 新_世界树类::交付计量首值(新_场景类& view,稳定编码 scene,稳定编码 W,
    稳定编码 F,std::int64_t value,抽象材料加工& material,稳定编码& state) {
    using S=抽象整体状态;
    using A=基础节点组追加状态;
    using P=新特征I64准备状态;
    if (value<0 || material.来源_.empty() || material.保护_.empty() || 有效(state)) return S::拒绝;
    const auto ft=material.来源_.front().数量类型;
    const auto sceneBinding=view.取得场景状态参与绑定(scene);
    const auto stateBinding=状态服务_.取得特征状态构造绑定();
    const auto now=读取组合真实时间();
    const auto checked=[](A a) {
        return a==A::预期不符 ? S::前提变化 : a==A::资源失败 ? S::资源失败 : S::结构不一致;
    };
    // 仅限本次新结果。来源及动作证据和首状态挂接与 F 一起提交。
    基础节点组追加请求 extra;
    extra.预期联合节点组=material.保护_;
    auto p=特征服务_.准备特征当前值组({{F,新特征准确值{value},false}});
    if (p.状态==P::资源失败) return S::资源失败;
    if (p.状态==P::联合更新占用 || p.状态==P::预期已变化 || p.状态==P::特征不存在) return S::前提变化;
    if (p.状态!=P::已准备 || !p.准备) return S::结构不一致;
    auto& batch=*p.准备;
    if (特征服务_.读取准备原当前值(batch,F)) return S::前提变化;
    const auto candidate=特征服务_.读取准备当前值候选(batch,F);
    auto first=状态服务_.准备特征状态(stateBinding,candidate,W,now,std::move(extra));
    const auto sealed=view.封存场景状态挂接(sceneBinding,std::move(first));
    if (sealed.封存.状态!=A::已完成 || !sealed.封存.片段) return checked(sealed.封存.状态);
    if (新_本能函数管理类::本次停止已请求()) return S::未绑定;
    const auto commit=特征服务_.提交特征当前值组(batch,{*sealed.封存.片段});
    if (commit.状态!=A::已完成) return checked(commit.状态);
    const auto applied=特征服务_.完成特征当前值组(batch);
    特征服务_.结束特征当前值组(batch);
    if (commit.附加片段回执组.size()!=1 || !commit.附加片段回执组.front().对应片段(*sealed.封存.片段)
        || applied.项结果组.size()!=1 || applied.项结果组.front().first!=F
        || !applied.项结果组.front().second.当前值已改变) return S::发布待核;
    const auto& ids=commit.附加片段回执组.front().新节点组();
    if (sealed.状态槽>=ids.size()) return S::发布待核;
    state=ids[sealed.状态槽];
    const auto actual=状态服务_.获取状态(state);
    const auto field=特征服务_.读取特征完整保护(F);
    if (!actual || actual->被描述存在节点!=W || actual->来源实例特征节点!=F ||
        actual->特征类型概念节点!=ft || actual->固定准确值!=新特征准确值{value} ||
        !field.信息 || field.信息->特征类型根!=ft || field.信息->特征.当前值!=actual->固定准确值 ||
        std::ranges::count(view.查询状态列表(scene),state)!=1) return S::发布待核;
    return S::已满足;
}

新本能函数本次条件结果对 新_本能函数集::计数(const 方法参数场景& s) noexcept {
    using S=抽象整体状态;
    using R=新本能函数执行状态;
    using T=新方法参数信息类型;
    新本能函数本次条件结果对 r;
    auto& out=r.结果;
    const auto fail=[&](S st) {
        if (st==S::结构不一致) throw std::logic_error("count input or publication invariant failed");
        if (!out.动作动态节点) out.状态=st==S::资源失败 ? R::资源失败 :
            st==S::拒绝 ? R::入口拒绝 : R::条件未具备;
    };
    try {
        const auto ctx=新_本能函数管理类::租用计数端口();
        if (!ctx) {out.状态=R::依赖未装配;return r;}
        auto& world=ctx->世界;
        const std::string key(新本能函数登记名_计数);
        if (s.用途()==新方法参数场景用途::登记) {
            if (!s.全部角色绑定().empty()) return r;
            const auto q=计数规格(world);
            const auto reg=ctx->方法.确保本能方法登记(key,q);
            if (!reg.方法节点) throw std::logic_error("count declaration rejected: "+std::to_string(int(reg.状态)));
            const auto m=ctx->方法.获取方法(*reg.方法节点);
            if (!m || m->本能函数登记名!=key || m->参数规格组!=q.参数规格组 || m->方法头!=q.方法头 ||
                m->登记结果组!=q.登记结果组 || m->行为!=q.行为 || !m->初始必要条件)
                throw std::logic_error("count method readback mismatch");
            out.状态=R::已按合同返回;
            return r;
        }
        const auto x=新_本能函数管理类::读取本次执行实例(s);
        if (!x || s.用途()!=新方法参数场景用途::执行 || !s.使用治理对象读取接口(ctx->任务) ||
            s.全部角色绑定().size()!=4 || ctx->方法.查询本能登记(key).方法节点!=s.方法节点()) return r;
        const auto* dest=s.查询参数(1);
        const auto* field=s.查询参数(2);
        const auto* src=s.查询参数(3);
        const auto* who=s.查询参数(4);
        if (!dest || !field || !src || !who || dest->信息类型!=T::存在 || field->信息类型!=T::特征 ||
            src->信息类型!=T::存在 || who->信息类型!=T::存在 || who->信息节点!=ctx->自我 ||
            dest->信息节点==src->信息节点 || dest->信息节点==who->信息节点) return r;
        const auto W=dest->信息节点,F=field->信息节点;
        const auto run=ctx->任务.获取执行实例(*x);
        if (!run || run->方法节点!=s.方法节点()) return r;
        r.条件.执行分支节点=s.执行分支节点();
        const auto previous=world.动态服务_.按来源查询动作(*x);
        if (previous.状态==新动态操作状态::资源失败) throw std::bad_alloc{};
        if (previous.状态==新动态操作状态::结构不一致) throw std::logic_error("ambiguous count action history");
        const auto started=[&](稳定编码 a){
            out.动作动态节点=a;
            out.状态=R::动作结果未知;
            out.动作阶段=新本能函数动作阶段::结果未知;
            out.结果取得状态=新本能函数结果取得状态::部分取得;
        };
        if (previous.动作) {started(previous.动作->节点);return r;}
        if (run->普通动作节点) {started(*run->普通动作节点);return r;}
        if (previous.状态!=新动态操作状态::已完成) return r;
        std::optional<稳定编码> scene;
        for (const auto& b:s.全部角色绑定()) {
            if (!b.有序引用) return r;
            auto& c=r.条件.参数角色组.emplace_back();
            c.有序引用=b.有序引用;
            c.世界场景节点=b.世界场景节点;
            if (b.有序引用->序号==1) scene=b.世界场景节点;
            if (b.有序引用->序号==2) c.实际特征组.push_back({F,std::nullopt});
        }
        if (!scene) return r;
        稳定编码 root{};
        {
            std::lock_guard lock(新世界树互斥);
            if (!world.已初始化_ || !有效(world.抽象世界根_)) return r;
            root=world.抽象世界根_;
        }
        新_场景类 view(root,world.存在服务_,world.状态服务_,world.动态服务_);
        const auto position=world.场景服务_.查询所属场景(ctx->自我);
        if (!position) return r;
        抽象材料加工 before;
        const auto prepared=world.取得计数范围(s,ctx->任务,ctx->认知,*x,view,*scene,before);
        if (prepared!=S::已读取) {fail(prepared);return r;}
        if (新_本能函数管理类::本次停止已请求()) {out.状态=R::工程停止;return r;}
        const auto issued=world.建立动作动态(*position,{ctx->自我,s.方法节点(),*x,W,F,读取组合真实时间()});
        if (!issued.动作建立结果 || !issued.动作建立结果->动态节点) {
            out.状态=R::动作执行失败; return r;
        }
        const auto a=*issued.动作建立结果->动态节点;
        if (issued.状态==新世界动作发布状态::动作挂接失败) {
            out.状态=R::动作执行失败;
            return r;
        }
        started(a);
        if (issued.状态!=新世界动作发布状态::已完成) return r;
        const auto linked=ctx->任务.记录本能动作身份(run->任务节点,*x,a,world.动态服务_);
        if (linked!=新任务操作状态::已修改 && linked!=新任务操作状态::精确重复) return r;
        // A 和 X 的入向字段已有变化。重读全部授权，确保没有换组或换成员。
        抽象材料加工 actual;
        const auto after=world.取得计数范围(s,ctx->任务,ctx->认知,*x,view,*scene,actual);
        if (after!=S::已读取) {fail(after);return r;}
        if (actual.来源_!=before.来源_ || 新_本能函数管理类::本次停止已请求()) return r;
        std::optional<std::int64_t> count;
        bool overlap=false;
        const auto got=world.核取本次对象数(s,ctx->任务,a,actual,count,overlap);
        if (got!=S::已读取 || !count || *count<0) {fail(got);return r;}
        稳定编码 state{};
        const auto published=world.交付计量首值(view,*scene,W,F,*count,actual,state);
        if (有效(state)) out.已形成状态节点组.push_back(state);
        if (published!=S::已满足) {fail(published);return r;}
        out.建议观察特征节点组.push_back(F);
        out.状态=R::已按合同返回;
        out.动作阶段=新本能函数动作阶段::已按函数合同返回;
        out.结果取得状态=新本能函数结果取得状态::已取得;
    } catch (const std::bad_alloc&) {
        if (!out.动作动态节点) out.状态=R::资源失败;
    } catch (基础节点组追加状态 st) {
        if (!out.动作动态节点) out.状态=st==基础节点组追加状态::资源失败 ? R::资源失败 : R::入口拒绝;
    } catch (const std::exception& e) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"计数",L"计数执行或登记不一致，保留已有事实。",e.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"计数",L"计数出现未解释的工程异常。");
    }
    return r;
}

抽象整体读回 新_世界树类::执行抽象整体(const 方法参数场景& s,const 新_任务类& 任务,
    const 接收需求认知服务& 认知,const 整体调用依据& 依据) {
    using S=抽象整体状态;

    using L=新语言含义采用状态;
    const auto x=新_本能函数管理类::读取本次执行实例(s);
    if (!x || !有效(*x) || s.用途()!=新方法参数场景用途::执行 ||
        s.全部角色绑定().size()!=3 || 依据.范围与授权保护.empty()) return {};
    const auto* work=s.查询参数(1);
    const auto* description=s.查询参数(2);
    const auto* scope=s.查询参数(3);
    if (!work || !description || !scope || work->信息类型!=新方法参数信息类型::存在
        || description->信息节点!=依据.描述材料 || scope->信息节点!=依据.范围材料) return {};
    for (const auto n:{依据.描述材料,依据.范围材料}) {
        if (!有效(n) || std::ranges::none_of(依据.范围与授权保护,
            [&](const auto& p){return p.结构.节点.编码==n;})) return {};
    }
    std::vector<基础联合节点快照> proof;
    const auto bound=核抽象调用绑定(s,任务,*x,依据.场景,proof);
    if (bound!=S::已读取) return {bound};
    proof.insert(proof.end(),依据.范围与授权保护.begin(),依据.范围与授权保护.end());
    auto source=认知.读取定量假设构造依据(依据.前提);
    if (source.前提.状态==L::前提已变化) return {S::前提变化};
    if (source.前提.状态==L::资源失败) return {S::资源失败};
    if (source.前提.状态!=L::已采用 || !source.前提.读据 || !source.零特征存在根
        || !std::holds_alternative<存在概念信息>(source.类别)) return {};
    const auto& h=*source.前提.读据;
    const auto* n=std::get_if<std::int64_t>(&h.数量.准确值);
    if (!n || *n<0 || h.来源!=依据.前提 || std::get<存在概念信息>(source.类别).节点!=h.类别
        || 语言服务_.读取离散数量类型(h.数量.单位)!=h.数量.类型) return {};
    for (auto& p:source.前提.完整保护) proof.push_back(std::move(p));
    const auto run=任务.获取执行实例(*x);
    if (!run || run->结果获取方案.目标组.size()!=1) return {S::未绑定};
    const auto& goal=run->结果获取方案.目标组.front();
    if (goal.作用对象节点!=work->信息节点 || goal.特征类型根概念节点!=依据.结果类型
        || goal.取值位置!=特征取值位置::当前值 || !goal.必须出现 || !有效(goal.实际特征节点)) return {};
    if (!依据.原整体 && (!goal.动作前明确无值 || goal.动作前准确值)) return {};
    if (依据.原整体 && (goal.动作前明确无值 || !goal.动作前准确值
        || *goal.动作前准确值!=新特征准确值{*依据.原整体})) return {};
    if (!核验抽象工作位置(依据.场景,work->信息节点,goal.实际特征节点,proof)) return {S::前提变化};
    const 新_场景类::整体依据 q{依据.场景,work->信息节点,依据.结果类型,
        h.来源.键.接收消息节点,h.来源.采用含义节点,h.类别,*source.零特征存在根,
        h.假设出现,h.量化出现,h.归类出现,*n,goal.实际特征节点};
    稳定编码 root{};
    {
        std::lock_guard lock(新世界树互斥);
        if (!已初始化_ || !有效(抽象世界根_)) return {};
        root=抽象世界根_;
    }
    新_场景类 view(root,存在服务_,状态服务_,动态服务_);
    auto out=view.发表抽象整体(q,*x,依据.时间,依据.原整体,依据.需分辨,std::move(proof));
    if (out.状态!=S::已发表) return out;
    // 发表改变了来源入向边。必须重新取得原关系读据，再从场景、存在、特征和状态独读。
    try {
        auto after=认知.读取定量假设构造依据(依据.前提);
        if (after.前提.状态!=L::已采用 || !after.前提.读据 ||
            after.零特征存在根!=source.零特征存在根) return {S::发布待核};
        const auto& b=*after.前提.读据;
        if (b.用途!=h.用途 || b.来源!=h.来源 || b.原文材料!=h.原文材料 || b.提出者!=h.提出者 || b.受话者!=h.受话者
            || b.语言场景!=h.语言场景 || b.类别!=h.类别 || b.假设出现!=q.假设 || b.量化出现!=q.量化
            || b.归类出现!=q.归类 || b.数量.单位!=h.数量.单位 || b.数量.类型!=h.数量.类型
            || std::get_if<std::int64_t>(&b.数量.准确值)==nullptr
            || std::get<std::int64_t>(b.数量.准确值)!=*n) return {S::发布待核};
        auto check=view.读取抽象整体(q,out.整体,依据.需分辨,after.前提.完整保护);
        std::sort(out.成员.begin(),out.成员.end());
        if (check.状态!=S::已满足 || check.整体!=out.整体 || check.引用特征!=out.引用特征
            || check.首状态!=out.首状态 || check.首次调用!=out.首次调用 || check.成员!=out.成员)
            return {S::发布待核};
        check.状态=S::已发表;
        return check;
    } catch (const std::bad_alloc&) { return {S::发布待核}; }
      catch (const std::length_error&) { return {S::发布待核}; }
}

新世界初始化结果 新_世界树类::准备抽象世界() noexcept {
    using W = 新世界初始化状态;
    using G = 全局根操作状态;
    using S = 新场景操作状态;
    constexpr auto 键 = 世界类型登记键::抽象;
    std::lock_guard 锁(新世界树互斥);
    if (!已初始化_) return {};
    const auto old = 新_全局根类::完整读回();
    if (old.状态 != G::已完成 || !old.全局根节点)
        return {old.状态 == G::资源失败 ? W::资源失败 : W::结构不一致};
    bool attached = false;
    for (const auto& item : old.挂接组) {
        if (item.登记键 != static_cast<std::int64_t>(键)) continue;
        if (attached || item.世界根节点 == 世界树根场景_ ||
            (有效(抽象世界根_) && 抽象世界根_ != item.世界根节点)) return {W::结构不一致};
        抽象世界根_ = item.世界根节点;
        attached = true;
    }
    新_场景类 view(抽象世界根_,存在服务_,状态服务_,动态服务_);
    // 挂接失败保留私有根定位，重入只补挂同一根。未经完整核验不向调用方交付。
    const auto r = view.建立根场景();
    if (r.状态 == S::资源失败) return {W::资源失败};
    if ((r.状态 != S::已完成 && r.状态 != S::无变化) ||
        !r.场景节点 || *r.场景节点 != 抽象世界根_ || !r.专属存在概念节点)
        return {W::结构不一致};
    const auto bind = 新_全局根类::挂接世界根(键,抽象世界根_);
    if (bind == G::资源失败) return {W::资源失败};
    if ((bind != G::已完成 && bind != G::无变化) || (attached && bind != G::无变化) ||
        view.获取根场景() != r.场景节点) return {W::结构不一致};
    return {bind == G::已完成 ? W::已完成 : W::无变化,r.场景节点,r.专属存在概念节点};
}

新世界初始化结果 新_世界树类::初始化() noexcept {
    新世界初始化结果 结果;
    try {
        std::lock_guard 锁(新世界树互斥);
        const auto 映射全局根状态 = [](全局根操作状态 状态) noexcept {
            return 状态 == 全局根操作状态::资源失败
                ? 新世界初始化状态::资源失败 : 新世界初始化状态::根场景建立失败;
        };
        constexpr std::array<结构键内部::键定义, 1> 归属键{{
            {"HY-Ego/6220/自我原场景字段/v1", &自我原场景字段}
        }};
        if (!结构键内部::绑定字段键(全局基础数据集, 归属键)) {
            结果.状态 = 新世界初始化状态::结构不一致;
            return 结果;
        }
        const auto 全局根 = 世界挂接内部::定位既有世界根(世界类型登记键::现实, 世界树根场景_);
        if (全局根 != 全局根操作状态::已完成) {
            结果.状态 = 映射全局根状态(全局根);
            return 结果;
        }
        // 名称全集会反读既有正式定义、词条范围和指代来源，须先装回各所有者的读口。
        const auto 绑定名称前提 = [&] {
            if (!有效(世界树根场景_)) return true;
            存在概念服务_.装配词条读取(词服务_);
            return 语言服务_.初始化语言知识结构() == 新语言知识状态::已完成
                && 存在概念服务_.初始化指代定义结构() == 指代定义结构状态::已就绪
                && 存在概念服务_.建立或取得正式概念身份范围().信息.has_value();
        };
        const auto 核对 = [](bool 完成, const wchar_t* 领域) {
            if (!完成) (void)记录运行日志(L"现实世界树", L"依赖核收失败", 领域);
            return 完成;
        };
        const bool 依赖完整 = 核对(特征值服务_.初始化(), L"特征值服务")
            && 核对(特征概念服务_.初始化基础结构(特征值服务_,存在概念服务_), L"特征概念服务")
            && 核对(存在概念服务_.初始化(), L"存在概念服务")
            && 核对(特征概念服务_.初始化依赖定义(特征值服务_), L"特征概念服务")
            && 核对(特征服务_.初始化(), L"特征服务")
            && 核对(二次特征概念服务_.初始化(), L"二次特征概念服务")
            && 核对(语言服务_.初始化(), L"语言服务")
            && 核对(词服务_.初始化(), L"词服务")
            && 核对(动态概念服务_.初始化(), L"动态概念服务")
            && 核对(绑定名称前提(), L"绑定名称前提")
            && 核对(名称关系服务_.初始化(), L"名称关系服务")
            && 核对(语言服务_.装配计量取名(名称关系服务_,特征概念服务_,词服务_), L"语言服务")
            && 核对(状态服务_.初始化(), L"状态服务")
            && 核对(存在服务_.初始化(), L"存在服务")
            && 核对(动态服务_.初始化(), L"动态服务")
            && 核对(场景服务_.初始化(), L"场景服务")
            && 核对(因果服务_.初始化(), L"因果服务");
        if (!依赖完整) {
            结果.状态 = 新世界初始化状态::依赖初始化失败;
            return 结果;
        }
        const auto 根结果 = 场景服务_.建立根场景();
        if (根结果.状态 != 新场景操作状态::已完成
            && 根结果.状态 != 新场景操作状态::无变化) {
            结果.状态 = 根结果.状态 == 新场景操作状态::结构不一致
                ? 新世界初始化状态::结构不一致
                : 新世界初始化状态::根场景建立失败;
            return 结果;
        }
        if (!根结果.场景节点 || !根结果.专属存在概念节点) {
            结果.状态 = 新世界初始化状态::结构不一致;
            return 结果;
        }
        const auto 挂接 = 新_全局根类::挂接世界根(世界类型登记键::现实, *根结果.场景节点);
        if (挂接 != 全局根操作状态::已完成 && 挂接 != 全局根操作状态::无变化) {
            结果.状态 = 映射全局根状态(挂接);
            return 结果;
        }
        已初始化_ = true;
        结果.状态 = 根结果.状态 == 新场景操作状态::已完成
            ? 新世界初始化状态::已完成
            : 新世界初始化状态::无变化;
        结果.世界树根场景 = 根结果.场景节点;
        结果.根场景专属存在概念 = 根结果.专属存在概念节点;
        return 结果;
    } catch (...) {
        结果.状态 = 新世界初始化状态::资源失败;
        return 结果;
    }
}

bool 新_世界树类::已初始化() const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_
            && 场景服务_.是场景节点(世界树根场景_);
    } catch (...) {
        return false;
    }
}

std::optional<稳定编码> 新_世界树类::获取世界树根场景() const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ && 场景服务_.是场景节点(世界树根场景_)
            ? std::optional<稳定编码>{世界树根场景_} : std::nullopt;
    } catch (...) {
        return std::nullopt;
    }
}

std::optional<新因果动作定义> 新_世界树类::读取自我动作事实(稳定编码 A) const noexcept {
    try {
        std::optional<稳定编码> self;
        { std::lock_guard 锁(新世界树互斥); self=自我节点_; }
        if (!self) return {};
        新动态信息 a;
        std::vector<基础联合节点快照> proof;
        using S=特征概念规则状态;
        if (动态服务_.读取动作身份字段保护(A,a,proof)!=S::已完成 || a.主题存在节点!=*self
            || a.动作目标种类!=新动作目标种类::普通存在 || !a.动作来源节点 || !a.动态概念节点
            || !a.动作目标存在节点 || !a.动作时间 || a.动作时间->语义!=新状态时间语义::实例绝对UTC) return {};
        const auto x=新_任务类::读取已绑定动作执行(*a.动作来源节点,A,状态服务_,特征服务_,特征概念服务_);
        if (!x || a.动作定义节点!=x->方法节点 || x->开始时间.语义!=a.动作时间->语义
            || x->开始时间.纳秒>a.动作时间->纳秒 || (x->结束时间 && (x->结束时间->语义!=a.动作时间->语义
            || x->结束时间->纳秒<a.动作时间->纳秒))) return {};
        const auto c=动态服务_.读取动作概念关系定义保护(*a.动态概念节点);
        if (c.状态!=动作概念定义保护状态::已读取 || !c.信息 || !c.信息->动作定义) return {};
        const auto& d=*c.信息->动作定义;
        std::optional<bool> same;
        if (d.能力类别!=动作能力定义类别::方法能力 || d.能力定义节点!=x->方法节点
            || d.抽象方法节点!=x->方法节点
            || 动态服务_.判断动作冻结能力保护(A,*a.动态概念节点,same,proof)!=S::已完成 || same!=true) return {};
        新因果动作定义 r;
        r.动作概念节点=*a.动态概念节点;
        r.执行主体存在节点=*self;
        r.作用对象存在节点=a.动作目标存在节点;
        r.本能方法节点=x->方法节点;
        r.触发方式=新因果动作触发方式::主动调用;
        return r;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"主动动作来源",L"读取执行事实异常"); }
}

std::optional<新因果动作定义> 新_世界树类::读取发生动作事实(const 新因果发生记录& r) const noexcept {
    try {
        if (!r.动作证据节点 || !r.结果动态节点 || r.发生身份!=*r.动作证据节点
            || r.前置状态节点组.size()!=1 || !r.前置动态节点组.empty()) return {};
        const auto A=*r.动作证据节点,D=*r.结果动态节点;
        const auto m=读取自我动作事实(A);
        if (!m || 场景服务_.查询动态所属场景(A)!=r.场景节点 || 场景服务_.查询动态所属场景(D)!=r.场景节点) return {};
        bool caused=false;
        std::vector<基础联合节点快照> proof;
        if (动态服务_.判断动作结果关系保护(A,D,新动作结果关系类型::导致变化,caused,proof)
            !=特征概念规则状态::已完成 || !caused) return {};
        const auto a=动态服务_.获取动态(A);
        const auto d=动态服务_.读取原子动态关系保护(D);
        if (!a || !a->动作来源节点 || !a->动作时间 || d.状态!=基础结构操作状态::已完成
            || d.前提已变化 || !d.信息 || d.信息->状态节点组.size()!=2
            || d.信息->状态节点组.front()!=r.前置状态节点组.front()
            || d.信息->状态节点组.back()!=r.结果状态节点) return {};
        if (std::count_if(a->动作结果组.begin(),a->动作结果组.end(),[](const auto& e) {
            return e.类型==新动作结果关系类型::导致变化;
        })!=1) return {};
        const auto before=状态服务_.获取状态(r.前置状态节点组.front());
        const auto after=状态服务_.获取状态(r.结果状态节点);
        if (!before || !after || !before->固定准确值 || !after->固定准确值
            || before->被描述存在节点!=m->作用对象存在节点 || after->被描述存在节点!=before->被描述存在节点
            || before->来源实例特征节点!=after->来源实例特征节点 || a->动作目标特征节点!=after->来源实例特征节点
            || before->强时间.语义!=a->动作时间->语义 || after->强时间.语义!=a->动作时间->语义
            || before->强时间.纳秒>a->动作时间->纳秒 || after->强时间.纳秒<a->动作时间->纳秒) return {};
        const auto x=新_任务类::读取已绑定动作执行(*a->动作来源节点,A,状态服务_,特征服务_,特征概念服务_);
        if (!x || std::find(x->动作输出状态节点组.begin(),x->动作输出状态节点组.end(),r.结果状态节点)
            ==x->动作输出状态节点组.end() || 全局基础数据集.核验联合节点预期(proof)!=基础节点组追加状态::已完成) return {};
        return m;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"主动动作变化",L"核验实际发生异常"); }
}

新因果处理结果 新_世界树类::交付主动动作变化(稳定编码 X,稳定编码 A,稳定编码 D) {
    const auto a=动态服务_.获取动态(A);
    if (!a || a->动作来源节点!=X || a->动作目标种类!=新动作目标种类::普通存在)
        return {新因果操作状态::动作证据不存在};
    const auto s=场景服务_.查询动态所属场景(A);
    const auto d=动态服务_.获取动态(D);
    if (!s || !d || d->种类!=新动态种类::原子 || d->状态节点组.size()!=2) return {};
    // 以动作身份去重并保留发生时序。多结果不能任选一条充当本次唯一的因果后件。
    if (std::count_if(a->动作结果组.begin(),a->动作结果组.end(),[](const auto& e) {
            return e.类型==新动作结果关系类型::导致变化;
        })!=1) return {新因果操作状态::动作证据不存在};
    return 因果服务_.处理动作事实({A,*s,{d->状态节点组.front()},{},d->状态节点组.back(),D,A});
}

动态实现状态 新_世界树类::关联组合实现(稳定编码 c,稳定编码 m,稳定编码 p,新_方法类& methods) {
    return methods.关联组合实现(c,m,p,动态概念服务_);
}

新世界事实服务引用 新_世界树类::获取事实服务引用() noexcept {
    return {特征值服务_, 特征概念服务_, 特征服务_,
        二次特征概念服务_, 存在概念服务_, 语言服务_,
        词服务_, 名称关系服务_, 状态服务_,
        存在服务_, 动态服务_, 场景服务_,因果服务_, 动态概念服务_};
}

std::optional<先天特征概念集合>
新_世界树类::获取先天特征概念() const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ ? 特征概念服务_.获取先天特征概念()
            : std::nullopt;
    } catch (...) {
        return std::nullopt;
    }
}

稳定编码 新_世界树类::建立特征概念(
    const 特征概念定义& 定义,
    std::optional<稳定编码> 上位概念) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_) return {};
        return 特征概念服务_.建立或取得特征概念(
            定义, 特征值服务_, 上位概念);
    } catch (...) {
        return {};
    }
}

特征概念编码操作结果 新_世界树类::建立特征概念强类型(
    const 特征概念定义& 定义,
    std::optional<稳定编码> 上位概念) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_) return {特征概念规则状态::入口拒绝, {}};
        return 特征概念服务_.建立或取得特征概念强类型(
            定义, 特征值服务_, 上位概念);
    } catch (...) {
        世界I64组合故障(L"世界特征概念强类型建立发生工程异常");
    }
}

新场景建立结果 新_世界树类::建立子场景(
    稳定编码 父场景节点) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ ? 场景服务_.建立场景(父场景节点)
            : 新场景建立结果{};
    } catch (...) {
        return {};
    }
}

新场景成员建立结果 新_世界树类::建立场景内存在(
    稳定编码 场景节点,
    const 新存在建立请求& 请求,
    const 新状态强时间& 初始状态时间) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_
            ? 场景服务_.建立成员存在(场景节点, 请求, 初始状态时间)
            : 新场景成员建立结果{};
    } catch (...) {
        return {};
    }
}

新场景操作状态 新_世界树类::迁移子场景(
    稳定编码 场景节点,
    稳定编码 新父场景节点) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_
            ? 场景服务_.迁移子场景(场景节点, 新父场景节点)
            : 新场景操作状态::入口拒绝;
    } catch (...) {
        return 新场景操作状态::资源失败;
    }
}

新场景操作状态 新_世界树类::迁移存在(
    稳定编码 存在节点,
    稳定编码 目标场景节点) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        // 已登记自我只经迁移自我改变场景，保证自我所在场景随同一次迁移更新。
        if (自我节点_ && *自我节点_ == 存在节点) return 新场景操作状态::入口拒绝;
        return 已初始化_
            ? 场景服务_.迁移成员存在(存在节点, 目标场景节点)
            : 新场景操作状态::入口拒绝;
    } catch (...) {
        return 新场景操作状态::资源失败;
    }
}

std::optional<稳定编码> 新_世界树类::独读自我原场景(稳定编码 自我) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !有效(自我) || !有效(自我原场景字段)) return std::nullopt;
        const auto 组 = 全局基础数据集.查询字段(自我, 自我原场景字段);
        if (组.size() != 1) return std::nullopt;
        const auto* 原 = std::get_if<稳定编码>(&组.front().内容);
        if (!原 || !场景服务_.获取场景(*原)) return std::nullopt;
        return *原;
    } catch (...) {
        return std::nullopt;
    }
}

新场景操作状态 新_世界树类::登记自我(
    稳定编码 自我节点,
    稳定编码 场景节点) noexcept {
    try {
        std::unique_lock 锁(新世界树互斥);
        if (!已初始化_ || !有效(自我节点) || !有效(场景节点)) return 新场景操作状态::入口拒绝;
        if (自我节点_) {
            if (*自我节点_ != 自我节点 || 自我原场景_ != std::optional{场景节点})
                return 新场景操作状态::入口拒绝;
            const auto 接收 = 自我场景资源接收_;
            锁.unlock();
            if (接收) 接收->接收自我场景就绪();
            return 新场景操作状态::无变化;
        }
        const auto 所属 = 场景服务_.查询所属场景(自我节点);
        if (!所属 || !有效(自我原场景字段) || !场景服务_.获取场景(场景节点))
            return 新场景操作状态::结构不一致;
        const auto 读 = 全局基础数据集.查询完整节点结构(自我节点);
        if (读.状态 == 基础结构操作状态::资源失败) return 新场景操作状态::资源失败;
        if (读.状态 != 基础结构操作状态::已完成 || !读.结构) return 新场景操作状态::结构不一致;
        if (std::ranges::none_of(读.结构->字段组, [](const auto& f) { return f.字段节点 == 自我原场景字段; })) {
            if (自我节点 != 场景节点 && 所属 != 场景节点) return 新场景操作状态::结构不一致;
            基础节点组追加请求 请求;
            请求.预期既有节点组.push_back(*读.结构);
            请求.追加字段组.push_back({自我节点, 自我原场景字段, 场景节点});
            const auto 写 = 全局基础数据集.原子追加节点组(请求);
            if (写.状态 == 基础节点组追加状态::资源失败) return 新场景操作状态::资源失败;
            if (写.状态 != 基础节点组追加状态::已完成) return 新场景操作状态::结构不一致;
        }
        if (独读自我原场景(自我节点) != 场景节点) return 新场景操作状态::结构不一致;
        关注交互场景版本_->fetch_add(1, std::memory_order_acq_rel);
        自我节点_ = 自我节点;
        自我所在场景_ = 所属;
        自我原场景_ = 场景节点;
        const auto 接收 = 自我场景资源接收_;
        锁.unlock();
        if (接收) 接收->接收自我场景就绪();
        return 新场景操作状态::已完成;
    } catch (...) {
        return 新场景操作状态::资源失败;
    }
}

void 新_世界树类::装配自我场景资源接收(std::shared_ptr<新自我场景资源接收接口> 接收) {
    std::shared_ptr<新自我场景资源接收接口> 旧接收, 通知;
    {
        std::lock_guard 锁(新世界树互斥);
        旧接收 = std::move(自我场景资源接收_);
        自我场景资源接收_ = std::move(接收);
        通知 = 自我场景资源接收_;
    }
    // 初次装配覆盖先登记自我后装配的顺序；替换/解除的旧能力亦在锁外释放。
    if (通知) 通知->接收自我场景就绪();
}

统一关系状态 新_世界树类::判断正式自我场景(
    稳定编码 self,稳定编码 candidate,bool original,std::vector<基础联合节点快照>& 证明) const noexcept {
    using S = 统一关系状态;
    using B = 基础结构操作状态;
    try {
        if (!有效(self) || !有效(candidate)) return S::输入不合法;
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !自我节点_) return S::依赖未就绪;
        if (self != *自我节点_) return S::类型不适用;
        if (!自我所在场景_ || !自我原场景_) return S::目标未知;
        const auto actual = original ? *自我原场景_ : *自我所在场景_;
        if (!场景服务_.获取场景(candidate)) return S::类型不适用;
        if (!场景服务_.获取场景(actual) || !存在服务_.是存在节点(self)) return S::结构不一致;
        // 原场景只在同一 owner 首次登记时写入；当前场景另校正式成员入边，不反推原场景。
        std::set<稳定编码> ids{self,candidate,actual,*自我所在场景_,世界树根场景_};
        auto batch = 全局基础数据集.查询节点组完整结构(std::vector<稳定编码>(ids.begin(),ids.end()));
        if (batch.状态 == B::资源失败) return S::资源失败;
        if (batch.状态 != B::已完成 || batch.节点组.size() != ids.size()) return S::结构不一致;
        std::vector<基础联合节点快照> proof;
        for (auto& item : batch.节点组) {
            if (!item.快照) return S::前提已变化;
            proof.push_back(std::move(*item.快照));
        }
        if (场景服务_.查询所属场景(self) != 自我所在场景_ || 独读自我原场景(self) != 自我原场景_)
            return S::前提已变化;
        const auto check = 全局基础数据集.核验联合节点预期(proof);
        if (check == 基础节点组追加状态::资源失败) return S::资源失败;
        if (check != 基础节点组追加状态::已完成) return S::前提已变化;
        证明 = std::move(proof);
        return candidate == actual ? S::成立 : S::不成立;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (...) { return S::结构不一致; }
}

std::optional<稳定编码> 新_世界树类::读取自我所在场景() const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 自我所在场景_;
    } catch (...) {
        return std::nullopt;
    }
}

std::optional<稳定编码> 新_世界树类::读取自我原场景() const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 自我原场景_;
    } catch (...) {
        return std::nullopt;
    }
}

新场景成员建立结果 新_世界树类::查找标识副本(
    稳定编码 场景节点, 稳定编码 标识类型, 稳定编码 外设节点) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !有效(场景节点) || !有效(标识类型) || !有效(外设节点)
            || 外设节点.值 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)()))
            return {};
        const auto 场景 = 场景服务_.获取场景(场景节点);
        if (!场景) return {新场景操作状态::场景不存在, {}, {}, {}};
        std::optional<稳定编码> 命中;
        for (const auto 成员 : 场景->直接成员存在组) {
            const auto 存在 = 存在服务_.获取存在(成员);
            if (!存在) return {新场景操作状态::结构不一致, {}, {}, {}};
            for (const auto 特征节点 : 存在->特征节点组) {
                const auto 特征 = 特征服务_.获取特征(特征节点);
                if (!特征) return {新场景操作状态::结构不一致, {}, {}, {}};
                const auto 根 = 特征概念服务_.比较单特征概念(
                    特征->特征概念节点, 特征->特征概念节点).特征类型根;
                if (根 != std::optional{标识类型} || !特征->当前值) continue;
                const auto* 值 = std::get_if<std::int64_t>(&*特征->当前值);
                if (!值 || *值 != static_cast<std::int64_t>(外设节点.值)) continue;
                if (命中) return {新场景操作状态::结构不一致, {}, {}, {}};
                命中 = 成员;
            }
        }
        if (!命中) return {新场景操作状态::存在不存在, {}, {}, {}};
        return {新场景操作状态::无变化, 命中, {}, {}};
    } catch (...) {
        return {新场景操作状态::资源失败, {}, {}, {}};
    }
}

新场景成员建立结果 新_世界树类::查找现实交互场景(
    稳定编码 外设场景节点, 稳定编码 外设场景标识类型) const noexcept {
    try {
        std::optional<稳定编码> 原;
        {
            std::lock_guard 锁(新世界树互斥);
            if (!已初始化_ || !自我原场景_ || !有效(外设场景节点) || !有效(外设场景标识类型)) return {};
            原 = 自我原场景_;
        }
        const auto 原场景 = 场景服务_.获取场景(*原);
        if (!原场景) return {新场景操作状态::结构不一致, {}, {}, {}};
        std::optional<稳定编码> 命中;
        for (const auto 子场景 : 原场景->直接子场景组) {
            const auto 副本 = 查找标识副本(子场景, 外设场景标识类型, 外设场景节点);
            if (副本.状态 == 新场景操作状态::存在不存在) continue;
            if (副本.状态 != 新场景操作状态::无变化 || !副本.存在节点 || 命中)
                return {新场景操作状态::结构不一致, {}, {}, {}};
            命中 = 副本.存在节点;
        }
        if (!命中) return {新场景操作状态::存在不存在, {}, {}, {}};
        return {新场景操作状态::无变化, 命中, {}, {}};
    } catch (...) {
        return {新场景操作状态::资源失败, {}, {}, {}};
    }
}

新场景成员建立结果 新_世界树类::建立或取得现实交互场景(
    稳定编码 外设场景节点, 稳定编码 外设场景标识类型) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !自我原场景_ || !有效(外设场景节点) || !有效(外设场景标识类型)
            || 外设场景节点.值 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)()))
            return {};
        const auto 原场景 = 场景服务_.获取场景(*自我原场景_);
        if (!原场景) return {新场景操作状态::结构不一致, {}, {}, {}};
        // 同一外设交互场景只对应一个现实交互场景：在自我原场景的直接子场景中按标识查找。
        std::optional<std::pair<稳定编码, 稳定编码>> 已有;
        for (const auto 子场景 : 原场景->直接子场景组) {
            const auto 副本 = 查找标识副本(子场景, 外设场景标识类型, 外设场景节点);
            if (副本.状态 == 新场景操作状态::存在不存在) continue;
            if (副本.状态 != 新场景操作状态::无变化 || !副本.存在节点 || 已有)
                return {新场景操作状态::结构不一致, {}, {}, {}};
            已有 = std::pair{子场景, *副本.存在节点};
        }
        if (已有) return {新场景操作状态::无变化, 已有->second, {}, {}, };
        const auto 场景 = 场景服务_.建立场景(*自我原场景_);
        if (场景.状态 != 新场景操作状态::已完成 || !场景.场景节点)
            return {场景.状态 == 新场景操作状态::已完成 ? 新场景操作状态::结构不一致 : 场景.状态, {}, {}, {}};
        新存在建立请求 请求;
        请求.初始特征组.push_back({外设场景标识类型, static_cast<std::int64_t>(外设场景节点.值)});
        auto 窗口 = 场景服务_.建立成员存在(*场景.场景节点, 请求, 读取组合真实时间());
        if (窗口.状态 != 新场景操作状态::已完成 || !窗口.存在节点) {
            (void)场景服务_.删除空场景(*场景.场景节点);
            return {窗口.状态 == 新场景操作状态::已完成 ? 新场景操作状态::结构不一致 : 窗口.状态, {}, {}, {}};
        }
        // 必需特征“参与自我”“参与交互者”随场景建立，暂无当前值（待成立的现实交互场景）。
        if (参与自我类型_ && 参与交互者类型_)
            for (const auto 类型 : {*参与自我类型_, *参与交互者类型_}) {
                const auto 添加 = 存在服务_.添加无当前值特征(*场景.场景节点, 类型);
                if (添加.状态 != 新存在操作状态::已完成 || !添加.特征节点)
                    return {新场景操作状态::结构不一致, {}, {}, {}};
            }
        return 窗口;
    } catch (...) {
        return {新场景操作状态::资源失败, {}, {}, {}};
    }
}

新场景操作状态 新_世界树类::配置现实交互场景特征(
    稳定编码 参与自我类型, 稳定编码 参与交互者类型) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !有效(参与自我类型) || !有效(参与交互者类型) || 参与自我类型 == 参与交互者类型)
            return 新场景操作状态::入口拒绝;
        if (参与自我类型_)
            return *参与自我类型_ == 参与自我类型 && 参与交互者类型_ == std::optional{参与交互者类型}
                ? 新场景操作状态::无变化 : 新场景操作状态::入口拒绝;
        参与自我类型_ = 参与自我类型;
        参与交互者类型_ = 参与交互者类型;
        return 新场景操作状态::已完成;
    } catch (...) {
        return 新场景操作状态::资源失败;
    }
}

namespace {
bool 原消息角色来源有效(const 新原消息角色来源& 来源) {
    return 有效(来源.M) && 有效(来源.外设场景) && 有效(来源.外设窗口) && 有效(来源.外设正文)
        && (来源.方向 == 新外设消息方向::接收 || 来源.方向 == 新外设消息方向::发送);
}

std::vector<std::uint64_t> 原消息角色来源材料(const 新原消息角色来源& 来源) {
    return {来源.M.值, 来源.外设场景.值, 来源.外设窗口.值, 来源.外设正文.值,
        static_cast<std::uint64_t>(来源.方向)};
}

新原消息角色状态 转角色发布状态(基础节点组追加状态 状态) {
    using S = 新原消息角色状态;
    using B = 基础节点组追加状态;
    switch (状态) {
    case B::已完成: return S::已完成;
    case B::预期不符: case B::节点不存在: case B::引用不存在: return S::前提已变化;
    case B::资源失败: return S::资源失败;
    default: return S::结构不一致;
    }
}
}

新原消息角色状态 新_世界树类::配置原消息角色事实(稳定编码 标识类型) noexcept {
    using S = 新原消息角色状态;
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !参与自我类型_ || !参与交互者类型_ || !有效(标识类型))
            return S::输入拒绝;
        if (角色外设场景标识类型_)
            return *角色外设场景标识类型_ == 标识类型 ? S::已完成 : S::输入拒绝;
        // 原消息的三类受保护字段按各自既有槽序绑定，实例和旧会话只读取原引用。
        std::array<结构键内部::键定义, 20> 键{{
            {"HY-Ego/8121/场景/原消息角色/v1/0", &原消息角色字段_[0]},
            {"HY-Ego/8121/场景/原消息角色/v1/1", &原消息角色字段_[1]},
            {"HY-Ego/8121/场景/原消息角色/v1/2", &原消息角色字段_[2]},
            {"HY-Ego/8121/场景/原消息角色/v1/3", &原消息角色字段_[3]},
            {"HY-Ego/8121/场景/原消息角色/v1/4", &原消息角色字段_[4]},
            {"HY-Ego/8121/场景/原消息角色/v1/5", &原消息角色字段_[5]},
            {"HY-Ego/8121/场景/本窗身份认知/v1/0", &本窗身份认知字段_[0]},
            {"HY-Ego/8121/场景/本窗身份认知/v1/1", &本窗身份认知字段_[1]},
            {"HY-Ego/8121/场景/本窗身份认知/v1/2", &本窗身份认知字段_[2]},
            {"HY-Ego/8121/场景/本窗身份认知/v1/3", &本窗身份认知字段_[3]},
            {"HY-Ego/8121/场景/本窗身份认知/v1/4", &本窗身份认知字段_[4]},
            {"HY-Ego/8121/场景/本窗身份认知/v1/5", &本窗身份认知字段_[5]},
            {"HY-Ego/8121/场景/本窗身份认知/v1/6", &本窗身份认知字段_[6]},
            {"HY-Ego/8121/场景/本窗身份认知/v1/7", &本窗身份认知字段_[7]},
            {"HY-Ego/8121/场景/本窗身份认知/v1/8", &本窗身份认知字段_[8]},
            {"HY-Ego/8121/场景/本窗服务动作/v1/0", &本窗服务动作字段_[0]},
            {"HY-Ego/8121/场景/本窗服务动作/v1/1", &本窗服务动作字段_[1]},
            {"HY-Ego/8121/场景/本窗服务动作/v1/2", &本窗服务动作字段_[2]},
            {"HY-Ego/8121/场景/本窗服务动作/v1/3", &本窗服务动作字段_[3]},
            {"HY-Ego/8121/场景/本窗服务动作/v1/4", &本窗服务动作字段_[4]},
        }};
        static_assert(键.size() == std::tuple_size_v<decltype(原消息角色字段_)>
            + std::tuple_size_v<decltype(本窗身份认知字段_)> + std::tuple_size_v<decltype(本窗服务动作字段_)>);
        if (!结构键内部::绑定字段键(全局基础数据集, 键)) return S::结构不一致;
        角色外设场景标识类型_ = 标识类型;
        return S::已完成;
    } catch (...) {
        return S::资源失败;
    }
}

新临时交互场景结果 新_世界树类::采用已确认临时交互场景(
    const 新临时交互场景来源& 来源) {
    std::lock_guard 锁(新世界树互斥);
    const auto 父 = 读取自我所在场景();
    if (!已初始化_ || !父 || !自我节点_ || !参与交互者类型_ || !角色外设场景标识类型_) return {};
    const auto 标识 = 特征概念服务_.获取特征概念(*角色外设场景标识类型_);
    if (!标识 || 标识->材料类型 != 特征概念材料物理类型::I64标量)
        return {新场景范围成员读取状态::结构不一致};
    return 场景服务_.建立或取得临时交互场景(
        来源, *父, *自我节点_, *参与交互者类型_, *角色外设场景标识类型_, 读取组合真实时间(), 特征服务_);
}

新临时交互场景保护读取 新_世界树类::读取正式临时交互场景来源保护(
    稳定编码 id,bool 按窗口) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !自我节点_) return {};
        auto r = 场景服务_.读取本树临时场景来源保护(id,按窗口);
        if (r.信息 && r.信息->自我 != *自我节点_)
            return {新场景范围成员读取状态::结构不一致};
        return r;
    } catch (const std::bad_alloc&) { return {新场景范围成员读取状态::资源失败}; }
    catch (...) { return {新场景范围成员读取状态::结构不一致}; }
}

std::vector<新临时交互场景信息> 新_世界树类::读取正式临时交互场景() const {
    std::lock_guard 锁(新世界树互斥);
    return 已初始化_ ? 场景服务_.读取本树正式临时交互场景(参与交互者类型_, &特征服务_) : std::vector<新临时交互场景信息>{};
}

新场景操作状态 新_世界树类::配置自我关注交互场景特征(稳定编码 类型) {
    using S = 新场景操作状态;
    std::lock_guard 锁(新世界树互斥);
    if (!已初始化_ || !有效(类型)) return S::入口拒绝;
    if (自我关注交互场景特征类型_)
        return *自我关注交互场景特征类型_ == 类型 ? S::无变化 : S::入口拒绝;
    关注交互场景版本_->fetch_add(1, std::memory_order_acq_rel);
    自我关注交互场景特征类型_ = 类型;
    return S::已完成;
}

新场景操作状态 新_世界树类::激活新入站消息关注场景(const 新外设消息信息& 消息) {
    using S = 新场景操作状态;
    using 角色状态 = 新原消息角色状态;
    std::lock_guard 锁(新世界树互斥);
    if (消息.来源.方向 != 新外设消息方向::接收 || !消息.来源.来源序号
        || 消息.正式记录时间.语义 != 新状态时间语义::实例绝对UTC) return S::入口拒绝;
    const auto 顺序 = std::pair{消息.正式记录时间.纳秒, 消息.来源.来源序号};
    if (最近关注入站顺序_ && 顺序 <= *最近关注入站顺序_) return S::无变化;

    const auto 角色 = 读取原消息场景角色事实({消息.消息节点, 消息.场景节点, 消息.窗口节点,
        消息.正文材料节点, 消息.来源.方向});
    if (角色.状态 == 角色状态::结构不一致 || 角色.状态 == 角色状态::资源失败)
        throw std::logic_error("inbound interaction roles are unreadable");
    if (角色.状态 != 角色状态::已完成 || !角色.事实 || !角色.事实->说话者
        || !自我节点_ || 角色.事实->受话者 != 自我节点_) return S::入口拒绝;

    const auto 场景组 = 读取正式临时交互场景();
    const auto 目标 = std::ranges::find(场景组, 角色.事实->场景, &新临时交互场景信息::场景);
    if (目标 == 场景组.end() || 目标->来源.外设场景 != 消息.场景节点 || 目标->来源.外设窗口 != 消息.窗口节点
        || 目标->窗口副本 != 角色.事实->窗口副本 || 目标->本窗对端 != *角色.事实->说话者
        || 目标->自我 != *自我节点_) return S::入口拒绝;
    if (!本次运行活动外设交互场景_.contains(消息.场景节点)) {
        关注交互场景版本_->fetch_add(1, std::memory_order_acq_rel);
        本次运行活动外设交互场景_.insert(消息.场景节点);
    }
    const auto 状态 = 选定自我关注交互场景已加锁(*目标);
    if (状态 == S::已完成 || 状态 == S::无变化) 最近关注入站顺序_ = 顺序;
    return 状态;
}

void 新_世界树类::结束外设交互会话关注() {
    std::lock_guard 锁(新世界树互斥);
    if (!本次运行活动外设交互场景_.empty())
        关注交互场景版本_->fetch_add(1, std::memory_order_acq_rel);
    本次运行活动外设交互场景_.clear();
    最近关注入站顺序_.reset();
}

新场景操作状态 新_世界树类::选定自我关注交互场景已加锁(const 新临时交互场景信息& 目标) {
    using S = 新场景操作状态;
    if (!自我所在场景_ || !自我关注交互场景特征类型_)
        throw std::logic_error("interaction focus is not configured");
    if (目标.父场景 != *自我所在场景_) return S::入口拒绝;

    const auto 类型 = *自我关注交互场景特征类型_;
    const auto F = 查找顶层特征已加锁(目标.父场景, 类型);
    const 新特征准确值 当前选择{目标.场景};
    if (F) {
        const auto 原 = 特征服务_.获取特征(*F);
        if (!原) throw std::logic_error("interaction focus feature is unreadable");
        if (原->当前值 == std::optional{当前选择}) return S::无变化;
    }
    const auto 时间 = 读取组合真实时间();
    关注交互场景版本_->fetch_add(1, std::memory_order_acq_rel);
    const auto 状态 = F ? 场景服务_.更新场景特征值(目标.父场景, *F, 当前选择, 时间).状态
        : 场景服务_.添加场景特征(目标.父场景, 类型, 当前选择, 时间).状态;
    if (状态 != S::已完成 && 状态 != S::无变化)
        throw std::logic_error("interaction focus feature update failed");
    const auto 读回 = 读取自我关注交互场景();
    if (!读回 || 读回->场景 != 目标.场景)
        throw std::logic_error("interaction focus feature readback failed");
    return 状态;
}

std::optional<新临时交互场景信息> 新_世界树类::读取自我关注交互场景() const {
    std::lock_guard 锁(新世界树互斥);
    if (!已初始化_ || !自我所在场景_ || !自我节点_ || !自我关注交互场景特征类型_) return {};
    const auto 特征 = 查找顶层特征已加锁(*自我所在场景_, *自我关注交互场景特征类型_);
    if (!特征) return {};
    const auto F = 特征服务_.获取特征(*特征);
    if (!F) throw std::logic_error("interaction focus feature is unreadable");
    if (!F->当前值) return {};
    const auto* 选择 = std::get_if<稳定编码>(&*F->当前值);
    if (!选择 || !有效(*选择)) throw std::logic_error("interaction focus feature is not a scene reference");
    const auto 场景组 = 读取正式临时交互场景();
    const auto 目标 = std::ranges::find(场景组, *选择, &新临时交互场景信息::场景);
    if (目标 == 场景组.end() || 目标->父场景 != *自我所在场景_ || 目标->自我 != *自我节点_
        || !本次运行活动外设交互场景_.contains(目标->来源.外设场景)) return {};
    return *目标;
}

新自我关注交互场景保护 新_世界树类::读取自我关注交互场景保护() const {
    std::lock_guard 锁(新世界树互斥);
    新自我关注交互场景保护 结果;
    结果.已配置 = 已初始化_ && 自我所在场景_ && 自我节点_ && 自我关注交互场景特征类型_;
    结果.版本 = 关注交互场景版本_;
    结果.读到版本 = 关注交互场景版本_->load(std::memory_order_acquire);
    if (!结果.已配置) return 结果;
    结果.场景 = 读取自我关注交互场景();
    if (!结果.场景) return 结果;

    const auto& 场景 = *结果.场景;
    const auto 关注特征 = 查找顶层特征已加锁(场景.父场景, *自我关注交互场景特征类型_);
    if (!关注特征) throw std::logic_error("focused interaction feature disappeared while locked");
    std::vector<稳定编码> 节点{场景.父场景, *关注特征, 场景.场景, 场景.自我, 场景.本窗对端, 场景.窗口副本};
    if (场景.参与交互者特征) 节点.push_back(*场景.参与交互者特征);
    std::sort(节点.begin(), 节点.end());
    节点.erase(std::unique(节点.begin(), 节点.end()), 节点.end());
    auto 读取 = 全局基础数据集.查询节点组完整结构(节点);
    using S = 基础结构操作状态;
    if (读取.状态 == S::资源失败) throw std::bad_alloc{};
    if (读取.状态 != S::已完成 || 读取.节点组.size() != 节点.size())
        throw std::logic_error("focused interaction evidence unreadable");
    for (auto& 项 : 读取.节点组) {
        if (!项.快照) {
            结果.前提已变化 = true;
            结果.场景.reset();
            结果.完整保护.clear();
            return 结果;
        }
        结果.完整保护.push_back(std::move(*项.快照));
    }
    return 结果;
}

bool 新_世界树类::以同窗关注执行(稳定编码 外设场景, 稳定编码 窗口, 稳定编码 自我, 稳定编码 对端,
    const std::function<void(const 新临时交互场景信息&)>& 执行) const {
    std::lock_guard 锁(新世界树互斥);
    const auto 当前 = 读取自我关注交互场景();
    if (!当前 || 当前->来源.外设场景 != 外设场景 || 当前->来源.外设窗口 != 窗口
        || 当前->自我 != 自我 || 当前->本窗对端 != 对端) return false;
    执行(*当前);
    return true;
}

新世界特征变化结果 新_世界树类::更新已关注交互者并形成动态(
    const 新临时交互场景信息& 预期场景, 稳定编码 特征, 稳定编码 动作) {
    std::lock_guard 锁(新世界树互斥);
    const auto 当前 = 读取自我关注交互场景();
    if (!当前 || 当前->场景 != 预期场景.场景 || 当前->父场景 != 预期场景.父场景
        || 当前->自我 != 预期场景.自我 || 当前->本窗对端 != 预期场景.本窗对端
        || 当前->窗口副本 != 预期场景.窗口副本 || 当前->来源 != 预期场景.来源) {
        新世界特征变化结果 结果;
        结果.状态 = 新世界特征变化状态::前提已变化;
        return 结果;
    }
    return 更新存在引用并形成动态(当前->父场景, 当前->自我, 特征, 当前->本窗对端, 动作);
}

新原消息角色准备结果 新_世界树类::准备原消息场景角色事实(const 新原消息角色来源& 来源) const noexcept {
    using S = 新原消息角色状态;
    try {
        if (!原消息角色来源有效(来源)) return {S::输入拒绝};
        std::lock_guard 锁(新世界树互斥);
        if (!角色外设场景标识类型_) return {S::未配置};
        const auto 场景组 = 场景服务_.读取本树正式临时交互场景();
        const auto 场景 = std::ranges::find_if(场景组, [&](const auto& 项) {
            return 项.来源.外设场景 == 来源.外设场景 && 项.来源.外设窗口 == 来源.外设窗口;
        });
        if (场景 == 场景组.end()) return {S::未找到};
        if (场景->自我 != 自我节点_) return {S::结构不一致};
        const bool 入站 = 来源.方向 == 新外设消息方向::接收;
        新原消息场景角色事实 事实{{}, 场景->场景, 场景->窗口副本,
            入站 ? 场景->本窗对端 : 场景->自我, 入站 ? 场景->自我 : 场景->本窗对端};
        const auto& 键 = 原消息角色字段_;
        基础节点组追加请求 请求;
        基础组内新节点 记录{{{键[1], 基础值{原消息角色来源材料(来源)}},
            {键[2], 事实.场景}, {键[3], 事实.窗口副本}}};
        if (事实.说话者) 记录.字段组.push_back({键[4], *事实.说话者});
        if (事实.受话者) 记录.字段组.push_back({键[5], *事实.受话者});
        请求.新节点组.push_back(std::move(记录));
        for (const auto k : 键) 请求.只读预期.节点组.push_back({k});
        for (const auto n : {世界树根场景_, 事实.场景, 事实.窗口副本})
            请求.只读预期.节点组.push_back({n});
        if (事实.说话者) 请求.只读预期.节点组.push_back({*事实.说话者});
        if (事实.受话者) 请求.只读预期.节点组.push_back({*事实.受话者});
        请求.当前追加字段键组.push_back({世界树根场景_, 键[0]});
        请求.追加字段组.push_back({世界树根场景_, 键[0], 基础组内节点引用{0}});
        auto 封存 = 全局基础数据集.封存原子追加片段(请求);
        if (封存.状态 != 基础节点组追加状态::已完成) return {转角色发布状态(封存.状态)};
        if (!封存.片段) return {S::结构不一致};
        return {S::已完成, 事实, std::move(封存.片段)};
    } catch (S 状态) {
        return {状态};
    } catch (...) {
        return {S::资源失败};
    }
}

namespace {
enum 本窗身份键 : std::size_t {
    身份当前, 身份历史, 身份场景, 身份对端, 身份已有, 身份原消息, 身份原角色, 身份语言定义, 身份名称关系
};

新本窗身份认知 读取身份认知记录(稳定编码 节点, 稳定编码 场景, const std::array<稳定编码,9>& 键,
    const 基础数据集& 数据) {
    const auto 读 = [&](本窗身份键 字段) {
        const auto 组 = 数据.查询字段(节点,键[字段]);
        if (组.size() != 1) throw std::logic_error("identity cognition field missing or repeated");
        return 组.front().内容;
    };
    const auto 引用 = [&](本窗身份键 字段) {return std::get<稳定编码>(读(字段));};
    const auto 消息 = std::get<std::vector<std::uint64_t>>(std::get<基础值>(读(身份原消息)).材料);
    if (引用(身份场景) != 场景 || 消息.size() != 1 || !消息.front())
        throw std::logic_error("identity cognition source does not match scene");
    return {节点,场景,引用(身份对端),引用(身份已有),稳定编码{消息.front()},
        引用(身份原角色),引用(身份语言定义),引用(身份名称关系)};
}
}

std::optional<新本窗身份认知> 新_世界树类::读取本窗身份认知(
    稳定编码 场景, std::optional<稳定编码> 原消息) const {
    std::lock_guard 锁(新世界树互斥);
    if (!角色外设场景标识类型_ || !有效(场景)) return {};
    const auto& 键 = 本窗身份认知字段_;
    const auto 记录组 = 全局基础数据集.查询字段(场景,键[原消息 ? 身份历史 : 身份当前]);
    std::optional<新本窗身份认知> 结果;
    for (const auto& 项 : 记录组) {
        const auto 已读 = 读取身份认知记录(std::get<稳定编码>(项.内容), 场景, 键, 全局基础数据集);
        if (原消息 && 已读.原消息 != *原消息) continue;
        if (结果) throw std::logic_error("identity cognition read is not unique");
        结果 = 已读;
    }
    return 结果;
}

std::optional<新本窗目标描述副本> 新_世界树类::采用本窗目标描述(
    const 新外设消息信息& 消息, 稳定编码 场景, 稳定编码 原对端, 稳定编码 自我,
    const 新本窗目标描述来源& 来源, 基础只读预期 角色保护, std::vector<基础联合节点快照> 来源保护) {
    std::lock_guard 锁(新世界树互斥);
    if (消息.消息节点 != 来源.需求消息 || 消息.来源.方向 != 新外设消息方向::接收) return {};
    const auto 场景组 = 场景服务_.读取本树正式临时交互场景();
    if (!std::ranges::any_of(场景组,[&](const auto& 项) {
        return 项.场景 == 场景 && 项.自我 == 自我 && 项.本窗对端 == 原对端
            && 项.来源.外设窗口 == 消息.窗口节点 && 项.来源.外设场景 == 消息.场景节点;
    })) return {};
    return 场景服务_.采用本窗目标描述(场景,来源,std::move(角色保护),std::move(来源保护));
}

std::optional<新本窗目标描述副本> 新_世界树类::读取本窗目标描述副本(
    稳定编码 场景, 稳定编码 语言存在) const {
    return 场景服务_.读取本窗目标描述副本(场景,语言存在);
}

std::optional<新本窗目标对应> 新_世界树类::采用本窗目标对应(
    const 新外设消息信息& 消息, 稳定编码 原对端, 稳定编码 自我,
    const 新本窗目标描述副本& 副本, const 新本窗目标对应& 对应,
    基础只读预期 角色保护, std::vector<基础联合节点快照> 来源保护) {
    std::lock_guard 锁(新世界树互斥);
    if (消息.消息节点 != 副本.来源.需求消息 || 消息.来源.方向 != 新外设消息方向::接收) return {};
    const auto 场景组 = 场景服务_.读取本树正式临时交互场景();
    if (!std::ranges::any_of(场景组,[&](const auto& 项) {
        return 项.场景 == 副本.场景 && 项.自我 == 自我 && 项.本窗对端 == 原对端
            && 项.来源.外设窗口 == 消息.窗口节点 && 项.来源.外设场景 == 消息.场景节点;
    })) return {};
    return 场景服务_.采用本窗目标对应(副本,对应,std::move(角色保护),std::move(来源保护));
}

std::optional<新本窗目标对应> 新_世界树类::读取本窗目标对应(稳定编码 场景, 稳定编码 语言存在) const {
    return 场景服务_.读取本窗目标对应(场景,语言存在);
}

bool 新_世界树类::采用本窗身份认知(新本窗身份认知材料 材料) {
    using B = 基础结构操作状态;
    using A = 基础节点组追加状态;
    const auto& c = 材料.对应;
    std::lock_guard 锁(新世界树互斥);
    if (!角色外设场景标识类型_ || !有效(c.场景) || !有效(c.原消息)) return false;
    const auto& 数据 = 全局基础数据集;
    const auto 场景组 = 场景服务_.读取本树正式临时交互场景();
    if (!std::ranges::any_of(场景组,[&](const auto& 项) {
        return 项.场景 == c.场景 && 项.本窗对端 == c.原对端 && 项.来源 == 材料.外设来源;
    })) return false;
    const auto& 键 = 本窗身份认知字段_;
    const auto 当前 = 数据.查询字段(c.场景,键[身份当前]);
    const auto 历史 = 数据.查询字段(c.场景,键[身份历史]);
    if (当前.size() > 1) throw std::logic_error("identity cognition current field is not unique");
    for (const auto& 项 : 历史) {
        const auto 旧 = 读取身份认知记录(std::get<稳定编码>(项.内容),c.场景,键,数据);
        if (旧.原消息 == c.原消息)
            return 旧.已知存在 == c.已知存在 && 旧.原对端 == c.原对端
                && 旧.原角色 == c.原角色 && 旧.语言定义 == c.语言定义;
    }
    if (!当前.empty()) {
        const auto 旧 = 读取身份认知记录(std::get<稳定编码>(当前.front().内容),c.场景,键,数据);
        if (旧.已知存在 != c.已知存在 || 旧.原对端 != c.原对端) return false;
    }
    基础节点组追加请求 请求;
    请求.新节点组.resize(1);
    请求.新节点组.front().字段组 = {
        {键[身份场景],c.场景},{键[身份对端],c.原对端},{键[身份已有],c.已知存在},
        {键[身份原消息],基础值{std::vector<std::uint64_t>{c.原消息.值}}},
        {键[身份原角色],c.原角色},{键[身份语言定义],c.语言定义},{键[身份名称关系],c.名称关系}};
    const 基础组内节点引用 记录{0};
    请求.追加字段组.push_back({c.场景,键[身份历史],记录});
    if (当前.empty()) 请求.追加字段组.push_back({c.场景,键[身份当前],记录});
    请求.只读预期.字段集合组 = {{c.场景,键[身份当前],{},当前},{c.场景,键[身份历史],{},历史}};
    请求.窄写字段键组.push_back({c.场景,键[身份历史]});
    if (当前.empty()) 请求.窄写字段键组.push_back({c.场景,键[身份当前]});
    请求.只读预期.节点组.push_back({c.场景});
    for (const auto 字段 : 键) 请求.只读预期.节点组.push_back({字段});
    请求.容许新增入向预期组 = std::move(材料.完整保护);
    const auto 宿主 = 数据.查询节点组完整结构({c.场景});
    if (宿主.状态 == B::资源失败) throw std::bad_alloc{};
    if (宿主.状态 != B::已完成 || 宿主.节点组.size() != 1 || !宿主.节点组.front().快照) return false;
    std::erase_if(请求.容许新增入向预期组,[&](const auto& 项) {return 项.结构.节点.编码 == c.场景;});
    请求.容许新增入向预期组.push_back(*宿主.节点组.front().快照);
    const auto 写 = 全局基础数据集.原子追加节点组(请求);
    if (写.状态 == A::已完成) {
        if (写.新节点组.size() != 1)
            throw std::logic_error("identity cognition publication receipt incomplete");
        const auto 节点 = 写.新节点组.front();
        const auto 已读 = 读取身份认知记录(节点, c.场景, 键, 数据);
        const auto 历史已读 = 数据.查询字段(c.场景, 键[身份历史]);
        if (!std::ranges::any_of(历史已读, [&](const auto& 项) { return 项.内容 == 基础字段内容{节点}; })
            || 已读.原对端 != c.原对端 || 已读.已知存在 != c.已知存在 || 已读.原消息 != c.原消息
            || 已读.原角色 != c.原角色 || 已读.语言定义 != c.语言定义 || 已读.名称关系 != c.名称关系)
            throw std::logic_error("identity cognition authoritative readback mismatch");
        return true;
    }
    if (写.状态 == A::资源失败) throw std::bad_alloc{};
    if (写.状态 == A::预期不符 || 写.状态 == A::节点不存在 || 写.状态 == A::引用不存在) return false;
    throw std::logic_error("identity cognition publication rejected by dataset, status=" + std::to_string(static_cast<unsigned>(写.状态)));
}

新原消息角色读取结果 新_世界树类::读取原消息场景角色事实(const 新原消息角色来源& 来源,
    std::vector<基础联合节点快照>* 保护) const noexcept {
    using S = 新原消息角色状态;
    using B = 基础结构操作状态;
    try {
        if (!原消息角色来源有效(来源)) return {S::输入拒绝};
        std::lock_guard 锁(新世界树互斥);
        if (!角色外设场景标识类型_) return {S::未配置};
        const auto& 键 = 原消息角色字段_;
        const auto 根 = 全局基础数据集.查询节点组完整结构({世界树根场景_});
        if (根.状态 == B::资源失败) return {S::资源失败};
        if (根.状态 != B::已完成 || 根.节点组.size() != 1 || !根.节点组.front().快照)
            return {S::结构不一致};
        std::set<稳定编码> 记录节点;
        for (const auto& f : 根.节点组.front().快照->结构.字段组) {
            if (f.字段节点 != 键[0]) continue;
            const auto* n = std::get_if<稳定编码>(&f.内容);
            if (!n || !有效(*n) || !记录节点.insert(*n).second) return {S::结构不一致};
        }
        if (记录节点.empty()) {
            if (保护) *保护 = {*根.节点组.front().快照};
            return {S::未找到};
        }
        const auto 批 = 全局基础数据集.查询节点组完整结构({记录节点.begin(), 记录节点.end()});
        if (批.状态 == B::资源失败) return {S::资源失败};
        if (批.状态 != B::已完成 || 批.节点组.size() != 记录节点.size()) return {S::结构不一致};
        std::optional<新原消息场景角色事实> 结果;
        for (const auto& item : 批.节点组) {
            if (!item.快照) return {S::结构不一致};
            const auto& fields = item.快照->结构.字段组;
            const auto 来源项 = std::ranges::find(fields, 键[1], &基础字段关系::字段节点);
            if (来源项 == fields.end() || std::ranges::count(fields, 键[1], &基础字段关系::字段节点) != 1)
                return {S::结构不一致};
            const auto* 值 = std::get_if<基础值>(&来源项->内容);
            const auto* 材料 = 值 ? std::get_if<std::vector<std::uint64_t>>(&值->材料) : nullptr;
            if (!材料 || 材料->size() != 5) return {S::结构不一致};
            if (材料->front() != 来源.M.值) continue;
            if (*材料 != 原消息角色来源材料(来源)) return {S::前提已变化};
            if (结果) return {S::结构不一致};
            const auto 引用 = [&](稳定编码 k) -> std::optional<稳定编码> {
                const auto f = std::ranges::find(fields, k, &基础字段关系::字段节点);
                if (f == fields.end()) return {};
                const auto* n = std::get_if<稳定编码>(&f->内容);
                if (!n || !有效(*n) || std::ranges::count(fields, k, &基础字段关系::字段节点) != 1)
                    throw S::结构不一致;
                return *n;
            };
            const auto 场景 = 引用(键[2]);
            const auto 窗口 = 引用(键[3]);
            const auto 说话者 = 引用(键[4]);
            const auto 受话者 = 引用(键[5]);
            if (!场景 || !窗口 || (说话者 && 说话者 == 受话者)) return {S::结构不一致};
            结果 = 新原消息场景角色事实{item.查询节点, *场景, *窗口, 说话者, 受话者};
        }
        if (保护) {
            std::vector<基础联合节点快照> p{*根.节点组.front().快照};
            for (const auto& item : 批.节点组) p.push_back(*item.快照);
            const auto check = 全局基础数据集.核验联合节点预期(p);
            if (check == 基础节点组追加状态::资源失败) return {S::资源失败};
            if (check != 基础节点组追加状态::已完成) return {S::前提已变化};
            *保护 = std::move(p);
        }
        return 结果 ? 新原消息角色读取结果{S::已完成, 结果} : 新原消息角色读取结果{S::未找到};
    } catch (S 状态) {
        return {状态};
    } catch (...) {
        return {S::资源失败};
    }
}

std::optional<稳定编码> 新_世界树类::确保交互窗口输出队列特征(稳定编码 窗口副本, 稳定编码 输出队列类型) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !有效(窗口副本) || !有效(输出队列类型)) return std::nullopt;
        if (const auto 已有 = 查找顶层特征已加锁(窗口副本, 输出队列类型)) return 已有;
        const auto 添加 = 存在服务_.添加无当前值特征(窗口副本, 输出队列类型);
        if (添加.状态 != 新存在操作状态::已完成 || !添加.特征节点) return std::nullopt;
        return 添加.特征节点;
    } catch (...) { return std::nullopt; }
}

std::optional<稳定编码> 新_世界树类::查找顶层特征已加锁(稳定编码 持有者, 稳定编码 类型根) const {
    const auto 存在 = 存在服务_.获取存在(持有者);
    if (!存在) return std::nullopt;
    std::optional<稳定编码> 命中;
    for (const auto 特征节点 : 存在->特征节点组) {
        const auto 特征 = 特征服务_.获取特征(特征节点);
        if (!特征) throw std::runtime_error("现实交互场景特征不可读");
        if (特征概念服务_.比较单特征概念(特征->特征概念节点, 特征->特征概念节点).特征类型根 != std::optional{类型根})
            continue;
        if (命中) throw std::runtime_error("现实交互场景特征类型重复");
        命中 = 特征节点;
    }
    return 命中;
}

新场景成员建立结果 新_世界树类::登记交互对方成员(
    稳定编码 现实交互场景, 稳定编码 交互对方) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !有效(现实交互场景) || !有效(交互对方) || !参与交互者类型_) return {};
        const auto F = 查找顶层特征已加锁(现实交互场景, *参与交互者类型_);
        if (!F) return {新场景操作状态::结构不一致, {}, {}, {}};
        const auto 特征 = 特征服务_.获取特征(*F);
        if (!特征) return {新场景操作状态::结构不一致, {}, {}, {}};
        const auto 迁入 = 场景服务_.迁移成员存在(交互对方, 现实交互场景);
        if (迁入 != 新场景操作状态::已完成 && 迁入 != 新场景操作状态::无变化) return {迁入, {}, {}, {}};
        // 同一次 owner 调用写“参与交互者”（R95：成员关系与参与特征不分开写）。
        if (特征->当前值 != std::optional<新特征准确值>{新特征准确值{交互对方}}) {
            const auto 更新 = 场景服务_.更新场景内存在特征值(现实交互场景, 现实交互场景, *F,
                新特征准确值{交互对方}, 读取组合真实时间());
            if (更新.状态 != 新场景操作状态::已完成 && 更新.状态 != 新场景操作状态::无变化)
                return {更新.状态, {}, {}, {}};
        }
        return {迁入, 交互对方, {}, {}};
    } catch (...) {
        return {新场景操作状态::资源失败, {}, {}, {}};
    }
}

新场景成员建立结果 新_世界树类::读取参与交互者(稳定编码 现实交互场景) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !有效(现实交互场景) || !参与交互者类型_) return {};
        const auto F = 查找顶层特征已加锁(现实交互场景, *参与交互者类型_);
        if (!F) return {新场景操作状态::结构不一致, {}, {}, {}};
        const auto 特征 = 特征服务_.获取特征(*F);
        if (!特征) return {新场景操作状态::结构不一致, {}, {}, {}};
        const auto *E = 特征->当前值 ? std::get_if<稳定编码>(&*特征->当前值) : nullptr;
        if (!特征->当前值) return {新场景操作状态::存在不存在, {}, {}, {}};
        if (!E) return {新场景操作状态::结构不一致, {}, {}, {}};
        return {新场景操作状态::无变化, *E, {}, {}};
    } catch (...) {
        return {新场景操作状态::资源失败, {}, {}, {}};
    }
}

新场景成员建立结果 新_世界树类::建立或取得交互者副本(
    稳定编码 现实交互场景, 稳定编码 外设交互者, 稳定编码 外设存在标识类型) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !有效(现实交互场景) || !有效(外设交互者) || !有效(外设存在标识类型)
            || 外设交互者.值 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)()))
            return {};
        auto 副本 = 查找标识副本(现实交互场景, 外设存在标识类型, 外设交互者);
        if (副本.状态 == 新场景操作状态::存在不存在) {
            新存在建立请求 请求;
            请求.初始特征组.push_back({外设存在标识类型, static_cast<std::int64_t>(外设交互者.值)});
            副本 = 场景服务_.建立成员存在(现实交互场景, 请求, 读取组合真实时间());
        }
        if ((副本.状态 != 新场景操作状态::已完成 && 副本.状态 != 新场景操作状态::无变化) || !副本.存在节点)
            return 副本;
        // 同一次 owner 调用中写场景的“参与交互者”＝副本（R95），不另起动作。
        if (参与交互者类型_) {
            const auto F = 查找顶层特征已加锁(现实交互场景, *参与交互者类型_);
            if (!F) return {新场景操作状态::结构不一致, {}, {}, {}};
            const auto 特征 = 特征服务_.获取特征(*F);
            if (!特征) return {新场景操作状态::结构不一致, {}, {}, {}};
            if (特征->当前值 != std::optional<新特征准确值>{新特征准确值{*副本.存在节点}}) {
                const auto 更新 = 场景服务_.更新场景内存在特征值(现实交互场景, 现实交互场景, *F,
                    新特征准确值{*副本.存在节点}, 读取组合真实时间());
                if (更新.状态 != 新场景操作状态::已完成 && 更新.状态 != 新场景操作状态::无变化)
                    return {更新.状态, {}, {}, {}};
            }
        }
        return 副本;
    } catch (...) {
        return {新场景操作状态::资源失败, {}, {}, {}};
    }
}

新场景操作状态 新_世界树类::迁移自我(稳定编码 目标场景节点) noexcept {
    std::shared_ptr<新自我场景资源接收接口> 接收;
    auto 结果 = 新场景操作状态::资源失败;
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !自我节点_) return 新场景操作状态::入口拒绝;
        if (自我所在场景_ != std::optional{目标场景节点})
            关注交互场景版本_->fetch_add(1, std::memory_order_acq_rel);
        const auto 状态 = 场景服务_.迁移成员存在(*自我节点_, 目标场景节点);
        if (状态 != 新场景操作状态::已完成 && 状态 != 新场景操作状态::无变化) return 状态;
        自我所在场景_ = 目标场景节点;
        接收 = 自我场景资源接收_;
        结果 = 状态;
        // 同一次 owner 调用维护目标场景的“参与自我”（R95）；目标不是现实交互场景时没有该特征。
        if (状态 == 新场景操作状态::已完成 && 参与自我类型_) {
            const auto F = 查找顶层特征已加锁(目标场景节点, *参与自我类型_);
            if (F) {
                const auto 特征 = 特征服务_.获取特征(*F);
                if (!特征) 结果 = 新场景操作状态::结构不一致;
                else if (特征->当前值 != std::optional<新特征准确值>{新特征准确值{*自我节点_}}) {
                    const auto 更新 = 场景服务_.更新场景内存在特征值(目标场景节点, 目标场景节点, *F,
                        新特征准确值{*自我节点_}, 读取组合真实时间());
                    if (更新.状态 != 新场景操作状态::已完成 && 更新.状态 != 新场景操作状态::无变化)
                        结果 = 更新.状态;
                }
            }
        }
    } catch (...) {
        结果 = 新场景操作状态::资源失败;
    }
    // 迁移事实已成立时，即使后继特征处理失败也通知实际场景；不撤销迁移。
    if (接收) 接收->接收自我场景就绪();
    return 结果;
}

新场景操作状态 新_世界树类::删除空场景(
    稳定编码 场景节点) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ ? 场景服务_.删除空场景(场景节点)
            : 新场景操作状态::入口拒绝;
    } catch (...) {
        return 新场景操作状态::资源失败;
    }
}

新场景特征添加结果 新_世界树类::给存在添加特征(
    稳定编码 场景节点,
    稳定编码 存在节点,
    稳定编码 特征概念节点,
    const 新特征准确值& 初始值,
    const 新状态强时间& 强时间) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ ? 场景服务_.添加场景内存在特征(
            场景节点, 存在节点, 特征概念节点, 初始值, 强时间)
            : 新场景特征添加结果{};
    } catch (...) {
        新场景特征添加结果 结果;
        结果.状态 = 新场景操作状态::资源失败;
        return 结果;
    }
}

新场景特征添加结果 新_世界树类::给场景添加特征(
    稳定编码 场景节点,
    稳定编码 特征概念节点,
    const 新特征准确值& 初始值,
    const 新状态强时间& 强时间) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ ? 场景服务_.添加场景特征(
            场景节点, 特征概念节点, 初始值, 强时间)
            : 新场景特征添加结果{};
    } catch (...) {
        新场景特征添加结果 结果;
        结果.状态 = 新场景操作状态::资源失败;
        return 结果;
    }
}

std::optional<新状态信息> 新_世界树类::查找最近同类型状态(
    稳定编码 场景节点,
    稳定编码 存在节点,
    稳定编码 当前特征概念节点,
    bool& 结构有效) const noexcept {
    结构有效 = false;
    try {
        std::optional<新状态信息> 最近;
        for (const auto 状态节点 : 场景服务_.查询状态列表(场景节点)) {
            const auto 状态 = 状态服务_.获取状态(状态节点);
            if (!状态) return std::nullopt;
            if (状态->被描述存在节点 != 存在节点) continue;
            const auto 概念关系 = 特征概念服务_.比较单特征概念(
                当前特征概念节点, 状态->特征类型概念节点);
            if (概念关系.状态 != 特征概念规则状态::已完成
                || !概念关系.关系) {
                return std::nullopt;
            }
            if (*概念关系.关系 == 单特征概念关系::无可比关系) continue;
            if (状态->强时间.语义 != 新状态时间语义::实例绝对UTC
                || 状态->强时间.纳秒 < 0) {
                return std::nullopt;
            }
            if (!最近 || 状态->强时间.纳秒 > 最近->强时间.纳秒) {
                最近 = *状态;
            } else if (状态->强时间.纳秒 == 最近->强时间.纳秒
                && 状态->节点 != 最近->节点) {
                return std::nullopt;
            }
        }
        结构有效 = true;
        return 最近;
    } catch (...) {
        return std::nullopt;
    }
}

新世界I64组合准备 新_世界树类::准备存在I64增量(
    const 新世界I64组合请求& 请求) noexcept {
    try {
        auto 内容 = std::make_unique<新世界I64组合准备::实现>();
        内容->所有者 = this;
        内容->请求 = 请求;
        auto& 材料 = 内容->材料;
        材料.场景节点 = 请求.场景节点;
        材料.存在节点 = 请求.存在节点;
        材料.特征节点 = 请求.特征节点;
        {
            std::lock_guard 锁(新世界树互斥);
            if (!已初始化_) 世界I64组合故障(L"组合world尚未初始化。");
            auto [特征, 类型] = 读取组合目标(
                场景服务_, 存在服务_, 特征服务_, 世界树根场景_, 请求);
            内容->原特征 = std::move(特征);
            内容->特征类型根 = 类型;
            材料.前值 = std::get<std::int64_t>(*内容->原特征.当前值);
            if ((请求.增量 > 0 && 材料.前值 > (std::numeric_limits<std::int64_t>::max)() - 请求.增量)
                || (请求.增量 < 0 && 材料.前值 < (std::numeric_limits<std::int64_t>::min)() - 请求.增量))
                世界I64组合故障(L"I64增量算术越界，不钳制为上限或零增量。");
            材料.后值 = 材料.前值 + 请求.增量;
        }
        const auto 复核定位 = [&]() {
            const auto [特征, 类型] = 读取组合目标(
                场景服务_, 存在服务_, 特征服务_, 世界树根场景_, 请求);
            if (!已初始化_ || 特征 != 内容->原特征 || 类型 != 内容->特征类型根)
                世界I64组合故障(L"组合准备期间目标定位、当前值或特征类型发生变化。");
        };
        if (请求.增量 != 0) {
            bool 结构有效 = false;
            auto 前状态 = 查找最近同类型状态(
                请求.场景节点, 请求.存在节点, 内容->原特征.特征概念节点, 结构有效);
            if (!结构有效) 世界I64组合故障(L"组合目标最近同类型状态结构不可读。");
            if (!前状态) {
                const auto 取样时间 = 读取组合真实时间();
                const auto 取样 = 存在服务_.建立当前I64特征状态(
                    请求.存在节点, 请求.特征节点, 内容->特征类型根, 材料.前值, 取样时间);
                if (取样.状态 != 新存在操作状态::已完成 || !取样.状态结果
                    || !取样.状态结果->状态节点 || 取样.特征结果 || 取样.专属概念结果)
                    世界I64组合故障(L"缺失前状态的当前准确值取样未完成。");
                {
                    std::lock_guard 锁(新世界树互斥);
                    复核定位();
                    if (!组合场景挂接成功(场景服务_.添加状态(
                        请求.场景节点, *取样.状态结果->状态节点)))
                        世界I64组合故障(L"真实当前前状态挂接失败，保留已发表状态。");
                }
                前状态 = 状态服务_.获取状态(*取样.状态结果->状态节点);
            }
            if (!前状态 || 前状态->被描述存在节点 != 请求.存在节点
                || 前状态->来源实例特征节点 != 请求.特征节点
                || 前状态->固定准确值 != 新特征准确值{材料.前值}
                || 前状态->强时间.语义 != 新状态时间语义::实例绝对UTC
                || 前状态->强时间.纳秒 < 0)
                世界I64组合故障(L"最近前状态不能证明本次准确前值，禁止补造过去状态。");
            const auto 前定义 = 特征服务_.捕获特征匹配定义(前状态->特征类型概念节点);
            if (!前定义 || 前定义->特征类型根 != 内容->特征类型根)
                世界I64组合故障(L"组合前状态与目标特征不属于同一类型根。");
            const auto 动作时间 = 读取组合真实时间();
            if (动作时间.纳秒 < 前状态->强时间.纳秒)
                世界I64组合故障(L"动作真实时间早于前状态，禁止伪造递增时间。");
            {
                std::lock_guard 锁(新世界树互斥);
                复核定位();
            }
            // 动作owner可能回调task方法投影，必须在world/feature锁外执行。
            const auto 动作结果 = 动态服务_.建立动作动态({请求.执行主体节点,
                请求.动作定义节点, 请求.动作来源节点, 请求.存在节点, 请求.特征节点, 动作时间});
            if (动作结果.状态 != 新动态操作状态::已完成 || !动作结果.动态节点)
                世界I64组合故障(L"本次普通动作未新建完成或已有未消费动作，禁止重放。");
            {
                std::lock_guard 锁(新世界树互斥);
                复核定位();
                if (!组合场景挂接成功(场景服务_.添加动态(请求.场景节点, *动作结果.动态节点)))
                    世界I64组合故障(L"普通动作场景挂接失败，禁止删除已发表动作。");
            }
            内容->动作 = 动态服务_.获取动态(*动作结果.动态节点);
            内容->前状态 = 状态服务_.获取状态(前状态->节点);
            if (!内容->动作 || 内容->动作->种类 != 新动态种类::动作
                || 内容->动作->主题存在节点 != 请求.执行主体节点
                || 内容->动作->动作定义节点 != std::optional<稳定编码>{请求.动作定义节点}
                || 内容->动作->动作来源节点 != std::optional<稳定编码>{请求.动作来源节点}
                || 内容->动作->动作目标存在节点 != std::optional<稳定编码>{请求.存在节点}
                || 内容->动作->动作目标特征节点 != std::optional<稳定编码>{请求.特征节点}
                || 内容->动作->动作目标种类 != 新动作目标种类::普通存在
                || 内容->动作->动作目标任务虚拟存在 || !内容->动作->动作结果组.empty()
                || 内容->动作->动作时间 != std::optional<新状态强时间>{动作时间}
                || !内容->前状态 || 内容->前状态->被描述存在节点 != 请求.存在节点
                || 内容->前状态->来源实例特征节点 != 请求.特征节点
                || 内容->前状态->固定准确值 != 新特征准确值{材料.前值}
                || 内容->前状态->强时间 != 前状态->强时间)
                世界I64组合故障(L"组合动作或前状态正式读回不完整。");
            材料.普通动作节点 = 动作结果.动态节点;
            材料.前状态节点 = 前状态->节点;
        }
        材料.核心时间 = 读取组合真实时间();
        if (内容->动作 && 材料.核心时间.纳秒 < 内容->动作->动作时间->纳秒)
            世界I64组合故障(L"组合见证时间早于已发表动作。");
        {
            std::lock_guard 锁(新世界树互斥);
            复核定位();
            // 所有前S/动作/P对F的消费者引用均已建立，随后只交付只读见证。
            材料.特征保护 = 读取组合完整保护(请求.特征节点);
            复核定位();
        }
        return 新世界I64组合准备{std::move(内容)};
    } catch (...) {
        世界I64组合故障(L"世界I64组合准备遇到工程异常，保留已发表现场。");
    }
}

新世界I64组合准备材料 新_世界树类::读取存在I64组合准备(
    const 新世界I64组合准备& 准备) const noexcept {
    try {
        if (!准备.实现_) 世界I64组合故障(L"读取缺少组合准备。");
        const auto& 内容 = *准备.实现_;
        内容.核对线程();
        if (内容.所有者 != this || 内容.已完成)
            世界I64组合故障(L"读取组合准备owner不符或已经消费。");
        return 内容.材料;
    } catch (...) {
        世界I64组合故障(L"读取组合准备出现工程异常。");
    }
}

新世界I64组合结果 新_世界树类::提交存在I64增量并形成动态(
    新世界I64组合准备& 准备, const 基础封存追加片段& 附加片段) noexcept {
    try {
        if (!准备.实现_) 世界I64组合故障(L"提交缺少组合准备。");
        auto& 内容 = *准备.实现_;
        内容.核对线程();
        if (内容.所有者 != this || 内容.已完成)
            世界I64组合故障(L"提交组合准备owner不符或重复消费。");
        const auto& 材料 = 内容.材料;
        const auto 复核定位 = [&]() {
            if (!已初始化_) 世界I64组合故障(L"组合world已失效。");
            const auto [特征, 类型] = 读取组合目标(
                场景服务_, 存在服务_, 特征服务_, 世界树根场景_, 内容.请求);
            if (特征 != 内容.原特征 || 类型 != 内容.特征类型根)
                世界I64组合故障(L"动作准备后组合目标材料发生变化，禁止覆盖或重放。");
        };
        {
            std::lock_guard 锁(新世界树互斥);
            复核定位();
            if (!组合快照相同(读取组合完整保护(材料.特征节点), 材料.特征保护))
                世界I64组合故障(L"封存后特征完整保护发生变化，已发表动作保留。");
        }

        if (内容.请求.增量 == 0) {
            if (材料.前值 != 材料.后值 || 材料.普通动作节点 || 材料.前状态节点
                || 内容.动作 || 内容.前状态)
                世界I64组合故障(L"零增量组合准备包含虚构动作或状态。");
            // 真实非空附加片段自身携带完整F预期；不造只含保护的空world片段。
            const auto 发布 = 全局基础数据集.原子追加封存片段组({附加片段});
            if (发布.状态 != 基础节点组追加状态::已完成 || 发布.片段回执组.size() != 1
                || !发布.片段回执组.front().对应片段(附加片段))
                世界I64组合故障(L"零增量附加片段发布未完整完成，保留现场。");
            内容.已完成 = true;
            return {true, std::nullopt, 发布.片段回执组.front()};
        }

        if (!内容.前状态 || !内容.动作 || !材料.前状态节点 || !材料.普通动作节点)
            世界I64组合故障(L"非零组合缺少本次真实前状态或动作。");
        // 显式动态读取与投影均不持world锁。
        const auto 动作 = 动态服务_.获取动态(*材料.普通动作节点);
        const auto 前状态 = 状态服务_.获取状态(*材料.前状态节点);
        if (!动作 || *动作 != *内容.动作 || !前状态 || *前状态 != *内容.前状态)
            世界I64组合故障(L"提交前普通动作或前状态偏离冻结材料。");
        {
            std::lock_guard 锁(新世界树互斥);
            const auto 场景动作 = 场景服务_.查询动态列表(材料.场景节点);
            const auto 场景状态 = 场景服务_.查询状态列表(材料.场景节点);
            if (std::count(场景动作.begin(), 场景动作.end(), *材料.普通动作节点) != 1
                || std::count(场景状态.begin(), 场景状态.end(), *材料.前状态节点) != 1)
                世界I64组合故障(L"组合动作或前状态的场景组织引用丢失。");
            复核定位();
        }

        auto 特征准备 = 特征服务_.准备顶层I64更新(材料.特征节点, 材料.后值);
        if (特征准备.状态 != 新特征I64准备状态::已准备 || !特征准备.准备
            || 特征准备.准备->特征节点() != 材料.特征节点
            || 特征准备.准备->原当前值() != std::optional<std::int64_t>{材料.前值}
            || 特征准备.准备->新当前值() != 材料.后值 || !特征准备.准备->核心有变化())
            世界I64组合故障(L"联合核心准备未取得本次准确前后值，已发表动作保留。");
        const auto 提交 = 特征服务_.提交顶层I64更新(*特征准备.准备, {附加片段});
        if (提交.状态 != 基础节点组追加状态::已完成 || 提交.附加片段回执组.size() != 1
            || !提交.附加片段回执组.front().对应片段(附加片段))
            世界I64组合故障(L"F与附加片段联合提交未完整完成，不重放动作。");
        const auto 特征结果 = 特征服务_.完成顶层I64更新(*特征准备.准备);
        if (特征结果.状态 != 新特征写入状态::已完成 || !特征结果.当前值已改变)
            世界I64组合故障(L"F核心已发表但聚合收尾不完整，保留已发表事实。");

        // 这里只重取真实时间。逻辑占用继续阻止F写/删，不持F互斥等待时钟。
        auto 后时间 = 读取组合真实时间();
        if (后时间.纳秒 < 材料.核心时间.纳秒)
            世界I64组合故障(L"真实UTC时钟倒退，无法形成动作后的真实状态。");
        while (后时间.纳秒 == 内容.动作->动作时间->纳秒) {
            std::this_thread::yield();
            后时间 = 读取组合真实时间();
            if (后时间.纳秒 < 材料.核心时间.纳秒)
                世界I64组合故障(L"等待真实后状态时间期间UTC倒退。");
        }
        const auto 存在结果 = 存在服务_.完成已提交I64特征变化(
            材料.存在节点, 材料.特征节点, 特征结果, 内容.特征类型根, 材料.后值, 后时间);
        if (存在结果.状态 != 新存在操作状态::已完成 || !存在结果.状态结果
            || !存在结果.状态结果->状态节点)
            世界I64组合故障(L"核心已发表但EC/后状态派生未完整完成，不重写F。");
        const auto 后状态节点 = *存在结果.状态结果->状态节点;
        const auto 后状态 = 状态服务_.获取状态(后状态节点);
        if (!后状态 || 后状态->被描述存在节点 != 材料.存在节点
            || 后状态->来源实例特征节点 != 材料.特征节点
            || 后状态->固定准确值 != 新特征准确值{材料.后值}
            || 后状态->强时间 != 后时间)
            世界I64组合故障(L"已发表后状态读回与本次组合结果不符。");
        const auto 后定义 = 特征服务_.捕获特征匹配定义(后状态->特征类型概念节点);
        if (!后定义 || 后定义->特征类型根 != 内容.特征类型根)
            世界I64组合故障(L"组合前后状态特征类型根不一致。");
        {
            std::lock_guard 锁(新世界树互斥);
            const auto [当前特征, 当前类型] = 读取组合目标(
                场景服务_, 存在服务_, 特征服务_, 世界树根场景_, 内容.请求);
            if (当前类型 != 内容.特征类型根
                || 当前特征.当前值 != std::optional<新特征准确值>{新特征准确值{材料.后值}}
                || !组合场景挂接成功(场景服务_.添加状态(材料.场景节点, 后状态节点)))
                世界I64组合故障(L"组合后状态场景挂接失败，保留已发表事实。");
        }

        新世界动态发布结果 动态发布;
        动态发布.动态建立结果 = 动态服务_.建立原子动态(
            材料.存在节点, *材料.前状态节点, 后状态节点);
        if (动态发布.动态建立结果->状态 != 新动态操作状态::已完成
            || !动态发布.动态建立结果->动态节点)
            世界I64组合故障(L"组合前后状态的真实变化动态建立未完成。");
        const auto 变化动态节点 = *动态发布.动态建立结果->动态节点;
        {
            std::lock_guard 锁(新世界树互斥);
            动态发布.场景挂接结果 = 场景服务_.添加动态(材料.场景节点, 变化动态节点);
            if (!组合场景挂接成功(*动态发布.场景挂接结果))
                世界I64组合故障(L"真实变化动态挂接失败，禁止删除已发表D。");
        }
        动态发布.概念处理结果 = 动态概念抽象服务_.处理新动态(变化动态节点);
        if (!动态概念处理成功(动态发布.概念处理结果->状态))
            世界I64组合故障(L"真实变化动态概念分类或抽象未完成。");
        switch (动态发布.概念处理结果->状态) {
        case 新动态概念自动抽象状态::已采用已有概念:
            动态发布.状态 = 新世界动态发布状态::已完成并采用已有概念; break;
        case 新动态概念自动抽象状态::已形成并采用上位概念:
            动态发布.状态 = 新世界动态发布状态::已完成并形成上位概念; break;
        case 新动态概念自动抽象状态::已是聚合概念:
            动态发布.状态 = 新世界动态发布状态::已完成且已有聚合概念; break;
        default:
            动态发布.状态 = 新世界动态发布状态::已完成并保留实例概念; break;
        }
        const auto 关联 = 动态服务_.关联动作结果(
            *材料.普通动作节点, 变化动态节点, 新动作结果关系类型::导致变化);
        if (关联 != 新动态操作状态::已完成 && 关联 != 新动态操作状态::无变化)
            世界I64组合故障(L"真实变化动态未能关联本次普通动作。");
        const auto 最终动态 = 动态服务_.获取动态(变化动态节点);
        const auto 最终动作 = 动态服务_.获取动态(*材料.普通动作节点);
        if (!最终动态 || 最终动态->种类 != 新动态种类::原子
            || 最终动态->主题存在节点 != 材料.存在节点
            || 最终动态->状态节点组 != std::vector<稳定编码>{*材料.前状态节点, 后状态节点}
            || !最终动作 || 最终动作->动作结果组 != std::vector<新动作结果关联>{
                {新动作结果关系类型::导致变化, 变化动态节点}})
            世界I64组合故障(L"动作和变化动态完成引用未精确读回。");
        {
            std::lock_guard 锁(新世界树互斥);
            const auto 动态组 = 场景服务_.查询动态列表(材料.场景节点);
            const auto 状态组 = 场景服务_.查询状态列表(材料.场景节点);
            if (std::count(动态组.begin(), 动态组.end(), *材料.普通动作节点) != 1
                || std::count(动态组.begin(), 动态组.end(), 变化动态节点) != 1
                || std::count(状态组.begin(), 状态组.end(), *材料.前状态节点) != 1
                || std::count(状态组.begin(), 状态组.end(), 后状态节点) != 1)
                世界I64组合故障(L"组合结果的场景组织未完整读回。");
        }
        新世界特征变化结果 变化;
        变化.状态 = 新世界特征变化状态::已完成;
        变化.前状态节点 = 材料.前状态节点;
        变化.新状态节点 = 后状态节点;
        变化.特征更新结果 = 新场景特征值更新结果{
            新场景操作状态::已完成, 存在结果, 后状态节点};
        变化.动态发布结果 = std::move(动态发布);
        变化.动作关联结果 = 关联;
        特征服务_.结束顶层I64更新(*特征准备.准备);
        内容.已完成 = true;
        return {false, std::move(变化), 提交.附加片段回执组.front()};
    } catch (...) {
        世界I64组合故障(L"组合提交或派生遇到工程异常，保留动作和全部已发表事实。");
    }
}

新动态概念自动抽象结果 新_世界树类::处理已登记动态概念(
    const 新_场景类& 场景视图, 稳定编码 场景节点, 稳定编码 动态节点) noexcept {
    新动态概念自动抽象结果 结果;
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !有效(动态节点) || !场景视图.是场景节点(场景节点)) return 结果;
        const auto 场景 = 场景视图.获取场景(场景节点);
        const auto 动态 = 动态服务_.获取动态(动态节点);
        结果.状态 = 新动态概念自动抽象状态::结构不一致;
        if (!场景 || !动态 || 动态->种类 != 新动态种类::原子 || 动态->状态节点组.size() != 2
            || std::count(场景->动态节点组.begin(), 场景->动态节点组.end(), 动态节点) != 1
            || std::count(场景->直接成员存在组.begin(), 场景->直接成员存在组.end(), 动态->主题存在节点) != 1)
            return 结果;
        const auto 前 = 状态服务_.获取状态(动态->状态节点组[0]);
        const auto 后 = 状态服务_.获取状态(动态->状态节点组[1]);
        const auto 存在 = 存在服务_.获取存在(动态->主题存在节点);
        if (!前 || !后 || !存在 || 前->被描述存在节点 != 动态->主题存在节点
            || 后->被描述存在节点 != 动态->主题存在节点 || 前->来源实例特征节点 != 后->来源实例特征节点
            || !有效(前->来源实例特征节点)
            || std::count(存在->特征节点组.begin(), 存在->特征节点组.end(), 前->来源实例特征节点) != 1
            || std::count(场景->状态节点组.begin(), 场景->状态节点组.end(), 前->节点) != 1
            || std::count(场景->状态节点组.begin(), 场景->状态节点组.end(), 后->节点) != 1
            || 前->强时间.语义 != 新状态时间语义::实例绝对UTC
            || 后->强时间.语义 != 新状态时间语义::实例绝对UTC
            || 前->强时间.纳秒 < 0 || 后->强时间.纳秒 <= 前->强时间.纳秒) return 结果;
        const auto 特征 = 特征服务_.获取特征(前->来源实例特征节点);
        if (!特征) return 结果;
        const auto 前类型 = 特征概念服务_.比较单特征概念(前->特征类型概念节点, 前->特征类型概念节点);
        const auto 后类型 = 特征概念服务_.比较单特征概念(后->特征类型概念节点, 后->特征类型概念节点);
        const auto 特征类型 = 特征概念服务_.比较单特征概念(特征->特征概念节点, 特征->特征概念节点);
        if (前类型.状态 != 特征概念规则状态::已完成 || !前类型.特征类型根
            || 后类型.状态 != 特征概念规则状态::已完成 || 后类型.特征类型根 != 前类型.特征类型根
            || 特征类型.状态 != 特征概念规则状态::已完成 || 特征类型.特征类型根 != 前类型.特征类型根)
            return 结果;
        return 动态概念抽象服务_.处理新动态(动态节点);
    } catch (...) {
        结果.状态 = 新动态概念自动抽象状态::资源失败;
        return 结果;
    }
}

新世界特征变化结果 新_世界树类::更新存在特征并形成动态(
    稳定编码 场景节点,
    稳定编码 存在节点,
    稳定编码 特征节点,
    const 新特征准确值& 新值,
    const 新状态强时间& 强时间,
    std::optional<稳定编码> 动作动态节点) noexcept {
    新世界特征变化结果 结果;
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_) {
            结果.状态 = 新世界特征变化状态::世界树未初始化;
            return 结果;
        }
        if (强时间.语义 != 新状态时间语义::实例绝对UTC
            || 强时间.纳秒 < 0) {
            结果.状态 = 新世界特征变化状态::时间不合法;
            return 结果;
        }
        if (!场景服务_.是场景节点(场景节点)) {
            结果.状态 = 新世界特征变化状态::场景不存在;
            return 结果;
        }
        const bool 是场景自身 = 存在节点 == 场景节点;
        const auto 所属场景 = 是场景自身
            ? std::optional<稳定编码>{场景节点}
            : 场景服务_.查询所属场景(存在节点);
        if (!所属场景 || *所属场景 != 场景节点) {
            结果.状态 = 新世界特征变化状态::存在不属于场景;
            return 结果;
        }
        const auto 存在 = 存在服务_.获取存在(存在节点);
        const auto 特征 = 特征服务_.获取特征(特征节点);
        if (!存在 || !特征
            || std::find(存在->特征节点组.begin(),
                存在->特征节点组.end(), 特征节点)
                == 存在->特征节点组.end()) {
            结果.状态 = 新世界特征变化状态::特征不属于存在;
            return 结果;
        }

        std::optional<新动态信息> 动作信息;
        if (动作动态节点) {
            const auto 场景动态 = 场景服务_.查询动态列表(场景节点);
            动作信息 = 动态服务_.获取动态(*动作动态节点);
            if (!动作信息 || 动作信息->种类 != 新动态种类::动作
                || !动作信息->动作目标存在节点
                || !动作信息->动作时间
                || *动作信息->动作目标存在节点 != 存在节点
                || 动作信息->动作目标特征节点
                    != std::optional<稳定编码>{特征节点}
                || 动作信息->动作时间->语义
                    != 新状态时间语义::实例绝对UTC
                || 动作信息->动作时间->纳秒 > 强时间.纳秒
                || std::find(场景动态.begin(), 场景动态.end(),
                    *动作动态节点) == 场景动态.end()) {
                结果.状态 = 新世界特征变化状态::动作不匹配;
                return 结果;
            }
        }

        bool 状态结构有效 = false;
        const auto 前状态 = 查找最近同类型状态(
            场景节点, 存在节点, 特征->特征概念节点, 状态结构有效);
        if (!状态结构有效) {
            结果.状态 = 新世界特征变化状态::结构不一致;
            return 结果;
        }
        if (前状态 && 强时间.纳秒 <= 前状态->强时间.纳秒) {
            结果.状态 = 新世界特征变化状态::时间非递增;
            结果.前状态节点 = 前状态->节点;
            return 结果;
        }
        if (前状态 && 动作信息
            && 动作信息->动作时间->纳秒 < 前状态->强时间.纳秒) {
            结果.状态 = 新世界特征变化状态::动作不匹配;
            结果.前状态节点 = 前状态->节点;
            return 结果;
        }

        结果.特征更新结果 = 场景服务_.更新场景内存在特征值(
            场景节点, 存在节点, 特征节点, 新值, 强时间);
        if (结果.特征更新结果->状态 == 新场景操作状态::存在前提已变化) {
            结果.状态 = 新世界特征变化状态::前提已变化;
            return 结果;
        }
        if (结果.特征更新结果->状态 == 新场景操作状态::无变化) {
            结果.状态 = 新世界特征变化状态::无变化;
            if (前状态) 结果.前状态节点 = 前状态->节点;
            return 结果;
        }
        if (结果.特征更新结果->状态 != 新场景操作状态::已完成
            || !结果.特征更新结果->状态节点) {
            结果.状态 = 新世界特征变化状态::特征更新未完成;
            if (前状态) 结果.前状态节点 = 前状态->节点;
            if (结果.特征更新结果->状态节点) {
                结果.新状态节点 = 结果.特征更新结果->状态节点;
            }
            return 结果;
        }
        结果.新状态节点 = 结果.特征更新结果->状态节点;
        const auto 新状态 = 状态服务_.获取状态(*结果.新状态节点);
        if (!新状态) {
            结果.状态 = 新世界特征变化状态::结构不一致;
            return 结果;
        }
        if (!前状态) {
            结果.状态 = 新世界特征变化状态::已生成状态但无可连接前状态;
            return 结果;
        }
        const auto 前定位 = 特征概念服务_.比较单特征概念(
            前状态->特征类型概念节点, 前状态->特征类型概念节点);
        const auto 后定位 = 特征概念服务_.比较单特征概念(
            新状态->特征类型概念节点, 新状态->特征类型概念节点);
        if (前定位.状态 != 特征概念规则状态::已完成 || !前定位.特征类型根
            || 后定位.状态 != 特征概念规则状态::已完成 || !后定位.特征类型根
            || !特征概念服务_.获取特征概念(*前定位.特征类型根)
            || !特征概念服务_.获取特征概念(*后定位.特征类型根)) {
            结果.状态 = 新世界特征变化状态::结构不一致;
            return 结果;
        }
        if (前定位.特征类型根 != 后定位.特征类型根) {
            结果.状态 = 新世界特征变化状态::已生成状态但无可连接前状态;
            return 结果;
        }
        结果.前状态节点 = 前状态->节点;
        结果.动态发布结果 = 完成动态发布(
            场景节点,
            动态服务_.建立原子动态(
                存在节点, 前状态->节点, 新状态->节点));
        if (!结果.动态发布结果->成功()) {
            结果.状态 = 新世界特征变化状态::动态发布未完成;
            return 结果;
        }
        if (动作动态节点) {
            const auto 结果动态 = 结果.动态发布结果->动态建立结果
                ? 结果.动态发布结果->动态建立结果->动态节点
                : std::nullopt;
            if (!结果动态) {
                结果.状态 = 新世界特征变化状态::结构不一致;
                return 结果;
            }
            结果.动作关联结果 = 关联动作结果(
                场景节点, *动作动态节点, *结果动态,
                新动作结果关系类型::导致变化);
            if (*结果.动作关联结果 != 新动态操作状态::已完成
                && *结果.动作关联结果 != 新动态操作状态::无变化) {
                结果.状态 = 新世界特征变化状态::已改变但动作关联未完成;
                return 结果;
            }
        }
        结果.状态 = 新世界特征变化状态::已完成;
        return 结果;
    } catch (...) {
        结果.状态 = 新世界特征变化状态::资源失败;
        return 结果;
    }
}

新世界特征变化结果 新_世界树类::更新存在引用并形成动态(
    稳定编码 场景, 稳定编码 主体, 稳定编码 特征,
    稳定编码 新目标, 稳定编码 既有动作) noexcept {
    try {
        新世界特征变化结果 结果;
        const auto 前提变化 = [&]() {
            结果.状态 = 新世界特征变化状态::前提已变化;
            return 结果;
        };
        if (!已初始化_) { 结果.状态 = 新世界特征变化状态::世界树未初始化; return 结果; }
        // 在读取语义之前取得定位保护，后续同CAS验证；不引入世界总锁。
        std::vector<稳定编码> 定位节点{场景, 主体, 特征, 既有动作};
        std::sort(定位节点.begin(), 定位节点.end());
        定位节点.erase(std::unique(定位节点.begin(), 定位节点.end()), 定位节点.end());
        基础节点组追加请求 保护请求;
        for (const auto 节点 : 定位节点)
            保护请求.预期联合节点组.push_back(读取组合完整保护(节点));
        if (!场景服务_.是场景节点(场景)
            || !场景服务_.存在属于场景范围(世界树根场景_, 场景))
            世界I64组合故障(L"单引用更新场景不属于本世界");
        if (主体 != 场景 && 场景服务_.查询所属场景(主体) != std::optional<稳定编码>{场景})
            return 前提变化();
        const auto 存在信息 = 存在服务_.获取存在(主体);
        const auto F = 特征服务_.获取特征(特征);
        const auto 动作 = 动态服务_.获取动态(既有动作);
        if (!存在信息 || !F || F->上级特征节点
            || std::find(存在信息->特征节点组.begin(), 存在信息->特征节点组.end(), 特征)
                == 存在信息->特征节点组.end()) return 前提变化();
        const auto 定义 = 特征服务_.捕获特征匹配定义(F->特征概念节点);
        if (!定义 || 定义->材料类型 != 特征概念材料物理类型::存在节点引用
            || (F->当前值 && !std::holds_alternative<稳定编码>(*F->当前值)))
            世界I64组合故障(L"单引用更新目标不是存在引用特征");
        const auto 场景动作 = 场景服务_.查询动态列表(场景);
        if (!动作 || 动作->种类 != 新动态种类::动作 || 动作->主题存在节点 != 主体
            || 动作->动作目标存在节点 != std::optional<稳定编码>{主体}
            || 动作->动作目标特征节点 != std::optional<稳定编码>{特征}
            || !动作->动作定义节点 || !动作->动作来源节点 || !动作->动作时间
            || 动作->动作时间->语义 != 新状态时间语义::实例绝对UTC
            || std::count(场景动作.begin(), 场景动作.end(), 既有动作) != 1)
            世界I64组合故障(L"单引用更新动作身份或场景不匹配");
        for (const auto 节点 : {*动作->动作定义节点, *动作->动作来源节点}) {
            if (std::find(定位节点.begin(), 定位节点.end(), 节点) != 定位节点.end()) continue;
            定位节点.push_back(节点);
            保护请求.预期联合节点组.push_back(读取组合完整保护(节点));
        }
        bool 状态结构有效 = false;
        const auto 前状态 = 查找最近同类型状态(场景, 主体, 定义->特征类型根, 状态结构有效);
        if (!状态结构有效) return 前提变化();
        if (F->当前值) {
            if (!前状态 || 前状态->来源实例特征节点 != 特征
                || 前状态->固定准确值 != F->当前值
                || 动作->动作时间->纳秒 <= 前状态->强时间.纳秒) return 前提变化();
            结果.前状态节点 = 前状态->节点;
            保护请求.预期联合节点组.push_back(读取组合完整保护(前状态->节点));
        } else if (前状态) return 前提变化();
        if (特征服务_.获取特征(特征) != F || 存在服务_.获取存在(主体) != 存在信息
            || 动态服务_.获取动态(既有动作) != 动作
            || 特征服务_.捕获特征匹配定义(F->特征概念节点) != 定义) return 前提变化();
        const auto 封存 = 全局基础数据集.封存原子追加片段(保护请求);
        if (封存.状态 != 基础节点组追加状态::已完成 || !封存.片段) {
            const std::wstring 说明 = L"单引用更新定位保护无法封存 状态=" + std::to_wstring(static_cast<int>(封存.状态))
                + L" 保护数=" + std::to_wstring(保护请求.预期联合节点组.size());
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"世界I64组合更新", 说明.c_str());
        }
        auto 准备 = 特征服务_.准备顶层存在引用更新(特征, 新目标);
        if (准备.状态 == 新特征I64准备状态::预期已变化
            || 准备.状态 == 新特征I64准备状态::联合更新占用) return 前提变化();
        if (准备.状态 != 新特征I64准备状态::已准备 || !准备.准备)
            世界I64组合故障(L"单引用更新准备失败");
        const auto 提交 = 特征服务_.提交顶层存在引用更新(*准备.准备, {*封存.片段});
        if (提交.状态 == 基础节点组追加状态::预期不符) {
            特征服务_.取消顶层存在引用更新(*准备.准备);
            return 前提变化();
        }
        if (提交.状态 != 基础节点组追加状态::已完成 || 提交.附加片段回执组.size() != 1
            || !提交.附加片段回执组.front().对应片段(*封存.片段))
            世界I64组合故障(L"单引用更新与定位保护联合提交失败");
        const auto F结果 = 特征服务_.完成顶层存在引用更新(*准备.准备);
        if (F结果.状态 != 新特征写入状态::已完成 && F结果.状态 != 新特征写入状态::无变化)
            世界I64组合故障(L"单引用更新历史聚合未完成");
        if (!F结果.当前值已改变) {
            特征服务_.结束顶层存在引用更新(*准备.准备);
            结果.状态 = 新世界特征变化状态::无变化;
            return 结果;
        }
        auto 后时间 = 读取组合真实时间();
        const auto 截止 = std::chrono::steady_clock::now() + std::chrono::seconds(1);
        while (后时间.纳秒 <= 动作->动作时间->纳秒
            || (前状态 && 后时间.纳秒 <= 前状态->强时间.纳秒)) {
            if (后时间.纳秒 < 动作->动作时间->纳秒
                || std::chrono::steady_clock::now() >= 截止)
                世界I64组合故障(L"单引用更新后状态UTC未正常推进");
            std::this_thread::yield();
            后时间 = 读取组合真实时间();
        }
        const auto E结果 = 存在服务_.完成已提交存在引用特征变化(
            主体, 特征, F结果, 定义->特征类型根, 新目标, 后时间);
        if (E结果.状态 != 新存在操作状态::已完成 || !E结果.状态结果 || !E结果.状态结果->状态节点)
            世界I64组合故障(L"单引用已发表但存在概念或状态派生失败");
        const auto 后S = *E结果.状态结果->状态节点;
        if (!组合场景挂接成功(场景服务_.添加状态(场景, 后S)))
            世界I64组合故障(L"单引用后状态挂接失败");
        结果.新状态节点 = 后S;
        结果.特征更新结果 = 新场景特征值更新结果{新场景操作状态::已完成, E结果, 后S};
        if (前状态) {
            结果.动态发布结果 = 完成动态发布(场景,
                动态服务_.建立原子动态(主体, 前状态->节点, 后S));
            if (!结果.动态发布结果->成功() || !结果.动态发布结果->动态建立结果
                || !结果.动态发布结果->动态建立结果->动态节点)
            {
                const auto& pub=*结果.动态发布结果;
                const auto status = pub.动态建立结果 ? static_cast<int>(pub.动态建立结果->状态) : 0;
                const auto info=std::wstring(L"单引用真实变化动态派生失败，世界=")+std::to_wstring(int(pub.状态))
                    +L" 动态="+std::to_wstring(status);
                世界I64组合故障(info.c_str());
            }
            const auto D = *结果.动态发布结果->动态建立结果->动态节点;
            结果.动作关联结果 = 关联动作结果(场景, 既有动作, D, 新动作结果关系类型::导致变化);
            if (*结果.动作关联结果 != 新动态操作状态::已完成
                && *结果.动作关联结果 != 新动态操作状态::无变化)
                世界I64组合故障(L"单引用动作结果关联失败");
            const auto 后动作 = 动态服务_.获取动态(既有动作);
            const auto 后动态 = 动态服务_.获取动态(D);
            if (!后动作 || std::count(后动作->动作结果组.begin(), 后动作->动作结果组.end(),
                    新动作结果关联{新动作结果关系类型::导致变化, D}) != 1
                || !后动态 || 后动态->主题存在节点 != 主体
                || 后动态->状态节点组 != std::vector<稳定编码>{前状态->节点, 后S})
                世界I64组合故障(L"单引用动作和变化动态正式读回失败");
        }
        const auto 后状态 = 状态服务_.获取状态(后S);
        if (!后状态 || 后状态->被描述存在节点 != 主体
            || 后状态->来源实例特征节点 != 特征
            || 后状态->固定准确值 != 新特征准确值{新目标})
            世界I64组合故障(L"单引用后状态正式读回失败");
        const auto 场景状态 = 场景服务_.查询状态列表(场景);
        if (std::count(场景状态.begin(), 场景状态.end(), 后S) != 1)
            世界I64组合故障(L"单引用后状态场景组织读回失败");
        特征服务_.结束顶层存在引用更新(*准备.准备);
        结果.状态 = 前状态 ? 新世界特征变化状态::已完成
            : 新世界特征变化状态::已生成状态但无可连接前状态;
        return 结果;
    } catch (...) { 世界I64组合故障(L"单引用更新或事实派生遇到工程异常"); }
}

std::optional<std::uint64_t> 选择下一个服务权限(std::optional<std::uint64_t> 最大) noexcept {
    if (!最大) return 1;
    if (*最大 == (std::numeric_limits<std::uint64_t>::max)()) return std::nullopt;
    return *最大 + 1;
}

std::optional<新状态信息> 新_世界树类::读取活动对端续判状态(稳定编码 场景,
    稳定编码 对端, 稳定编码 状态, std::int64_t 已受理时刻, bool 来源活动) const {
    if (!来源活动 || !有效(状态) || 场景服务_.查询所属场景(对端) != 场景) return std::nullopt;
    const auto S = 状态服务_.获取状态(状态);
    if (!S || S->被描述存在节点 != 对端 || S->强时间.语义 != 新状态时间语义::实例绝对UTC
        || S->强时间.纳秒 <= 已受理时刻 || !S->固定准确值) return std::nullopt;
    const auto 主体 = 存在服务_.获取存在(对端);
    if (!主体 || std::ranges::find(主体->特征节点组, S->来源实例特征节点) == 主体->特征节点组.end())
        return std::nullopt;
    const auto F = 特征服务_.获取特征(S->来源实例特征节点);
    if (!F || F->当前值 != S->固定准确值) return std::nullopt;
    const auto 场景状态 = 场景服务_.查询状态列表(场景);
    if (std::ranges::count(场景状态, 状态) != 1) return std::nullopt;
    for (const auto n : 状态服务_.按实例特征查询状态(S->来源实例特征节点)) {
        if (n == 状态) continue;
        const auto 候选 = 状态服务_.获取状态(n);
        if (!候选 || (候选->被描述存在节点 == 对端
            && 候选->强时间.语义 == 新状态时间语义::实例绝对UTC
            && 候选->强时间.纳秒 >= S->强时间.纳秒)) return std::nullopt;
    }
    if (状态服务_.获取状态(状态) != S || 特征服务_.获取特征(S->来源实例特征节点) != F
        || 场景服务_.查询所属场景(对端) != 场景) return std::nullopt;
    return S;
}

namespace {
enum 被动登记字段 : std::size_t { 认知的动作, 动作认知, 动作登记对象, 动作结果状态, 动作服务F };
class 被动服务状态参与 final : public 新状态结果引用参与接口 {
public:
    被动服务状态参与(const std::array<稳定编码,5>& 键, 稳定编码 来源, 稳定编码 对端, 稳定编码 F)
        : 键_(键), 来源_(来源), 对端_(对端), F_(F) {}
    新状态结果追加构造 构造同组状态引用(const 新同组状态端点& S) const override {
        if (S.来源特征节点 != F_ || S.固定准确值 != 新特征准确值{对端_})
            throw std::logic_error("passive service action points to a different state");
        槽 = S.后续新节点起点;
        新状态结果追加构造 q;
        q.新增状态保持数 = 1;
        const auto endpoint = std::visit([](auto n) -> 基础组内字段内容 { return n; },S.状态定位);
        q.追加请求.新节点组.push_back({{{键_[动作认知],来源_},{键_[动作登记对象],对端_},
            {键_[动作结果状态],endpoint},{键_[动作服务F],F_}}});
        q.追加请求.追加字段组.push_back({来源_,键_[认知的动作],基础组内节点引用{槽}});
        return q;
    }
    void 登记共同发表回执(const 基础片段发布回执&) noexcept override {}
    mutable std::size_t 槽 = 0;
private:
    const std::array<稳定编码,5>& 键_;
    稳定编码 来源_, 对端_, F_;
};
}

std::optional<新活动服务登记结果> 新_世界树类::读取本窗服务动作(稳定编码 认知) const {
    using S = 新活动服务登记状态;
    const auto& 键 = 本窗服务动作字段_;
    if (!有效(认知) || !有效(键[认知的动作])) return {};
    const auto 组 = 全局基础数据集.查询字段(认知,键[认知的动作]);
    if (组.empty()) return {};
    if (组.size() != 1) throw std::logic_error("passive service action is not unique");
    const auto 动作 = std::get<稳定编码>(组.front().内容);
    const auto 读 = [&](被动登记字段 k) {
        const auto 项 = 全局基础数据集.查询字段(动作,键[k]);
        if (项.size() != 1) throw std::logic_error("passive service action result is incomplete");
        return std::get<稳定编码>(项.front().内容);
    };
    const auto E = 读(动作登记对象);
    const auto 状态 = 读(动作结果状态);
    const auto S读 = 状态服务_.获取状态(状态);
    if (读(动作认知) != 认知 || !S读 || S读->来源实例特征节点 != 读(动作服务F)
        || S读->固定准确值 != 新特征准确值{E}) throw std::logic_error("passive action changed source");
    return 新活动服务登记结果{S::已处理,{},状态,动作,认知,E};
}

新活动服务登记结果 新_世界树类::确认登记本窗服务对象(稳定编码 外设场景, 稳定编码 自我,
    稳定编码 服务F) {
    using S = 新活动服务登记状态;
    const auto 窗组 = 读取正式临时交互场景();
    const auto 同窗 = [&](const auto& x) {return x.来源.外设场景 == 外设场景 && x.自我 == 自我;};
    if (std::ranges::count_if(窗组,同窗) != 1) return {S::入口拒绝};
    const auto& 窗 = *std::ranges::find_if(窗组,同窗);
    const auto 当前 = 读取本窗身份认知(窗.场景);
    if (!当前 || 当前->原对端 != 窗.本窗对端) return {S::资格待定};
    const auto F = 特征服务_.获取特征(服务F);
    const auto H = 存在服务_.获取存在(自我);
    if (!F || !H || F->上级特征节点 || 当前->已知存在 == 自我
        || std::ranges::find(H->特征节点组,服务F) == H->特征节点组.end()) return {S::入口拒绝};
    const auto 定义 = 获取事实服务引用().特征概念服务.获取特征概念(F->特征概念节点);
    const auto* 域 = 定义 ? std::get_if<特征概念存在引用值域>(&定义->值域) : nullptr;
    if (!域 || 定义->材料类型 != 特征概念材料物理类型::存在节点引用
        || 定义->比较规则 != 特征概念比较规则::存在身份精确) return {S::入口拒绝};
    const auto 判定 = 存在服务_.比较存在与概念信息(当前->已知存在,域->存在概念节点);
    if (判定.状态 == 特征概念规则状态::前提已变化) return {S::前提已变化};
    if (判定.状态 == 特征概念规则状态::资源失败) return {S::资源失败};
    if (判定.状态 != 特征概念规则状态::已完成) return {S::入口拒绝};
    const auto 属于 = 读取正式人类二元结论(判定);
    if (!属于) return {S::资格待定, {}, {}, {}, 当前->采用节点, 当前->已知存在};
    if (!*属于) return {S::资格排除, {}, {}, {}, 当前->采用节点, 当前->已知存在};
    const auto* 前 = F->当前值 ? std::get_if<稳定编码>(&*F->当前值) : nullptr;
    if (F->当前值 && !前) return {S::入口拒绝};
    return 登记活动数据集服务对象实现(自我, 服务F, 当前->已知存在,
        前 ? std::optional<稳定编码>{*前} : std::nullopt, 当前);
}

新活动服务登记结果 新_世界树类::登记活动数据集服务对象(
    稳定编码 自我, 稳定编码 服务F, 稳定编码 对端, std::optional<稳定编码> 预期当前) {
    return 登记活动数据集服务对象实现(自我,服务F,对端,预期当前,{});
}

新活动服务登记结果 新_世界树类::登记活动数据集服务对象实现(
    稳定编码 自我, 稳定编码 服务F, 稳定编码 对端, std::optional<稳定编码> 预期当前,
    std::optional<新本窗身份认知> 认知) {
    using S = 新活动服务登记状态;
    using A = 基础节点组追加状态;
    static std::mutex 单写序;
    std::lock_guard 锁(单写序);
    bool 已发表 = false;
    try {
        const auto 自我E = 存在服务_.获取存在(自我);
        const auto 对端E = 存在服务_.获取存在(对端);
        const auto F = 特征服务_.获取特征(服务F);
        if (自我 == 对端 || !自我E || !对端E || !F || F->上级特征节点
            || std::ranges::find(自我E->特征节点组, 服务F) == 自我E->特征节点组.end())
            return {S::入口拒绝};
        const auto 精确当前 = 预期当前 ? std::optional<新特征准确值>{*预期当前} : std::nullopt;
        if (F->当前值 != 精确当前) return {S::前提已变化};
        const auto 服务快照 = 读取组合完整保护(服务F);
        if (特征服务_.获取特征(服务F) != F) return {S::前提已变化};
        auto& 概念 = 获取事实服务引用().特征概念服务;
        auto& 值 = 获取事实服务引用().特征值服务;
        const auto 定义 = 概念.获取特征概念(F->特征概念节点);
        const auto* 域 = 定义 ? std::get_if<特征概念存在引用值域>(&定义->值域) : nullptr;
        if (!域 || 定义->材料类型 != 特征概念材料物理类型::存在节点引用
            || 定义->比较规则 != 特征概念比较规则::存在身份精确) return {S::入口拒绝};
        const auto 自我场景 = 场景服务_.查询所属场景(自我);
        const auto 对端场景 = 场景服务_.查询所属场景(对端);
        if (!自我场景 || !对端场景) return {S::入口拒绝};
        if (认知) {
            const auto 当前 = 读取本窗身份认知(认知->场景);
            if (!当前 || 当前->采用节点 != 认知->采用节点 || 当前->已知存在 != 对端) return {S::前提已变化};
            if (auto 已有 = 读取本窗服务动作(认知->采用节点))
                return *已有;
        }
        auto 判定 = 存在服务_.比较存在与概念信息(对端, 域->存在概念节点, true);
        if (判定.状态 == 特征概念规则状态::资源失败) return {S::资源失败};
        if (判定.状态 == 特征概念规则状态::前提已变化) return {S::前提已变化};
        if (判定.状态 != 特征概念规则状态::已完成) return {S::入口拒绝};
        const auto 属于 = 读取正式人类二元结论(判定);
        if (!属于) return {S::资格待定};
        if (!*属于) return {S::资格排除};
        if (判定.依据保护.empty()) return {S::前提已变化};

        const auto 权限槽 = 概念.读取先天特征类型槽(先天特征类型槽::服务权限);
        if (权限槽.状态 != 特征概念规则状态::已完成 || !权限槽.类型根) return {S::入口拒绝};
        const auto 类型 = *权限槽.类型根;
        基础节点组追加请求 业务;
        业务.预期联合节点组 = std::move(判定.依据保护);
        业务.预期联合节点组.push_back(服务快照);
        if (认知) {
            const auto 本窗 = 读取组合完整保护(认知->场景);
            const auto 一致 = std::ranges::any_of(本窗.结构.字段组,[&](const auto& 项) {
                return 项.字段节点 == 本窗身份认知字段_[身份当前]
                    && 项.内容 == 基础字段内容{认知->采用节点};
            });
            if (!一致) return {S::前提已变化};
            业务.预期联合节点组.push_back(本窗);
            业务.预期联合节点组.push_back(读取组合完整保护(认知->采用节点));
            for (const auto 字段 : 本窗服务动作字段_) 业务.只读预期.节点组.push_back({字段});
        }
        业务.预期联合节点组.push_back(读取组合完整保护(自我));
        std::set<std::uint64_t> 号码;
        std::optional<std::uint64_t> 当前权限;
        for (const auto& 历史 : F->历史不同值) {
            const auto* E = std::get_if<稳定编码>(&历史);
            const auto 主体 = E ? 存在服务_.获取存在(*E) : std::nullopt;
            if (!主体) return {S::前提已变化};
            auto 主体快照 = 读取组合完整保护(*E);
            std::optional<新服务权限值结果> 权限;
            for (const auto 归属F : 主体->特征节点组) {
                const auto t = 特征服务_.读取当前特征类型(归属F);
                if (t.状态 != 新特征类型读取状态::已读取 || !t.特征类型根) return {S::前提已变化};
                if (*t.特征类型根 != 类型) continue;
                if (权限) return {S::前提已变化};
                auto 快照 = 读取组合完整保护(归属F);
                const auto 读 = 特征服务_.获取特征(归属F);
                const auto* V = 读 && 读->当前值 ? std::get_if<稳定编码>(&*读->当前值) : nullptr;
                if (!V || 读->标准值 != 读->当前值 || 读->历史不同值 != std::vector<新特征准确值>{*V})
                    return {S::前提已变化};
                权限 = 值.读取服务权限值(*V);
                if (权限->状态 != 新服务权限值状态::已读取 || !权限->数值) return {S::前提已变化};
                业务.预期联合节点组.push_back(std::move(快照));
            }
            if (!权限 || !号码.insert(*权限->数值).second) return {S::前提已变化};
            auto& 预期 = 业务.只读预期;
            const auto& 守卫 = 权限->窄预期;
            预期.节点组.insert(预期.节点组.end(), 守卫.节点组.begin(), 守卫.节点组.end());
            预期.字段集合组.insert(预期.字段集合组.end(), 守卫.字段集合组.begin(), 守卫.字段集合组.end());
            if (*E == 对端) 当前权限 = *权限->数值;
            业务.预期联合节点组.push_back(std::move(主体快照));
        }
        if (预期当前 == 对端)
            return 当前权限
                ? 新活动服务登记结果{S::已是当前, 当前权限} : 新活动服务登记结果{S::前提已变化};

        const auto 自我绑定 = 场景服务_.取得场景状态参与绑定(*自我场景);
        const auto 对端绑定 = *自我场景 == *对端场景 ? 自我绑定 : 场景服务_.取得场景状态参与绑定(*对端场景);
        const auto 时间 = 读取组合真实时间();
        if (场景服务_.查询所属场景(自我) != 自我场景 || 场景服务_.查询所属场景(对端) != 对端场景
            || 存在服务_.获取存在(自我) != 自我E || 存在服务_.获取存在(对端) != 对端E)
            return {S::前提已变化};
        std::vector<基础封存追加片段> 片段;
        struct 首建权限准备 {
            std::variant<稳定编码, 基础组内节点引用> 值;
            基础组内节点引用 特征, 状态;
        };
        std::optional<首建权限准备> 首建;
        if (!当前权限) {
            当前权限 = 选择下一个服务权限(号码.empty() ? std::nullopt : std::optional{*号码.rbegin()});
            if (!当前权限) return {S::权限已满};
            using V = 新服务权限值准备状态;
            const auto 准备值 = 值.准备服务权限值(*当前权限, 业务);
            if (准备值.状态 == V::前提已变化) return {S::前提已变化};
            if (准备值.状态 == V::资源失败) return {S::资源失败};
            if (准备值.状态 != V::已准备 || !准备值.引用)
                世界I64组合故障(L"服务权限值无法准备");
            const auto& 权限值 = *准备值.引用;
            基础组内节点引用 权限F{};
            const auto 计数 = 存在服务_.准备存在权限首建(业务, 对端, 类型, 权限值, 权限F);
            if (计数.状态 != A::已完成 || !计数.片段)
                return {计数.状态 == A::资源失败 ? S::资源失败 : S::前提已变化};
            片段.push_back(*计数.片段);
            const auto 状态 = 状态服务_.准备节点引用首状态(业务, 对端, 权限F, 类型, 权限值, 时间);
            if (!状态) return {S::前提已变化};
            场景服务_.合并服务权限状态挂接(对端绑定, 业务, *状态, *自我场景 == *对端场景);
            首建 = 首建权限准备{权限值, 权限F, *状态};
        }
        auto 准备 = 特征服务_.准备顶层存在引用更新(服务F, 对端, true);
        if (准备.状态 != 新特征I64准备状态::已准备 || !准备.准备)
            return {准备.状态 == 新特征I64准备状态::资源失败 ? S::资源失败 : S::前提已变化};
        if (特征服务_.读取准备原当前值(*准备.准备) != 精确当前) return {S::前提已变化};
        const auto 候选 = 特征服务_.读取准备当前值候选(*准备.准备);
        auto 状态 = 状态服务_.准备特征状态(状态服务_.取得特征状态构造绑定(), 候选, 自我, 时间, std::move(业务));
        std::optional<被动服务状态参与> 动作;
        if (认知) {
            动作.emplace(本窗服务动作字段_,认知->采用节点,对端,服务F);
            状态服务_.合并结果引用(状态,*动作);
        }
        const auto 封存 = 场景服务_.封存场景状态挂接(自我绑定, std::move(状态));
        if (封存.封存.状态 != A::已完成 || !封存.封存.片段) return {S::前提已变化};
        片段.push_back(*封存.封存.片段);
        const auto 提交 = 特征服务_.提交顶层存在引用更新(*准备.准备, 片段);
        if (提交.状态 != A::已完成)
            return {提交.状态 == A::资源失败 ? S::资源失败 : S::前提已变化};
        已发表 = true;
        const auto& 回执组 = 提交.附加片段回执组;
        if (回执组.size() != 片段.size()) 世界I64组合故障(L"服务登记组合回执不完整");
        for (std::size_t i = 0; i < 片段.size(); ++i)
            if (!回执组[i].对应片段(片段[i])) 世界I64组合故障(L"服务登记组合回执不符");
        const auto 业务回执 = std::ranges::find_if(回执组, [&](const auto& 回执) {
            return 回执.对应片段(*封存.封存.片段);
        });
        if (业务回执 == 回执组.end()) 世界I64组合故障(L"服务登记业务片段回执缺失");
        const auto 服务结果 = 特征服务_.完成顶层存在引用更新(*准备.准备);
        if (服务结果.状态 != 新特征写入状态::已完成 || !服务结果.当前值已改变)
            世界I64组合故障(L"正式服务引用收尾不符");
        const auto& 节点组 = 业务回执->新节点组();
        if (封存.状态槽 >= 节点组.size()) 世界I64组合故障(L"服务对象状态回执未定位");
        const auto S节点 = 节点组[封存.状态槽];
        const auto 后S = 状态服务_.获取状态(S节点);
        if (!后S || 后S->来源实例特征节点 != 服务F || 后S->固定准确值 != 新特征准确值{对端})
            世界I64组合故障(L"服务对象状态正式读回不符");
        if (首建) {
            const auto 解析槽 = [&](基础组内节点引用 槽) {
                if (槽.索引 >= 节点组.size()) 世界I64组合故障(L"首次服务权限的正式回执槽不可读");
                return 节点组[槽.索引];
            };
            const auto* 既有值 = std::get_if<稳定编码>(&首建->值);
            const auto V节点 = 既有值 ? *既有值 : 解析槽(std::get<基础组内节点引用>(首建->值));
            const auto F节点 = 解析槽(首建->特征);
            const auto 权限状态节点 = 解析槽(首建->状态);
            const auto 已发布对端 = 存在服务_.获取存在(对端);
            const auto 权限特征 = 特征服务_.获取特征(F节点);
            const auto 权限值 = 值.读取服务权限值(V节点);
            const auto 权限状态 = 状态服务_.获取状态(权限状态节点);
            const auto 对端状态组 = 场景服务_.查询状态列表(*对端场景);
            const auto 准确值 = 新特征准确值{V节点};
            if (!已发布对端 || std::ranges::count(已发布对端->特征节点组, F节点) != 1
                || !权限特征 || 权限特征->特征概念节点 != 类型 || 权限特征->当前值 != 准确值
                || 权限特征->标准值 != 准确值 || 权限特征->历史不同值 != std::vector<新特征准确值>{准确值}
                || 权限值.状态 != 新服务权限值状态::已读取 || 权限值.数值 != 当前权限
                || !权限状态 || 权限状态->被描述存在节点 != 对端 || 权限状态->来源实例特征节点 != F节点
                || 权限状态->特征类型概念节点 != 类型 || 权限状态->固定准确值 != 准确值
                || std::ranges::count(对端状态组, 权限状态节点) != 1)
                世界I64组合故障(L"首次服务权限的正式特征、值或状态读回不符");
        }
        特征服务_.结束顶层存在引用更新(*准备.准备);
        if (!动作) return {S::已登记, 当前权限, S节点};
        const auto 动作读 = 读取本窗服务动作(认知->采用节点);
        if (动作->槽 >= 节点组.size() || !动作读 || 动作读->被动动作 != 节点组[动作->槽]
            || 动作读->服务状态节点 != S节点 || 动作读->认知存在 != 对端)
            世界I64组合故障(L"被动服务动作和精确结果状态读回不符");
        return {S::已登记,当前权限,S节点,动作读->被动动作,认知->采用节点,对端};
    } catch (const std::bad_alloc&) {
        if (!已发表) return {S::资源失败};
        世界I64组合故障(L"服务登记已发表但读回资源失败");
    } catch (基础节点组追加状态) {
        if (!已发表) return {S::前提已变化};
        世界I64组合故障(L"服务登记已发表但场景读取异常");
    } catch (...) { 世界I64组合故障(L"活动服务登记工程结构异常"); }
}

新世界特征变化结果 新_世界树类::更新场景特征并形成动态(
    稳定编码 场景节点,
    稳定编码 特征节点,
    const 新特征准确值& 新值,
    const 新状态强时间& 强时间,
    std::optional<稳定编码> 动作动态节点) noexcept {
    return 更新存在特征并形成动态(
        场景节点, 场景节点, 特征节点, 新值, 强时间, 动作动态节点);
}

新世界动作发布结果 新_世界树类::建立动作动态(
    稳定编码 场景节点,
    const 新动作动态建立请求& 请求) noexcept {
    新世界动作发布结果 结果;
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_) {
            结果.状态 = 新世界动作发布状态::世界树未初始化;
            return 结果;
        }
        if (!场景服务_.是场景节点(场景节点)) return 结果;
        结果.动作建立结果 = 动态服务_.建立动作动态(请求);
        const bool 新建 = 结果.动作建立结果->状态
            == 新动态操作状态::已完成;
        const bool 重放 = 结果.动作建立结果->状态
            == 新动态操作状态::无变化;
        if ((!新建 && !重放) || !结果.动作建立结果->动态节点) {
            结果.状态 = 新世界动作发布状态::动作建立失败;
            return 结果;
        }
        结果.场景挂接结果 = 场景服务_.添加动态(
            场景节点, *结果.动作建立结果->动态节点);
        if (*结果.场景挂接结果 != 新场景操作状态::已完成
            && *结果.场景挂接结果 != 新场景操作状态::无变化) {
            if (新建) {
                结果.失败回滚结果 = 动态服务_.删除动态(
                    *结果.动作建立结果->动态节点);
            }
            结果.状态 = !新建 || (结果.失败回滚结果
                    && *结果.失败回滚结果 == 新动态操作状态::已完成)
                ? 新世界动作发布状态::动作挂接失败
                : 新世界动作发布状态::动作挂接失败且回滚失败;
            return 结果;
        }
        结果.状态 = 重放
            ? 新世界动作发布状态::精确重复
            : 新世界动作发布状态::已完成;
        return 结果;
    } catch (...) {
        结果.状态 = 新世界动作发布状态::资源失败;
        return 结果;
    }
}

新动态操作状态 新_世界树类::关联动作结果(
    稳定编码 场景节点,
    稳定编码 动作动态节点,
    稳定编码 结果动态节点,
    新动作结果关系类型 关系类型) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_ || !场景服务_.是场景节点(场景节点)) {
            return 新动态操作状态::入口拒绝;
        }
        const auto 场景动态 = 场景服务_.查询动态列表(场景节点);
        if (std::find(场景动态.begin(), 场景动态.end(), 动作动态节点)
                == 场景动态.end()
            || std::find(场景动态.begin(), 场景动态.end(), 结果动态节点)
                == 场景动态.end()) {
            return 新动态操作状态::动作结果不匹配;
        }
        return 动态服务_.关联动作结果(
            动作动态节点, 结果动态节点, 关系类型);
    } catch (...) {
        return 新动态操作状态::资源失败;
    }
}

新世界动态发布结果 新_世界树类::完成动态发布(
    稳定编码 场景节点,
    新动态建立结果 建立结果) noexcept {
    新世界动态发布结果 结果;
    结果.动态建立结果 = 建立结果;
    if (建立结果.状态 != 新动态操作状态::已完成
        || !建立结果.动态节点) {
        结果.状态 = 新世界动态发布状态::动态建立失败;
        return 结果;
    }
    结果.场景挂接结果 = 场景服务_.添加动态(
        场景节点, *建立结果.动态节点);
    if (*结果.场景挂接结果 != 新场景操作状态::已完成
        && *结果.场景挂接结果 != 新场景操作状态::无变化) {
        结果.失败回滚结果 = 动态服务_.删除动态(*建立结果.动态节点);
        结果.状态 = *结果.失败回滚结果 == 新动态操作状态::已完成
            ? 新世界动态发布状态::动态挂接失败
            : 新世界动态发布状态::动态挂接失败且回滚失败;
        return 结果;
    }

    结果.概念处理结果 = 动态概念抽象服务_.处理新动态(
        *建立结果.动态节点);
    if (!动态概念处理成功(结果.概念处理结果->状态)) {
        结果.状态 = 结果.概念处理结果->状态
                == 新动态概念自动抽象状态::最具体概念冲突
            ? 新世界动态发布状态::已登记但概念识别冲突
            : 新世界动态发布状态::动态已登记但概念处理未完成;
        return 结果;
    }
    switch (结果.概念处理结果->状态) {
    case 新动态概念自动抽象状态::已采用已有概念:
        结果.状态 = 新世界动态发布状态::已完成并采用已有概念;
        break;
    case 新动态概念自动抽象状态::已形成并采用上位概念:
        结果.状态 = 新世界动态发布状态::已完成并形成上位概念;
        break;
    case 新动态概念自动抽象状态::已是聚合概念:
        结果.状态 = 新世界动态发布状态::已完成且已有聚合概念;
        break;
    case 新动态概念自动抽象状态::无同结构候选:
        结果.状态 = 新世界动态发布状态::已完成并保留实例概念;
        break;
    default:
        结果.状态 = 新世界动态发布状态::动态已登记但概念处理未完成;
        break;
    }
    return 结果;
}

新世界动态发布结果 新_世界树类::建立原子动态(
    稳定编码 场景节点,
    稳定编码 主题存在节点,
    稳定编码 前状态节点,
    稳定编码 后状态节点) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_) {
            新世界动态发布结果 结果;
            结果.状态 = 新世界动态发布状态::世界树未初始化;
            return 结果;
        }
        return 完成动态发布(场景节点,
            动态服务_.建立原子动态(
                主题存在节点, 前状态节点, 后状态节点));
    } catch (...) {
        新世界动态发布结果 结果;
        结果.状态 = 新世界动态发布状态::资源失败;
        return 结果;
    }
}

新世界动态发布结果 新_世界树类::建立复合动态(
    稳定编码 场景节点,
    稳定编码 主题存在节点,
    const std::vector<稳定编码>& 成员动态组) noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        if (!已初始化_) {
            新世界动态发布结果 结果;
            结果.状态 = 新世界动态发布状态::世界树未初始化;
            return 结果;
        }
        return 完成动态发布(场景节点,
            动态服务_.建立复合动态(主题存在节点, 成员动态组));
    } catch (...) {
        新世界动态发布结果 结果;
        结果.状态 = 新世界动态发布状态::资源失败;
        return 结果;
    }
}

std::optional<新场景信息> 新_世界树类::查询场景(
    稳定编码 场景节点) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ ? 场景服务_.获取场景(场景节点) : std::nullopt;
    } catch (...) { return std::nullopt; }
}

std::optional<新存在信息> 新_世界树类::查询存在(
    稳定编码 存在节点) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ && !场景服务_.属于内部治理组织(存在节点)
            ? 存在服务_.获取存在(存在节点) : std::nullopt;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"世界查询存在", L"实例世界归属读取异常。"); }
}

std::optional<新特征信息> 新_世界树类::查询特征(
    稳定编码 特征节点) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ && !场景服务_.属于内部治理组织(特征节点)
            ? 特征服务_.获取特征(特征节点) : std::nullopt;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"世界查询特征", L"实例世界归属读取异常。"); }
}

std::optional<新状态信息> 新_世界树类::查询状态(
    稳定编码 状态节点) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ && !场景服务_.属于内部治理组织(状态节点)
            ? 状态服务_.获取状态(状态节点) : std::nullopt;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"世界查询状态", L"实例世界归属读取异常。"); }
}

std::optional<新动态信息> 新_世界树类::查询动态(
    稳定编码 动态节点) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ && !场景服务_.属于内部治理组织(动态节点)
            ? 动态服务_.获取动态(动态节点) : std::nullopt;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"世界查询动态", L"实例世界归属读取异常。"); }
}

std::optional<动态概念信息> 新_世界树类::查询动态概念(
    稳定编码 动态概念节点) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_
            ? 动态概念服务_.获取动态概念(动态概念节点) : std::nullopt;
    } catch (...) { return std::nullopt; }
}

std::vector<稳定编码> 新_世界树类::查询直接子场景(
    稳定编码 场景节点) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ ? 场景服务_.查询直接子场景(场景节点)
            : std::vector<稳定编码>{};
    } catch (...) { return {}; }
}

std::vector<稳定编码> 新_世界树类::查询直接成员存在(
    稳定编码 场景节点) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ ? 场景服务_.查询直接成员存在(场景节点)
            : std::vector<稳定编码>{};
    } catch (...) { return {}; }
}

std::vector<稳定编码> 新_世界树类::查询场景状态(
    稳定编码 场景节点) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ ? 场景服务_.查询状态列表(场景节点)
            : std::vector<稳定编码>{};
    } catch (...) { return {}; }
}

std::vector<稳定编码> 新_世界树类::查询场景动态(
    稳定编码 场景节点) const noexcept {
    try {
        std::lock_guard 锁(新世界树互斥);
        return 已初始化_ ? 场景服务_.查询动态列表(场景节点)
            : std::vector<稳定编码>{};
    } catch (...) { return {}; }
}

} // namespace 海中鱼巣

namespace 海中鱼巣 {
// 自我采用完成后才允许把同窗参与材料交给本次传输。提交时由原窗口所有者再核同组前提。
bool 新_世界树类::核本窗参与(const 重构_存在类& 存在,const 重构_组成服务& 服务,
    const 重构_外设窗口& 页,const 重构_内窗参与& 内,重构_传输凭据& 入,重构_结构回执& 回) noexcept {
    using 判=重构_结构结论;
    入.来话参与.reset();
    回=定键内部::受理<重构_结构回执>([&](重构_结构回执& 证){
        if(入.阶段!=重构_传输阶段::来话 || !入.序号){证.状态=判::输入非法;return;}
        基础数据::变化组 组;
        if(!重构_世界树引用组合::核内窗参与(存在,服务,页,内,false,组,证))return;
        if(!定键内部::同根复核(存在.库_,组,证))return;
        证.状态=判::已读;
    });
    if(回.状态!=判::已读)return false;
    入.来话参与=内;
    return true;
}
}

namespace 海中鱼巣 {
重构_内窗结果 新_世界树类::办理确认内窗(const 重构_窗口出站环境& 窗,const 重构_交互确认& 原,
    const 重构_单例信息& 我,bool 采用,基础数据::变化组 组) noexcept {
    return 重构_世界树引用组合::办理内窗(窗,原,我.身份.编码,采用,std::move(组));
}
}
