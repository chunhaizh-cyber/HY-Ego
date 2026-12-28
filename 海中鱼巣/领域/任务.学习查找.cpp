#include "../核心/治理分段计时.h"
#include "任务.学习查找.h"
#include "方法.必要条件投影.h"
#include "任务.方法选择.h"
#include "任务.学习词典.h"
#include "本能字段询问.运行接口.h"
#include "新_词类.h"
#include "语言.方向答语.h"
#include "概念_名称关系类.h"
#include "新_语言类.h"
#include "新_本能函数管理类.h"
#include <algorithm>
#include <map>
#include <ranges>
#include <type_traits>
#include <set>
#include "../核心/容错检查.h"
#include "../核心/日志系统.h"

namespace 海中鱼巣 {
namespace 学习读据内部 {
bool 特征结构类型(稳定编码) noexcept;
bool 词条类型登记(稳定编码, const 基础字段关系&) noexcept;
bool 名称登记类型(稳定编码) noexcept;
bool 名称登记边(const 基础外部关系&) noexcept;
bool 方法身份(const 基础节点结构&);
std::optional<std::int64_t> 引用计数(const 基础字段关系&);
std::int64_t 实例引用数(const 基础联合节点快照&);
bool 语言身份(const 基础节点结构&);
bool 特征概念定义(const 基础节点结构&);
bool 存在概念定义(const 基础节点结构&);
bool 基础类型定义(const 基础节点结构&);
bool 组外任务登记(const 基础字段关系&,const std::vector<稳定编码>&);
bool 存在概念登记边(const 基础外部关系&,bool) noexcept;
bool 待完善特征登记(const 基础字段关系&,const 基础外部关系&) noexcept;
}
const 新方法信息* 新学习查找回执::条件方法() const noexcept {
    if (!当前 || !条件 || !有效(条件->方法)
        || std::ranges::find(当前->候选方法节点组,条件->方法)==当前->候选方法节点组.end()) return nullptr;
    const auto i=std::ranges::find(闭包,条件->方法,&新方法信息::节点);
    return i!=闭包.end() && !i->来源方法节点 ? &*i : nullptr;
}

// 首次查找只确定候选。条件检查另取当次方法全貌，仅允许原方法原样保留、
// 命中统计非递减及本次条件方法追加配对。既不继承旧适用性，也不据此选择方法。
bool 新学习查找回执::核同子项查找定义(const 新学习查找回执& 前) const {
    if (!定位.来源.子项 || !定位.检查票 || 定位.检查票->工作号!=工作号
        || 定位.检查票->查找.get()!=&前 || 定位.原查找号!=前.工作号
        || 定位.来源!=前.定位.来源 || 前.判断!=新学习查找判断::已发表
        || !当前 || 当前!=前.当前 || 当前->节点!=定位.当前材料
        || 判断!=新学习查找判断::条件已核 || !条件方法() || !条件->查阅发现
        || 闭包.size()!=前.闭包.size()) return false;
    for (const auto& 原:前.闭包) {
        const auto i=std::ranges::find(闭包,原.节点,&新方法信息::节点);
        if (i==闭包.end()) return false;
        if (*i==原) continue;
        if (原.节点!=条件->方法 || 原.条件结果组.size()>i->条件结果组.size()) return false;
        auto 现=*i;
        现.条件结果组=原.条件结果组;
        if (现!=原) return false;
        for (const auto& 旧:原.条件结果组) {
            const auto 对=std::ranges::find(i->条件结果组,旧.配对节点,&新方法条件结果信息::配对节点);
            if (对==i->条件结果组.end() || 对->命中次数<旧.命中次数) return false;
            auto 核=*对;
            核.命中次数=旧.命中次数;
            if (核!=旧) return false;
        }
    }
    return true;
}

bool 新学习材料核收::可提议(const 新学习查找回执& r) noexcept {
    const auto& p=r.定位;
    if (p.用途!=新学习查找用途::检查条件 || !r.工作号 || !p.原查找号 || p.原查找号==r.工作号
        || r.状态!=新学习激活读取状态::已读取 || r.判断!=新学习查找判断::条件已核
        || !r.依据 || !r.依据->资格.信息 || !r.当前 || !r.条件 || !r.当前->查询完整
        || r.当前->节点!=p.当前材料 || r.当前->任务节点!=p.来源.T || r.当前->需求节点!=p.来源.D
        || !r.条件方法()) return false;
    const auto& c=*r.条件;
    // 诊断责任：向上送出。只接受本次工作独读的必要材料，查阅自身缺输出槽不构成新条件。
    const auto& x=*r.依据->资格.信息;
    if (r.依据->原定位!=p.来源 || x.需求.子项!=p.来源.子项 || x.需求.记录!=p.来源.记录
        || x.需求.需求!=p.来源.D || x.任务!=p.来源.T || x.虚拟存在!=p.来源.Vt
        || x.实例号!=p.来源.实例号 || x.记录修订!=p.来源.修订 || !x.需求.活动
        || x.所求.种类!=新学习缺口::首次名称 || x.所求.对象!=c.词条 || x.需求.词条!=c.词条
        || c.查阅发现 || x.需求.目标.目标特征类型概念节点==c.材料类型 || x.所求.特征类型==c.材料类型)
        return false;
    if (c.保护.empty() || c.当前引用 || !有效(c.材料类型) || !有效(c.分支)
        || c.配对判断==新学习配对判断::结果不合) return false;
    return c.材料特征 ? 有效(*c.材料特征) && c.判断==新学习条件判断::参数当前值未取得
                     : c.判断==新学习条件判断::参数特征未形成;
}

namespace {
using S=新学习激活读取状态;
using J=新学习查找判断;
using U=新学习查找用途;
using R=新任务操作状态;
using H=新任务治理方法召回状态;
using A=基础节点组追加状态;
S 核快照(const std::vector<基础联合节点快照>& 组) {
    const auto s=全局基础数据集.核验联合节点预期(组);
    if (s==A::已完成) return S::已读取;
    if (s==A::预期不符) return S::需重读;
    return s==A::资源失败 ? S::资源失败 : S::结构不一致;
}

S 核保护(const 新学习激活读据& x) { return 核快照(x.保护); }

using 条件态=新学习条件判断;
using 配对态=新学习配对判断;
using 快照=基础联合节点快照;
// 同一批读取内比较，避免失败后再次取材而把后续变化误作本次冲突。
void 记条件差异(const 新学习查找回执& r,const wchar_t* 位置,const 快照& a,const 快照* b) noexcept try {
    auto 文=L"T="+std::to_wstring(r.定位.来源.T.值)+L" W="+std::to_wstring(r.工作号)
        +L" 位置="+位置+L" 节点="+std::to_wstring(a.结构.节点.编码.值);
    const auto 差=[&](const wchar_t* 类,const auto& 前,const auto& 后) {
        if (前==后) return;
        文+=L" "+std::wstring(类)+std::to_wstring(前.size())+L"->"+std::to_wstring(后.size());
        const auto 记=[&](const auto& 甲,const auto& 乙,const wchar_t* 方向) {
            const auto it=std::mismatch(甲.begin(),甲.end(),乙.begin(),乙.end()).first;
            if (it!=甲.end() && std::ranges::find(乙,*it)==乙.end()) {
                const auto& f=*it;
                文+=方向+std::to_wstring(f.编码.值);
                if constexpr(requires{f.字段节点;}) 文+=L" 键="+std::to_wstring(f.字段节点.值)+L" 属="+std::to_wstring(f.所属节点.值);
                else 文+=L" 源="+std::to_wstring(f.源节点.值)+L" 端="+std::to_wstring(f.目标节点.值);
            }
        };
        记(前,后,L" 减=");记(后,前,L" 增=");
    };
    if (!b) 文+=L" 节点缺失";
    else {
        if (a.结构.节点!=b->结构.节点) 文+=L" 本体变化";
        差(L"字段",a.结构.字段组,b->结构.字段组);
        差(L"入引",a.入向字段组,b->入向字段组);
        差(L"入边",a.入向外部关系组,b->入向外部关系组);
        差(L"出边",a.出向外部关系组,b->出向外部关系组);
    }
    (void)记录运行日志(L"学习",L"条件读据差异",文);
} catch (...) {} // 诊断不改变重取决定。

// 本次查阅使用给定概念、类型及主体身份，不按反向使用者枚举候选。
// 保留组内引用及原关系。对根的追加只接受正式组织边与同一端点的登记。
bool 仅组外登记(const 快照& a,const 快照& b,const std::vector<稳定编码>& ids,稳定编码 主体) {
    using namespace 学习读据内部;
    const auto 保留=[](const auto& 原,const auto& 今){
        return 原.size()<=今.size() && std::equal(原.begin(),原.end(),今.begin());
    };
    if (a.结构.节点!=b.结构.节点 || a.入向外部关系组!=b.入向外部关系组
        || !保留(a.出向外部关系组,b.出向外部关系组)) return false;
    if (!保留(a.结构.字段组,b.结构.字段组)) {
        // 引用数仅随组外实例增减。定义、值域、计数字段身份及组内引用仍须相同。
        if (a.结构.字段组.size()!=b.结构.字段组.size() || !学习读据内部::特征概念定义(a.结构)) return false;
        bool 已核=false;
        for (size_t i=0;i<a.结构.字段组.size();++i) {
            const auto& x=a.结构.字段组[i];
            const auto& y=b.结构.字段组[i];
            if (x==y) continue;
            const auto 前=引用计数(x),后=引用计数(y);
            if (已核 || !前 || !后 || x.编码!=y.编码 || x.所属节点!=y.所属节点
                || *后-*前!=实例引用数(b)-实例引用数(a)) return false;
            已核=true;
        }
    }
    const auto id=a.结构.节点.编码;
    const bool 上位=存在概念定义(a.结构);
    if (a.入向字段组!=b.入向字段组) {
        const bool 定义=特征结构类型(id) || 名称登记类型(id) || 学习读据内部::特征概念定义(a.结构);
        if (!定义) {
            if (!保留(a.入向字段组,b.入向字段组)) return false;
            if (id!=主体 && id!=严格UTF8字节精确规范化合同节点 && !上位
                && !语言身份(a.结构) && !方法身份(a.结构) && !基础类型定义(a.结构)) {
                for (size_t i=a.入向字段组.size();i<b.入向字段组.size();++i)
                    if (!词条类型登记(id,b.入向字段组[i])) return false;
            }
        }
        const auto 组内=[&](const auto& f){return std::binary_search(ids.begin(),ids.end(),f.所属节点);};
        if (!std::ranges::equal(a.入向字段组 | std::views::filter(组内),
                                b.入向字段组 | std::views::filter(组内))) return false;
    }
    auto j=a.结构.字段组.size();
    for (auto i=a.出向外部关系组.size();i<b.出向外部关系组.size();++i) {
        const auto& e=b.出向外部关系组[i];
        if (!有效(e.目标节点) || std::binary_search(ids.begin(),ids.end(),e.目标节点)) return false;
        if (存在概念登记边(e,上位) || 名称登记边(e)) continue;
        if (j==b.结构.字段组.size() || !待完善特征登记(b.结构.字段组[j++],e)) return false;
    }
    // 本次 T、父 T 及受保护端点的登记不能增删或替换。
    for (;j<b.结构.字段组.size();++j)
        if (!组外任务登记(b.结构.字段组[j],ids)) return false;
    return true;
}

template<class 条件>
S 核条件读据(const 新学习查找回执& r,const wchar_t* 位置,条件& d) {
    const auto& 组=d.保护;
    // 空槽建立前仍严格核验，提交及执行沿用完整原始读据。
    if (!r.定位.来源.子项 || !d.材料特征) return 核快照(组);
    if (!r.依据 || !r.依据->资格.信息 || 组.empty()) return S::结构不一致;
    std::vector<稳定编码> ids;
    ids.reserve(组.size());
    for (const auto& a:组) ids.push_back(a.结构.节点.编码);
    auto 读=全局基础数据集.查询节点组完整结构(ids);
    if (读.状态==基础结构操作状态::资源失败) return S::资源失败;
    if (读.状态!=基础结构操作状态::已完成 || 读.节点组.size()!=组.size()) return S::结构不一致;
    for (size_t i=0;i<组.size();++i) {
        const auto& a=组[i];
        const auto& 取=读.节点组[i];
        if (取.查询节点!=ids[i]) return S::结构不一致;
        const auto* b=取.快照 ? &*取.快照 : nullptr;
        if (!b || a.结构.节点!=b->结构.节点 || a.结构.字段组!=b->结构.字段组
            || a.入向字段组!=b->入向字段组 || a.入向外部关系组!=b->入向外部关系组
            || a.出向外部关系组!=b->出向外部关系组) {
            const bool 无关=b && 仅组外登记(a,*b,ids,r.依据->资格.信息->需求.自我);
            记条件差异(r,无关 ? (r.条件 ? L"核收组外变化" : L"取材组外变化") : 位置,a,b);
            if (无关) continue;
            return S::需重读;
        }
    }
    // 仅取材时冻结本批已核同的完整前提供严格写入。核收只读，不刷新已发布回执。
    if constexpr (!std::is_const_v<条件>) {
        for (size_t i=0;i<组.size();++i) d.保护[i]=std::move(*读.节点组[i].快照);
    }
    return S::已读取;
}


// 保留首次读到的整份端点。等保护组确定再核对重合端点，不能拼接两个视图。
struct 条件现场 final {
    std::map<稳定编码,快照> 批;
    std::stop_token 停;
    const 新学习查找回执& 回执;
    std::vector<快照> 重合差异;
    void 核重合(const 新学习条件读据& d) const {
        if (重合差异.empty()) return;
        std::vector<稳定编码> ids;
        for (const auto& [id,_]:批) ids.push_back(id);
        for (const auto& n:重合差异) {
            const auto& a=批.at(n.结构.节点.编码);
            const bool 无关=d.材料特征 && 回执.依据 && 回执.依据->资格.信息
                && 仅组外登记(a,n,ids,回执.依据->资格.信息->需求.自我);
            记条件差异(回执,无关 ? L"合入组外变化" : L"合入",a,&n);
            if (!无关) throw S::需重读;
        }
    }
    void 合入(const std::vector<快照>& 组) {
        if (组.empty()) throw S::结构不一致;
        for (const auto& n:组) {
            if (停.stop_requested()) throw S::已停止;
            auto [i,新]=批.try_emplace(n.结构.节点.编码,n);
            const auto& a=i->second;
            if (!新 && (a.结构.节点!=n.结构.节点 || a.结构.字段组!=n.结构.字段组
                || a.入向字段组!=n.入向字段组 || a.入向外部关系组!=n.入向外部关系组
                || a.出向外部关系组!=n.出向外部关系组)) {
                if (回执.定位.来源.子项) 重合差异.push_back(n);
                else {
                    记条件差异(回执,L"合入",a,&n);
                    throw S::需重读;
                }
            }
        }
    }
};

// 按已承接的来源逐条回到语言场景。首次消息和后续补充可以分别给出例证、词义。
void 取同窗方向陈述(const 新学习激活读据& x,const 新学习来源& 源,
    const 新方向比较读回& 当前,const 新字段询问登记端口& 端口,条件现场& 场,新学习条件读据& d) {
    using G=新方向取材状态;
    const 新补问同窗副本读回* 基窗=当前.状态==G::已读取 ? &当前.同窗 : nullptr;
    bool 冲突=false;
    for (const auto& a:x.已承接来源) {
        if (场.停.stop_requested()) throw S::已停止;
        const auto& s=a.来源;
        if (s.原窗!=源.原窗 || s.说话者!=源.说话者 || s.受话者!=源.受话者) continue;
        if (s.方向!=x.需求.方向) throw S::关联不符;
        std::optional<新方向比较读回> 另读;
        if (&s!=&源) 另读=端口.读取方向比较(s);
        const auto& 读=另读 ? *另读 : 当前;
        switch (读.状态) {
        case G::已读取: case G::无例证: break;
        case G::待原窗: throw S::材料未齐;
        case G::需重读: throw S::需重读;
        case G::未装配: throw S::依赖未就绪;
        case G::资源失败: throw S::资源失败;
        case G::来源不符: throw S::关联不符;
        default: throw S::结构不一致;
        }
        if (!读.明示方向) continue;
        const auto& 窗=读.同窗;
        if (读.消息!=s.原消息 || 读.含义!=s.阶段 || !窗.关注版本
            || 窗.自我!=s.受话者 || 窗.本窗对端!=s.说话者 || 窗.外部窗口!=s.原窗
            || 读.明示方向->类型!=x.所求.特征类型) throw S::关联不符;
        if (基窗 && (基窗->外设场景!=窗.外设场景 || 基窗->临时场景!=窗.临时场景
            || 基窗->窗口副本!=窗.窗口副本 || 基窗->标识特征!=窗.标识特征
            || 基窗->关注版本!=窗.关注版本 || 基窗->读到版本!=窗.读到版本)) throw S::需重读;
        场.合入(读.含义保护);
        场.合入(窗.完整保护);
        if (!d.方向陈述.empty() && d.方向陈述.front()->明示方向!=读.明示方向) 冲突=true;
        d.方向陈述.push_back(另读 ? std::make_shared<const 新方向比较读回>(std::move(*另读))
            : std::make_shared<const 新方向比较读回>(当前));
        if (!基窗) 基窗=&d.方向陈述.back()->同窗;
    }
    if (!d.方向陈述.empty()) d.判断=冲突 ? 条件态::同窗方向陈述冲突 : 条件态::同窗已有方向陈述;
}

// 分支来源只说明这条知识从何处取得，不在这里选定配对或授权动作。
std::array<新方法有序参数引用,3> 方向参数引用(稳定编码 D,const 新补问同窗副本读回& w) {
    using P=新方法参数信息类型;
    return {{{1,P::存在,D},{2,P::存在,w.自我},{3,P::存在,w.本窗对端}}};
}

新方向询问准备 核方向询问准备(const 新方法信息& m,const 新学习激活读据& x,
    const 新方向比较读回& 例,const 新_方法类& 方法) {
    const auto& w=例.同窗;
    if (w.自我!=x.需求.自我 || !有效(w.本窗对端) || !有效(w.外设场景)
        || (x.需求.方向 ? !x.方向参数 || x.方向参数->信息节点!=x.需求.词条 : (!x.名称特征 && !x.有原文依据()))) throw S::关联不符;
    新方向询问准备 p{方向参数引用(x.需求.需求,w),m.执行分支组.front().节点};
    std::vector<新方法参数角色绑定> 组;
    组.reserve(p.参数.size());
    for (const auto& a:p.参数) 组.emplace_back().有序引用=a;
    const auto 读=方法.建立参数场景(m.节点,std::move(组),nullptr,nullptr,{},p.分支);
    using M=新方法操作状态;
    switch (读.状态) {
    case M::已建立: break;
    case M::定义前提已变化: case M::参数引用失效: case M::方法不存在: throw S::需重读;
    case M::参数材料未到: throw S::材料未齐;
    case M::参数概念不相容:
        (void)调试日志<调试切片::TASK_SCHEDULING>(L"学习",L"询问实参不相容",[&]{return L"D="+std::to_wstring(x.需求.需求.值);});
        throw S::关联不符;
    case M::尚未初始化: case M::能力未支持: throw S::依赖未就绪;
    case M::资源失败: throw S::资源失败;
    default: throw S::结构不一致;
    }
    if (!读.参数场景 || 读.参数场景->方法节点()!=m.节点 || 读.参数场景->执行分支节点()!=p.分支)
        throw S::结构不一致;
    const auto& 场=*读.参数场景;
    for (const auto& a:p.参数) {
        const auto* 实参=场.查询参数(a.序号);
        if (!实参 || *实参!=a) throw S::关联不符;
    }

    for (const auto& pair:m.条件结果组) {
        if (!有效(pair.配对节点) || pair.来源配对节点 || pair.来源执行分支节点组.empty())
            throw S::结构不一致;
        if (std::ranges::find(pair.来源执行分支节点组,p.分支)!=pair.来源执行分支节点组.end())
            p.来源配对.push_back(pair.配对节点);
    }
    // 只接本阶段确实形成的单分支模拟知识。不能仅因来源列表含分支就授权。
    if (p.来源配对.size()==1 && m.条件结果组.size()==1 && m.初始必要条件) {
        const auto& q=m.条件结果组.front();
        auto 预期=m.执行分支组.front().定义.必要条件;
        if (方法.合入未涵盖必要条件(*m.初始必要条件,m.参数规格组,预期)
            ==新_方法类::必要条件合入状态::前提已变化) throw S::需重读;
        新方法结果定义 空;
        空.关系规则=新方法项关系规则::全部成立;
        if (q.知识来源==新方法知识来源种类::模拟 && q.来源执行分支节点组.size()==1
            && q.条件==预期 && q.结果==空 && q.线性关系组.empty()
            && 有效(q.条件节点) && 有效(q.结果节点))
            p.组织来源=q.配对节点;
    }
    return p;
}

bool 核同方向准备(const 新学习查找回执& r,const std::optional<新学习方向定位>& n) {
    const auto& d=*r.条件;
    if (!d.询问准备 || !d.比较 || !r.条件方法()) return false;
    const auto& m=*r.条件方法();
    const auto& p=*d.询问准备;
    if (!r.依据 || !r.依据->资格.信息 || r.依据->资格.信息->需求.方向!=n || m.节点!=d.方法 || m.执行分支组.size()!=1 || m.执行分支组.front().定义.顺序!=0
        || p.分支!=m.执行分支组.front().节点 || p.参数!=方向参数引用(r.定位.来源.D,d.比较->同窗)
        || m.条件结果组.size()!=d.配对.size()) return false;
    std::size_t i=0,j=0;
    for (const auto& pair:m.条件结果组) {
        if (pair.配对节点!=d.配对[i++]) return false;
        if (std::ranges::find(pair.来源执行分支节点组,p.分支)==pair.来源执行分支节点组.end()) continue;
        if (j==p.来源配对.size() || p.来源配对[j++]!=pair.配对节点) return false;
    }
    return j==p.来源配对.size();
}

bool 核归类分支(新学习条件读据& d,const 新方法信息& m,const 新学习激活读据& x,
    const 新词典归类信息概念组& 类) {
    const auto 核=新_本能函数管理类::筹办声明(m).核归类参数;
    if (!核 || !核(m,x.所求.特征类型,类)) return false;
    const auto& b=m.执行分支组.front();
    auto n=投影执行分支必要条件(m,b.节点);
    if (n.状态!=新方法执行分支读取状态::已读取 || n.分支!=b) throw S::需重读;
    const auto& c=n.有效必要条件.条件;
    const 新方法参数关系 关系{新方法参数关系种类::内容引用参数,3,1,{类.目标词条FT}};
    const 新方法引用内容条件 内容{{},类.明确材料范围,新方法内容作用点::参数自身};
    if (c.关系规则!=新方法项关系规则::全部成立
        || std::ranges::find(c.参数关系组,关系)==c.参数关系组.end()
        || std::ranges::none_of(c.条件项组,[&](const auto& i){return i.参数序号==3 && i.引用内容条件==内容;}))
        return false;
    d.方法=m.节点;d.分支=b.节点;d.必要条件=std::move(n.有效必要条件);
    // 仅可排除结果位置明显不合者。空结果与可能覆盖者均待正式适用性核验。
    if (!m.条件结果组.empty()) d.配对判断=配对态::结果不合;
    for (const auto& pair:m.条件结果组) {
        if (!有效(pair.配对节点) || pair.来源配对节点) throw S::结构不一致;
        d.配对.push_back(pair.配对节点);
        if (pair.结果.结果项组.empty() || std::ranges::any_of(pair.结果.结果项组,[&](const auto& i){
            return i.参数序号==2 && i.取值位置==x.需求.目标.取值位置;
        })) d.配对判断=配对态::适用性待核;
    }
    return true;
}

条件态 观察归类行(新学习条件读据& d,const 新_词类& 词) {
    const auto 组=词.取得语言服务().读取词典语言材料组(*d.当前引用);
    if (!组) return 条件态::未见归类依据;
    if (组->材料Q!=d.当前引用) throw S::结构不一致;
    bool 错词=false,明确=false;
    for (const auto& 行:组->行组) {
        if (行.定义.材料Q!=组->材料Q || !有效(行.节点)) throw S::结构不一致;
        d.观察行.push_back(行.节点);
        错词|=行.定义.词条X!=d.词条;
        明确|=行.概念解读.状态==新词典归类概念状态::已明确;
    }
    if (错词) return 条件态::词条不符;
    if (d.观察行.empty()) return 条件态::未见归类依据;
    return 明确 ? 条件态::明确行待核 : 条件态::归类未明确;
}

条件态 核词典参数(条件现场& 场,新学习条件读据& d,const 新_词类& 词,
    const 概念_特征类& 类型,const 新_特征类& 特征,const 新学习词典依赖* dep,
    const 新本能词典任务参数工厂* 工厂) {
    auto p=读取学习词典参数(场.批,场.停,d.词条,词,类型,特征,dep,工厂);
    d.材料类型=p.材料类型;
    d.材料特征=p.材料特征;
    d.当前引用=p.当前引用;
    d.词典材料=std::move(p.词典材料);
    if (!d.材料特征) return 条件态::参数特征未形成;
    if (!d.当前引用) return 条件态::参数当前值未取得;
    if (!d.词典材料) throw S::依赖未就绪;
    return 观察归类行(d,词);
}

bool 核材料(const 新任务候选方法材料& c,const 新学习激活读据& x) {
    return x.当前材料==c.节点 && c.任务节点==x.任务 && c.需求节点==x.需求.需求
        && c.需求目标==x.需求.目标 && c.查询完整 && c.查询状态==新方法操作状态::已找到
        && !c.查询.作用域 && !c.查询.实现方式 && c.查询.作用存在概念组.empty()
        && c.查询.可能结果概念组.empty() && (!x.需求.子项 ? c.查询.涉及特征类型概念组.empty()
            : c.查询.涉及特征类型概念组.size()==1 && c.查询.涉及特征类型概念组.front()==x.需求.目标.目标特征类型概念节点);
}
}

std::shared_ptr<const 新学习激活读据> 新_任务类::读取子项执行现场(const 新任务信息& t, bool* 需重读,bool 方向预核) const {
    // 父项由待检查转为目标已满足会使联合快照失效。只对明确的读据漂移、
    // 仍在途且身份未变的同一次执行重新取一整份，不沿用旧快照或跳过任何检查。
    bool 已重取=false;
    for (;;) {
        if (需重读) *需重读=false;
        auto q=读取学习资格内部(t.需求节点,t.节点,{},nullptr,true,{},方向预核);
        auto 状态=q.状态;
        if (状态==S::已读取 && q.信息) {
            auto& x=*q.信息;
            if (!x.需求.子项 || !x.父需求 || !x.需求.活动 || !x.父需求->活动 || !x.材料特征
                || x.任务!=t.节点 || x.需求.需求!=t.需求节点 || x.虚拟存在!=t.任务虚拟存在节点
                || x.当前状态!=t.当前状态 || x.当前材料!=t.当前候选方法材料节点 || !x.当前材料
                || (x.判断!=新学习激活判断::首次目标未满足 && x.判断!=新学习激活判断::目标已满足)) return {};
            const auto c=获取当前候选方法材料(t.节点);
            if (!c || !核材料(*c,x) || c->候选方法节点组.empty()) return {};
            // 资格已核完整快照（含候选材料），方向预核随后在场景批末尾再次核同。
            if (!方向预核) 状态=核保护(x);
            if (状态==S::已读取) return std::make_shared<const 新学习激活读据>(std::move(x));
        }
        if (状态==S::资源失败) throw std::bad_alloc{};
        if (状态==S::结构不一致) throw std::logic_error("inconsistent learning execution evidence");
        if (需重读 && 状态==S::需重读) *需重读=true;
        const bool 重取=状态==S::需重读 && !已重取 && t.当前状态==新任务状态::执行中
            && t.最近执行实例节点 && 获取任务(t.节点)==t;
        try {
            (void)记录运行日志(L"任务",重取 ? L"学习在途重取" : L"学习现场未取得",
                L"T="+std::to_wstring(t.节点.值)+L" 状态="+std::to_wstring(unsigned(状态)));
        } catch (...) {} // 诊断不改变取证结果。
        if (!重取) return {};
        已重取=true;
    }
}

bool 新学习查找回执::可学方向询问() const noexcept {
    return 核同方向取材() && 条件->询问准备->来源配对.empty();
}

bool 新学习查找回执::核同方向取材() const noexcept {
    if (状态!=S::已读取 || 判断!=J::条件已核 || 定位.用途!=U::检查条件
        || !工作号 || !定位.原查找号 || 工作号==定位.原查找号 || 定位.检查票
        || 定位.来源.子项 || 定位.等待依据 || !依据 || !依据->资格.信息
        || !当前 || 当前->节点!=定位.当前材料 || 当前->候选方法节点组.empty()
        || !条件 || 条件->判断!=新学习条件判断::方向比较已核 || !条件->询问准备
        || !条件->比较 || 条件->保护.empty() || !当前->查询完整
        || !条件方法()) return false;
    const auto& k=定位.本次来源();
    const auto& x=*依据->资格.信息;
    return x.任务==k.T && x.需求.需求==k.D && x.虚拟存在==k.Vt && x.需求.活动
        && x.当前状态==新任务状态::待检查条件 && x.判断==新学习激活判断::首次目标未满足
        && !x.需求.子项 && 核同方向准备(*this,x.需求.方向);
}

新方向比较读回 新学习查找回执::复查方向比较() const {
    if (!可学方向询问() && !可建方向询问组织()) return {新方向取材状态::来源不符};
    const auto& x=*依据->资格.信息;
    const auto& k=定位.本次来源();
    const auto it=std::ranges::find(x.已承接来源,k.来源序号,&新学习承接定位::来源序号);
    if (it==x.已承接来源.end() || it->交接号!=k.交接号 || it->步骤!=k.步骤
        || it->来源.方向!=x.需求.方向) return {新方向取材状态::来源不符};
    const auto 端口=方向读取_.lock();
    return 端口 ? 端口->读取方向比较(it->来源) : 新方向比较读回{};
}

bool 新学习查找回执::核同方向等待(const 新学习查找定位& p) const noexcept {
    if (p.等待依据.get()!=this || p.用途!=U::等待复核 || !可学方向询问()
        || p.检查票 || p.查无子任务与执行 || p.方向复核
        || p.原查找号!=工作号 || p.当前材料!=定位.当前材料) return false;
    auto 原=定位.本次来源();
    if (p.来源.修订<原.修订) return false;
    原.修订=p.来源.修订;
    return p.来源==原;
}

void 新_任务类::取学习查找材料(新学习查找回执& r,std::stop_token 停) const {
    const auto& p=r.定位;
    const auto& k=p.来源;
    const bool 等待=p.用途==U::等待复核;
    const bool 检查=p.用途==U::检查条件;
    if (!r.工作号 || (等待 || 检查)!=(p.原查找号!=0)
        || (p.原查找号 && (!p.当前材料 || p.原查找号==r.工作号))) throw S::输入不合法;
    const auto& 本次=p.本次来源();
    if (p.方向复核 && (!检查 || k.子项 || 本次.子项 || p.检查票 || p.等待依据 || p.查无子任务与执行
        || 本次.实例号!=k.实例号 || 本次.记录!=k.记录 || 本次.修订<k.修订
        || (本次.修订==k.修订 && 本次.来源序号<=k.来源序号)
        || 本次.D!=k.D || 本次.T!=k.T || 本次.Vt!=k.Vt)) throw S::关联不符;
    r.依据=学习资格回执内部(r.工作号,本次,停,&p);
    治理分段计时::记(L"学习资格");
    if (!r.依据) throw S::资源失败;
    const auto& q=r.依据->资格;
    if (q.状态!=S::已读取) throw q.状态;
    if (!q.信息 || !r.依据->核对_) throw S::结构不一致;
    const auto& x=*q.信息;
    if (!x.需求.活动) { r.判断=J::未活动;return; }
    // 已消费但未检查的候选可在本次准派工作内独读。这里只核原材料，不补旧工作票、
    // 不二次发表或消费。已有执行、方法采用、组织或其他后续事实一律留给原结果链。
    const bool 重取 = x.判断==新学习激活判断::非首次状态 && p.用途==U::准派
        && x.当前状态==新任务状态::待检查条件 && p.当前材料 && x.当前材料==p.当前材料
        && !k.子项 && !p.检查票 && !p.等待依据 && !p.查无子任务与执行 && !p.问答;
    if (x.判断==新学习激活判断::非首次状态 && !重取) return;
    const bool 恢复空组=p.用途==U::准派 && x.当前状态==新任务状态::等待条件
        && p.当前材料 && p.当前材料==x.当前材料 && !k.子项
        && (x.所求.种类==新学习缺口::首次名称 || 有效(x.需求.缺失头));
    const auto 核未执行 = [&]() {
        const auto t = 获取任务(k.T);
        return t && t->节点 == k.T && t->需求节点 == k.D && t->任务虚拟存在节点 == k.Vt
            && t->当前状态 == x.当前状态 && t->当前候选方法材料节点 == p.当前材料
            && !t->表达需求节点 && !t->最近执行实例节点 && !t->最近方法节点 && !t->方法实例节点
            && !t->方法执行组织节点 && t->影响评估节点组.empty() && !t->完成结算节点;
    };
    if (重取 && !核未执行()) return;
    治理分段计时::记(L"检查未执行",k.T.值);
    if (p.当前材料) {
        r.当前=获取候选方法材料(*p.当前材料);
        if (!r.当前 || !核材料(*r.当前,x) || (等待 && (bool(k.子项) || bool(p.等待依据 && p.等待依据->可学方向询问()))!=!r.当前->候选方法节点组.empty())) {
            const auto s=核保护(x);
            throw s==S::已读取 ? S::结构不一致 : s;
        }
    }
    治理分段计时::记(L"核当前候选材料",k.T.值);
    // 已经消费的材料以原迁移为据。准派只读，不再发表或消费，也不补原工作回执。
    const auto 读原消费=[&]() -> 稳定编码 {
        const auto 组 = 读取任务状态迁移身份组(k.T);
        if (!组) throw S::需重读;
        稳定编码 消费记录{};
        for (const auto n : *组) {
            if (停.stop_requested()) throw S::已停止;
            const auto 记录 = 读取任务状态迁移记录(n);
            if (!记录) throw S::需重读;
            if (记录->原因种类 != 新任务状态迁移原因种类::消费方法候选
                || 记录->原因材料引用组.size()!=1 || 记录->原因材料引用组.front()!=r.当前->节点) continue;
            if (有效(消费记录) || 记录->任务引用.任务节点!=k.T || 记录->任务引用.虚拟存在节点!=k.Vt
                || 记录->任务引用.状态特征节点!=x.状态特征
                || 记录->前状态值!=static_cast<std::int64_t>(新任务状态::待查找方法)
                || 记录->后状态值!=static_cast<std::int64_t>(x.当前状态)) throw S::结构不一致;
            消费记录=n;
        }
        return 消费记录;
    };
    if (恢复空组) {
        if (!r.当前 || !r.当前->候选方法节点组.empty() || !核未执行()
            || 获取当前候选方法材料(k.T)!=r.当前) return;
        r.原消费记录_=读原消费();
        if (!有效(r.原消费记录_)) return;
    }
    if (x.判断==新学习激活判断::目标已满足) { r.判断=J::已满足;return; }
    const bool 方向 = x.需求.方向.has_value();
    if (p.方向复核 && !方向) throw S::关联不符;
    // 学习资格回执已核本次任务、来源序号、步骤、交接号和记录修订。
    const bool 有教学依据=有效(x.需求.所教操作) && r.依据->核对_->来源.教学.has_value();
    if (!重取 && (x.判断!=新学习激活判断::首次目标未满足
        || (!k.子项 && !方向 && !有效(x.需求.缺失头) && !有教学依据 && !有效(x.需求.语言出现()) && !x.名称特征))) throw S::材料未齐;
    // 同窗来话按各自进度完成。入口、步骤及其调用都已归属才可交付一次查找，
    // 否则留在原待查找任务，不能消费尚未齐备的候选后停在条件检查。
    if (有教学依据 && !等待 && !检查) {
        const auto step=r.依据->核对_->来源.教学->入口步骤;
        if (step.值) {
            std::vector<基础联合节点快照> proof;
            const auto heads=[&] {
                try { return 方法服务_.读取待完善方法(x.需求.自我,&proof); }
                catch (A s) {
                    if (s==A::预期不符) throw S::需重读;
                    throw;
                }
            }();
            const auto head=std::ranges::find(heads,x.需求.所教操作,&待完善方法读回::头);
            if (head==heads.end() || proof.empty()) throw S::关联不符;
            std::set<稳定编码> calls;
            bool declared=false;
            for (const auto& row:head->各句) {
                if (row.编号=="B071-2" && row.绑定.at(0)==head->头 && row.绑定.at(1)==step) declared=true;
                if (row.编号=="B071-3" && row.绑定.at(0)==step) calls.insert(row.绑定.at(1));
            }
            if (const auto v=核快照(proof);v!=S::已读取) throw v;
            if (!declared || calls.size()!=1) throw S::材料未齐;
        }
    }
    if (检查 && !k.子项 && 方向 && (!x.方向参数 || x.方向参数->信息节点!=x.需求.词条))
        throw S::关联不符;
    if (停.stop_requested()) throw S::已停止;
    if (检查) {
        const auto 拒绝关联=[&](int 行) {
            (void)调试日志<调试切片::TASK_SCHEDULING>(L"学习",L"候选条件来源不符",[&] {
                return L"T="+std::to_wstring(k.T.值)+L" line="+std::to_wstring(行);
            });
            return S::关联不符;
        };
        using M=新_方法类::执行结构读取状态;
        if (!r.当前 || r.当前->候选方法节点组.empty()) throw S::结构不一致;
        const auto& ids=r.当前->候选方法节点组;
        auto 读=方法服务_.读取方法执行结构闭包(ids);
        治理分段计时::记(L"候选及闭包");
        if (读.状态==M::尚未初始化) throw S::依赖未就绪;
        if (读.状态==M::方法不存在 || 读.状态==M::前提已变化) throw S::需重读;
        if (读.状态!=M::已读取 || 读.根方法节点组.size()!=ids.size()) throw S::结构不一致;
        条件现场 场{{},停,r};
        场.合入(x.保护);
        场.合入(读.完整保护组);
        for (auto id:ids) {
            const auto i=std::ranges::find(读.方法组,id,&新方法信息::节点);
            if (i==读.方法组.end() || i->来源方法节点 || !场.批.contains(id)) throw S::结构不一致;
            if (i->启用状态!=新方法启用状态::启用) throw S::需重读;
        }
        // 一个候选独立准备一份条件读据。这里只确定本轮要补齐的条件或交给筹办的额外材料，
        // 不改候选组，不产生方法采用。没有附加材料的普通方法仍由完整执行组织检查。
        std::map<稳定编码,新学习条件读据> 取材;
        for (const auto& m:读.方法组) {
            if (std::ranges::find(ids,m.节点)==ids.end()) continue;
            if (停.stop_requested()) throw S::已停止;
            const auto 声明=新_本能函数管理类::筹办声明(m);
            新学习条件读据 d;
            d.词条=x.需求.词条;
            if (!k.子项 && x.名称特征 && 声明.核归类参数) {
                d.名称特征=*x.名称特征;
                using C=正式结构操作状态;
                const auto 类=存在概念服务_.读取词典归类信息概念();
                if (类.状态==C::前提已变化) throw S::需重读;
                if (类.状态==C::未找到 || 类.状态==C::依赖未就绪) throw S::依赖未就绪;
                if (类.状态!=C::已读取 || !类.信息) throw S::结构不一致;
                if (!核归类分支(d,m,x,*类.信息)) continue;
                    d.判断=核词典参数(场,d,*词条读取_,特征概念服务_,特征服务_,学习词典_,本能词典任务参数工厂_);
                if (p.查无子任务与执行 && !d.当前引用) {
                    // X 是查阅事实来源。当前已有 Q 时仍按上面的现值取材，不用旧查无覆盖。
                    const auto [子T,X]=*p.查无子任务与执行;
                    const auto 子=获取任务(子T);
                    if (!子 || 子->最近执行实例节点!=X || 子->当前状态!=新任务状态::等待条件)
                        throw S::需重读;
                    const auto 读子=读取学习资格内部(子->需求节点,子T,停,nullptr);
                    if (读子.状态!=S::已读取) throw 读子.状态;
                    if (!读子.信息 || !读子.信息->需求.子项 || !读子.信息->需求.活动
                        || 读子.信息->需求.记录!=k.记录 || 读子.信息->实例号!=k.实例号
                        || 读子.信息->需求.词条!=d.词条 || 读子.信息->需求.子项->父任务!=k.T
                        || 读子.信息->需求.子项->父需求!=k.D || 读子.信息->当前状态!=新任务状态::等待条件
                        || 读子.信息->需求.目标.目标特征类型概念节点!=d.材料类型) throw 拒绝关联(__LINE__);
                    场.合入(读子.信息->保护);
                    const auto 执行=获取执行实例(X);
                    if (!执行 || 执行->任务节点!=子T || 执行->执行服务需求!=子->需求节点
                        || !执行->词典读取 || !是正式词典方法(执行->方法节点)) throw 拒绝关联(__LINE__);
                    const auto& 回=*执行->词典读取;
                    if (!新_本能函数管理类::本次来源无材料(*执行).value_or(false)
                        || !回.查询来源.场景 || !回.查询来源.查询记录 || 回.词条!=d.词条
                        || 回.材料特征!=d.材料特征)
                        throw 拒绝关联(__LINE__);
                    if (获取任务(子T)!=子) throw S::需重读;
                    d.判断=条件态::本次来源查无;
                }
                if (d.判断==条件态::词条不符) throw 拒绝关联(__LINE__);
            } else if (!k.子项 && 声明.核信息声明) {
                const auto 匹配=声明.核信息声明(m);
                if (!匹配) throw S::依赖未就绪;
                if (!*匹配) throw 拒绝关联(__LINE__);
                d.方法 = m.节点;
                for (const auto& pair:m.条件结果组) d.配对.push_back(pair.配对节点);
                if (!d.配对.empty()) d.配对判断=配对态::适用性待核;
                for (const auto& b : m.执行分支组) {
                    const auto n = 投影执行分支必要条件(m, b.节点);
                    if (n.状态 != 新方法执行分支读取状态::已读取 || n.分支 != b) throw S::需重读;
                    if (b.定义.顺序 == 0) d.必要条件 = n.有效必要条件;
                    else if (d.必要条件 != n.有效必要条件) throw 拒绝关联(__LINE__);
                }
                if (有教学依据 || std::ranges::any_of(x.已承接来源,[&](const auto& a){
                        return (a.来源序号==k.来源序号 || a.来源序号==本次.来源序号)
                            && 是知识巡查来源(a.来源,x.所求);
                    })) {
                    // 材料提供者没有因此成为具备相应能力、可直接求教的对象。
                    d.判断=条件态::分支未确定;
                    if (!取材.emplace(m.节点,std::move(d)).second) throw 拒绝关联(__LINE__);
                    continue;
                }
                if (有效(x.需求.缺失头)) {
                    // 当前缺失头只携带 D、T、C，不能据 D 的请求方或当前窗口推断知识持有人。
                    if (x.已承接来源.empty()) throw S::材料未齐;
                    for (const auto& p:x.已承接来源) {
                        if (p.来源.材料!=x.需求.缺失头 || 有效(p.来源.说话者) || 有效(p.来源.原消息))
                            throw 拒绝关联(__LINE__);
                    }
                    d.判断=条件态::分支未确定;
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
                    (void)调试日志<调试切片::TASK_SCHEDULING>(L"学习",L"方法求知待询问来源",[&] {
                        return L"T="+std::to_wstring(k.T.值)+L" L="+std::to_wstring(k.D.值)
                            +L" H="+std::to_wstring(x.需求.缺失头.值)+L" M="+std::to_wstring(m.节点.值);
                    });
#endif
                    if (!取材.emplace(m.节点,std::move(d)).second) throw S::结构不一致;
                    continue;
                }
                const auto 定位=[&](const 新学习激活定位& a) -> const 新学习来源& {
                    const auto i=std::ranges::find(x.已承接来源,a.来源序号,&新学习承接定位::来源序号);
                    if (i==x.已承接来源.end() || i->步骤!=a.步骤 || i->交接号!=a.交接号
                        || i->来源.方向!=x.需求.方向) throw 拒绝关联(__LINE__);
                    return i->来源;
                };
                const auto& 首=定位(k);
                const auto& 源=定位(本次);
                if (首.原窗!=源.原窗 || 首.说话者!=源.说话者 || 首.受话者!=源.受话者) throw 拒绝关联(__LINE__);
                const auto 端口=新_本能函数管理类::租用字段询问端口();
                if (!端口) throw S::依赖未就绪;
                if (停.stop_requested()) throw S::已停止;
                auto 例=端口->读取方向比较(源);
                using G=新方向取材状态;
                if (方向 && (例.状态==G::无例证 || 例.状态==G::已读取))
                    取同窗方向陈述(x,源,例,*端口,场,d);
                switch (例.状态) {
                case G::无例证:
                    if (d.方向陈述.empty()) d.判断=条件态::待取方向比较;
                    break;
                case G::待原窗: d.判断=条件态::待方向原窗; break;
                case G::需重读: throw S::需重读;
                case G::来源不符: throw 拒绝关联(__LINE__);
                case G::未装配: throw S::依赖未就绪;
                case G::资源失败: throw S::资源失败;
                case G::已读取: {
                    if (例.消息!=源.原消息 || 例.含义!=源.阶段 || !例.同窗.关注版本
                        || 例.同窗.自我!=源.受话者 || 例.同窗.本窗对端!=源.说话者
                        || 例.同窗.外部窗口!=源.原窗) throw 拒绝关联(__LINE__);
                    if (停.stop_requested()) throw S::已停止;
                    if (!d.方向陈述.empty()) {
                        场.合入(例.含义保护);
                        场.合入(例.同窗.完整保护);
                        d.比较=std::make_shared<const 新方向比较读回>(std::move(例));
                        break;
                    }
                    d.询问准备=核方向询问准备(m,x,例,方法服务_);
                    const auto 参数=端口->读取登记材料();
                    if (!参数) throw S::依赖未就绪;
                    if (有效(x.需求.词出现)) {
                        if (源.阶段!=x.需求.词出现 || x.所求.适用范围!=x.需求.词条) throw 拒绝关联(__LINE__);
                    } else if (参数->语言节点!=(方向 ? x.需求.方向->语言 : x.所求.适用范围)) throw 拒绝关联(__LINE__);
                    d.语言=参数->语言节点;
                    d.第三方指代=参数->第三方指代概念;
                    d.第三方别名=参数->第三方别名关系;
                    r.方向读取_=端口;
                    场.合入(例.含义保护);
                    场.合入(例.同窗.完整保护);
                    d.比较=std::make_shared<const 新方向比较读回>(std::move(例));
                    d.判断=条件态::方向比较已核;
                    break;
                }
                default: throw S::结构不一致;
                }
            } else if (k.子项 && 声明.核读取参数) {
                if (!x.父需求 || (!学习词典_ && !本能词典任务参数工厂_)) throw S::依赖未就绪;
                d.方法=m.节点;
                d.材料类型=x.需求.目标.目标特征类型概念节点;
                d.材料特征=x.材料特征;
                if (!声明.核读取参数(m,d.材料类型)) throw S::关联不符;
                d.分支=m.执行分支组.front().节点;
                auto n=投影执行分支必要条件(m,d.分支);
                if (n.状态!=新方法执行分支读取状态::已读取 || n.分支!=m.执行分支组.front()) throw S::需重读;
                d.必要条件=std::move(n.有效必要条件);
                治理分段计时::记(L"分支条件");
                auto 发现=声明.定向发现(*this,k.T,d.方法,&r,&m);
                治理分段计时::记(L"借用现场定向发现",m.节点.值);
                using Z=新词典学习发现状态;
                if (发现.状态==Z::资源失败) throw S::资源失败;
                if (发现.状态!=Z::已读取 || !发现.发现) throw S::依赖未就绪;
                auto& z=*发现.发现;
                if (z.任务节点!=k.T || z.需求节点!=k.D || z.方法节点!=m.节点
                    || z.当前目标!=新需求完整目标{d.词条,x.需求.目标}) throw S::关联不符;
                if (z.处置==新词典学习处置::请求已无需要 || z.处置==新词典学习处置::目标当前满足)
                    throw S::需重读;
                d.判断=d.材料特征 ? 条件态::材料查阅条件已核 : 条件态::参数特征未形成;
                d.配对=z.适用配对节点组;
                d.查阅发现=std::move(z);
            } else continue;
            if (!取材.emplace(m.节点,std::move(d)).second) throw S::结构不一致;
        }
        // 同一条件工作只交一份读据。优先当前可执行的材料，其次可补的正式前提，
        // 再处理空配对学习。查无或不明确不算可补；仍保留该次未取得的证据。
        const auto 层次=[](const 新学习条件读据& c) {
            if (!c.方向陈述.empty() || c.唯一查阅配对()
                || (c.询问准备 && c.询问准备->组织来源)
                || (c.判断==条件态::明确行待核 && c.配对判断==配对态::适用性待核)) return 3;
            if (c.配对判断!=配对态::结果不合 && (c.判断==条件态::参数特征未形成
                || c.判断==条件态::参数当前值未取得 || c.判断==条件态::明确行待核)) return 2;
            if (c.询问准备 || c.查阅发现) return 1;
            return 0;
        };
        std::vector<稳定编码> 同级;
        int 最高=-1;
        for (const auto& [id,c]:取材) {
            const int 级=层次(c);
            if (级<最高) continue;
            if (级>最高) { 同级.clear(); 最高=级; }
            同级.push_back(id);
        }
        新学习条件读据 d;
        d.词条=x.需求.词条;
        if (!同级.empty()) {
        治理分段计时::记(L"条件优先级",k.T.值);
            const auto t=获取任务(k.T);
            if (!t || t->需求节点!=k.D || t->当前候选方法材料节点!=r.当前->节点) throw S::需重读;
        治理分段计时::记(L"核同候选归属",k.T.值);
            const auto id=任务方法选择::抽取(*t,k.D,std::move(同级));
            d=std::move(取材.at(id));
        }
        if (停.stop_requested()) throw S::已停止;
        治理分段计时::记(L"配对筛选");
        场.核重合(d);
        d.保护.reserve(场.批.size());
        for (auto& [_,n]:场.批) d.保护.push_back(std::move(n));
        if (const auto s=核条件读据(r,L"取材",d);s!=S::已读取) throw s;
        治理分段计时::记(L"取材联合核对");
        r.闭包=std::move(读.方法组);
        r.条件=std::move(d);
        r.判断=J::条件已核;
        return;
    }
    auto& h=r.召回;
    h.任务节点=k.T;
    h.需求节点=k.D;
    if (!读取任务候选定义(学习需求投影(x),{},h,!k.子项)) {
        if (h.状态==H::资源失败) throw S::资源失败;
        if (h.状态==H::结构不一致) throw S::结构不一致;
        // 查询所依赖的方法定义在本次读取中已变化。保留原学习定位，丢弃本轮候选。
        if (h.状态==H::方法查询未完成 && h.方法查询
            && h.方法查询->状态==新方法操作状态::定义前提已变化) {
            try {
                (void)记录运行日志(L"任务",L"学习方法定义变化重读",
                    L"D="+std::to_wstring(k.D.值)+L" T="+std::to_wstring(k.T.值)
                    +L" W="+std::to_wstring(r.工作号));
            } catch (...) {} // 观察失败不改变正式读取状态。
            throw S::需重读;
        }
        throw S::依赖未就绪;
    }
    const auto& c=*h.方法查询;
    for (auto M:c.方法节点组) {
        if (停.stop_requested()) throw S::已停止;
        auto m=方法服务_.获取方法(M);
        if (!m || m->节点!=M || m->来源方法节点 || m->启用状态!=新方法启用状态::启用) throw S::需重读;
        r.闭包.push_back(std::move(*m));
    }
    // 准派和等待复核仅交付材料，由核收或迁移提交核验。实际查找还要在工作线程发表候选。
    if (p.用途==U::实际查找) {
        if (const auto s=核保护(x);s!=S::已读取) throw s;
    }
    if (重取) {
        if (!r.当前 || r.当前->候选方法节点组.empty() || c.方法节点组!=r.当前->候选方法节点组
            || 获取当前候选方法材料(k.T)!=r.当前 || !核未执行()) return;
        const auto 消费记录=读原消费();
        if (!有效(消费记录)) return;
        r.原消费记录_=消费记录;
        h.候选材料节点=r.当前->节点;
        r.判断=J::已发表;
        return;
    }
    const auto 同组知识=[&](const 新学习查找回执& 前) {
        if (前.闭包.size()!=r.闭包.size()) return false;
        for (auto a:前.闭包) {
            const auto i=std::ranges::find(r.闭包,a.节点,&新方法信息::节点);
            if (i==r.闭包.end()) return false;
            auto b=*i;
            for (auto* m:{&a,&b}) for (auto& pair:m->条件结果组) pair.命中次数=0;
            if (a!=b) return false;
        }
        return true;
    };
    if (等待 && p.等待依据 && p.等待依据->可学方向询问()) {
        const auto& 旧=p.等待依据;
        if (!旧 || !旧->核同方向等待(p) || 旧->当前!=r.当前
            || 旧->依据->资格.信息->需求.方向!=x.需求.方向) throw S::关联不符;
        r.判断=同组知识(*旧) && p.来源.修订==旧->定位.本次来源().修订 ? J::仍等知识:J::知识已变化;
        return;
    }
    if (等待 && k.子项) {
        const auto& 旧=p.等待依据;
        if (!旧 || 旧->判断!=J::条件已核 || 旧->工作号!=p.原查找号 || !旧->定位.检查票
            || 旧->当前!=r.当前 || !旧->条件 || !旧->条件->查阅发现
            || 旧->条件->查阅发现->处置!=新词典学习处置::可提交学习) throw S::输入不合法;
        const auto& 前=旧->定位.检查票->查找;
        if (!前 || 前->当前!=r.当前 || 前->闭包.empty() || 前->定位.来源.T!=k.T
            || 前->定位.来源.D!=k.D || 前->定位.来源.Vt!=k.Vt) throw S::关联不符;
        r.判断=同组知识(*前) ? J::仍等知识:J::知识已变化;
        return;
    }
    r.判断=(等待 || 恢复空组) ? (r.闭包.empty()?J::仍等知识:J::知识已变化) : J::可查;
}

std::shared_ptr<const 新学习查找回执> 新_任务类::读取学习查找材料(
    std::uint64_t n,const 新学习查找定位& p,std::stop_token 停) const noexcept try {
    auto r=std::shared_ptr<新学习查找回执>(new 新学习查找回执);
    r->工作号=n;r->定位=p;
    try {
        if (p.用途==U::实际查找) throw S::输入不合法;
        if (p.问答) 读取学习问答(*r,停);
        else 取学习查找材料(*r,停);
        r->状态=S::已读取;
    } catch (S s) {
        r->状态=s;
        if (s==S::结构不一致) {
            wchar_t 文[256]{};
            (void)_snwprintf_s(文,_TRUNCATE,L"T=%llu W=%llu 材料=%llu 召回=%d 方法查询=%d 闭包数=%llu",
                static_cast<unsigned long long>(p.来源.T.值),static_cast<unsigned long long>(n),
                static_cast<unsigned long long>(p.当前材料 ? p.当前材料->值 : 0),int(r->召回.状态),
                r->召回.方法查询 ? int(r->召回.方法查询->状态) : -1,static_cast<unsigned long long>(r->闭包.size()));
            (void)记录运行日志(L"学习",L"扫描结构不一致",文);
        }
    }
    return r;
} catch (const std::bad_alloc&) {return {};}
catch (...) {工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"学习查找",L"准派材料读取异常");}

