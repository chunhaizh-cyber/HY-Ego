#include "方法问题学习.服务.h"
#include "接收需求认知.服务.h"
#include "表达.组织.h"
#include "../领域/学习.需求治理.h"
#include "../领域/关系概念类.h"
#include "../领域/语言含义图.数据.h"
#include "新_世界树类.h"
#include "因果.反向查询服务.h"
#include "../领域/概念_动态类.h"
#include "../领域/新_本能函数管理类.h"
#include "../领域/任务.学习查找.h"
#include "../领域/新_语言类.h"
#include "词典.知识导出服务.h"
#include "../领域/新_方法类.h"
#include "../领域/新_词类.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/新_存在类.h"
#include "../领域/概念_特征类.h"
#include "../领域/新_特征值类.h"
#include "../核心/日志系统.h"
#include <map>
#include <algorithm>
#include <set>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
bool 结果定义为空(const 新方法结果定义& r) {
    return r.结果项组.empty() && r.参数关系组.empty() && r.场景事实限定组.empty();
}
const 新本能函数条件角色材料* 查找有序参数(const 新本能函数本次条件& 条件, std::uint32_t 序号) {
    for (const auto& 角色 : 条件.参数角色组)
        if (角色.有序引用 && 角色.有序引用->序号 == 序号) return &角色;
    return nullptr;
}
// R-1：概念层值域（实例身份 / 集合约束）原样保留；其余材料值域本版不收窄。
bool 概念层值域(const 新特征匹配定义快照& d) {
    return d.比较规则 == 特征概念比较规则::概念集合身份判等
        || d.比较规则 == 特征概念比较规则::存在身份精确
        || d.比较规则 == 特征概念比较规则::存在集合身份判等
        || d.比较规则 == 特征概念比较规则::需求集合身份判等
        || d.比较规则 == 特征概念比较规则::服务任务集合身份判等
        || d.比较规则 == 特征概念比较规则::消息集合身份判等
        || d.材料类型 == 特征概念材料物理类型::存在节点引用
        || d.材料类型 == 特征概念材料物理类型::需求节点引用
        || d.材料类型 == 特征概念材料物理类型::信息节点引用;
}
std::wstring 处理状态文字(新方法问题处理状态 s) {
    switch (s) {
    case 新方法问题处理状态::待处理: return L"待处理";
    case 新方法问题处理状态::已发布: return L"已发布";
    case 新方法问题处理状态::前提已变化: return L"前提已变化";
    case 新方法问题处理状态::缺口: return L"缺口";
    case 新方法问题处理状态::逻辑错误: return L"逻辑错误";
    case 新方法问题处理状态::当前无需发布: return L"当前无需发布";
    }
    return L"?";
}
}

