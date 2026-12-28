#include "自我.独立学习交接.h"
#include "自我.学习材料子项.h"
#include "自我.学习材料承接.h"
#include "../核心/日志系统.h"
#include "../领域/新_语言类.h"
#include "../领域/新_因果类.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/新_方法类.h"
#include "../领域/新_特征类.h"
#include "../领域/新_词类.h"
#include "../领域/词典语言.数据.h"
#include "../业务/查询.词典候选.h"
#include <algorithm>
#include <map>
#include <set>
#include <sstream>
#include <chrono>
#include <limits>

namespace 海中鱼巣 {
namespace {
struct 自主巡查项 final { 稳定编码 概念,模式,词条; };

// 从已有角色回到概念所有者。没有命名依据的角色不按方法登记键猜词。
void 巡查方法因果(const 新学习交接上下文& 域,const 新_因果类& 因果,
    const std::vector<稳定编码>& 范围,std::stop_token stop) {
    const auto 表=域.服务.方法->读取方法目录();
    if (表.状态!=新方法目录读取状态::已读取) {
        (void)记录运行日志(L"自主巡查",L"方法目录未读完",std::to_wstring(static_cast<int>(表.状态)));
        return;
    }
    std::map<稳定编码,稳定编码> 角色;
    std::size_t 方法数{},无配对{},规则数{},无发生{},未命名{},未定{};
    const auto 纳入=[&](稳定编码 c,稳定编码 owner){ if (c.值) 角色.try_emplace(c,owner); };
    for (const auto& m:表.项组) {
        if (stop.stop_requested()) return;
        if (m.来源方法节点) continue;
        ++方法数;
        if (!m.条件结果配对数量) ++无配对;
        for (const auto& p:m.参数规格组) {
            if (p.存在概念节点) 纳入(*p.存在概念节点,m.节点);
            for (const auto& f:p.特征规格组) 纳入(f.特征类型概念节点,m.节点);
        }
    }
    for (const auto ft:范围) for (const auto& c:因果.查询关系先天结果(ft)) {
        if (stop.stop_requested()) return;
        ++规则数;
        if (c.发生身份组.empty()) ++无发生;
        纳入(c.定义.动作概念,c.节点);
        纳入(c.定义.唯一结果.结果特征类型,c.节点);
        for (const auto& r:c.定义.角色组) 纳入(r.范围概念,c.节点);
    }
    for (const auto& [c,owner]:角色) {
        if (stop.stop_requested()) return;
        const auto n=域.服务.名称.查询概念名称(c);
        if (n.状态==概念名称关系查询状态::未找到) {
            ++未命名;
            (void)记录运行日志(L"自主巡查",L"角色未取得名称依据",
                L"owner="+std::to_wstring(owner.值)+L" C="+std::to_wstring(c.值));
        } else if (n.状态!=概念名称关系查询状态::已找到) ++未定;
    }
    std::wostringstream s;
    s<<L"methods="<<方法数<<L" noPair="<<无配对<<L" rules="<<规则数<<L" noOccurrence="<<无发生
        <<L" concepts="<<角色.size()<<L" unnamed="<<未命名<<L" unresolved="<<未定;
    (void)记录运行日志(L"自主巡查",L"方法因果角色核读",s.str());
}

// 正式模式中的词形只给出学习线索。词头查验只保留记录键和词性，不读用释义作答案。
enum class 巡查进展 { 跳过, 重读, 已交接 };
}
class 自主巡查交接 final {
public:
static 巡查进展 核知识词条(新学习交接上下文& 域,新_语言类& 语言,稳定编码 lang,
    const std::shared_ptr<const 离线词典数据源>& 包,const 自主巡查项& a,std::stop_token stop,int& 读点) {
    using R=巡查进展;
    const auto 重读=[&](int line) { 读点=line;return R::重读; };
    using N=概念名称关系查询状态;
    const auto& svc=域.服务;
    const auto w=svc.词.读取词条保护(a.词条);
    if (!w.信息) return 重读(__LINE__);
    const auto& text=w.信息->规范化词面;
    if (w.信息->语言节点!=lang || w.信息->规范化合同节点!=严格UTF8字节精确规范化合同节点
        || !包->是规范化词头(text) || 包->繁简规范化(text)!=text) return R::跳过;
    const auto name=svc.名称.读取词条名称候选保护(a.词条);
    if (name.状态==N::已找到) return R::跳过;
    if (name.状态!=N::未找到 || !name.候选组.empty()) return 重读(__LINE__);
    const auto ft=域.目标.目标特征类型概念节点;
    const auto f=svc.词.按类型读取词条特征(a.词条,ft);
    if (!f.特征) return f.状态==新词条查询状态::未找到 ? R::跳过 : 重读(__LINE__);
    const auto F=f.特征->特征节点;
    const auto info=svc.特征.读取特征完整保护(F);
    if (!info.信息) return 重读(__LINE__);
    const auto& v=info.信息->特征;
    if (info.信息->特征类型根!=ft || v.当前值 || !v.历史不同值.empty() || !v.历史值命中信息.empty()) return R::跳过;
    const auto batch=包->读取可信批次标识();
    if (!batch) return R::跳过;
    const auto head=词典查询服务{包}.查询词义({"zh",text});
    if (head.状态==词典操作状态::未命中) return R::跳过;
    if (head.状态!=词典操作状态::已完成 || head.义项组.empty()) return 重读(__LINE__);
    新可信词头来源定义 def{lang,w.信息->规范化合同节点,*batch,head.包标识,"zh",text,{}};
    for (const auto& i:head.义项组) {
        if (i.词头语种!="zh" || i.词面!=text || i.记录键.empty()) throw std::logic_error("invalid knowledge headword");
        const auto pos=包->读取记录词性(i.记录键);
        if (!pos || 读取词性用途(*pos)!=词典语义用途::存在类别) return R::跳过;
        def.记录键组.push_back(i.记录键);
    }
    const auto m=语言.获取表达模式(a.模式,svc.词);
    const auto c=语言.获取结构概念(a.概念);
    if (!m.信息 || !c.信息) return 重读(__LINE__);
    if (m.信息->结构概念节点!=c.信息->节点 || m.信息->语言节点!=lang
        || std::ranges::find(m.信息->固定词条节点组,a.词条)==m.信息->固定词条节点组.end()
        || !std::ranges::any_of(m.信息->定义.组成项组,[&](const auto& i){
            return i.种类==新语言表达组成种类::固定词面 && i.词面==text;})) return R::跳过;
    if (stop.stop_requested()) return 重读(__LINE__);
    const auto h=语言.建立或取得可信词头来源(def);
    if (h.状态==新语言分界工程状态::输入拒绝) return R::跳过;
    if (!h.信息) return 重读(__LINE__);
    const auto check=语言.读取可信词头来源(h.信息->节点);
    // 所有者按词典记录归一，同一记录的多个义项保留在词典中。
    if (!check.信息 || check.信息->节点!=h.信息->节点 || check.信息->定义!=h.信息->定义) return 重读(__LINE__);
    std::vector<基础联合节点快照> proof;
    std::map<稳定编码,std::size_t> ids;
    for (const auto* list:{&m.完整保护,&c.完整保护,&w.完整保护,&name.完整保护,&info.信息->完整保护组}) {
        for (const auto& x:*list) {
            const auto [it,first]=ids.emplace(x.结构.节点.编码,proof.size());
            if (first) proof.push_back(x);
            else {
                const auto& y=proof[it->second];
                if (x.结构.节点!=y.结构.节点 || x.结构.字段组!=y.结构.字段组 || x.入向字段组!=y.入向字段组
                    || x.出向外部关系组!=y.出向外部关系组 || x.入向外部关系组!=y.入向外部关系组) return 重读(__LINE__);
            }
        }
    }
    if (stop.stop_requested()) return 重读(__LINE__);
    const auto& q=域.队列;
    新学习来源 src{a.概念,{},{},{},{},a.模式,0,0,{lang,a.词条,F,h.信息->节点}};
    const auto res=域.学习.提交并提醒({q.自我,q.队列,{新学习缺口::首次名称,a.词条,ft,lang},src,{},true,q.实例号},nullptr,&proof);
    using S=新学习治理状态;
    if (res.状态==S::前提已变化 || res.状态==S::资源失败 || res.状态==S::已停止) return 重读(__LINE__);
    if (res.状态!=S::已建立 && res.状态!=S::已补充 && res.状态!=S::已复用)
        throw std::logic_error("knowledge source rejected");
    std::wostringstream s;
    s<<L"SC="<<a.概念.值<<L" form="<<a.模式.值<<L" W="<<a.词条.值<<L" F="<<F.值
        <<L" head="<<h.信息->节点.值<<L" senses="<<head.义项组.size()<<L" keys="<<check.信息->定义.记录键组.size()<<L" record="<<res.记录.号<<L" status="<<static_cast<int>(res.状态);
    (void)记录运行日志(L"自主巡查",L"首次名称空据交接",s.str());
    return R::已交接;
}
};

自主知识巡查口 装配自主知识巡查(新_语言类& 语言,const 新_因果类& 因果,稳定编码 lang,
    std::vector<稳定编码> 范围,std::shared_ptr<const 离线词典数据源> 包,const std::atomic<std::uint64_t>& 方法变化) {
    return [&语言,&因果,lang,范围=std::move(范围),包=std::move(包),&方法变化,已查方法=std::optional<std::uint64_t>{},
        已查模式=std::optional<std::uint64_t>{},见=std::set<稳定编码>{},
        项=std::vector<自主巡查项>{},序=std::size_t{},延后=std::size_t{}](新学习交接上下文& 域,std::stop_token stop) mutable {
        if (stop.stop_requested()) return;
        const auto 当前方法=方法变化.load(std::memory_order_relaxed);
        if (域.服务.方法 && 已查方法!=当前方法) {
            try {
                巡查方法因果(域,因果,范围,stop);
            } catch (const 新关系先天概念读据变化&) {
                // 角色组尚未交付，不推进代次。下一巡查时点仍先让来话和在途工作。
                (void)记录运行日志(L"自主巡查",L"先天概念整批重读",L"方法代次="+std::to_wstring(当前方法));
                return;
            }
            已查方法=当前方法;
            return;
        }
        if (!包 || !包->释义辅助表就绪()) return;
        const auto 当前模式=语言.表达模式新增代次();
        if (序==项.size() && 已查模式!=当前模式) {
            const auto 表=语言.枚举全部表达模式(lang,域.服务.词,true);
            if (表.状态!=新语言知识状态::已完成) {
                (void)记录运行日志(L"自主巡查",L"知识范围未读完",std::to_wstring(static_cast<int>(表.状态)));
                return;
            }
            项.clear(); 序=0;
            for (const auto& m:表.信息组) {
                std::size_t index{};
                for (const auto& i:m.定义.组成项组) {
                    if (i.种类==新语言表达组成种类::模式槽位) continue;
                    const auto w=m.固定词条节点组.at(index++);
                    if (i.种类==新语言表达组成种类::固定词面 && 见.insert(w).second)
                        项.push_back({m.结构概念节点,m.节点,w});
                }
            }
            已查模式=当前模式;
            (void)记录运行日志(L"自主巡查",L"结构概念词条范围",std::to_wstring(项.size()));
            return;
        }
        for (int i=0;i<8 && 序<项.size() && !stop.stop_requested();++i) {
            int 读点=0;
            const auto result=自主巡查交接::核知识词条(域,语言,lang,包,项[序],stop,读点);
            if (result==巡查进展::重读) {
                if (++延后<3) return;
                (void)记录运行日志(L"自主巡查",L"未取得完整读据",L"W="+std::to_wstring(项[序].词条.值)+L" line="+std::to_wstring(读点));
            }
            延后=0;
            if (++序==项.size()) (void)记录运行日志(L"自主巡查",L"本轮已遍历",std::to_wstring(序));
            if (result==巡查进展::已交接) return;
        }
    };
}
namespace {
using 阶段 = 新学习取材阶段;
using 状态 = 新学习治理状态;
using 进度 = 新学习进度;
using 处理 = 新自我消息处理状态;
using 操作 = 新学习操作;
using 接收 = 新任务承接接收状态;
using 任务态 = 新任务操作状态;

const 新需求目标定义* 直属目标(const 新学习交接上下文& 域, 新学习缺口 种类) {
    if (种类 == 新学习缺口::方法 && 域.方法目标) return &*域.方法目标;
    if (种类 == 新学习缺口::本次词义 && 域.词义目标) return &*域.词义目标;
    if (种类 == 新学习缺口::句式 && 域.句式目标) return &*域.句式目标;
    if (种类 == 新学习缺口::首次名称) return &域.目标;
    if (种类 == 新学习缺口::名称方向 && 域.方向目标) return &*域.方向目标;
    return nullptr;
}

bool 核正式(const 新学习取材结果& 读) {
    const auto& r = 读.原请求;
    const auto& d = 读.正式.信息;
    const auto& 记 = *读.原记录.记录;
    const auto* 目标 = 直属目标(*r.上下文, 记.所求.种类);
    const auto& 定位 = 记.来源组[r.来源序号 - 1].来源.方向;
    if (读.正式.状态 != 状态::已读取 || !d || 读.正式.保护.empty() || d->子项
        || d->自我 != r.上下文->队列.自我 || d->记录 != r.记录 || d->方向 != 定位
        || d->目标信息() != (定位 ? 定位->词条 : 记.所求.对象)
        || !有效(d->需求) || (有效(r.D) && d->需求 != r.D)) return false;
    if (目标) return d->目标 == *目标;
    // 复合关系只沿原组的正式成果核收，不进入普通缺口的认领、出生或方法查找。
    return r.阶段 == 阶段::来源 && 记.所求.种类 == 新学习缺口::复合关系
        && d->结构概念 == 记.所求.对象 && d->目标.目标特征类型概念节点 == 记.所求.特征类型
        && 有效(读取全组已解决关系(记, d->需求, 记.来源组.front().任务));
}

bool 核原回执(const 新任务承接处理结果& 回, 新学习取材请求& r) {
    const auto& a = 回.承接;
    if (回.状态 != 新任务承接处理状态::已承接 || !a || a->需求节点 != r.D
        || a->状态 != 新任务治理承接状态::已读回 || !a->建立结果 || !a->任务 || !a->虚拟存在)
        return false;
    const auto& 建 = *a->建立结果;
    const auto& t = *a->任务;
    const auto& v = *a->虚拟存在;
    if ((建.状态 != 任务态::已建立 && 建.状态 != 任务态::已复用)
        || !有效(t.节点) || !有效(v.节点) || 建.任务节点 != t.节点
        || 建.任务虚拟存在节点 != v.节点 || t.需求节点 != r.D || t.表达需求节点
        || (有效(r.T) && r.T != t.节点) || (有效(r.Vt) && r.Vt != v.节点)
        || t.任务虚拟存在节点 != v.节点 || v.任务节点 != t.节点 || t.当前状态 != v.当前状态)
        return false;
    r.T = t.节点;
    r.Vt = v.节点;
    return true;
}
}

// 只取材料。任何一次读取失败均保留其原状态，不据失败推断没有 D 或 T。
std::shared_ptr<const 新学习取材结果> 读取独立学习交接(const 新学习取材请求& r) try {
    auto p = std::make_shared<新学习取材结果>();
    auto& 读 = *p;
    读.原请求 = r;
    const auto& 域 = *r.上下文;
    const auto& 服务 = 域.服务;
    const auto Q = 域.学习.读取自我学习队列(服务.存在, 域.队列.自我);
    读.状态 = Q.状态;
    if (Q.状态 != 状态::已读取) return p;
    if (!Q.实例号 || Q.实例号 != 域.队列.实例号 || Q.队列 != r.记录.队列
        || Q.队列 != 域.队列.队列 || !r.来源序号) {
        读.状态 = 状态::输入不合法;
        return p;
    }
    读.原记录 = 域.学习.读取(r.记录);
    读.状态 = 读.原记录.状态;
    if (!读.原记录.记录) return p;
    const auto& 记 = *读.原记录.记录;
    const auto* 目标 = 直属目标(域, 记.所求.种类);
    const bool 成果核收 = r.阶段 == 阶段::来源 && !记.来源组.empty()
        && 有效(读取全组已解决关系(记, 记.来源组.front().需求, 记.来源组.front().任务));
    if ((!目标 && !成果核收) || 记.标识 != r.记录
        || (目标 && 记.所求.特征类型 != 目标->目标特征类型概念节点)
        || !有效(记.所求.对象) || !有效(记.所求.适用范围) || r.来源序号 > 记.来源组.size()) {
        读.状态 = 状态::输入不合法;
        return p;
    }
    const auto& 项 = 记.来源组[r.来源序号 - 1];
    if (项.来源.方向 && (r.阶段 == 阶段::核材料任务 || r.阶段 == 阶段::准备材料子项
        || r.阶段 == 阶段::核材料子项 || r.阶段 == 阶段::核查找缺口)) {
        读.状态 = 状态::输入不合法;
        return p;
    }
    if (r.阶段==阶段::核材料任务) {
        读取材料任务关联(读);
        return p;
    }
    if (r.阶段==阶段::准备材料子项 || r.阶段==阶段::核材料子项) {
        读取材料子项(读);
        return p;
    }
    if (r.阶段==阶段::核查找缺口) {
        if (!r.查找 || r.查找->用途!=新学习查找用途::等待复核
            || r.查找->来源!=新学习激活定位{Q.实例号,r.记录,r.修订,r.来源序号,r.步骤,r.交接号,r.D,r.T,r.Vt}) {
            读.状态=状态::输入不合法;
            return p;
        }
        读.查找=域.任务.读取学习查找材料(r.工作编号,*r.查找,{});
        // 仅首次名称具备词条身份范围。缺失头等其他目标不能沿用这个作用范围。
        if (记.所求.种类==新学习缺口::首次名称 && 读.查找 && 读.查找->判断==新学习查找判断::仍等知识) {
            if (!域.存在概念) { 读.状态=状态::未就绪; return p; }
            读.词条范围=域.存在概念->读取词条身份范围概念保护();
        }
        return p;
    }
    if (r.阶段 == 阶段::来源 || r.阶段 == 阶段::核需求) 读.双根 = 域.读双根();
    if (r.阶段 == 阶段::出生) {
        新学习出生请求 出生{r.记录, r.来源序号, 记.修订, r.步骤, r.交接号, *目标, {}};
        读.正式 = 域.学习.准备正式学习需求(服务, 出生, 读.凭据);
        读.状态 = 读.正式.状态;
        // 出生未发表时，先区分原缺口尚在与已有名称。是否已建 D 仍须由来源阶段按原记录核实。
        if (读.状态==状态::前提已变化 && 项.进度==进度::已认领
            && 项.交接号==r.交接号 && 项.步骤==r.步骤 && !有效(项.需求) && !有效(项.任务)
            && 有效(项.来源.原消息)) {
            if (记.所求.种类==新学习缺口::本次词义) {
                读.需复查原认领=true;
            } else if (记.所求.种类==新学习缺口::首次名称) {
                const auto 名=服务.名称.读取词条名称候选保护(记.所求.对象);
                using N=概念名称关系查询状态;
                if (名.状态==N::资源失败 || 名.状态==N::工程未完成 || 名.状态==N::读取未完成)
                    读.状态=状态::资源失败;
                else if (名.状态==N::读取漂移 || 名.状态==N::依赖已变化
                    || (名.状态==N::未找到 && 名.候选组.empty())) 读.需复查原认领=true;
                else if (名.状态!=N::已找到 || 名.候选组.empty()) 读.状态=状态::结构不一致;
            }
        }
    } else if (r.阶段 == 阶段::核需求 || r.阶段 == 阶段::核关联 || r.阶段 == 阶段::核退还
        || (r.阶段 == 阶段::来源 && (项.进度 == 进度::已承接 || 项.进度 == 进度::已认领 || 成果核收))) {
        const auto D = r.阶段 == 阶段::来源 ? 项.需求 : r.D;
        读.正式 = 有效(D) ? 域.学习.读取正式学习需求(服务, D)
            : 域.学习.按记录读取直属学习需求(服务, r.记录);
        读.状态 = 读.正式.状态;
        if (核正式(读) && r.阶段 != 阶段::核需求) {
            读.关联 = 域.任务.读取学习任务(读.正式.信息->需求);
            if (读.关联.状态 == 任务态::已找到 && 读.关联.任务节点 && 读.关联.任务虚拟存在节点) {
                std::vector<基础联合节点快照> 保护;
                auto 属 = 域.任务.读取任务所属需求保护(*读.关联.任务节点, 保护);
                读.反查一致 = 属.状态 == 特征任务成员读取状态::已读取
                    && 属.需求节点 == 读.正式.信息->需求 && !保护.empty();
                if (成果核收 && 读.反查一致) {
                    const auto 准 = 域.任务.读取学习激活资格(项.需求, 项.任务, {});
                    using S = 新学习激活读取状态;
                    if (准.状态 == S::资源失败 || 准.状态 == S::需重读) {
                        读.状态 = 准.状态 == S::资源失败 ? 状态::资源失败 : 状态::前提已变化;
                        读.反查一致 = false;
                    } else {
                        读.反查一致 = 准.状态 == S::已读取 && 准.信息 && !准.信息->保护.empty()
                            && 准.信息->实例号 == Q.实例号 && 准.信息->记录修订 == 记.修订
                            && 准.信息->所求 == 记.所求 && 准.信息->已核关系定义 == 项.解决依据
                            && 准.信息->任务 == 项.任务 && 准.信息->虚拟存在 == 读.关联.任务虚拟存在节点;
                    }
                }
            }
        }
    }
    return p;
} catch (const std::bad_alloc&) { return {}; }

新独立学习交接::新独立学习交接(const 新学习交接上下文& ctx, 新学习记录标识 id)
    : 域(ctx), 标识(id), 来源(1) {
    来源.front().请求.上下文 = &域;
    来源.front().请求.记录 = id;
}

void 核收学习承接回执(新学习来源交接& 项) {
    if (!项.回执.valid() || 项.回执.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready)
        return;
    auto& r = 项.请求;
    try {
        const auto& 回 = 项.回执.get();
        if (回.原消息 == 项.管理请求) {
            项.管理成功 = 核原回执(回, r);
            项.明确未办 = (回.状态 == 新任务承接处理状态::停止取消
                || 回.状态 == 新任务承接处理状态::入口拒绝 || 回.状态 == 新任务承接处理状态::服务未就绪)
                && (!回.承接 || !回.承接->写入已尝试);
        }
    } catch (const std::future_error&) {
        // 承诺丢失也要查同一 D，不能重投或仅凭存在 T 入账。
        项.管理成功 = false;
    }
    r.阶段 = 项.明确未办 ? 阶段::核退还 : 阶段::核关联;
}

void 新独立学习交接::消费(新学习来源交接& 项, const 新学习取材结果& 读,
    新_任务管理线程类* 管理, bool 退出) {
    auto& r = 项.请求;
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
    const auto 记交接=[&](const wchar_t* 点,int 状态值) noexcept {
        try { (void)调试日志<调试切片::TASK_SCHEDULING>(L"学习",点,[&] {
            return L"id="+std::to_wstring(r.记录.号)+L" phase="+std::to_wstring(int(r.阶段))
                +L" D="+std::to_wstring(r.D.值)+L" T="+std::to_wstring(r.T.值)
                +L" status="+std::to_wstring(状态值);
        }); } catch (...) {}
    };
    记交接(L"交接取材",int(读.状态));
#endif
    const auto 待核 = [&] {
        if (!项.待核) try {
            (void)记录运行日志(L"独立学习",L"交接待核",L"record="+std::to_wstring(r.记录.号)
                +L" phase="+std::to_wstring(int(r.阶段))+L" D="+std::to_wstring(r.D.值)
                +L" T="+std::to_wstring(r.T.值)+L" read="+std::to_wstring(int(读.状态))
                +L" link="+std::to_wstring(int(读.关联.状态)));
        } catch (const std::bad_alloc&) { /* 原回执保留。 */ }
        项.待核 = true;
    };
    const auto 终结 = [&](处理 s) {
#ifdef HY_EGO_DEBUG_LOG_TASK_TIMELINE
        try { (void)调试日志<调试切片::TASK_TIMELINE>(L"独立学习",L"交接收束",[&] {
            return L"record="+std::to_wstring(r.记录.号)+L" phase="+std::to_wstring(int(r.阶段))
                +L" D="+std::to_wstring(r.D.值)+L" T="+std::to_wstring(r.T.值)
                +L" read="+std::to_wstring(int(读.状态))+L" conclusion="+std::to_wstring(int(s));
        }); } catch (...) {}
#endif
        r.阶段 = 阶段::已结束;
        if (s != 处理::已复核 && (结论 == 处理::已复核 || 结论 == 处理::任务已承接)) 结论 = s;
    };
    if (读.原请求 != r) return 待核();
    if (读.状态 == 状态::资源失败 || 读.状态 == 状态::已停止
        || (读.状态 == 状态::前提已变化 && !读.原记录.记录)) return;
    if (!读.原记录.记录 || r.来源序号 > 读.原记录.记录->来源组.size()
        || 读.状态 == 状态::输入不合法 || 读.状态 == 状态::结构不一致)
        return 待核();
    const auto& 记 = *读.原记录.记录;
    const auto& 位置 = 记.来源组[r.来源序号 - 1];
    const auto& 源 = 位置.来源;
    r.修订 = 记.修订;
    const auto 已承接 = [&](处理 s, 稳定编码 vt) {
        if (!退出 && 管理 && (记.所求.种类 == 新学习缺口::首次名称
            || 记.所求.种类 == 新学习缺口::本次词义 || 记.所求.种类 == 新学习缺口::句式
            || 记.所求.种类 == 新学习缺口::名称方向 || 记.所求.种类 == 新学习缺口::方法
            || (位置.进度 == 进度::已解决 && 记.所求.种类 == 新学习缺口::复合关系))) {
            项.待投 = 新学习激活定位{域.队列.实例号, 标识, 记.修订, r.来源序号,
                位置.步骤, 位置.交接号, 位置.需求, 位置.任务, vt};
            const auto 回 = 管理->提示学习已承接(*项.待投);
            if (回 == 新学习提示接收::身份冲突) return 待核();
            if (回 == 新学习提示接收::暂忙) return;
            项.待投.reset();
        }
        终结(s);
    };
    const auto 准入 = [&] {
        if (记.所求.种类 == 新学习缺口::方法 && !源.教学) {
            if (源.材料 != 记.所求.对象 || !有效(源.阶段) || 源.查验依据.size() != 3
                || 源.查验依据.back() != 源.阶段 || 有效(源.原消息)) return 处理::内部错误;
            return 域.准入(记.所求.对象, 记.所求.特征类型, 源.材料, 读.双根);
        }
        if (是知识巡查来源(源,记.所求))
            return 域.准入(记.所求.对象,记.所求.特征类型,源.材料,读.双根);
        if (!有效(源.材料) || !有效(源.原消息) || !有效(源.原窗) || !有效(源.说话者)
            || 源.受话者 != 域.队列.自我 || !有效(源.阶段) || 源.查验依据.empty()
            || 源.起始标量 >= 源.结束标量) return 处理::等待材料;
        return 域.准入(记.所求.对象, 记.所求.特征类型, 源.材料, 读.双根);
    };
    const auto 更新 = [&](操作 动作) {
        const auto 回 = 域.学习.核对并更新({标识, r.来源序号, r.修订, r.交接号,
            动作, r.步骤, r.D, r.T, {}});
        if (回.状态 == 状态::已更新 || 回.状态 == 状态::已复用) {
            r.修订 = 回.修订;
            return true;
        }
        if (回.状态 != 状态::前提已变化 && 回.状态 != 状态::资源失败 && 回.状态 != 状态::已停止)
            待核();
        return false;
    };
    if (r.阶段 == 阶段::来源) {
        if (退出) return;
        if (读.状态 == 状态::前提已变化 || 读.关联.状态 == 任务态::预期已变化
            || 读.关联.状态 == 任务态::资源失败) return;
        if (位置.进度 == 进度::已承接 || 位置.进度 == 进度::已解决) {
            if (!核正式(读) || 读.正式.信息->需求 != 位置.需求 || !读.反查一致
                || 读.关联.任务节点 != 位置.任务 || !读.关联.任务虚拟存在节点) return 待核();
            if (位置.进度 == 进度::已解决) {
                if (记.所求.种类 != 新学习缺口::复合关系 || !管理
                    || !有效(读取全组已解决关系(记, 位置.需求, 位置.任务))) return 待核();
                if (r.来源序号 != 1) return 终结(处理::已复核);
                // 提醒只交原D。是否满足由管理工作重新取当前全部读据决定。
                const auto 回 = 管理->提交需求就绪通知(位置.需求);
                if (回 == 新任务结果状态接收状态::资源失败) return;
                if (回 != 新任务结果状态接收状态::已接收待异步检测) return 待核();
            }
            return 已承接(处理::已复核, *读.关联.任务虚拟存在节点);
        }
        if (位置.进度 == 进度::已认领) {
            // 重开时原交接号仍属于该来源。先按原记录查重；即便已有T，也须由管理重新
            // 核收原D的承接回执并反查T/Vt后才入账，不能复造旧工作或执行请求。
            if (!位置.交接号 || !位置.步骤 || 位置.交接步骤 != 位置.步骤) return 待核();
            r.步骤 = 位置.步骤;
            r.交接号 = 位置.交接号;
            if (读.状态 == 状态::未找到 && !有效(位置.需求) && !有效(位置.任务)) {
                if (准入() != 处理::已复核) return 待核();
                r.阶段 = 阶段::出生;
                return;
            }
            if (!核正式(读) || !读.正式.信息->活动) return 待核();
            if (读.关联.状态 == 任务态::已找到) {
                if (!读.反查一致 || !读.关联.任务节点 || !读.关联.任务虚拟存在节点
                    || (有效(位置.任务) && 位置.任务 != *读.关联.任务节点)) return 待核();
                r.T = *读.关联.任务节点;
                r.Vt = *读.关联.任务虚拟存在节点;
            } else if (读.关联.状态 != 任务态::任务不存在 || 有效(位置.任务)) return 待核();
            r.D = 读.正式.信息->需求;
            r.阶段 = 阶段::核需求;
            return;
        }
        if (位置.进度 != 进度::未决) return 终结(处理::已复核);
        const auto 决定 = 准入();
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
        记交接(L"首次准入",int(决定));
#endif
        if (决定 == 处理::内部错误) return 待核();
        if (决定 != 处理::已复核) {
            if (记.所求.种类 == 新学习缺口::方法 && !源.教学 && 域.交还来源) 域.交还来源(标识, 决定);
            return 终结(决定);
        }
        if (位置.交接号 == (std::numeric_limits<std::uint64_t>::max)()) return 待核();
        r.步骤 = 位置.步骤;
        r.交接号 = 位置.交接号 + 1;
        if (更新(操作::认领)) r.阶段 = 阶段::出生;
        return;
    }
    if (位置.步骤 != r.步骤 || 位置.交接步骤 != r.步骤 || 位置.交接号 != r.交接号)
        return 待核();
    if (位置.进度 == 进度::已承接) {
        if (!项.管理成功 || 位置.需求 != r.D || 位置.任务 != r.T) return 待核();
        return 已承接(处理::任务已承接, r.Vt);
    }
    if (位置.进度 != 进度::已认领) return 待核();
    if (r.阶段 == 阶段::出生) {
        if (退出) {
            if (更新(操作::明确拒收)) 终结(处理::停止取消);
            return;
        }
        if (读.凭据 && 读.状态 == 状态::已读取) {
            const auto 建 = 域.学习.提交正式学习需求(读.凭据, r.D);
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
        记交接(L"学习需求提交",int(建));
#endif
            if (建 == 状态::资源失败 || 建 == 状态::前提已变化 || 建 == 状态::已停止) return;
            if (建 != 状态::已建立 && 建 != 状态::结果待核) return 待核();
        } else if (读.状态 == 状态::已复用 && 读.正式.信息) {
            r.D = 读.正式.信息->需求;
        } else if (读.状态==状态::前提已变化 && 读.需复查原认领) {
            // 原认领不退还，不在此重发。下轮重新核双根、原 D 和任务归属。
            r.阶段=阶段::来源;
            return;
        } else if (读.状态 == 状态::前提已变化 || 读.状态 == 状态::未就绪) {
            // 先按记录复查，不能把“已具名称”等业务前提变化变成循环写入。
            r.阶段 = 阶段::核退还;
            return;
        } else return 待核();
        r.阶段 = 阶段::核需求;
        return;
    }
    if (读.状态 == 状态::前提已变化) return;
    if (r.阶段 == 阶段::核退还 && !有效(r.D) && 读.状态 == 状态::未找到) {
        if (更新(操作::明确拒收)) 终结(处理::等待材料);
        return;
    }
    if (!核正式(读)) return 待核();
    const bool 同记录已由其他来源建立 = r.阶段 == 阶段::核退还 && !有效(r.D);
    r.D = 读.正式.信息->需求;
    if (同记录已由其他来源建立 && !退出) {
        r.阶段 = 阶段::核需求; // 以原记录唯一 D 重新准入，不退回或重建。
        return;
    }
    if (r.阶段 == 阶段::核需求) {
        if (退出) { r.阶段 = 阶段::核退还; return; }
        const auto 决定 = 准入();
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
        记交接(L"核需求准入",int(决定));
#endif
        // 在学习任务受理之前释放原筹办反馈，不绑定 TL 的任何回执。
        if (记.所求.种类 == 新学习缺口::方法 && !源.教学 && 域.交还来源)
            域.交还来源(标识, 读.正式.信息->活动 ? 决定 : 处理::等待材料);
        if (!读.正式.信息->活动 || 决定 != 处理::已复核) {
            if (决定 == 处理::内部错误) return 待核();
            r.阶段 = 阶段::核退还;
            return;
        }
        if (!项.管理请求.消息编号) {
            const auto 号 = 域.取号();
            if (!号) return 待核();
            项.管理请求 = {号, r.D, 新任务承接依据::自我独立学习需求};
        }
        if (!管理 || 项.管理请求.需求节点 != r.D || 项.回执.valid()) return 待核();
        auto 许可 = 域.学习.取得交接许可(域.队列.实例号);
        if (!许可.owns_lock()) return;
        auto 受理 = 管理->提交独立学习需求(项.管理请求);
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
        记交接(L"管理受理",int(受理.状态));
#endif
        许可.unlock();
        switch (受理.状态) {
        case 接收::邮箱已满: case 接收::尚未启动: case 接收::资源失败: return;
        case 接收::入口拒绝: case 接收::已停止接收:
            r.阶段 = 阶段::核退还;
            return;
        case 接收::已接收: case 接收::精确重复:
            if (受理.处理结果.valid()) {
                项.回执 = std::move(受理.处理结果);
                r.阶段 = 阶段::等管理;
                return;
            }
            break;
        default: break;
        }
        r.阶段 = 阶段::核关联;
        return;
    }
    if (读.关联.状态 == 任务态::预期已变化 || 读.关联.状态 == 任务态::资源失败) return;
    if (r.阶段 == 阶段::核退还) {
        if (读.关联.状态 != 任务态::任务不存在) return 待核();
        if (更新(操作::明确拒收)) 终结(退出 ? 处理::停止取消 : 处理::任务管理未就绪);
        return;
    }
    if (r.阶段 != 阶段::核关联 || !项.管理成功 || !读.反查一致
        || 读.关联.任务节点 != r.T || 读.关联.任务虚拟存在节点 != r.Vt) return 待核();
    if (更新(操作::承接)) {
        r.阶段 = 阶段::核入账;
        if (记.所求.种类==新学习缺口::本次词义) try {
            (void)记录运行日志(L"独立学习",L"本次词义任务归属双向核对",
                L"M="+std::to_wstring(源.原消息.值)+L" W="+std::to_wstring(记.所求.适用范围.值)
                +L" occurrence="+std::to_wstring(源.阶段.值)+L" D="+std::to_wstring(r.D.值)
                +L" T="+std::to_wstring(r.T.值)+L" Vt="+std::to_wstring(r.Vt.值));
        } catch (const std::bad_alloc&) { /* 不影响已完成的入账。 */ }
        if (记.所求.种类==新学习缺口::首次名称) {
            (void)记录运行日志(L"独立学习",L"首次名称任务归属双向核对",
                L"M="+std::to_wstring(源.原消息.值)+L" W="+std::to_wstring(记.所求.对象.值)
                +L" occurrence="+std::to_wstring(源.阶段.值)+L" D="+std::to_wstring(r.D.值)
                +L" T="+std::to_wstring(r.T.值)+L" Vt="+std::to_wstring(r.Vt.值));
        }
    }
}

std::optional<新自我消息处理状态> 新独立学习交接::推进(
    新_自我工作线程类& 工位, 新_任务管理线程类& 管理, std::stop_token 停止) {
    using namespace std::chrono;
    if (停止.stop_requested()) return {};
    if (取材.valid()) {
        if (取材.wait_for(milliseconds(0)) != std::future_status::ready) return {};
        auto 读 = 取材.get();
        const auto 原 = 来源[当前].请求;
        if (工位.确认学习取材(原) != 新自我工作操作状态::已完成) {
            return 处理::工程停止;
        }
        取材 = {};
        if (!读 || 停止.stop_requested()) return {};
        if (读->原请求 != 原) return 处理::工程停止;
        if (读->原记录.记录 && 来源.size() < 读->原记录.记录->来源组.size()) {
            const auto 旧 = 来源.size();
            来源.resize(读->原记录.记录->来源组.size());
            for (auto i = 旧; i < 来源.size(); ++i) {
                auto& 新 = 来源[i].请求;
                新.记录 = 标识;
                新.来源序号 = i + 1;
                新.上下文 = &域;
            }
        }
        消费(来源[当前], *读, &管理, false);
        当前 = (当前 + 1) % 来源.size();
        return {};
    }
    if (再提醒.exchange(false)) {
        for (auto& 项 : 来源) {
            项.待核 = false;
            if (项.待投) { 项.待投时收到提醒 = true; continue; }
            if (项.请求.阶段 != 阶段::已结束) continue;
            const auto 序 = 项.请求.来源序号;
            项 = {};
            项.请求 = {0, &域, 标识, 序};
        }
    }
    bool 全部结束 = true;
    等新依据 = true;
    for (std::size_t n = 0; n < 来源.size(); ++n, 当前 = (当前 + 1) % 来源.size()) {
        auto& 项 = 来源[当前];
        auto& r = 项.请求;
        if (项.待投) {
            全部结束 = false;
            if (项.待核) continue;
            const auto 回 = 管理.提示学习已承接(*项.待投);
            if (回 == 新学习提示接收::身份冲突) { 项.待核 = true; continue; }
            等新依据 = false;
            if (回 != 新学习提示接收::暂忙) {
                项.待投.reset();
                if (r.阶段 == 阶段::核入账 && 结论 == 处理::已复核) 结论 = 处理::任务已承接;
                if (项.待投时收到提醒) {
                    const auto 序 = r.来源序号;
                    项 = {};
                    项.请求 = {0, &域, 标识, 序};
                } else r.阶段 = 阶段::已结束;
            }
            continue;
        }
        if (r.阶段 == 阶段::已结束) continue;
        全部结束 = false;
        if (项.待核) continue;
        等新依据 = false;
        if (r.阶段 == 阶段::等管理) {
            核收学习承接回执(项);
            if (r.阶段 == 阶段::等管理) continue;
            return {};
        }
        if (!域.学习.允许交接(域.队列.实例号)
            && (r.阶段 == 阶段::来源 || r.阶段 == 阶段::出生 || r.阶段 == 阶段::核需求)) continue;
        r.工作编号 = 域.取号();
        if (!r.工作编号) return 处理::工程停止;
        auto 交 = 工位.提交学习取材(std::make_shared<const 新学习取材请求>(r));
        if (交.状态 == 新自我工作接收状态::已接收 || 交.状态 == 新自我工作接收状态::精确重复)
            取材 = std::move(交.处理结果);
        else if (交.状态 != 新自我工作接收状态::已有扫描 && 交.状态 != 新自我工作接收状态::资源失败
            && !停止.stop_requested()) return 处理::工程停止;
        return {};
    }
    if (全部结束) { 等新依据 = false; return 结论; }
    return {};
}

// 只在双方均已加入后调用。无新业务提交，只核旧回执、原关联和最终记账。
bool 新独立学习交接::退出核收(新_自我工作线程类& 工位) {
    bool 收齐 = true;
    if (取材.valid()) {
        const auto& 原 = 来源[当前].请求;
        if (取材.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready) 收齐 = false;
        else {
            const auto& 读 = 取材.get();
            // 取消交空结果也须以完整原请求释放，禁止使用只读结果再提交新工作。
            if ((读 && 读->原请求 != 原)
                || 工位.确认学习取材(原) != 新自我工作操作状态::已完成) 收齐 = false;
            else 取材 = {};
        }
    }
    for (auto& 项 : 来源) {
        auto& r = 项.请求;
        if (项.待投) { // 已正式入账，退出只撤未投提示。
            if (项.待核) { 收齐 = false; continue; }
            项.待投.reset();
            r.阶段 = 阶段::已结束;
        }
        if (r.阶段 == 阶段::来源 || r.阶段 == 阶段::已结束) continue;
        if (r.阶段 == 阶段::等管理) 核收学习承接回执(项);
        if (r.阶段 == 阶段::等管理) { 收齐 = false; continue; }
        if (r.阶段 == 阶段::出生) r.阶段 = 阶段::核退还;
        // 核需求 → 核退还，或核关联 → 核入账。没有真实阶段进展即止。
        for (int 步 = 0; 步 < 2 && r.阶段 != 阶段::已结束; ++步) {
            auto 读 = 读取独立学习交接(r);
            if (!读) break;
            const auto 前 = r.阶段;
            消费(项, *读, nullptr, true);
            if (前 == r.阶段) break;
        }
        if (r.阶段 != 阶段::已结束) 收齐 = false;
    }
    return 收齐;
}
} // namespace 海中鱼巣