// 只可从管理发出的子项检查工作进入。读据和建立空槽分离，写后重新取得整份读据。
std::shared_ptr<const 新学习查找回执> 新_任务类::检查学习材料子项(
    std::uint64_t n,const 新学习查找定位& p,std::stop_token 停) noexcept try {
    auto r=std::shared_ptr<新学习查找回执>(new 新学习查找回执);
    r->工作号=n;r->定位=p;
    try {
        const auto& 票=p.检查票;
        if (!票 || !票->查找 || !p.来源.子项 || p.用途!=U::检查条件 || 票->工作号!=n
            || 票->查找->工作号!=p.原查找号 || 票->查找->判断!=J::已发表
            || 票->查找->定位.来源!=p.来源 || 票->查找->召回.候选材料节点!=p.当前材料)
            throw S::输入不合法;
        取学习查找材料(*r,停);
        if (r->判断==J::条件已核 && r->条件 && r->条件->唯一查阅配对()) {
            const auto* 方法=r->条件方法();
            if (!方法 || std::ranges::find(方法->条件结果组,r->条件->配对.front(),
                &新方法条件结果信息::配对节点)==方法->条件结果组.end()) throw S::需重读;
        }
        if (r->判断!=J::条件已核 || !r->条件 || !r->条件->查阅发现 || r->条件->材料特征) {
            r->状态=S::已读取;return r;
        }
        const auto& d=*r->条件;
        if (!r->核同子项查找定义(*票->查找)) throw S::需重读;
        const auto& m=*r->条件方法();
        using P=新方法参数信息类型;
        const auto ft=d.材料类型;
        if (!词条材料写入_ || !d.查阅发现 || m.实例根节点 || m.方法头.作用存在概念组.size()!=1
            || m.参数规格组[0].有序规格!=新方法有序参数规格{1,P::词条,m.方法头.作用存在概念组.front(),{ft},0}
            || m.参数规格组[1].有序规格!=新方法有序参数规格{2,P::特征,ft,{},1}
            || d.查阅发现->处置!=新词典学习处置::条件未具备
            || d.查阅发现->缺口组.size()!=1
            || d.查阅发现->缺口组.front()!=新词典学习缺口{新词典学习缺口种类::参数特征未形成,2,{},ft,{}})
            throw S::依赖未就绪;
        r->状态=S::已读取;
        const auto a=采用学习查找回执(n,*r,停);
        if (a.状态!=S::已读取) throw a.状态;
        if (停.stop_requested()) throw S::已停止;
        if (票->已用.test_and_set()) throw S::需重读;
        const auto f=词条材料写入_->建立或取得词条特征(d.词条,ft);
        using F=新词条特征取得状态;
        if (f.状态==F::资源失败) throw S::资源失败;
        if (f.状态==F::场景未装配) throw S::依赖未就绪;
        if (f.状态==F::词条不存在) throw S::需重读;
        if (f.状态!=F::已建立 && f.状态!=F::已复用) throw S::结构不一致;
        if (!f.特征 || f.特征->特征类型根!=ft || !f.特征->特征节点.值) throw S::结构不一致;
        auto 后=读取学习查找材料(n,p,停);
        if (后 && 后->状态==S::已读取 && 后->判断==J::条件已核
            && (!后->条件 || 后->条件->材料特征!=f.特征->特征节点)) throw S::需重读;
        return 后;
    } catch (S s) {r->状态=s;}
    return r;
} catch (const std::bad_alloc&) {return {};}
catch (...) {工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"学习材料检查",L"落实词条材料特征异常");}