// TRIAL-LEARNING-DIRECT §3（候选规则沿 TRIAL-LEARNING-REVIEW §4）。诊断责任：读取不到定义按缺口返回，工程异常向上送出。
新尝试补全导出结果 形成尝试补全候选(const 新方法问题反馈材料& 材料,
    const 新方法信息& m, const 新_方法类& 方法读取, const 新尝试补全概念服务& 概念) {
    新尝试补全导出结果 出;
    const auto 缺口 = [&](std::wstring 原因) {
        出.种类 = 新尝试补全导出种类::缺口; 出.候选.reset(); 出.原因 = std::move(原因); return 出;
    };
    const auto 逻辑错误 = [&](std::wstring 原因) {
        出.种类 = 新尝试补全导出种类::逻辑错误; 出.候选.reset(); 出.原因 = std::move(原因); return 出;
    };
    // 4.1 前提
    if (!材料.本次运行对) return 缺口(L"无本次运行对");
    const auto& 采用 = 材料.任务采用;
    const auto& 运行 = *材料.本次运行对;
    if (运行.结果.词典实际输入) {
        const auto 无需发布 = [&](std::wstring 原因) {
            出.种类 = 新尝试补全导出种类::当前无需发布;
            出.原因 = std::move(原因);
            return 出;
        };
        if (!结果定义为空(采用.结果)) return 缺口(L"采用配对结果非空，词典验证另行处理");
        if (m.节点 != 材料.来源抽象方法节点) return 无需发布(L"当前方法不再接纳执行来源");
        // 正式问题材料只在同X结束、评估后采集。空回执表示收束前未取得材料，
        // 不能据此推断是主动停止，也不能补造查询未命中。
        if (!材料.词典终态) return 无需发布(L"本次词典执行已收束，未取得材料回执");
        const auto& 终态 = *材料.词典终态;
        if (!运行.结果.动作动态节点 || *运行.结果.动作动态节点 != 终态.动作)
            throw std::logic_error("dictionary trial action differs from terminal receipt");
        if (终态.查阅结局 == 新词典查阅结局::正式未命中)
            return 无需发布(L"本次词典正式未命中，保留实际执行材料");
        if (终态.采用阶段 != 新词典材料采用阶段::已采用)
            return 无需发布(L"本次词典执行已收束，尚未采用材料");
        if (!终态.材料Q
            || !终态.变化阶段 || *终态.变化阶段 == 新词典变化处理阶段::待处理)
            return 缺口(L"词典材料尚未达到已采用终态");
        const auto& 输入 = *运行.结果.词典实际输入;
        const auto 定义 = 导出词典条件结果(采用.原始条件, 运行.条件, 输入, 输入.词条,
            终态, 概念.存在概念, 概念.特征概念, 概念.特征值);
        if (定义.状态 == 新词典知识导出状态::正式来源已退出)
            return 无需发布(L"本次正式来源词条已经退出");
        if (!定义.定义) throw std::logic_error("dictionary trial export missing definition");
        新尝试补全候选 候选;
        候选.方法节点 = m.节点;
        候选.原配对节点 = 采用.来源配对节点;
        候选.执行实例节点 = 材料.执行实例节点;
        候选.原配对条件 = 采用.原始条件;
        候选.实际条件 = 定义.定义->条件;
        候选.实际结果 = 定义.定义->结果;
        候选.来源执行分支节点组 = 采用.来源执行分支节点组;
        for (const auto B : 定义.定义->来源执行分支节点组)
            if (std::find(候选.来源执行分支节点组.begin(), 候选.来源执行分支节点组.end(), B)
                == 候选.来源执行分支节点组.end()) 候选.来源执行分支节点组.push_back(B);
        候选.与原条件相同 = 候选.实际条件 == 候选.原配对条件;
        for (const auto& 条件 : 候选.实际条件.条件项组)
            if (std::find(候选.原配对条件.条件项组.begin(), 候选.原配对条件.条件项组.end(), 条件)
                == 候选.原配对条件.条件项组.end())
                候选.差异项组.push_back({新尝试补全差异种类::条件收窄, 条件.参数序号, 0});
        候选.差异项组.push_back({新尝试补全差异种类::结果新增, 2, 0});
        出.种类 = 新尝试补全导出种类::候选;
        出.候选 = std::move(候选);
        return 出;
    }
    const auto 含词条引用=[](const auto& 组) {
        return std::any_of(组.begin(),组.end(),[](const auto& 项) {
            return 项.有序引用&&项.有序引用->信息类型==新方法参数信息类型::词条;
        });
    };
    if(std::any_of(采用.参数要求组.begin(),采用.参数要求组.end(),[](const auto& 项) {
            return 项.有序规格&&项.有序规格->信息类型==新方法参数信息类型::词条;
        })||含词条引用(采用.参数绑定组)||含词条引用(运行.条件.参数角色组))
        return 缺口(L"词条参数的真实结果知识抽象尚未支持");
    if (运行.结果.结果取得状态 != 新本能函数结果取得状态::已取得)
        return 缺口(L"结果未取得 取得状态=" + std::to_wstring(static_cast<int>(运行.结果.结果取得状态)));
    if (!结果定义为空(采用.结果)) return 缺口(L"采用配对结果非空（验证另行设计）");
    if (m.节点 != 材料.来源抽象方法节点) return 缺口(L"方法与执行来源方法不同");
    const auto 原 = std::find_if(m.条件结果组.begin(), m.条件结果组.end(),
        [&](const auto& p) { return p.配对节点 == 采用.来源配对节点; });
    if (原 == m.条件结果组.end()) return 缺口(L"原配对已不被方法引用 配对=" + std::to_wstring(采用.来源配对节点.值));
    if (原->条件 != 采用.原始条件 || !结果定义为空(原->结果))
        return 缺口(L"原配对已变化 配对=" + std::to_wstring(原->配对节点.值));
    新尝试补全候选 c;
    c.方法节点 = m.节点; c.原配对节点 = 原->配对节点; c.执行实例节点 = 材料.执行实例节点;
    c.原配对条件 = 原->条件;
    c.实际条件 = 采用.原始条件; c.来源执行分支节点组 = 采用.来源执行分支节点组;
    // 4.2 实际条件：只收窄I64区间到动作前实际值，不推广
    bool 有收窄 = false;
    for (auto& 项 : c.实际条件.条件项组) {
        if (项.任务成员变量序号) return 缺口(L"任务成员变量条件项未支持");
        if (项.精确数值域) {
            const auto 区间 = *项.精确数值域;
            const auto* 角色 = 查找有序参数(运行.条件, 项.参数序号);
            if (!角色 || !角色->有序引用) return 缺口(L"条件项参数无本次实参 参数=" + std::to_wstring(项.参数序号));
            if (角色->有序引用->信息类型 != 新方法参数信息类型::特征)
                return 缺口(L"存在参数附属数值条件未支持 参数=" + std::to_wstring(项.参数序号));
            const auto 实际 = std::find_if(角色->实际特征组.begin(), 角色->实际特征组.end(),
                [&](const auto& f) { return f.特征节点 == 角色->有序引用->信息节点; });
            const auto* v = 实际 != 角色->实际特征组.end() && 实际->动作前准确值
                ? std::get_if<std::int64_t>(&*实际->动作前准确值) : nullptr;
            if (!v) return 缺口(L"条件项实际值缺失 参数=" + std::to_wstring(项.参数序号));
            if (*v < 区间.下界 || *v > 区间.上界)
                return 逻辑错误(L"合同违规：实际值不在已核验区间 参数=" + std::to_wstring(项.参数序号)
                    + L" 值=" + std::to_wstring(*v));
            if (区间.下界 != 区间.上界) {
                项.精确数值域 = 特征概念I64闭区间{*v, *v};
                c.差异项组.push_back({新尝试补全差异种类::条件收窄, 项.参数序号, 0});
                有收窄 = true;
            }
        } else if (项.特征值域概念节点) {
            const auto d = 方法读取.读取模拟特征范围(*项.特征值域概念节点);
            if (!d) return 缺口(L"条件值域定义不可读 参数=" + std::to_wstring(项.参数序号));
            if (!概念层值域(*d)) return 缺口(L"条件材料类型未支持 参数=" + std::to_wstring(项.参数序号));
        }
    }
    c.与原条件相同 = !有收窄;
    // 4.3 实际结果：只取本次函数报告形成、且在执行实际状态中的状态
    std::set<稳定编码> 声明结果类型;
    for (const auto ft : m.方法头.可能结果概念组)
        // 可能结果可为信息结构概念，只把特征概念交特征定义捕获。
        if (const auto d = 方法读取.是模拟特征概念(ft) ? 方法读取.读取模拟特征范围(ft) : std::nullopt)
            声明结果类型.insert(d->特征类型根);
    std::map<std::uint32_t, const 新状态信息*> 按参数;
    // 登记结果组（R110）中不依附参数的项：本次状态落在其作用对象上时按“结果作用存在”记录（零参数方法）。
    std::vector<const 新状态信息*> 按作用存在;
    for (const auto 节点 : 运行.结果.已形成状态节点组) {
        const auto s = std::find_if(材料.实际状态组.begin(), 材料.实际状态组.end(),
            [&](const auto& x) { return x.节点 == 节点; });
        if (s == 材料.实际状态组.end()) continue;
        const 新本能函数条件角色材料* 参 = nullptr;
        for (const auto& 角色 : 运行.条件.参数角色组)
            if (角色.有序引用 && 角色.有序引用->信息类型 == 新方法参数信息类型::特征
                && 角色.有序引用->信息节点 == s->来源实例特征节点) 参 = &角色;
        if (!参) {
            const auto ds = 方法读取.读取模拟特征范围(s->特征类型概念节点);
            const bool 属登记项 = ds && std::any_of(m.登记结果组.begin(), m.登记结果组.end(), [&](const auto& 项) {
                if (项.参数序号 != 0 || !项.作用存在概念节点) return false;
                const auto d = 方法读取.读取模拟特征范围(项.特征类型概念节点);
                return d && d->特征类型根 == ds->特征类型根
                    && 概念.存在.存在节点属于概念(s->被描述存在节点, *项.作用存在概念节点);
            });
            if (!属登记项) return 缺口(L"表达能力不足：本次形成状态不在参数特征上 状态=" + std::to_wstring(s->节点.值)
                + L" 特征=" + std::to_wstring(s->来源实例特征节点.值));
            if (std::any_of(按作用存在.begin(), 按作用存在.end(), [&](const auto* x) {
                    return x->来源实例特征节点 == s->来源实例特征节点; }))
                return 缺口(L"同特征多个本次状态 特征=" + std::to_wstring(s->来源实例特征节点.值));
            按作用存在.push_back(&*s);
            continue;
        }
        if (!按参数.emplace(参->有序引用->序号, &*s).second)
            return 缺口(L"同特征多个本次状态 参数=" + std::to_wstring(参->有序引用->序号));
    }
    if (按参数.empty() && 按作用存在.empty()) return 缺口(L"已取得但本次无形成状态");
    // 写回值取值域：存在身份精确时为“值域＝该存在专属概念”的特征概念（2026-11-10 用户裁决，记实际写回的存在本身）。
    const auto 存在值域 = [&](稳定编码 类型根, 稳定编码 E) -> std::optional<稳定编码> {
        const auto 存在 = 概念.存在.获取存在(E);
        const auto 根 = 概念.特征概念.获取特征概念(类型根);
        if (!存在 || !根) return std::nullopt;
        特征概念定义 定义;
        定义.材料类型 = 根->材料类型; 定义.单位 = 根->单位;
        定义.比较规则 = 根->比较规则; 定义.聚合规则 = 根->聚合规则;
        定义.值域 = 特征概念存在引用值域{存在->专属存在概念节点};
        const auto 值域概念 = 概念.特征概念.建立或取得特征概念(定义, 概念.特征值, 类型根);
        if (!有效(值域概念)) return std::nullopt;
        return 值域概念;
    };
    for (const auto* s : 按作用存在) {
        const auto ds = 方法读取.读取模拟特征范围(s->特征类型概念节点);
        if (!ds) return 缺口(L"结果类型定义不可读 作用存在=" + std::to_wstring(s->被描述存在节点.值));
        if (!声明结果类型.contains(ds->特征类型根))
            return 逻辑错误(L"合同违规：本次形成状态的特征类型未在方法头声明为结果 作用存在="
                + std::to_wstring(s->被描述存在节点.值));
        if (!s->固定准确值) return 缺口(L"本次状态值未知 作用存在=" + std::to_wstring(s->被描述存在节点.值));
        新方法结果项定义 r; r.结果作用存在 = s->被描述存在节点; r.特征类型概念节点 = ds->特征类型根;
        if (ds->比较规则 == 特征概念比较规则::存在身份精确) {
            const auto* E = std::get_if<稳定编码>(&*s->固定准确值);
            if (!E) return 缺口(L"存在引用结果值形状不符 作用存在=" + std::to_wstring(s->被描述存在节点.值));
            const auto 值域 = 存在值域(ds->特征类型根, *E);
            if (!值域) return 缺口(L"写回存在值域概念未能建立 值=" + std::to_wstring(E->值));
            r.特征值域概念节点 = *值域;
        } else if (const auto* v = std::get_if<std::int64_t>(&*s->固定准确值)) {
            r.精确数值域 = 特征概念I64闭区间{*v, *v};
        } else {
            return 缺口(L"结果材料类型未支持 作用存在=" + std::to_wstring(s->被描述存在节点.值));
        }
        c.实际结果.结果项组.push_back(r);
        c.差异项组.push_back({新尝试补全差异种类::结果新增, 0, 0});
    }
    for (const auto& [p, s] : 按参数) {
        const auto 规格 = std::find_if(m.参数规格组.begin(), m.参数规格组.end(),
            [&](const auto& x) { return x.有序规格 && x.有序规格->序号 == p; });
        if (规格 == m.参数规格组.end()) return 缺口(L"结果参数无有序规格 参数=" + std::to_wstring(p));
        const auto d = 方法读取.读取模拟特征范围(规格->有序规格->范围概念节点);
        const auto ds = 方法读取.读取模拟特征范围(s->特征类型概念节点);
        if (!d || !ds) return 缺口(L"结果类型定义不可读 参数=" + std::to_wstring(p));
        if (ds->特征类型根 != d->特征类型根 || !声明结果类型.contains(d->特征类型根))
            return 逻辑错误(L"合同违规：本次形成状态的特征类型未在方法头声明为结果 参数=" + std::to_wstring(p)
                + L" 类型=" + std::to_wstring(s->特征类型概念节点.值));
        if (!s->固定准确值) return 缺口(L"本次状态值未知 参数=" + std::to_wstring(p));
        新方法结果项定义 r; r.参数序号 = p; r.特征类型概念节点 = d->特征类型根;
        if (d->比较规则 == 特征概念比较规则::存在身份精确) {
            const auto* E = std::get_if<稳定编码>(&*s->固定准确值);
            if (!E) return 缺口(L"存在引用结果值形状不符 参数=" + std::to_wstring(p));
            const 新本能函数条件角色材料* q = nullptr;
            for (const auto& 角色 : 运行.条件.参数角色组)
                if (角色.有序引用 && 角色.有序引用->信息类型 == 新方法参数信息类型::存在
                    && 角色.有序引用->信息节点 == *E) q = &角色;
            if (q) {
                c.实际结果.参数关系组.push_back({新方法参数关系种类::特征引用存在, p, q->有序引用->序号});
                c.差异项组.push_back({新尝试补全差异种类::结果关系新增, p, q->有序引用->序号});
            } else {
                // 用户裁决（2026-11-10）：写回值不是参数实参时，结果记实际写回的存在本身——
                // 在结果特征类型根下取得值域为该存在专属概念的特征概念。
                const auto 存在 = 概念.存在.获取存在(*E);
                if (!存在) return 缺口(L"写回存在不可读 参数=" + std::to_wstring(p) + L" 值=" + std::to_wstring(E->值));
                const auto 根 = 概念.特征概念.获取特征概念(d->特征类型根);
                if (!根) return 缺口(L"结果类型根不可读 参数=" + std::to_wstring(p));
                特征概念定义 定义;
                定义.材料类型 = 根->材料类型; 定义.单位 = 根->单位;
                定义.比较规则 = 根->比较规则; 定义.聚合规则 = 根->聚合规则;
                定义.值域 = 特征概念存在引用值域{存在->专属存在概念节点};
                const auto 值域概念 = 概念.特征概念.建立或取得特征概念(定义, 概念.特征值, d->特征类型根);
                if (!有效(值域概念)) return 缺口(L"写回存在值域概念未能建立 参数=" + std::to_wstring(p)
                    + L" 值=" + std::to_wstring(E->值));
                r.特征值域概念节点 = 值域概念;
            }
        } else if (const auto* v = std::get_if<std::int64_t>(&*s->固定准确值)) {
            r.精确数值域 = 特征概念I64闭区间{*v, *v};
        } else {
            return 缺口(L"结果材料类型未支持 参数=" + std::to_wstring(p));
        }
        c.实际结果.结果项组.push_back(r);
        c.差异项组.push_back({新尝试补全差异种类::结果新增, p, 0});
    }
    c.实际结果.关系规则 = 新方法项关系规则::全部成立;
    出.种类 = 新尝试补全导出种类::候选;
    出.候选 = std::move(c);
    return 出;
}

// 这里只判同一范围内存在正式的未取得输入，不能据条件未齐宣告整个领域没有方法。
namespace {
// 从正式持有者取得特征前态。领域材料范围由其所有者解码，普通存在核真实类别和直接特征。
std::optional<std::map<稳定编码,正式内容值状态>> 读取组合前态(
    const 新_方法类& methods,const 新_语言类& lang,稳定编码 obj,稳定编码 scope) {
    using V=正式内容值状态;
    std::map<稳定编码,V> result;
    const auto add=[&](稳定编码 type,V value) {
        if(!result.emplace(type,value).second) result[type]=V::不适用;
    };
    if(const auto entity=methods.读取模拟来源存在(obj)) {
        if(entity->专属存在概念节点!=scope) return {};
        for(const auto id:entity->特征节点组) {
            const auto f=methods.读取模拟来源完整特征(id);
            if(!f) return {};
            add(f->特征概念节点,f->当前值 ? V::已知 : V::当前未知);
        }
    } else {
        const auto r=lang.读取分界参数保护(obj,scope);
        if(r.状态==正式信息参数读取状态::资源失败) throw std::bad_alloc{};
        if(r.状态!=正式信息参数读取状态::已读取 || !r.信息) return {};
        for(const auto& item:r.信息->直接内容组) add(item.特征类型,item.内容.状态);
    }
    return result;
}
}

