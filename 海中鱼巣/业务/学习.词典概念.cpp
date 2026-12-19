#include "学习.词典概念.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/新_语言类.h"
#ifdef HY_EGO_DEBUG_LOG_WORKER_EXECUTION
#include "../核心/日志系统.h"
#endif
#include <algorithm>
#include <set>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
using 结果=词典概念学习状态;
using 名称状态=概念名称关系查询状态;
using 待完善=待完善存在概念状态;
struct 重读 {};

void 并入(std::vector<基础联合节点快照>& 全集,const std::vector<基础联合节点快照>& 新) {
    if (新.empty()) throw std::logic_error("dictionary learning: empty protection");
    for (const auto& v:新) {
        const auto i=std::ranges::find_if(全集,[&](const auto& a){return a.结构.节点.编码==v.结构.节点.编码;});
        if (i==全集.end()) 全集.push_back(v);
        else if (i->结构.节点!=v.结构.节点 || i->结构.字段组!=v.结构.字段组
            || i->入向外部关系组!=v.入向外部关系组 || i->出向外部关系组!=v.出向外部关系组
            || i->入向字段组!=v.入向字段组) throw 重读{};
    }
}

概念名称候选保护结果 读候选(概念_名称关系类& 名称,稳定编码 W) {
    auto r=名称.读取词条名称候选保护(W);
    if (r.状态==名称状态::资源失败) throw std::bad_alloc{};
    if (r.状态==名称状态::读取漂移 || r.状态==名称状态::依赖已变化) throw 重读{};
    if (r.状态!=名称状态::已找到 && r.状态!=名称状态::未找到)
        throw std::logic_error("dictionary learning: name read incomplete");
    return r;
}
}

词典概念学习状态 学习词典概念(新_语言类& 语言,概念_名称关系类& 名称,
    const 新词典概念依据& d,const std::function<bool()>& 停止) try {
    auto& 存在=名称.词典存在概念所有者();
    const auto 父=存在.读取普通存在概念定义保护(d.上位);
    if (父.状态==正式概念读取状态::前提已变化) return 结果::需重读;
    if (父.状态==正式概念读取状态::非本提供者概念) {
        const auto p=存在.读取待完善存在概念(d.上位);
        if (p.状态==待完善::资源失败) throw std::bad_alloc{};
        if (p.状态==待完善::前提已变化) return 结果::需重读;
        if (p.状态==待完善::未找到 || (p.信息 && !p.信息->归属父端)) return 结果::未决;
        if (!p.信息) throw std::logic_error("dictionary learning: pending parent unreadable");
    } else {
        if (!父.信息) throw std::logic_error("dictionary learning: parent unavailable");
        if (父.信息->种类!=存在概念种类::抽象) return 结果::未决;
    }
    if (停止()) return 结果::需重读;
    const auto id=语言.登记词典概念依据(d);
    // 首次创建会改变 W、父端及语言来源的入向引用。名称发表须取得新的同源保护。
    std::optional<稳定编码> C;
    for (;;) {
        if (停止()) return 结果::需重读;
        auto r=语言.读词典概念依据(id);
        if (r.信息!=d) throw std::logic_error("dictionary learning: source mismatch");
        const auto n=读候选(名称,d.中心词条);
        bool 已证上位 = false;
        for (const auto& 行 : n.候选组) {
            const auto* 义 = std::get_if<概念名称关系信息>(&行);
            if (!义) return 结果::未决;
            if (!义->是整体名()) continue;
            if (义->概念节点 != d.上位 || 义->词条节点 != d.中心词条) return 结果::未决;
            已证上位 = true;
        }
        if (!已证上位) return 结果::未决;
        并入(r.保护,n.完整保护);
        const auto w=读候选(名称,d.词条);
        并入(r.保护,w.完整保护);
        // 不为无法判断是否同义的旧名称再造概念。异义必须能回到同批真实词头逐项区分。
        std::set<稳定编码> 既有;
        std::optional<稳定编码> 同义;
        for (const auto& c:存在.读取词典待完善概念组(d.词条)) {
            const auto 原=语言.读词典概念依据(*c.来源.词典依据);
            const auto& v=原.信息;
            if (v.词条!=d.词条 || c.归属父端!=v.上位) throw std::logic_error("dictionary learning: prior source mismatch");
            if (v.可信词头!=d.可信词头) return 结果::未决;
            if (v.记录键==d.记录键 && v.义项键==d.义项键) {
                if (同义 || v.上位!=d.上位 || v.结构!=d.结构 || v.中心词条!=d.中心词条) return 结果::未决;
                同义=c.节点;
            }
            既有.insert(c.节点);
        }
        for (const auto& v:w.候选组) {
            const auto* 项=std::get_if<概念名称关系信息>(&v);
            if (!项 || !既有.contains(项->概念节点)) return 结果::未决;
        }
        if (停止()) return 结果::需重读;
        if (C && C!=同义) return 结果::需重读;
        if (!同义) {
            const 待完善存在概念来源 来源{{},d.词条,d.行或递归来源,
                static_cast<std::size_t>(d.起点),static_cast<std::size_t>(d.终点),id};
            auto 建=存在.建立或取得词典待完善概念(来源,d.上位,r.保护);
            if (建.状态==待完善::资源失败) throw std::bad_alloc{};
            if (建.状态==待完善::前提已变化) return 结果::需重读;
            if (!建.信息 || 建.信息->来源!=来源 || 建.信息->归属父端!=d.上位)
                throw std::logic_error("dictionary learning: concept parent readback failed");
            C=建.信息->节点;
            continue;
        }
        C=同义;
        const auto 名=名称.采用词典名称(id,*C,d,r.保护);
        using S=概念名称关系建立状态;
        if (名.状态==S::资源失败) throw std::bad_alloc{};
        if (名.状态==S::依赖已变化 || 名.状态==S::读取漂移) return 结果::需重读;
        if (!名.名称关系节点) throw std::logic_error("dictionary learning: name publication or readback failed");
#ifdef HY_EGO_DEBUG_LOG_WORKER_EXECUTION
        (void)调试日志<调试切片::WORKER_EXECUTION>(L"查词典",L"被动概念独读",[&] {
            return L"A="+std::to_wstring(d.主动作.值)+L" scene="+std::to_wstring(d.交互场景.值)
                +L" Q="+std::to_wstring(d.材料Q.值)+L" source="+std::to_wstring(d.行或递归来源.值)
                +L" W="+std::to_wstring(d.词条.值)+L" C="+std::to_wstring(C->值)
                +L" parent="+std::to_wstring(d.上位.值)+L" name="+std::to_wstring(名.名称关系节点->值)
                +L" new="+std::to_wstring(名.状态==S::已建立);
        });
#endif
        return 名.状态==S::已建立 ? 结果::已建立 : 结果::已复用;
    }
} catch (const 重读&) { return 结果::需重读; }
}