新任务治理方法召回结果 新_任务类::查询任务方法候选并发布(
    稳定编码 T,const 新任务筹办排除集& 排除,std::uint64_t n,const 新学习查找定位* 来源,
    std::shared_ptr<const 新学习查找回执>& 读据,std::stop_token 停) noexcept try {
    读据.reset();
    if (!来源) return 查询任务方法候选并发布(T,排除);
    const auto& p=*来源;
    auto r=std::shared_ptr<新学习查找回执>(new 新学习查找回执);
    r->工作号=n;r->定位=p;
    auto& h=r->召回;
    h.任务节点=T;
    try {
        if (p.用途!=U::实际查找 || T!=p.来源.T || !排除.空()) throw S::输入不合法;
        取学习查找材料(*r,停);
        if (r->判断!=J::可查) {
            h.状态=H::任务状态已变化;
            r->状态=S::已读取;
            读据=r;
            return h;
        }
        if (停.stop_requested()) throw S::已停止;
        发表任务候选(学习需求投影(*r->依据->资格.信息),h,r.get(),停);
        if (!h.候选材料节点) {
            if (!h.发布已尝试 && h.发布结果 && h.发布结果->状态!=R::资源失败) throw S::需重读;
            if (h.状态==H::资源失败) throw S::资源失败;
            throw h.状态==H::任务状态已变化 ? S::需重读 : S::结构不一致;
        }
        // 发表已改变 T/D 的链接与入向字段，不复用发表前快照。
        auto 后=p;
        后.当前材料=h.候选材料节点;
        auto 依据=学习资格回执内部(n,p.来源,{},&后);
        if (!依据) throw S::资源失败;
        r->依据=依据;
        if (依据->资格.状态!=S::已读取) throw 依据->资格.状态;
        if (!依据->资格.信息 || !依据->核对_) throw S::结构不一致;
        const auto& y=*依据->资格.信息;
        if (!y.需求.活动 || y.当前状态!=新任务状态::待查找方法) throw S::需重读;
        r->当前=获取当前候选方法材料(p.来源.T);
        if (const auto 核=核保护(y);核!=S::已读取) throw 核;
        if (!r->当前 || !核材料(*r->当前,y) || r->当前->候选方法节点组!=h.方法查询->方法节点组)
            throw S::结构不一致;
        r->判断=y.判断==新学习激活判断::目标已满足 ? J::已满足 : J::已发表;
        r->状态=S::已读取;
        if (y.有词出现依据()) (void)记录运行日志(L"学习",L"出现所求实际查找",
            L"T="+std::to_wstring(T.值)+L" D="+std::to_wstring(p.来源.D.值)
            +L" W="+std::to_wstring(y.需求.词条.值)+L" occurrence="+std::to_wstring(y.需求.词出现.值)
            +L" candidates="+std::to_wstring(r->当前->候选方法节点组.size()));
        // 仅独立学习任务实际查找工作可交付。扫描、准派和等待复核均无学习副作用。
        if (r->判断==J::已发表 && 学习治理_ && 学习治理_->内部推演_) {
            const auto status=学习治理_->内部推演_(*r,停);
            if (有效(y.需求.所教操作)) (void)记录运行日志(L"任务",L"直属方法学习实际查找",
                L"TL="+std::to_wstring(T.值)+L" D="+std::to_wstring(p.来源.D.值)
                +L" work="+std::to_wstring(n)+L" C="+std::to_wstring(r->当前->节点.值)
                +L" candidates="+std::to_wstring(r->当前->候选方法节点组.size())
                +L" status="+std::to_wstring(int(status)));
            if (有效(y.需求.缺失头)) (void)记录运行日志(L"任务",L"方法学习实际查找",
                L"TL="+std::to_wstring(T.值)+L" H="+std::to_wstring(y.需求.缺失头.值)
                +L" work="+std::to_wstring(n)+L" status="+std::to_wstring(int(status)));
            if (status!=S::已读取) throw status;
        }
    } catch(S s) { r->状态=s; }
      catch(const std::bad_alloc&) {r->状态=S::资源失败;}
    if (r->状态!=S::已读取 || r->判断!=J::已发表) {
        h.状态=r->状态==S::资源失败 ? H::资源失败 :
            r->状态==S::结构不一致 ? H::结构不一致 :
            r->状态==S::依赖未就绪 ? H::方法查询未完成 : H::任务状态已变化;
    }
    读据=r;
    return h;
} catch (const std::bad_alloc&) {return {H::资源失败,T};}
catch (...) {工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"学习查找",L"发表异常，保留原链接");}