std::optional<稳定编码> 方法问题学习服务::读取整体学习范围(const 新任务候选方法材料& c,稳定编码 range,
    const 新_方法类& methods,const 新_语言类& lang) {
    const auto& g=c.需求目标;
    if (!c.查询完整 || c.查询状态!=新方法操作状态::已找到 || c.候选方法节点组.size()!=1
        || g.目标形式!=新需求目标形式::值 || g.取值位置!=特征取值位置::当前值
        || g.目标值域概念节点!=g.目标特征类型概念节点 || !g.目标比较关系概念节点
        || g.引用内容定位 || g.新增成员来源见证) return {};
    const auto m=methods.获取方法(c.候选方法节点组.front());
    if (!m || m->作用域!=新方法作用域::普通世界 || m->实现方式!=新方法实现方式::本能
        || m->来源方法节点 || m->实例根节点 || m->启用状态!=新方法启用状态::启用
        || m->条件结果组.size()!=1 || m->参数规格组.empty() || !m->参数规格组.front().有序规格) return {};
    const auto& p=m->条件结果组.front();
    if (p.结果.结果项组.size()!=1 || p.条件.条件项组.size()!=1) return {};
    const auto& r=p.结果.结果项组.front();
    const auto& need=p.条件.条件项组.front();
    const auto& subject=*m->参数规格组.front().有序规格;
    if (subject.序号!=1 || subject.信息类型!=新方法参数信息类型::存在
        || r.参数序号!=subject.序号 || r.特征类型概念节点!=g.目标特征类型概念节点
        || r.特征值域概念节点!=g.目标值域概念节点 || !need.特征类型概念节点
        || need.特征类型概念节点==r.特征类型概念节点 || !need.参数序号
        || need.参数序号>m->参数规格组.size()) return {};
    const auto& arg=m->参数规格组[need.参数序号-1].有序规格;
    if (!arg || arg->信息类型!=新方法参数信息类型::特征 || arg->所属存在位置!=subject.序号
        || arg->范围概念节点!=need.特征类型概念节点 || need.取值位置!=特征取值位置::当前值) return {};
    const auto read=读取组合前态(methods,lang,range,subject.范围概念节点);
    const auto missing=[&](稳定编码 ft) {
        return read && read->contains(ft) && read->at(ft)==正式内容值状态::当前未知;
    };
    if (!missing(*need.特征类型概念节点) || !missing(g.目标特征类型概念节点)) return {};
    return subject.范围概念节点;
}

namespace {
struct 语言方案候选 {
    新语言方法出处 出处;
    待验证方法描述 描述;
    std::vector<基础联合节点快照> 保护;
};

// 只投影已采用的直接陈述。一般目的、条件、叙事和动作事实不产生方法知识。
std::optional<语言方案候选> 读取待学习说明依据(新_世界树类& world,稳定编码 self,
    const 新接收认知来源键& key,稳定编码 U) {
    auto f=world.获取事实服务引用();
    auto read=f.语言服务.读取正式接收统一含义(key);
    using S=新语言含义采用状态;
    if(read.状态==S::资源失败) throw std::bad_alloc{};
    if(read.状态==S::前提已变化)throw 基础节点组追加状态::预期不符;
    if(read.状态!=S::已采用||!read.信息) return {};
    const auto& in=*read.信息;
    const auto& net=in.网;
    if(in.节点!=U||in.来源!=key||in.受话者!=self||!有效(self)||!有效(in.说话者)
        ||in.说话者==self||!有效(in.原文材料)||!net.所属语言场景||net.根.has_value()==false
        ||net.根.value().表达用途!=新表达用途::陈述) return {};
    auto item=[&](std::int64_t id)->const 新关系出现&{
        const auto it=std::ranges::find(net.内容项组,id,&新关系出现::编号);
        if(it==net.内容项组.end())throw std::logic_error("invalid method clause reference");
        return *it;
    };
    const auto& root=item(net.根.value().内容引用);
    if(root.所用知识组.size()!=1) return {};
    const auto check=[](新语言知识状态 s){
        using K=新语言知识状态;
        if(s==K::工程未完成||s==K::额度不足)throw std::bad_alloc{};
        if(s==K::读取漂移||s==K::未找到||s==K::引用不可读)throw 基础节点组追加状态::预期不符;
        if(s!=K::已完成)throw std::logic_error("invalid language method knowledge");
    };
    const auto mode=f.语言服务.获取表达模式(root.所用知识组.front(),f.词服务);
    check(mode.状态);
    if(!mode.信息||mode.信息->语言节点!=in.语言)throw std::runtime_error("missing claim mode");
    const auto def=f.语言服务.获取结构概念(mode.信息->结构概念节点);
    check(def.状态);
    if(!def.信息) throw std::runtime_error("missing claim structure");
    if(def.信息->定义.种类!=新语言结构信息种类::方法) return {};
    if(read.完整保护.empty()||mode.完整保护.empty()||def.完整保护.empty())
        throw std::logic_error("unsupported unprotected method statement");
    std::vector<基础联合节点快照> roleProof;
    const auto parts=读取正式子句说明(def.信息->定义,net,关系概念类{},roleProof);
    if(parts.size()!=2 || roleProof.empty())return {};
    const auto result=std::ranges::find(parts,"结果项",&正式子句说明::声明类型);
    const auto steps=std::ranges::find(parts,"步骤",&正式子句说明::声明类型);
    if(result==parts.end() || steps==parts.end() || result->前件 || result->有序内容.size()!=1)return {};
    // 领域采用只收方法步骤与配对预期，不收同类型的入口和转移角色。
    if(result->主体类型!="I" || result->角色名!="结果" || steps->主体类型!="M" || steps->角色名!="步骤")return {};
    语言方案候选 out;
    out.保护=std::move(read.完整保护);
    const auto& roles=roleProof;
    for(const auto* list:{&mode.完整保护,&def.完整保护,&roles})for(const auto& proof:*list){
        const auto pos=std::ranges::find_if(out.保护,[&](const auto& v){return v.结构.节点.编码==proof.结构.节点.编码;});
        if(pos==out.保护.end())out.保护.push_back(proof);
        else if(pos->结构.节点!=proof.结构.节点||pos->结构.字段组!=proof.结构.字段组
            ||pos->入向字段组!=proof.入向字段组||pos->入向外部关系组!=proof.入向外部关系组
            ||pos->出向外部关系组!=proof.出向外部关系组) throw 基础节点组追加状态::预期不符;
    }
    auto& plan=out.描述;
    for (const auto& role:def.信息->定义.含义角色组) {
        if (!role.说明外参) return {};
        const auto& [关系,位置]=*role.说明外参;
        if (关系==result->关系 && 位置==result->逻辑位置) plan.说明角色=role.参数角色;
        else if (role.参数角色!=新语言知识参数角色::目标内容) return {};
    }
    plan.原消息=key.接收消息节点;plan.含义=U;plan.说明者=in.说话者;
    auto action=[](const 新关系出现& i)->std::optional<方法描述动作>{
        const auto* event=std::get_if<新事件含义单元>(&i.内容);
        if(!event||!event->动作发生||event->状态变化||event->关联主张)return {};
        const auto& a=*event->动作发生;
        if(!a.主体||!有效(a.动作概念)||a.对象角色组.size()!=1||a.对象角色组.front().名称!="作用目标"
            ||(a.方式!=新动作表达方式::完成&&a.方式!=新动作表达方式::尝试))return {};
        const auto* s=std::get_if<新绑定指称>(&*a.主体);
        const auto* t=std::get_if<新绑定指称>(&a.对象角色组.front().指称);
        if(!s||!t||s->类别!=新指称类别::存在||t->类别!=新指称类别::存在||!有效(s->节点)||!有效(t->节点))return {};
        return 方法描述动作{i.编号,a.动作概念,s->节点,t->节点,a.方式};
    };
    const auto goal=action(item(result->有序内容.front()));
    if(!goal||goal->方式!=新动作表达方式::完成)return {};
    plan.预期=*goal;
    plan.适用前件=steps->前件;
    for(const auto id:steps->有序内容) {
        auto step=action(item(id));
        if(!step||step->主体!=goal->主体)return {};
        plan.步骤.push_back(*step);
    }
    if(plan.步骤.empty()||key.原文终点>INT64_MAX)return {};
    out.出处={self,key.接收消息节点,U,goal->操作,goal->主体,goal->目标,
        static_cast<std::int64_t>(key.原文起点),static_cast<std::int64_t>(key.原文终点)};
    return out;
}
}

std::optional<待验证方法描述> 方法问题学习服务::读取语言方法(新_世界树类& world,稳定编码 self,稳定编码 id) const try {
    for(const auto& row:方法_.读取语言方法出处(self)){
        if(row.节点!=id)continue;
        const auto& src=row.出处;
        auto r=读取待学习说明依据(world,self,{src.原消息,static_cast<std::uint64_t>(src.起点),
            static_cast<std::uint64_t>(src.终点),{}},src.含义);
        if(!r||r->出处!=src)return {};
        r->描述.节点=id;
        return r->描述;
    }
    return {};
} catch(基础节点组追加状态 s) {
    if(s!=基础节点组追加状态::预期不符)throw std::logic_error("invalid language method source status");
    (void)记录运行日志(L"方法学习",L"独立读回前提变化",L"暂不采用原说明");
    return {};
}

std::vector<待验证方法描述> 方法问题学习服务::读取同方案说明(
    新_世界树类& world,稳定编码 self,稳定编码 id) const try {
    const auto base=读取语言方法(world,self,id);
    if(!base)return {};
    const auto 同动作=[](const 方法描述动作& a,const 方法描述动作& b){
        return a.操作==b.操作 && a.主体==b.主体 && a.目标==b.目标 && a.方式==b.方式;
    };
    std::vector<待验证方法描述> result{*base};
    for(const auto& row:方法_.读取语言方法出处(self)){
        const auto& src=row.出处;
        if(row.节点==id||src.所求操作!=base->预期.操作||src.主体!=base->预期.主体
            ||src.作用目标!=base->预期.目标) continue;
        auto other=读取待学习说明依据(world,self,{src.原消息,static_cast<std::uint64_t>(src.起点),
            static_cast<std::uint64_t>(src.终点),{}},src.含义);
        if(!other||other->出处!=src||other->描述.说明者!=base->说明者
            ||!std::ranges::equal(base->步骤,other->描述.步骤,同动作))continue;
        other->描述.节点=row.节点;
        result.push_back(std::move(other->描述));
    }
    return result;
} catch(基础节点组追加状态 s) {
    if(s!=基础节点组追加状态::预期不符)throw std::logic_error("invalid related method source status");
    (void)记录运行日志(L"方法学习",L"补充说明前提变化",L"不交付不完整的同方案说明组");
    return {};
}

void 方法问题学习服务::学习关系说明(接收需求认知服务& reception,稳定编码 self,
    const 新接收认知来源键& key,稳定编码 U,std::stop_token stop) {
    for (int i=0;i<2&&!stop.stop_requested();++i) try {
        const auto input=reception.读取关系说明(key,U,stop);
        if (input.范围.自我==self && !stop.stop_requested()) 方法_.采用方法关系(input);
        return;
    } catch (基础节点组追加状态 s) {
        if (s!=基础节点组追加状态::预期不符) throw;
    }
    (void)记录运行日志(L"方法学习",L"关系来源前提变化",L"保留原说明 U="+std::to_wstring(U.值));
}

std::optional<待验证方法描述> 方法问题学习服务::学习语言方法(新_世界树类& world,稳定编码 self,
    const 新接收认知来源键& key,稳定编码 U) {
    // 只重读一次。重入仍按同一 U 查重，已发表项目绝不换源或重复追加。
    for(int attempt=0;attempt<2;++attempt) try {
        auto source=读取待学习说明依据(world,self,key,U);
        if(!source)return {};
        const auto row=方法_.采用语言方法出处(source->出处,std::move(source->保护));
        source->描述.节点=row.节点;
        auto actual=读取语言方法(world,self,row.节点);
        if(!actual)throw 基础节点组追加状态::预期不符;
        if(*actual!=source->描述)throw std::logic_error("method description readback inconsistent");
        return actual;
    } catch(基础节点组追加状态 s) {
        if(s!=基础节点组追加状态::预期不符)throw;
    }
    (void)记录运行日志(L"方法学习",L"来源前提变化",L"保留原语言材料，未确认采用 U="+std::to_wstring(U.值));
    return {};
}

namespace {
// 交接和实际查找都从原关系重建来源；查找不能再次提交学习记录。
std::optional<新学习来源> 核同教学说明(新_世界树类& world,const 新_方法类& methods,
    稳定编码 self,const 待验证方法描述& 当前,std::stop_token stop,稳定编码& 范围,
    std::vector<基础联合节点快照>& 保护) {
    using R=新语言知识参数角色;
    if (当前.说明角色!=R::对应示范 || 当前.适用前件 || 当前.步骤.size()!=1
        || 当前.预期.主体!=self || stop.stop_requested()) return {};
    const auto f=world.获取事实服务引用();
    const auto 操作=当前.预期.操作;
    const auto 身份=f.存在服务.读取存在身份保护(当前.预期.目标);
    if (身份.状态==基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (!身份.信息 || 身份.前提已变化 || 身份.预期节点组.empty()) return {};
    const auto 读角色=[&](const 待验证方法描述& d) {
        auto r=f.语言服务.读取入站文本角色(d.原消息);
        using S=新接收指代调用状态;
        if (r.状态==S::资源失败) throw std::bad_alloc{};
        if (r.状态==S::结构不一致) throw std::logic_error("inconsistent source roles");
        if (r.状态!=S::已完成 || !r.信息 || !r.信息->事实 || r.信息->说话者!=d.说明者
            || r.信息->受话者!=self || r.信息->消息.回应消息节点
            || r.信息->消息.消息节点!=d.原消息) throw 基础节点组追加状态::预期不符;
        return r.信息->消息;
    };
    const auto m=读角色(当前);
    保护=身份.预期节点组;
    std::optional<新学习教学定位> def;
    新学习来源 s{};
    const auto 同动作=[](const 方法描述动作& a,const 方法描述动作& b) {
        return a.操作==b.操作 && a.方式==b.方式 && a.主体==b.主体 && a.目标==b.目标;
    };
    // 同名或在同一窗口不足以确定指称。示范及唯一先行定义均从各自原关系出现重建。
    for (const auto& row:methods.读取语言方法出处(self)) {
        if (stop.stop_requested()) return {};
        const auto& src=row.出处;
        if (src.所求操作!=操作 || src.主体!=当前.预期.主体 || src.作用目标!=当前.预期.目标) continue;
        const auto start=static_cast<std::uint64_t>(src.起点),end=static_cast<std::uint64_t>(src.终点);
        auto x=读取待学习说明依据(world,self,{src.原消息,start,end,{}},src.含义);
        if (!x || x->出处!=src) return {};
        auto& d=x->描述;
        d.节点=row.节点;
        if (d.说明者!=当前.说明者) continue;
        if (row.节点==当前.节点) {
            if (d!=当前) return {};
            s.材料=d.节点; s.原消息=d.原消息; s.阶段=d.含义;
            s.原窗=m.窗口节点; s.说话者=d.说明者; s.受话者=self;
            s.起始标量=start; s.结束标量=end;
        } else {
            if (d.说明角色!=R::授课定义) continue;
            const auto p=读角色(d);
            if (p.窗口节点!=m.窗口节点 || p.场景节点!=m.场景节点 || p.来源.方向!=m.来源.方向) continue;
            if (m.来源.方向==新外设消息方向::文件读取) {
                if (p.文件全文消息!=m.文件全文消息 || p.文件交互者!=m.文件交互者
                    || p.读取主体!=self || p.读取动作!=m.读取动作 || p.文件定位材料!=m.文件定位材料
                    || p.来源.来源序号!=m.来源.来源序号 || p.文件止字节>m.文件起字节) continue;
            } else if (p.来源.公开宿主会话!=m.来源.公开宿主会话 || p.来源.对话框标识!=m.来源.对话框标识
                || p.来源.来源序号>=m.来源.来源序号) continue;
            if (def || d.适用前件 || !同动作(d.预期,当前.预期)
                || !std::ranges::equal(d.步骤,当前.步骤,同动作)) return {};
            def=新学习教学定位{d.节点,d.原消息,d.含义,start,end};
        }
        for (const auto& n:x->保护) {
            const auto it=std::ranges::find_if(保护,[&](const auto& y){return y.结构.节点.编码==n.结构.节点.编码;});
            if (it==保护.end()) 保护.push_back(n);
            else if (it->结构.节点!=n.结构.节点 || it->结构.字段组!=n.结构.字段组
                || it->入向字段组!=n.入向字段组 || it->入向外部关系组!=n.入向外部关系组
                || it->出向外部关系组!=n.出向外部关系组) return {};
        }
    }
    if (!def || !有效(s.材料) || stop.stop_requested()) return {};
    s.教学=def;
    s.查验依据={操作,当前.预期.主体,当前.预期.目标,当前.步骤.front().操作};
    范围=身份.信息->专属存在概念节点;
    return s;
}
}

namespace {
// 授课资格来自实际使用的知识角色和有归属的入口关系，名称仅用于展示。
struct 过程授课依据 {
    新学习来源 来源;
    待完善方法读回 方法;
};
std::optional<过程授课依据> 读取过程授课(新_世界树类& world,const 新_方法类& methods,
    稳定编码 self,const 新接收认知来源键& key,稳定编码 U,std::vector<基础联合节点快照>* protection=nullptr) {
    auto f=world.获取事实服务引用();
    auto read=f.语言服务.读取正式接收统一含义(key);
    using S=新语言含义采用状态;
    if(read.状态==S::资源失败) throw std::bad_alloc{};
    if(read.状态==S::前提已变化) throw 基础节点组追加状态::预期不符;
    if(read.状态!=S::已采用 || !read.信息 || read.信息->节点!=U || read.信息->来源!=key
        || key.原文起点 || !key.原文终点 || !key.根出现路径.empty()) return {};
    const auto& u=*read.信息;
    if(u.受话者!=self || u.说话者==self || !有效(u.说话者) || !u.网.根
        || u.网.根->表达用途!=新表达用途::陈述 || u.网.内容项组.size()!=1) return {};
    const auto& root=u.网.内容项组.front();
    const auto* rel=std::get_if<新定义关系实例>(&root.内容);
    if(!rel || root.所用知识组.size()!=1 || u.网.根->内容引用!=root.编号) return {};
    const auto mode=f.语言服务.获取表达模式(root.所用知识组.front(),f.词服务);
    const auto check=[](新语言知识状态 r) {
        using K=新语言知识状态;
        if(r==K::工程未完成 || r==K::额度不足) throw std::bad_alloc{};
        if(r==K::读取漂移 || r==K::未找到 || r==K::引用不可读) throw 基础节点组追加状态::预期不符;
        if(r!=K::已完成) throw std::logic_error("invalid instruction source");
    };
    check(mode.状态);
    if(!mode.信息 || mode.信息->语言节点!=u.语言) throw std::logic_error("instruction language mismatch");
    const auto def=f.语言服务.获取结构概念(mode.信息->结构概念节点);
    check(def.状态);
    if(!def.信息) throw std::logic_error("instruction structure missing");
    const auto& d=def.信息->定义;
    if(d.种类!=新语言结构信息种类::方法 || !d.句型展开 || d.句型展开->内容项组.size()!=1) return {};
    const auto* t=std::get_if<新定义关系实例>(&d.句型展开->内容项组.front().内容);
    if(!t || t->定义!=rel->定义 || t->参数组.empty()) return {};
    const auto& p=t->参数组.front();
    const auto* slot=std::get_if<新模板局部指称>(&p.取值);
    if(!slot || p.逻辑位置!=0) return {};
    const auto r=std::ranges::find(d.含义角色组,slot->局部角色,&新语言结构含义角色::局部编号);
    if(r==d.含义角色组.end() || r->参数角色!=新语言知识参数角色::授课定义) return {};
    const auto roles=f.语言服务.读取入站文本角色(key.接收消息节点);
    if(roles.状态==新接收指代调用状态::资源失败) throw std::bad_alloc{};
    if(roles.状态!=新接收指代调用状态::已完成 || !roles.信息 || !roles.信息->事实
        || roles.信息->说话者!=u.说话者 || roles.信息->受话者!=self) return {};
    const auto& message=roles.信息->消息;
    if(message.消息节点!=key.接收消息节点 || message.回应消息节点 || message.正文材料节点!=u.原文材料) return {};
    std::vector<基础联合节点快照> proof;
    std::optional<过程授课依据> out;
    for(const auto& h:methods.读取待完善方法(self,&proof)) {
        if(h.范围!=方法说明范围{self,u.说话者,message.窗口节点,message.场景节点,u.语言}) continue;
        for(const auto& row:h.各句) {
            if(row.消息!=message.消息节点 || row.含义!=U || row.定义!=rel->定义
                || row.编号!="B071-1" || row.绑定.size()!=2 || row.绑定.front()!=h.头) continue;
            if(out) return {};
            const auto step=row.绑定.back();
            新学习来源 s{};
            s.材料=step; s.原消息=row.消息; s.原窗=h.范围.窗口;
            s.说话者=u.说话者; s.受话者=self; s.阶段=U;
            s.起始标量=key.原文起点; s.结束标量=key.原文终点;
            s.查验依据={h.头,self,h.范围.场景,step};
            s.教学=新学习教学定位{h.头,row.消息,U,s.起始标量,s.结束标量,step};
            out=过程授课依据{s,h};
        }
    }
    if(!out) return {};
    for(const auto* group:{&std::as_const(read.完整保护),&mode.完整保护,&def.完整保护,&std::as_const(proof)}) {
        if(group->empty()) throw std::logic_error("unprotected instruction source");
        const auto v=全局基础数据集.核验联合节点预期(*group);
        if(v==基础节点组追加状态::资源失败) throw std::bad_alloc{};
        if(v!=基础节点组追加状态::已完成) throw 基础节点组追加状态::预期不符;
        if(protection) protection->insert(protection->end(),group->begin(),group->end());
    }
    return out;
}
}
void 方法问题学习服务::交接过程授课(新_世界树类& world,const 新接收认知来源键& key,稳定编码 U,
    新_学习类& learning,const 新学习队列结果& q,稳定编码 ft,std::stop_token stop) const try {
    const auto teaching=读取过程授课(world,方法_,q.自我,key,U);
    if(!teaching || stop.stop_requested()) return;
    const auto& h=teaching->方法;
    const 新学习所求 goal{新学习缺口::方法,h.头,ft,h.范围.场景};
    const auto r=learning.提交并提醒({q.自我,q.队列,goal,teaching->来源,{},true,q.实例号});
    using G=新学习治理状态;
    if(r.状态==G::资源失败) throw std::bad_alloc{};
    if(r.状态==G::已停止 || r.状态==G::前提已变化) return;
    if(r.状态!=G::已建立 && r.状态!=G::已复用 && r.状态!=G::已补充)
        throw std::logic_error("invalid procedure handoff");
    (void)记录运行日志(L"方法学习",L"明示过程交接",L"head="+std::to_wstring(h.头.值)
        +L" M="+std::to_wstring(key.接收消息节点.值)+L" U="+std::to_wstring(U.值)
        +L" entry="+std::to_wstring(teaching->来源.材料.值));
} catch(基础节点组追加状态 v) {
    if(v!=基础节点组追加状态::预期不符) throw;
    (void)记录运行日志(L"方法学习",L"授课前提变化",L"U="+std::to_wstring(U.值));
}

void 方法问题学习服务::交接教学来源(新_世界树类& world,const 待验证方法描述& 当前,
    新_学习类& 学习,const 新学习队列结果& q,稳定编码 类型,std::stop_token stop) const try {
    using G=新学习治理状态;
    稳定编码 范围{};
    std::vector<基础联合节点快照> 保护;
    const auto source=核同教学说明(world,方法_,q.自我,当前,stop,范围,保护);
    if (!source) return;
    const auto& s=*source;
    const auto f=world.获取事实服务引用();
    const auto 操作=当前.预期.操作;
    const auto 实现=f.动态概念服务.按概念读取实现(操作,方法_);
    if (实现.状态==动态实现状态::资源失败) throw std::bad_alloc{};
    if (实现.状态!=动态实现状态::尚无关联) return;
    const 新学习所求 求{新学习缺口::方法,操作,类型,范围};
    const auto v=全局基础数据集.核验联合节点预期(保护);
    if (v==基础节点组追加状态::资源失败) throw std::bad_alloc{};
    if (v!=基础节点组追加状态::已完成 || stop.stop_requested()) return;
    const auto r=学习.提交并提醒({q.自我,q.队列,求,s,{},true,q.实例号});
    if (r.状态==G::资源失败) throw std::bad_alloc{};
    if (r.状态!=G::已建立 && r.状态!=G::已复用 && r.状态!=G::已补充
        && r.状态!=G::已停止 && r.状态!=G::前提已变化)
        throw std::logic_error("invalid teaching handoff");
} catch (基础节点组追加状态 s) {
    if (s!=基础节点组追加状态::预期不符) throw;
}

namespace {
// 词面只给出词条候选。随后查正式动作名称关系和声明关联，绝不据被调头的名字检索登记名。
struct 过程调用读据 {
    稳定编码 动作{},方法{};
    std::size_t 规格数{},结果数{};
};
过程调用读据 读取入口声明(新世界事实服务引用 f,const 新_方法类& methods,
    const 待完善方法读回& h,稳定编码 step,稳定编码 target,std::vector<基础联合节点快照>& protection) {
    const auto row=std::ranges::find_if(h.各句,[&](const auto& r) {
        return r.编号=="B071-3" && r.绑定==std::vector<稳定编码>{step,target};
    });
    if(row==h.各句.end() || target==h.头 || row->名称.size()!=2) return {};
    using W=新词条保护状态;
    using N=概念名称关系查询状态;
    const auto w=f.词服务.按规范化词面查询保护(h.范围.语种,严格UTF8字节精确规范化合同节点,row->名称[1]);
    if(w.状态==W::未找到) return {};
    if(w.状态==W::前提已变化) throw 基础节点组追加状态::预期不符;
    if(w.状态==W::资源失败) throw std::bad_alloc{};
    if(w.状态!=W::已读取 || !w.信息 || w.完整保护.empty()) throw std::logic_error("step name unreadable");
    const auto names=f.名称关系服务.读取词条名称候选保护(w.信息->节点);
    if(names.状态==N::未找到) return {};
    if(names.状态==N::读取漂移 || names.状态==N::依赖已变化) throw 基础节点组追加状态::预期不符;
    if(names.状态==N::资源失败 || names.状态==N::读取未完成 || names.状态==N::工程未完成) throw std::bad_alloc{};
    if(names.状态!=N::已找到 || names.完整保护.empty()) throw std::logic_error("step designation unreadable");
    std::optional<概念名称关系信息> one;
    for(const auto& item:names.候选组) {
        const auto* a=std::get_if<概念名称关系信息>(&item);
        if(!a) continue;
        if(f.动态概念服务.读取待完善动态概念(a->概念节点)) return {};
        if(!f.动态概念服务.是动作概念节点(a->概念节点)) continue;
        if(one) return {};
        one=*a;
    }
    if(!one) return {};
    const auto op=f.动态概念服务.读取动作概念定义保护(one->概念节点);
    if(op.状态==动作概念定义保护状态::前提已变化) throw 基础节点组追加状态::预期不符;
    if(!op.信息 || !op.信息->动作定义 || op.完整保护组.empty()
        || std::ranges::count(op.信息->名称关系,one->节点)!=1) throw std::logic_error("step action source mismatch");
    const auto& d=*op.信息->动作定义;
    if(d.能力类别!=动作能力定义类别::方法能力 || op.本能声明方法组.size()!=1) return {};
    const auto M=op.本能声明方法组.front();
    const auto graph=methods.读取方法执行结构闭包({M});
    if(graph.状态==新_方法类::执行结构读取状态::前提已变化) throw 基础节点组追加状态::预期不符;
    if(graph.状态!=新_方法类::执行结构读取状态::已读取 || graph.完整保护组.empty()
        || graph.方法组.size()!=1 || graph.方法组.front().节点!=M) throw std::logic_error("step declaration lost");
    const auto& m=graph.方法组.front();
    if(m.启用状态!=新方法启用状态::启用 || m.实现方式!=新方法实现方式::本能 || !m.本能函数登记名
        || methods.查询本能登记(*m.本能函数登记名).方法节点!=M || !m.初始必要条件 || m.登记结果组.empty()
        || m.参数规格组.size()!=d.参数规格组.size()) return {};
    for(std::size_t j=0;j<m.参数规格组.size();++j)
        if(!m.参数规格组[j].有序规格 || m.参数规格组[j].有序规格!=d.参数规格组[j].有序规格) return {};
    for(const auto* proof:{&w.完整保护,&names.完整保护,&op.完整保护组,&graph.完整保护组}) {
        const auto v=全局基础数据集.核验联合节点预期(*proof);
        if(v==基础节点组追加状态::资源失败) throw std::bad_alloc{};
        if(v!=基础节点组追加状态::已完成) throw v;
        protection.insert(protection.end(),proof->begin(),proof->end());
    }
    return {one->概念节点,M,m.参数规格组.size(),m.登记结果组.size()};
}

// 只有查找工作取得的已承接材料可供验证。读完与已掌握是两个独立结果。
新学习激活读取状态 核抽象推演输入(const 新学习查找回执& work,const 新学习激活读据& x,
    新_世界树类& world,const 新_方法类& methods,std::stop_token stop, const auto& publish,
    const auto& findMethods) try {
    using S=新学习激活读取状态;
    const auto& k=work.定位.来源;
    const auto& sources=x.已承接来源;
    const auto i=std::ranges::find(sources,k.来源序号,&新学习承接定位::来源序号);
    if (i==sources.end() || !i->来源.教学 || i->步骤!=k.步骤 || i->交接号!=k.交接号
        || x.记录修订!=k.修订 || x.虚拟存在!=k.Vt || x.实例号!=k.实例号
        || x.当前材料!=work.当前->节点 || 有效(x.需求.缺失头)) return S::关联不符;
    const auto& src=i->来源;
    if (有效(src.教学->入口步骤)) {
        auto protection=x.保护;
        const auto teaching=读取过程授课(world,methods,x.需求.自我,
            {src.原消息,src.起始标量,src.结束标量,{}},src.阶段,&protection);
        if(!teaching || teaching->来源!=src) return S::需重读;
        const auto& h=teaching->方法;
        if(h.头!=x.需求.所教操作 || h.范围.场景!=x.所求.适用范围) return S::关联不符;
        if(stop.stop_requested()) return S::已停止;
        std::set<稳定编码> parameters,steps,called,pairs,conditions,results;
        std::set<std::uint32_t> positions;
        std::set<稳定编码> typedConditions,typedResults,unresolved;
        for(const auto& row:h.各句) {
            const auto& ids=row.绑定;
            if(row.编号=="B069-1") parameters.insert(ids.at(1));
            if(row.参数) positions.insert(row.参数->序号);
            if(row.编号=="B071-2") steps.insert(ids.at(1));
            if(row.编号=="B071-3" && ids.front()==src.材料) called.insert(ids.at(1));
            if(row.编号=="B070-1") pairs.insert(ids.at(1));
            if(row.编号=="B070-2") {
                conditions.insert(ids.front());
                (row.条件 ? typedConditions : unresolved).insert(ids.front());
            }
            if(row.编号=="B070-3") {
                results.insert(ids.front());
                (row.结果 ? typedResults : unresolved).insert(ids.front());
            }
        }
        const auto complete=std::ranges::count_if(pairs,[&](auto id){
            return conditions.contains(id) && results.contains(id);
        });
        const auto bound=std::ranges::count_if(pairs,[&](auto id) {
            return !unresolved.contains(id) && typedConditions.contains(id) && typedResults.contains(id);
        });
        const bool uniqueCall=steps.contains(src.材料) && called.size()==1;
        const auto target=uniqueCall ? *called.begin() : 稳定编码{};
        const auto action=uniqueCall ? 读取入口声明(world.获取事实服务引用(),methods,h,src.材料,target,protection) : 过程调用读据{};
        if(const auto v=全局基础数据集.核验联合节点预期(x.保护);v!=基础节点组追加状态::已完成) throw v;
        (void)记录运行日志(L"方法学习",L"过程取材独读",L"D="+std::to_wstring(k.D.值)
            +L" TL="+std::to_wstring(k.T.值)+L" head="+std::to_wstring(h.头.值)
            +L" U="+std::to_wstring(src.阶段.值)+L" params="+std::to_wstring(parameters.size())
            +L" entryDeclared="+std::to_wstring(steps.contains(src.材料))
            +L" entryCalls="+std::to_wstring(called.size())+L" describedPairs="+std::to_wstring(complete)
            +L" typedParams="+std::to_wstring(positions.size())+L" typedPairs="+std::to_wstring(bound)
            +L" calledHead="+std::to_wstring(target.值)
            +L" action="+std::to_wstring(action.动作.值)+L" method="+std::to_wstring(action.方法.值)
            +L" roles="+std::to_wstring(action.规格数)+L" outputs="+std::to_wstring(action.结果数)
            +(有效(action.方法)? L"；实际声明与材料独读完成，数值配对须另有实算依据":
                L"；被调动作实现尚未唯一核实，未发表可执行方法"));
        if(!uniqueCall) return S::需重读;
        if(!有效(action.方法)) return S::已读取;
        if(stop.stop_requested()) return S::已停止;
        // 合并真实材料前核对同一节点的各份读据，不让去重掩盖版本冲突。
        std::map<稳定编码,const 基础联合节点快照*> seen;
        for(const auto& n:protection) {
            const auto [it,added]=seen.emplace(n.结构.节点.编码,&n);
            if(added) continue;
            const auto& p=*it->second;
            if(p.结构.节点!=n.结构.节点 || p.结构.字段组!=n.结构.字段组
                || p.入向字段组!=n.入向字段组 || p.入向外部关系组!=n.入向外部关系组
                || p.出向外部关系组!=n.出向外部关系组) return S::需重读;
        }
        std::set<稳定编码> kept;
        std::erase_if(protection,[&](const auto& n){return !kept.insert(n.结构.节点.编码).second;});
        const auto v=全局基础数据集.核验联合节点预期(protection);
        if(v==基础节点组追加状态::资源失败) return S::资源失败;
        if(v!=基础节点组追加状态::已完成) return S::需重读;
        const auto result=publish(h,src.材料,target,action.方法,src.阶段,protection);
        using MS=新方法操作状态;
        (void)记录运行日志(L"方法学习",L"声明组合评审",L"TL="+std::to_wstring(k.T.值)
            +L" D="+std::to_wstring(k.D.值)+L" source="+std::to_wstring(h.头.值)
            +L" step="+std::to_wstring(src.材料.值)+L" callee="+std::to_wstring(action.方法.值)
            +L" status="+std::to_wstring(unsigned(result.状态))+L" method="+std::to_wstring(result.方法节点.value_or(稳定编码{}).值));
        if(result.状态==MS::资源失败) return S::资源失败;
        if(result.状态==MS::定义前提已变化) return S::需重读;
        if(result.状态==MS::入口拒绝) return S::已读取;
        if(!result.方法节点 || (result.状态!=MS::已建立 && result.状态!=MS::已找到)) return S::结构不一致;
        // 按原始所求重查。登记回执仅用于核对，既不提供查询目标，也不决定采用。
        新方法候选查询 lookup;
        std::set<稳定编码> requestedTypes;
        for(const auto& item:h.各句) if(item.限定 && 有效(item.限定->结果类型))
            requestedTypes.insert(item.限定->结果类型);
        if(requestedTypes.empty()) return S::结构不一致;
        lookup.涉及特征类型概念组.assign(requestedTypes.begin(),requestedTypes.end());
        const auto candidates=findMethods(lookup,h);
        if(candidates.状态==MS::资源失败) return S::资源失败;
        if(candidates.状态==MS::定义前提已变化) return S::需重读;
        if(candidates.状态!=MS::已找到) return S::结构不一致;
        const auto& ids=candidates.方法节点组;
        std::wstring found;
        for(const auto id:ids) found+=(found.empty()?L"":L",")+std::to_wstring(id.值);
        (void)记录运行日志(L"方法学习",L"原所求重查",L"TL="+std::to_wstring(k.T.值)
            +L" D="+std::to_wstring(k.D.值)+L" scope="+std::to_wstring(h.头.值)
            +L" FT="+std::to_wstring(requestedTypes.begin()->值)
            +L" candidates="+found+L"；候选不表示实参已具备");
        const auto matched=std::ranges::find(ids,*result.方法节点);
        if(matched==ids.end()) return S::需重读;
        const auto m=methods.获取方法(*matched);
        if(!m || !m->组合入口步骤节点 || m->组合步骤组.size()!=1
            || m->组合步骤组.front().调用方法节点!=action.方法
            || m->组合步骤组.front().声明出处.size()!=h.各句.size()) return S::结构不一致;
        const auto declaration=[&](const auto& p) {
            if(p.结果.结果项组.size()!=1) return false;
            const auto& out=p.结果.结果项组.front();
            return out.主要结果 && out.特征类型概念节点 && requestedTypes.contains(*out.特征类型概念节点)
                && !out.精确数值域 && !out.特征值域概念节点 && !out.变化方向概念节点;
        };
        if(std::ranges::count_if(m->条件结果组,declaration)!=1) return S::结构不一致;
        const auto& rule=*std::ranges::find_if(m->条件结果组,declaration);
        std::wstring map;
        for(auto pos:m->组合步骤组.front().外参位置) map+=(map.empty()?L"":L",")+std::to_wstring(pos);
        (void)记录运行日志(L"方法学习",L"声明组合独读",L"M="+std::to_wstring(m->节点.值)
            +L" H="+std::to_wstring(m->方法头节点.值)+L" Vm="+std::to_wstring(m->方法虚拟存在节点.值)
            +L" pair="+std::to_wstring(rule.配对节点.值)+L" step="+std::to_wstring(m->组合入口步骤节点->值)
            +L" positions="+map+L" conditions="+std::to_wstring(rule.条件.条件项组.size())
            +L" FT="+std::to_wstring(rule.结果.结果项组.at(0).特征类型概念节点.value().值)
            +L" refs="+std::to_wstring(m->组合步骤组.front().声明出处.size())+L"；实际值仍待求");
        return S::已读取;
    }
    auto raw=读取待学习说明依据(world,x.需求.自我,{src.原消息,src.起始标量,src.结束标量,{}},src.阶段);
    if (!raw) return S::需重读;
    auto& plan=raw->描述;
    plan.节点=src.材料;
    稳定编码 scope{};
    std::vector<基础联合节点快照> proof;
    const auto checked=核同教学说明(world,methods,x.需求.自我,plan,stop,scope,proof);
    if (stop.stop_requested()) return S::已停止;
    if (!checked) return S::需重读;
    if (*checked!=src || plan.预期.操作!=x.所求.对象 || scope!=x.所求.适用范围)
        return S::关联不符;
    const auto& step=plan.步骤.front();
    auto f=world.获取事实服务引用();
    const auto def=f.动态概念服务.读取动作概念定义保护(step.操作);
    if (def.状态==动作概念定义保护状态::前提已变化) return S::需重读;
    if (!def.信息 || !def.信息->动作定义 || def.完整保护组.empty()) return S::结构不一致;
    const auto links=f.动态概念服务.按概念读取实现(step.操作,methods);
    using L=动态实现状态;
    switch(links.状态) {
    case L::资源失败:return S::资源失败;
    case L::前提变化:return S::需重读;
    case L::尚无关联: case L::全部暂不可用: case L::待完善: case L::已读取:break;
    default:return S::结构不一致;
    }
    const auto available=std::ranges::count_if(links.关联组,[](const auto& p){return p.实现已装配;});
    // 动作陈述没有独立输入组、计量依据与结果投影。只读核查不能把动作主张当作执行样本。
    std::wstring gap;
    if (step.操作==plan.预期.操作 && step.主体==plan.预期.主体 && step.目标==plan.预期.目标)
        gap+=L"同操作同角色自指；";
    if (step.方式==新动作表达方式::尝试) gap+=L"尝试未证完成；";
    if (def.信息->动作定义->能力类别==动作能力定义类别::内部治理能力)
        gap+=L"治理动作不能作材料操作；";
    if (!available) gap+=L"无可用步骤实现；";
    if (!plan.适用前件) gap+=L"条件未说明；";
    for (const auto* group:{&x.保护,&def.完整保护组,&std::as_const(proof)}) {
        const auto state=全局基础数据集.核验联合节点预期(*group);
        if (state==基础节点组追加状态::资源失败) return S::资源失败;
        if (state==基础节点组追加状态::预期不符) return S::需重读;
        if (state!=基础节点组追加状态::已完成) return S::结构不一致;
    }
    if (stop.stop_requested()) return S::已停止;
    (void)记录运行日志(L"方法学习",L"验证材料待完善",L"TL="+std::to_wstring(k.T.值)
        +L" work="+std::to_wstring(work.工作号)+L" revision="+std::to_wstring(k.修订)
        +L" definition="+std::to_wstring(src.教学->定义说明.值)+L" demonstration="+std::to_wstring(src.材料.值)
        +L" goal="+std::to_wstring(plan.预期.操作.值)+L" step="+std::to_wstring(step.操作.值)
        +L" actor="+std::to_wstring(step.主体.值)+L" target="+std::to_wstring(step.目标.值)
        +L" scope="+std::to_wstring(scope.值)+L" available="+std::to_wstring(available)
        +L"；"+gap+L"缺独立输入与结果依据，未推演、未发表配对");
    return S::已读取;
} catch (基础节点组追加状态 s) {
    return s==基础节点组追加状态::预期不符 ? 新学习激活读取状态::需重读 : 新学习激活读取状态::结构不一致;
}
}

新学习激活读取状态 方法问题学习服务::反推组合(const 新学习查找回执& work,新_世界树类& world,
    新_任务类& tasks,新_需求类& demands,std::stop_token stop) {
    using S=新学习激活读取状态;
    if (!work.依据 || !work.依据->资格.信息) return S::结构不一致;
    const auto& x=*work.依据->资格.信息;
    if (x.所求.种类!=新学习缺口::方法) return S::已读取;
    const auto& k=work.定位.来源;
    const auto H=x.需求.缺失头;
    if (stop.stop_requested()) return S::已停止;
    if (!work.工作号 || work.定位.用途!=新学习查找用途::实际查找 || work.判断!=新学习查找判断::已发表
        || work.依据->工作号!=work.工作号 || !work.当前 || !work.当前->查询完整
        || work.当前->任务节点!=k.T || work.当前->需求节点!=k.D || x.任务!=k.T || x.需求.需求!=k.D
        || x.需求.记录!=k.记录 || x.需求.子项 || x.父需求 || !x.需求.活动 || x.需求.目标信息()!=x.所求.对象
        || x.当前状态!=新任务状态::待查找方法 || x.判断!=新学习激活判断::首次目标未满足)
        return S::关联不符;
    if (有效(x.需求.所教操作)) return 核抽象推演输入(work,x,world,方法_,stop,
        [&](const auto&... args){return 方法_.按声明组合方法(args...);},
        [&](const auto& query,const auto& source){return 方法_.查询候选方法内部(query,nullptr,&source);});
    const auto source=方法_.读取缺失方法(H);
    if (!source) return S::结构不一致;
    const auto& h=source->定义;
    const auto T=h.来源任务节点,D=h.来源需求节点;
    if (T==k.T || D==k.D || h.方法头.作用存在概念组!=std::vector<稳定编码>{x.所求.适用范围}) return S::关联不符;
    const auto current=tasks.获取当前候选方法材料(T);
    (void)记录运行日志(L"方法学习",L"组合反推来源",L"TL="+std::to_wstring(k.T.值)
        +L" H="+std::to_wstring(H.值)+L" work="+std::to_wstring(work.工作号)
        +L" T="+std::to_wstring(T.值)+L" C="+std::to_wstring(current?current->节点.值:0)
        +L" source="+std::to_wstring(k.来源序号)+L" receipt="+std::to_wstring(k.交接号));
    if (!current || current->任务节点!=T || current->需求节点!=D || current->候选方法节点组.empty()) return S::已读取;
    const auto& 候选=*current;
    const auto scope=std::find_if(x.已承接来源.begin(),x.已承接来源.end(),[&](const auto& v){
        return v.来源序号==k.来源序号 && v.交接号==k.交接号 && v.来源.材料==H
            && v.来源.查验依据==std::vector<稳定编码>{D,T,候选.节点};
    });
    if (scope==x.已承接来源.end()) {
        (void)记录运行日志(L"方法学习",L"组合反推来源",L"缺少对应承接条目 H="+std::to_wstring(H.值));
        return S::已读取;
    }
    const auto self=x.需求.自我;
    const auto& g=候选.需求目标;
    const auto goal=g.目标特征类型概念节点;
    const auto f=world.获取事实服务引用();
    const auto d=demands.获取需求(D);
    if (!d || d->目标!=g || d->执行域!=新需求执行域::自我执行 || d->活动状态!=新需求活动状态::活动
        || d->需求主体存在节点!=self || h.方法头.涉及特征类型概念组!=std::vector<稳定编码>{goal}
        || h.目标值域概念节点!=g.目标值域概念节点 || h.目标比较关系概念节点!=g.目标比较关系概念节点
        || 读取整体学习范围(候选,d->目标存在节点,方法_,f.语言服务)!=x.所求.适用范围) return S::已读取;
    const auto fresh=[&]() {
        if (stop.stop_requested()) return S::已停止;
        const auto tl=tasks.获取任务(k.T);
        if (!tl || tl->需求节点!=k.D || tl->当前状态!=新任务状态::待查找方法 || tl->当前候选方法材料节点!=work.当前->节点
            || tl->任务虚拟存在节点!=k.Vt || tl->最近执行实例节点 || tl->完成结算节点) return S::需重读;
        const auto origin=tasks.获取任务(T);
        if (!origin || origin->需求节点!=D || origin->当前候选方法材料节点!=候选.节点 || origin->最近执行实例节点
            || origin->完成结算节点 || (origin->当前状态!=新任务状态::待查找方法
                && origin->当前状态!=新任务状态::待检查条件 && origin->当前状态!=新任务状态::等待条件))
            return S::来源不适用;
        const auto v=全局基础数据集.核验联合节点预期(x.保护);
        if (v==基础节点组追加状态::资源失败) return S::资源失败;
        return v==基础节点组追加状态::已完成 ? S::已读取 : S::需重读;
    };
    if (auto s=fresh();s!=S::已读取) {
        (void)记录运行日志(L"方法学习",L"组合反推来源",L"联合复核状态="+std::to_wstring(int(s)));
        // T 可独立重筹办。原候选撤销只结束本次推演，不否定 TL 已完成的正式查找。
        return s==S::来源不适用 ? S::已读取 : s;
    }
    const auto 可产出=[](const 新方法信息& m,稳定编码 ft) {
        if (m.作用域!=新方法作用域::普通世界 || m.实现方式!=新方法实现方式::本能
            || m.来源方法节点 || m.实例根节点 || m.启用状态!=新方法启用状态::启用
            || m.条件结果组.size()!=1 || m.参数规格组.empty() || !m.参数规格组.front().有序规格) return false;
        const auto& p=m.条件结果组.front();
        if (p.来源执行分支节点组.size()>1 || p.结果.结果项组.size()!=1 || p.条件.条件项组.empty()) return false;
        const auto& r=p.结果.结果项组.front();
        return r.参数序号==1 && r.特征类型概念节点==ft && r.特征值域概念节点==ft
            && r.取值位置==特征取值位置::当前值;
    };
    const auto last=方法_.获取方法(候选.候选方法节点组.front());
    if (!last || !可产出(*last,goal)) return S::已读取;
    const auto& tail=last->条件结果组.front();
    if (tail.条件.条件项组.size()!=1) return S::已读取;
    const auto& need=tail.条件.条件项组.front();
    if (!need.特征类型概念节点 || need.特征类型概念节点==goal) return S::已读取;
    const auto gap=*need.特征类型概念节点;
    const auto cmp=f.二次特征概念服务.获取二次特征概念(*g.目标比较关系概念节点);
    if (!cmp || cmp->算法!=二次特征算法::特征材料相似度 || cmp->参照特征概念节点!=goal
        || cmp->结果域种类组.size()!=1 || cmp->结果域种类组.front()!=二次特征结果域种类::包含于参照值域) return S::已读取;
    const auto range=d->目标存在节点;
    const auto& subject=*last->参数规格组.front().有序规格;
    if (subject.序号!=1 || subject.信息类型!=新方法参数信息类型::存在) return S::已读取;
    const auto trace=[&](const wchar_t* status,稳定编码 m={}) {
        (void)记录运行日志(L"方法学习",L"组合反推",std::wstring(status)
            +L" TL="+std::to_wstring(k.T.值)+L" L="+std::to_wstring(k.D.值)+L" H="+std::to_wstring(H.值)
            +L" work="+std::to_wstring(work.工作号)+L" T="+std::to_wstring(候选.任务节点.值)
            +L" D="+std::to_wstring(d->节点.值)+L" goal="+std::to_wstring(goal.值)+L" P="+std::to_wstring(tail.配对节点.值)
            +L" need="+std::to_wstring(gap.值)+L" M="+std::to_wstring(m.值));
    };
    using V=正式内容值状态;
    const auto initial=读取组合前态(方法_,f.语言服务,range,subject.范围概念节点);
    if(!initial) return S::已读取;
    const auto holds=[&](稳定编码 ft,V state) {
        return initial->contains(ft) && initial->at(ft)==state;
    };
    if(!holds(goal,V::当前未知) || !holds(gap,V::当前未知)) return S::已读取;
    // 沿缺失的直接必要条件反推。只有一个缺口可以组成线性链，歧义和多输入缺口留待筹办。
    std::vector<新方法信息> path{*last};
    std::set<稳定编码> visited{goal};
    auto seek=gap;
    for(;;) {
        if(stop.stop_requested()) return S::已停止;
        if(!visited.insert(seek).second || !holds(seek,V::当前未知)) return S::已读取;
        新方法候选查询 query;
        query.作用域=新方法作用域::普通世界;
        query.实现方式=新方法实现方式::本能;
        query.可能结果概念组={seek};
        const auto producers=方法_.查询候选方法(query);
        if(producers.状态!=新方法操作状态::已找到)
            return producers.状态==新方法操作状态::资源失败 ? S::资源失败 : S::需重读;
        std::optional<新方法信息> selected;
        std::optional<稳定编码> next;
        for(const auto id:producers.方法节点组) {
            const auto m=方法_.获取方法(id);
            if(!m) return S::需重读;
            if(!可产出(*m,seek)) continue;
            const auto& owner=*m->参数规格组.front().有序规格;
            if(owner.序号!=subject.序号 || owner.信息类型!=subject.信息类型
                || owner.范围概念节点!=subject.范围概念节点) continue;
            const auto& cond=m->条件结果组.front().条件;
            bool ok=true;
            std::optional<稳定编码> missing;
            for(const auto& c:cond.条件项组) {
                if(!c.参数序号 || c.参数序号>m->参数规格组.size() || !c.特征类型概念节点
                    || c.特征值域概念节点!=c.特征类型概念节点 || c.取值位置!=特征取值位置::当前值) {ok=false;break;}
                const auto& spec=m->参数规格组[c.参数序号-1].有序规格;
                if(!spec || spec->信息类型!=新方法参数信息类型::特征 || spec->所属存在位置!=owner.序号
                    || spec->范围概念节点!=c.特征类型概念节点) {ok=false;break;}
                const auto ft=*c.特征类型概念节点;
                if(holds(ft,V::已知)) continue;
                if(visited.contains(ft) || !holds(ft,V::当前未知) || cond.条件项组.size()!=1) {ok=false;break;}
                missing=ft;
            }
            if(!ok) continue;
            if(selected) {trace(L"前步不唯一");return S::已读取;}
            selected=m;
            next=missing;
        }
        if(!selected) {trace(L"前步材料未就绪");return S::已读取;}
        path.push_back(std::move(*selected));
        if(!next) break;
        seek=*next;
    }
    std::reverse(path.begin(),path.end());
    const auto& head=path.front().条件结果组.front();
    struct 来源 { 稳定编码 X,R,C; };
    std::vector<std::vector<来源>> sources(path.size());
    const auto history=tasks.查询全部任务();
    if (history.状态!=新任务操作状态::已找到) {trace(L"任务范围未取得");return S::需重读;}
    for (const auto otherT:history.任务节点组) {
        if (stop.stop_requested()) return S::已停止;
        const auto t=tasks.获取任务(otherT);
        if (!t) {trace(L"历史任务不可读");return S::已读取;}
        if (!t->最近执行实例节点 || t->影响评估节点组.empty()) continue;
        const auto exe=tasks.获取执行实例(*t->最近执行实例节点);
        if (!exe || !exe->本能采用 || !exe->影响评估节点 || !exe->结束时间 || !exe->普通动作节点) continue;
        const auto match=std::ranges::find(path,exe->方法节点,&新方法信息::节点);
        if(match==path.end()) continue;
        const auto& p=match->条件结果组.front();
        if (exe->本能采用->来源配对节点!=p.配对节点 || exe->本能采用->执行分支节点!=(p.来源执行分支节点组.empty()?std::optional<稳定编码>{}:p.来源执行分支节点组.front())) continue;
        const auto a=f.动态服务.获取动态(*exe->普通动作节点);
        if (!a || a->主题存在节点!=self || a->动作来源节点!=exe->节点 || !a->动作目标存在节点 || !a->动态概念节点) continue;
        sources[match-path.begin()].push_back({exe->节点,*a->动作目标存在节点,*a->动态概念节点});
    }
    因果反向查询服务 reverse(f.因果服务,f.特征服务,f.特征概念服务,f.存在概念服务,
        f.动态概念服务,f.动态服务,f.存在服务,f.场景服务);
    std::optional<稳定编码> operation;
    using 边=std::vector<std::uint32_t>;
    struct 依据链 { 来源 end; std::vector<边> maps; 新方法步骤实证 proof; };
    std::vector<依据链> chains;
    for(const auto& a:sources.front()) chains.push_back({a,{},{}});
    for(std::size_t i=1;i<sources.size();++i) {
        std::vector<依据链> next;
        for(const auto& prev:chains) for(const auto& b:sources[i]) {
            if(stop.stop_requested()) return S::已停止;
            if(prev.end.R!=b.R) continue;
            新方法步骤实证 proof;
            const auto read=reverse.读取步骤对应(f.语言服务,f.特征值服务,f.词服务,f.状态服务,prev.end.X,b.X,&proof);
            if(read.状态==新语言分界工程状态::输入拒绝) continue;
            if(read.状态!=新语言分界工程状态::已完成 || !read.信息)
                return read.状态==新语言分界工程状态::资源失败 ? S::资源失败 : S::需重读;
            auto chain=prev;
            chain.end=b;
            if(chain.maps.empty()) chain.proof=std::move(proof);
            else if(!chain.proof.接续(proof)) return S::需重读;
            chain.maps.push_back(*read.信息);
            next.push_back(std::move(chain));
        }
        chains=std::move(next);
        if(chains.empty()) break;
    }
    新方法步骤实证 evidence;
    for(const auto& chain:chains) {
        if(operation && (operation!=chain.end.C || chains.front().maps!=chain.maps)) {
            trace(L"步骤对应不唯一");return S::已读取;
        }
        operation=chain.end.C;
        evidence=chain.proof;
    }
    if (!operation) {trace(L"缺少同源执行证据");return S::已读取;}
    const auto now=demands.获取需求(d->节点);
    if (!now || now->目标!=g || now->目标存在节点!=range || now->执行域!=d->执行域 || now->活动状态!=d->活动状态
        || now->需求主体存在节点!=self || tasks.获取当前候选方法材料(候选.任务节点)!=候选
        || 读取组合前态(方法_,f.语言服务,range,subject.范围概念节点)!=initial) return S::已读取;
    if (auto s=fresh();s!=S::已读取) return s==S::来源不适用 ? S::已读取 : s;
    const auto made=方法_.按配对组合方法(evidence);
    if (!made.方法节点 || (made.状态!=新方法操作状态::已建立 && made.状态!=新方法操作状态::已找到)) {
        trace(L"组合未发表");
        if (made.状态==新方法操作状态::资源失败) return S::资源失败;
        if (made.状态==新方法操作状态::定义前提已变化) return S::需重读;
        return S::结构不一致;
    }
    const auto m=方法_.获取方法(*made.方法节点);
    if (!m || m->组合步骤组.size()!=evidence.步数() || m->组合步骤组.front().来源配对节点!=head.配对节点
        || m->组合步骤组.back().来源配对节点!=tail.配对节点 || m->条件结果组.size()!=1
        || m->条件结果组.front().条件!=head.条件 || m->条件结果组.front().结果!=tail.结果) {
        trace(L"整体配对复读不符",*made.方法节点);return S::结构不一致;
    }
    const auto link=world.关联组合实现(*operation,m->节点,m->条件结果组.front().配对节点,方法_);
    trace(link==动态实现状态::已关联 ? L"已关联" : link==动态实现状态::无变化 ? L"已有实现" : L"未关联",m->节点);
    if (link==动态实现状态::前提变化) return S::需重读;
    if (link==动态实现状态::资源失败) return S::资源失败;
    return link==动态实现状态::已关联 || link==动态实现状态::无变化 ? S::已读取 : S::结构不一致;
}

方法问题学习服务::方法问题学习服务(新_方法类& 方法, const 新_存在类& 存在,
    概念_特征类& 特征概念, const 新_特征值类& 特征值, 概念_存在类& 存在概念) noexcept
    : 方法_(方法), 概念_{存在, 特征概念, 特征值, 存在概念} {}

// TRIAL-LEARNING-DIRECT §4—§5。诊断责任：本地记录（处理结论一次写运行日志，逻辑错误写逻辑错误日志）；资源失败与发布未知以学习运行异常向上送出。
std::pair<新方法问题处理状态, std::wstring> 方法问题学习服务::处理尝试补全(
    const 新方法问题学习消息& 消息, const 新方法问题反馈材料& 材料) {
    using S = 新方法问题处理状态;
    const auto 方法 = 方法_.获取方法(消息.方法节点);
    if (!方法) return {材料.本次运行对 && 材料.本次运行对->结果.词典实际输入
        ? S::当前无需发布 : S::前提已变化, L"方法已退出"};
    const auto 导出 = 形成尝试补全候选(材料, *方法, 方法_, 概念_);
    if (导出.种类 == 新尝试补全导出种类::缺口) return {S::缺口, 导出.原因};
    if (导出.种类 == 新尝试补全导出种类::逻辑错误) return {S::逻辑错误, 导出.原因};
    if (导出.种类 == 新尝试补全导出种类::当前无需发布) return {S::当前无需发布, 导出.原因};
    const auto& 候选 = *导出.候选;
    if (!材料.本次运行对->结果.词典实际输入
        && 方法_.查找尝试配对(候选.方法节点, 候选.实际条件, 候选.实际结果))
        return {S::已发布, L"同义尝试配对已存在"};
    const auto 发布 = 方法_.发布尝试条件结果(候选);
    const auto 新配对文字 = [&] {
        return 发布.新配对节点组.empty() ? std::wstring{} : L" 新配对=" + std::to_wstring(发布.新配对节点组.front().值);
    };
    switch (发布.状态) {
    case 新方法学习发布状态::已发布:
        return {S::已发布, (发布.已有配对节点 ? L"替换当前空配对" : L"追加尝试配对") + 新配对文字()};
    case 新方法学习发布状态::精确重复:
        return {S::已发布, L"当前已有同义条件结果知识"};
    case 新方法学习发布状态::当前无需发布:
        return {S::当前无需发布, L"当前方法已无接纳对象"};
    case 新方法学习发布状态::同条件结果冲突:
        return {S::缺口, L"同条件结果冲突，保留本次执行材料待知识治理"};
    case 新方法学习发布状态::前提已变化:
    case 新方法学习发布状态::方法不可用:
    case 新方法学习发布状态::条件结果不合法:
        return {S::前提已变化, L"发布：前提已变化 状态=" + std::to_wstring(static_cast<int>(发布.状态))};
    case 新方法学习发布状态::资源失败:
        throw 新学习运行异常(消息.方法节点, 新学习运行异常原因::资源不足, "trial publication resource failure");
    case 新方法学习发布状态::发布结果未知:
        if (方法_.查找尝试配对(候选.方法节点, 候选.实际条件, 候选.实际结果))
            return {S::已发布, L"发布未知后按原请求读回确认"};
        throw 新学习运行异常(消息.方法节点, 新学习运行异常原因::发布结果未知, "trial publication unknown");
    default:
        throw 新学习运行异常(消息.方法节点, 新学习运行异常原因::结构不一致,
            "trial publication status " + std::to_string(static_cast<int>(发布.状态)));
    }
}

新学习结束通知 方法问题学习服务::学习(const 新方法问题学习消息& 消息,
    const std::function<bool()>& 停止检查) {
    auto 拒绝 = [&](新学习运行异常原因 原因) { throw 新学习运行异常(消息.方法节点, 原因); };
    try {
        if (!有效(消息.方法节点) || !有效(消息.任务节点)
            || !有效(消息.执行实例节点) || !消息.材料) 拒绝(新学习运行异常原因::输入不合法);
        const auto& 材料 = *消息.材料;
        if (材料.任务节点!=消息.任务节点 || 材料.执行实例节点!=消息.执行实例节点
            || 材料.来源抽象方法节点!=消息.方法节点 || !有效(材料.影响评估节点) || 材料.问题组.empty())
            拒绝(新学习运行异常原因::结构不一致);
        for (const auto 问题 : 材料.问题组)
            if (问题<新方法问题种类::方向不符 || 问题>新方法问题种类::尝试执行)
                拒绝(新学习运行异常原因::结构不一致);
        if (停止检查 && 停止检查()) 拒绝(新学习运行异常原因::停止取消);
        {
            std::lock_guard 锁(互斥_);
            const auto [位置,插入]=收集组_.try_emplace(消息.执行实例节点,
                新方法问题学习收集结果{消息, 材料.本次运行对.has_value()});
            if (!插入) {
                if (位置->second.消息!=消息) 拒绝(新学习运行异常原因::结构不一致);
                // 已结束直接返回；待处理继续处理。
                if (位置->second.处理状态!=新方法问题处理状态::待处理) return {消息.方法节点};
            }
        }
        std::pair<新方法问题处理状态, std::wstring> 处理{新方法问题处理状态::缺口, L"材料不完整（无本次运行对）"};
        if (材料.本次运行对) 处理 = 处理尝试补全(消息, 材料);
        {
            std::lock_guard 锁(互斥_);
            if (const auto 位置=收集组_.find(消息.执行实例节点); 位置!=收集组_.end()) {
                位置->second.处理状态=处理.first;
                位置->second.处理原因=处理.second;
            }
        }
        const auto 文本 = L"方法=" + std::to_wstring(消息.方法节点.值) + L" 任务=" + std::to_wstring(消息.任务节点.值)
            + L" 执行=" + std::to_wstring(消息.执行实例节点.值)
            + L" 处理=" + 处理状态文字(处理.first) + L" 原因=" + 处理.second;
        // R-2：合同违规经正式逻辑错误入口记录，不弹窗、不终止；其余处理结论写运行日志。
        if (处理.first==新方法问题处理状态::逻辑错误) (void)记录逻辑错误日志(L"方法问题学习", L"尝试补全", 文本);
        else (void)记录运行日志(L"方法问题学习", L"尝试补全", 文本);
#ifdef HY_EGO_DEBUG_LOG_PARAM_BINDING
        try { (void)调试日志<调试切片::PARAM_BINDING>(L"方法问题学习", L"尝试补全", 文本); } catch (...) {}
#endif
        return {消息.方法节点};
    } catch (const std::bad_alloc&) { 拒绝(新学习运行异常原因::资源不足); }
    throw 新学习运行异常(消息.方法节点,新学习运行异常原因::内部错误);
}
std::optional<新方法问题学习收集结果> 方法问题学习服务::读取收集结果(稳定编码 执行实例节点) const noexcept {
    try {
        std::lock_guard 锁(互斥_);
        if (const auto 位置=收集组_.find(执行实例节点); 位置!=收集组_.end()) return 位置->second;
    } catch (...) {}
    return std::nullopt;
}
}