新学习查找采用结果 新_任务类::采用学习查找回执(
    std::uint64_t n,const 新学习查找回执& r,std::stop_token 停) noexcept try {
    using T=新任务状态;
    using K=新任务状态迁移原因种类;
    if (停.stop_requested()) return {S::已停止};
    if (!n || r.工作号!=n) return {};
    if (r.状态!=S::已读取) return {r.状态,true};
    // 工作者只读。管理核同派发代次后在锁外进入这里，学习内部核原来源和采用资格。
    const bool 问答=r.定位.问答 && r.判断==J::已核本问回答 && r.本问答据;
    const bool 明示=r.定位.用途==U::检查条件 && r.判断==J::条件已核 && r.条件
        && r.条件->判断==条件态::同窗已有方向陈述 && !r.条件->方向陈述.empty();
    if (问答 || 明示) {
        if (!学习治理_ || !学习名称_ || 停.stop_requested()) return {S::已停止};
        const auto& p=r.定位;
        auto 前=学习资格回执内部(n,p.本次来源(),停,&p);
        // 同一来源在等待时可以补充证据。复核原承接号与步骤，仅刷新该记录的修订号。
        if (问答 && 前 && 前->新定位) 前=学习资格回执内部(n,*前->新定位,停,&p);
        if (!前) return {S::资源失败};
        if (前->资格.状态!=S::已读取) return {前->资格.状态};
        if (!前->核对_ || !前->资格.信息) return {S::结构不一致};
        const auto& 初=*前->资格.信息;
        if ((!初.需求.方向 && (!问答 || (!r.本问答据->同义概念 && !r.本问答据->说明含义.值))) || 初.当前材料!=p.当前材料 || !初.需求.活动
            || 初.当前状态!=(问答 ? T::等待条件 : T::待检查条件)) return {S::来源不适用};
        const auto& 名=初.需求.方向;
        const auto 同义=问答 ? r.本问答据->同义概念 : std::nullopt;
        const bool 整句=初.有句式依据();
        if (整句!=(问答 && 有效(r.本问答据->说明含义)) || int(名.has_value())+int(同义.has_value())+int(整句)!=1) return {S::关联不符};
        std::int64_t 方向{};
        const 基础只读预期* 消息=nullptr;
        const std::vector<基础联合节点快照>* 保护=nullptr;
        if (问答) {
            const auto& 答=*r.本问答据;
            if (!答.窗口收件时间 || 答.回答.表达需求!=p.问答->表达
                || !有效(答.回答.接收消息) || !有效(答.回答.发送消息)) return {S::关联不符};
            方向=答.方向; 消息=&答.消息保护; 保护=&答.回答.完整保护;
        } else {
            const auto& 陈=r.条件->方向陈述;
            if (!r.依据 || !r.依据->资格.信息 || r.依据->资格.信息->需求.方向!=初.需求.方向
                || !陈.front() || !陈.front()->明示方向) return {S::关联不符};
            const auto& 值=*陈.front()->明示方向;
            const auto 数=std::get_if<std::int64_t>(&值.准确值);
            if (!数 || 值.类型!=初.所求.特征类型 || 有效(值.单位)) return {S::关联不符};
            for (const auto& c:陈) {
                if (!c || c->明示方向!=陈.front()->明示方向 || !c->同窗.关注版本
                    || c->同窗.关注版本->load()!=c->同窗.读到版本) return {S::需重读};
                for (const auto* 据:{&c->同窗.原角色读据,&c->同窗.直接父场景读据,&c->同窗.关注自我读据}) {
                    auto a=全局基础数据集.核验只读预期(*据);
                    if (a==基础节点组追加状态::资源失败) return {S::资源失败};
                    if (a!=基础节点组追加状态::已完成) return {S::需重读};
                }
            }
            方向=*数; 消息=&陈.front()->同窗.原角色读据; 保护=&r.条件->保护;
        }
        if (初.判断==新学习激活判断::首次目标未满足) {
            using G=新学习治理状态;
            const auto 采用词义=[&] {
                if (!语言分界结果读取_ || !问答 || (!同义 && !整句) || !r.本问答据) return G::输入不合法;
                新学习迁移许可 门;
                const auto auth=学习治理_->核准学习迁移(*前->核对_,门);
                if (auth!=G::已读取) return auth;
                if (停.stop_requested()) return G::已停止;
                using P=基础节点组追加状态;
                const auto z=整句 ? 语言分界结果读取_->采用句式解释(初.需求.需求,初.任务,初.需求.句段,
                    r.本问答据->回答,初.保护,*消息) : 语言分界结果读取_->采用单次词义(初.需求.需求,初.任务,初.需求.词出现,
                    初.需求.词条,*同义,r.本问答据->回答,初.保护,*消息);
                if (z==P::资源失败) return G::资源失败;
                if (z==P::预期不符) return G::前提已变化;
                return z==P::已完成 ? G::已更新 : G::未找到;
            };
            const auto s=有效(初.需求.语言出现()) ? 采用词义() : 同义 ? 学习治理_->采用交谈称名(*前->核对_,初,*学习名称_,*同义,*保护,*消息,停) : 学习治理_->采用结果域称名(*前->核对_,初,*学习名称_,方向,*保护,*消息,停);
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
            try { (void)调试日志<调试切片::TASK_SCHEDULING>(L"学习",整句 ? L"原话解释采用" : 有效(初.需求.词出现) ? L"本次词义采用" : 同义 ? L"交谈称名采用" : L"结果域称名采用",[&] {
                return L"W="+std::to_wstring(初.需求.词条.值)+L" C="+std::to_wstring(同义 ? 同义->值 : 名 ? 名->比较概念.值 : 0)
                    +(同义 ? std::wstring{} : L" value="+std::to_wstring(方向))+L" status="+std::to_wstring(int(s));
            }); } catch (...) {}
#endif
            if (s==G::未找到) return {S::来源不适用};
            if (s==G::已停止) return {S::已停止};
            if (s==G::前提已变化) return {S::需重读};
            if (s==G::资源失败) return {S::资源失败};
            if (s!=G::已更新) return {S::结构不一致};
        }
        新学习查找回执 复;
        复.定位=p; 复.工作号=n; 复.本问答据=r.本问答据;
        复.判断=问答 ? J::已核本问回答 : J::已满足;
        复.依据=学习资格回执内部(n,前->原定位,停,&p);
        if (!复.依据) return {S::资源失败};
        if (复.依据->资格.状态!=S::已读取) return {复.依据->资格.状态};
        if (!复.依据->资格.信息 || !复.依据->核对_) return {S::结构不一致};
        const auto& 后=*复.依据->资格.信息;
        if (后.需求.方向!=名 || 后.当前状态!=初.当前状态 || 后.当前材料!=初.当前材料
            || 后.判断!=新学习激活判断::目标已满足) return {S::需重读};
        if (整句) {
            if (后.需求.句段!=初.需求.句段 || !有效(后.已学模式)) return {S::来源不适用};
        } else if (有效(初.需求.词出现)) {
            if (后.需求.词出现!=初.需求.词出现 || 后.已选词义!=同义 || 后.需求.词条!=初.需求.词条) return {S::来源不适用};
        } else if (同义) {
            if (后.名称特征!=初.名称特征 || 后.命中关系与概念.size()!=1
                || 后.命中关系与概念.front().second!=*同义) return {S::来源不适用};
        } else {
            if (!后.方向参数) return {S::需重读};
            const auto& 材料=后.方向参数->直接内容组.at(0).内容;
            if (!材料.值 || std::get_if<std::int64_t>(&*材料.值)==nullptr
                || std::get<std::int64_t>(*材料.值)!=方向) return {S::来源不适用};
        }
        const auto 终态=问答 ? T::已完成 : T::未执行但目标已满足;
        新学习治理状态 许可{};
        bool 冲突=false;
        auto 结果=迁移任务状态受保护(后.任务,终态,{问答 ? K::等待复核放行 : K::执行前目标收束,
            {后.需求.需求,后.需求.目标信息()}},后.保护,nullptr,false,&冲突,false,复.依据.get(),停,&许可,&复);
        if (许可==新学习治理状态::已停止) return {S::已停止};
        if (冲突 || 结果==R::预期已变化 || 结果==R::无变化 || 结果==R::任务状态不允许) return {S::需重读};
        if (结果==R::资源失败) return {S::资源失败};
        if (结果!=R::已修改) return {S::结构不一致};
        const auto t=获取任务(后.任务);
        const auto v=获取任务虚拟存在(后.任务);
        const auto 核=名 ? 学习名称_->读取词义方向保护(名->比较概念,名->词条) : 新名称方向读取结果{};
        if (!t || !v || t->当前状态!=终态 || v->当前状态!=终态 || v->节点!=后.虚拟存在
            || t->需求节点!=后.需求.需求 || (问答 && t->最近执行实例节点!=p.问答->执行)
            || (名 && (核.状态!=概念名称关系查询状态::已找到 || 核.当前值!=方向)))
            return {S::结构不一致};
        if (整句) {
            const auto& 答=r.本问答据->回答;
            (void)记录运行日志(L"学习",L"解释句式独读收束",L"T="+std::to_wstring(后.任务.值)+L" D="+std::to_wstring(后.需求.需求.值)
                +L" pre="+std::to_wstring(后.需求.句段.值)+L" E="+std::to_wstring(答.表达需求.值)
                +L" send="+std::to_wstring(答.发送消息.值)+L" recv="+std::to_wstring(答.接收消息.值)
                +L" U="+std::to_wstring(r.本问答据->说明含义.值)+L" A="+std::to_wstring(答.节点.值)
                +L" pattern="+std::to_wstring(后.已学模式.值));
        } else if (有效(后.需求.词出现)) {
            (void)记录运行日志(L"学习",L"本次词义独读收束",L"T="+std::to_wstring(后.任务.值)
                +L" D="+std::to_wstring(后.需求.需求.值)+L" occurrence="+std::to_wstring(后.需求.词出现.值)
                +L" C="+std::to_wstring(后.已选词义.值)+L" E="+std::to_wstring(r.本问答据->回答.表达需求.值)
                +L" A="+std::to_wstring(r.本问答据->回答.节点.值));
        }
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
        else if (同义) try {
            (void)调试日志<调试切片::TASK_SCHEDULING>(L"学习",L"交谈称名独读收束",[&] {
                const auto& 答=r.本问答据->回答;
                return L"T="+std::to_wstring(后.任务.值)+L" D="+std::to_wstring(后.需求.需求.值)
                    +L" X="+std::to_wstring(t->最近执行实例节点.value_or(稳定编码{}).值)
                    +L" send="+std::to_wstring(答.发送消息.值)+L" recv="+std::to_wstring(答.接收消息.值)
                    +L" W="+std::to_wstring(后.需求.词条.值)+L" N="+std::to_wstring(后.命中关系与概念.front().first.值)
                    +L" C="+std::to_wstring(同义->值)+L" terminal="+std::to_wstring(int(t->当前状态))+L" satisfied=1";
            });
        } catch (...) {} else try { (void)调试日志<调试切片::TASK_SCHEDULING>(L"学习",L"结果域子概念称名独读收束",[&] {
            return L"T="+std::to_wstring(后.任务.值)+L" D="+std::to_wstring(后.需求.需求.值)
                    +L" X="+std::to_wstring(t->最近执行实例节点.value_or(稳定编码{}).值)+L" N="+std::to_wstring(核.名称.节点.值)
                    +L" child="+std::to_wstring(核.名称.概念节点.值)
                +L" W="+std::to_wstring(名->词条.值)+L" C="+std::to_wstring(名->比较概念.值)
                +L" value="+std::to_wstring(*核.当前值)
                +L" terminal="+std::to_wstring(int(t->当前状态))+L" satisfied=1";
        }); } catch (...) {}
#endif
        新学习查找采用结果 out{S::已读取};
        out.迁移=新学习迁移结果{问答 ? 新学习迁移状态::已执行已满足 : 新学习迁移状态::未执行已满足,结果,后.任务,后.虚拟存在};
        return out;
    }
    if (!r.依据 || !r.依据->核对_ || !r.依据->资格.信息 || r.依据->工作号!=n
        || r.依据->原定位!=r.定位.本次来源()) return {};
    const auto& x=*r.依据->资格.信息;
    // 直属名称在材料子项学习后可能已经成立。此时有正式目标读据，无需再筹办归类方法。
    const bool 名称收束=r.定位.用途==U::检查条件 && r.判断==J::已满足
        && !x.需求.子项 && x.判断==新学习激活判断::目标已满足
        && x.当前状态==T::待检查条件 && ((x.名称特征 && !x.命中关系与概念.empty()) || (x.需求.方向 && x.方向参数));
    if (名称收束 && (!r.当前 || !核材料(*r.当前,x) || r.当前->候选方法节点组.empty()
        || r.定位.当前材料!=x.当前材料 || !r.定位.原查找号 || r.条件)) return {S::结构不一致};
    if (r.定位.用途==U::检查条件 && !名称收束) {
        if (r.判断!=J::条件已核) return {S::需重读};
        if (!r.当前 || !r.条件 || r.条件->保护.empty() || x.当前状态!=T::待检查条件
            || !核材料(*r.当前,x) || !学习治理_) return {};
        const auto 漂移=[&](const wchar_t* 位置) {
            try {
                (void)记录运行日志(L"学习",L"条件核收重取",L"T="+std::to_wstring(x.任务.值)
                    +L" W="+std::to_wstring(n)+L" 位置="+位置);
            } catch (...) {} // 诊断不改变重取。
            return 新学习查找采用结果{S::需重读};
        };
        新学习迁移许可 许可;
        const auto s=学习治理_->核准学习迁移(*r.依据->核对_,许可);
        if (s==新学习治理状态::已停止) return {S::已停止};
        if (s==新学习治理状态::前提已变化) return 漂移(L"迁移许可");
        if (s!=新学习治理状态::已读取) return {S::结构不一致};
        // 只检查承接仍有效及全部端点，不进入任何任务迁移。
        const auto 核窗=[](const 新补问同窗副本读回& 窗) -> 新学习查找采用结果 {
            if (!窗.关注版本) return {};
            for (const auto* 据:{&窗.原角色读据,&窗.直接父场景读据,&窗.关注自我读据}) {
                const auto 核=全局基础数据集.核验只读预期(*据);
                if (核==A::资源失败) return {S::资源失败};
                if (核==A::预期不符 || 核==A::节点不存在 || 核==A::引用不存在) return {S::需重读};
                if (核!=A::已完成) return {S::结构不一致};
            }
            if (窗.关注版本->load(std::memory_order_acquire)!=窗.读到版本) return {S::需重读};
            return {S::已读取};
        };
        const auto& c=*r.条件;
        if (!c.方向陈述.empty()) {
            if (!x.需求.方向 || c.询问准备 || (c.判断!=条件态::同窗已有方向陈述
                && c.判断!=条件态::同窗方向陈述冲突)) return {};
            for (const auto& 读:c.方向陈述) {
                if (!读 || !读->明示方向 || 读->明示方向->类型!=x.所求.特征类型) return {};
                const auto 核=核窗(读->同窗);
                if (核.状态!=S::已读取) return 核;
            }
        } else {
            if (c.询问准备.has_value()!=bool(c.比较)) return {};
            if (c.比较 && (x.需求.子项 || c.判断!=条件态::方向比较已核
                || !核同方向准备(r,x.需求.方向))) return {};
        }
        const auto 核=核条件读据(r,L"核收",c);
        if (核==S::需重读) return 漂移(L"条件联合保护");
        if (核!=S::已读取) return {核};
        return c.比较 ? 核窗(c.比较->同窗) : 新学习查找采用结果{S::已读取};
    }
    // 满足和知识变化直接把同一组读据交给受保护迁移，提交时原子核验。
    // 其余分支可能只交付检查票或另行消费候选，保留核收检查。
    if (r.判断!=J::已满足 && r.判断!=J::知识已变化) {
        if (const auto 核=核保护(x);核!=S::已读取) return {核,true};
    }
    if (r.定位.用途==U::准派 && x.当前状态==T::等待条件
        && (r.判断==J::仍等知识 || r.判断==J::已满足 || r.判断==J::知识已变化)
        && (!有效(r.原消费记录_) || !r.当前 || !r.当前->候选方法节点组.empty()
            || !核材料(*r.当前,x) || 获取当前候选方法材料(x.任务)!=r.当前)) return {S::需重读,true};
    新学习查找采用结果 out{S::已读取};
    if (r.原候选已核()) {
        // 重新核收只开放条件读取；原迁移已经发生，不再交给消费或发表入口。
        if (x.当前状态!=T::待检查条件 || x.当前材料!=r.定位.当前材料
            || !r.当前 || !核材料(*r.当前,x) || 获取当前候选方法材料(x.任务)!=r.当前)
            return {S::需重读,true};
        return out;
    }
    const bool 消费=r.判断==J::已发表;
    const bool 满足=r.判断==J::已满足;
    if (!消费 && !满足 && r.判断!=J::知识已变化) return out;
    const auto 后=满足 ? T::未执行但目标已满足 : T::待查找方法;
    auto 原因=满足 ? K::执行前目标收束 :
        r.定位.等待依据 ? K::学习后重新筹办 : K::等待复核放行;
    auto 引用=x.需求.需求;
    if (消费) {
        if (r.定位.用途!=U::实际查找 || !r.当前 || !r.召回.候选材料节点) return {};
        // 这些目标没有可供父名称空集决议登记的名称特征，不能借该路径建立等待。
        if ((x.需求.子项 || x.需求.方向 || x.有原文依据() || 有效(x.需求.所教操作))
            && r.当前->候选方法节点组.empty()) return {S::依赖未就绪};
        新学习治理状态 核准{};
        auto 核收=消费任务方法候选内部(x.任务,*r.召回.候选材料节点,&r,停,&核准);
        if (x.需求.子项) {
            wchar_t 文[256]{};
            (void)_snwprintf_s(文,_TRUNCATE,L"T=%llu W=%llu 材料=%llu 重查=%d 消费=%d 迁移=%d 许可=%d",
                static_cast<unsigned long long>(x.任务.值),static_cast<unsigned long long>(n),
                static_cast<unsigned long long>(r.召回.候选材料节点->值),int(r.定位.是子项重新查找(x)),
                int(核收.状态),核收.状态写入 ? int(*核收.状态写入) : -1,int(核准));
            (void)记录运行日志(L"学习",L"子项候选核收",文);
        }
        if (核准==新学习治理状态::已停止) return {S::已停止};
        using C=新任务治理候选消费状态;
        switch (核收.状态) {
        case C::已进入等待条件:
        case C::已进入条件检查:
            out.消费=std::move(核收);
            return out;
        case C::任务状态已变化:return {S::需重读,true};
        case C::资源失败:return {S::资源失败,true};
        case C::尚未初始化:return {S::依赖未就绪};
        default:return {S::结构不一致};
        }
    }
    新学习治理状态 许可{};
    bool 冲突=false;
    const auto s=迁移任务状态受保护(x.任务,后,{原因,{引用}},x.保护,nullptr,false,&冲突,false,r.依据.get(),停,&许可,&r);
    if (许可==新学习治理状态::已停止) return {S::已停止};
    if (冲突 || s==R::预期已变化 || s==R::无变化) return {S::需重读,true};
    if (s==R::任务状态不允许 && !名称收束) return {S::需重读,true};
    if (s==R::资源失败) return {S::资源失败,true};
    if (s!=R::已修改) return {S::结构不一致};
    const auto t=获取任务(x.任务);
    const auto v=获取任务虚拟存在(x.任务);
    if (!t || !v || t->当前状态!=后 || v->当前状态!=后 || v->节点!=x.虚拟存在
        || t->需求节点!=x.需求.需求 || t->当前候选方法材料节点!=x.当前材料)
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"学习查找",L"迁移后正式读回不一致，不重放");
    if (满足 && !x.需求.子项 && std::ranges::any_of(x.已承接来源,[&](const auto& a){
        return 是知识巡查来源(a.来源,x.所求);
    })) try {
        for (const auto& [relation,c]:x.命中关系与概念)
            (void)记录运行日志(L"自主巡查",L"学习目标及任务终态独读",
                L"W="+std::to_wstring(x.需求.词条.值)+L" F="+std::to_wstring(x.名称特征.value_or(稳定编码{}).值)
                +L" R="+std::to_wstring(relation.值)+L" C="+std::to_wstring(c.值)
                +L" D="+std::to_wstring(t->需求节点.值)+L" T="+std::to_wstring(t->节点.值)
                +L" state="+std::to_wstring(static_cast<int>(t->当前状态)));
    } catch (const std::bad_alloc&) { /* 已提交，日志分配失败不重放迁移。 */ }
    out.迁移=新学习迁移结果{满足 ? 新学习迁移状态::未执行已满足:新学习迁移状态::已激活,s,x.任务,x.虚拟存在};
    return out;
} catch (const std::bad_alloc&) {return {S::资源失败,true};}
catch (...) {工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"学习查找",L"核收查找工作异常");}
} // namespace 海中鱼巣
