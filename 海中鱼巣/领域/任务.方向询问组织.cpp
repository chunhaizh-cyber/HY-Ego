#include "任务.学习查找.h"
#include "本能字段询问.运行接口.h"
#include "新_语言类.h"
#include "语言.方向答语.h"
#include "新_动态类.h"
#include "新_存在类.h"
#include "新_特征类.h"
#include <algorithm>
#include "../核心/容错检查.h"
#include "概念_名称关系类.h"
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
#include "../核心/日志系统.h"
#endif

namespace 海中鱼巣 {
namespace {
using S=新学习激活读取状态;
using O=新任务执行组织状态;
using R=新学习查找回执;

bool 同一例证(const 新方向比较读回& a,const 新方向比较读回& b);

bool 同一询问(const R& 前,const R& 后) {
    if (!后.可建方向询问组织() || 前.条件->第三方指代!=后.条件->第三方指代
        || 前.条件->第三方别名!=后.条件->第三方别名 || 前.闭包!=后.闭包 || 前.当前!=后.当前
        || 前.依据->资格.信息->需求.方向!=后.依据->资格.信息->需求.方向
        || 前.条件->询问准备->参数!=后.条件->询问准备->参数) return false;
    return 同一例证(*前.条件->比较,*后.条件->比较);
}

bool 同一例证(const 新方向比较读回& a,const 新方向比较读回& b) {
    const auto& x=a.同窗;
    const auto& y=b.同窗;
    return a.消息==b.消息 && a.含义==b.含义 && a.左方==b.左方 && a.参照==b.参照
        && a.类型==b.类型 && a.单位==b.单位 && a.左值==b.左值 && a.参照值==b.参照值
        && a.比较符号==b.比较符号 && x.临时场景==y.临时场景 && x.直接父==y.直接父
        && x.外设场景==y.外设场景 && x.外部窗口==y.外部窗口 && x.输出队列==y.输出队列
        && x.自我==y.自我 && x.窗口副本==y.窗口副本 && x.标识特征==y.标识特征
        && x.本窗对端==y.本窗对端 && x.关注版本==y.关注版本 && x.读到版本==y.读到版本;
}

bool 同一声明(新方法信息 a,新方法信息 b) {
    a.条件结果组.clear();
    b.条件结果组.clear();
    return a==b;
}
}

bool 新学习查找回执::同一询问来源(const 新学习查找回执& 后) const {
    return 可建方向询问组织() && 同一询问(*this,后);
}

bool 新学习查找回执::可建方向询问组织() const noexcept {
    if (!核同方向取材() || !条件->比较->同窗.关注版本
        || !条件->询问准备->组织来源 || 条件->配对.size()!=1) return false;
    const auto& p=*条件->询问准备;
    return p.来源配对==条件->配对 && p.组织来源==条件->配对.front()
        && 当前->任务节点==定位.来源.T && 当前->需求节点==定位.来源.D;
}

bool 新学习查找回执::核同方向组织(const 新任务方法执行组织& o) const noexcept {
    if (!可建方向询问组织() || !o.节点.值 || o.任务节点!=定位.来源.T
        || o.任务虚拟存在节点!=定位.来源.Vt) return false;
    const auto& m=*条件方法();
    const auto 根=std::ranges::find_if(o.方法作用域组,[&](const auto& 项){
        return 项.来源方法节点==m.节点 && std::ranges::find(o.根方法作用域节点组,项.节点)!=o.根方法作用域节点组.end();
    });
    if (根==o.方法作用域组.end()) return false;
    const auto& 域=*根;
    if (域.来源方法节点!=m.节点
        || 域.来源方法虚拟存在节点!=m.方法虚拟存在节点 || 域.作用域!=m.作用域
        || 域.实现方式!=m.实现方式 || 域.来源执行分支组!=m.执行分支组
        || 域.参数要求组.size()!=m.参数规格组.size() || 域.配对要求组.size()!=1) return false;
    for (size_t i=0;i<m.参数规格组.size();++i)
        if (域.参数要求组[i].规格!=m.参数规格组[i]) return false;
    const auto& q=域.配对要求组.front();
    const auto& a=m.条件结果组.front();
    return q.来源配对节点==a.配对节点 && q.来源条件节点==a.条件节点
        && q.来源结果节点==a.结果节点 && q.条件==a.条件 && q.结果==a.结果
        && q.线性关系组==a.线性关系组 && q.来源执行分支节点组==a.来源执行分支节点组;
}

std::shared_ptr<const 新学习查找回执> 新_任务类::读取方向询问票据(
    std::uint64_t n,const 新学习查找定位& p,const 新方向组织票& 票,
    std::stop_token 停) noexcept try {
    auto r=std::shared_ptr<R>(new R);
    r->工作号=n;
    r->定位=p;
    try {
        const auto& 原=票.查找;
        if (!原 || !n || 票.工作号!=n || p.来源.子项 || p.检查票 || p.等待依据
            || p.用途!=新学习查找用途::检查条件
            || 原->工作号!=p.原查找号 || 原->判断!=新学习查找判断::已发表
            || 原->状态!=S::已读取 || 原->定位.来源!=p.来源 || !原->依据 || !原->依据->资格.信息
            || 原->依据->资格.信息->需求.子项 || 原->召回.候选材料节点!=p.当前材料
            || 原->闭包.empty()) throw S::输入不合法;
        取学习查找材料(*r,停);
        r->状态=S::已读取;
        if (r->判断!=新学习查找判断::条件已核 || !r->条件) return r;
        if (原->当前!=r->当前 || 原->依据->资格.信息->需求.方向!=r->依据->资格.信息->需求.方向)
            throw S::需重读;
        for (const auto& m:原->闭包) {
            const auto i=std::ranges::find(r->闭包,m.节点,&新方法信息::节点);
            if (i==r->闭包.end() || (m.节点==r->条件->方法 ? !同一声明(m,*i) : m!=*i)) throw S::需重读;
        }
        const auto 核=采用学习查找回执(n,*r,停);
        if (核.状态!=S::已读取) throw 核.状态;
        if (停.stop_requested()) throw S::已停止;
        if (票.已用.test_and_set()) throw S::需重读;
    } catch (S s) { r->状态=s; }
    return r;
} catch (const std::bad_alloc&) { return {}; }
catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"方向询问组织",L"检查询问执行组织时发生异常"); }
bool 新学习查找回执::核同方向筹办(const 新任务方法执行组织& o,
    const 新任务治理条件筹办结果& b,const 新任务方法选择结果& s) const noexcept {
    if (!核同方向组织(o) || s.任务节点!=o.任务节点 || b.任务节点!=o.任务节点
        || s.状态!=新任务方法选择状态::已选定 || s.保证满足目标 || !s.本能采用
        || b.状态!=新任务治理条件筹办状态::已完成 || !b.候选已完整核验
        || b.候选材料节点!=定位.当前材料 || b.方法选择状态!=s.状态) return false;
    const auto& p=*条件->询问准备;
    const auto& a=*s.本能采用;
    const auto 项=std::ranges::find_if(b.方法筹办组,[&](const auto& i){return i.方法节点==条件->方法;});
    if (项==b.方法筹办组.end()) return false;
    const auto& m=*项;
    const auto 根=std::ranges::find_if(o.方法作用域组,[&](const auto& i){return i.节点==m.方法作用域节点;});
    if (根==o.方法作用域组.end() || 根->来源方法节点!=条件->方法
        || std::ranges::find(o.根方法作用域节点组,根->节点)==o.根方法作用域节点组.end()
        || 根->配对要求组.size()!=1) return false;
    const auto& 域=*根;
    const auto& 需=域.配对要求组.front();
    if (a.定位!=新任务本能采用定位{o.节点,域.节点,需.节点}
        || a.来源方法节点!=条件->方法 || a.执行分支节点!=p.分支
        || a.来源配对节点!=需.来源配对节点 || a.来源条件节点!=需.来源条件节点
        || a.来源结果节点!=需.来源结果节点 || a.原始条件!=需.条件 || a.结果!=需.结果
        || a.来源执行分支节点组!=需.来源执行分支节点组 || a.参数要求组!=条件方法()->参数规格组
        || s.方法节点!=a.来源方法节点 || s.执行分支节点!=p.分支 || s.配对节点!=a.来源配对节点
        || s.条件节点!=a.来源条件节点 || s.结果节点!=a.来源结果节点
        || m.状态!=新任务候选方法筹办状态::条件具备 || m.方法节点!=a.来源方法节点
        || m.方法作用域节点!=域.节点 || m.条件结果组.size()!=1
        || m.条件结果组!=s.条件核验组 || a.参数绑定组.size()!=p.参数.size()
        || m.参数绑定组!=a.参数绑定组 || s.参数绑定组!=a.参数绑定组) return false;
    for (size_t i=0;i<p.参数.size();++i)
        if (a.参数绑定组[i].有序引用!=p.参数[i]) return false;
    const auto& c=m.条件结果组.front();
    return c.状态==新任务方法条件项核验状态::具备 && c.执行要求定位==a.定位
        && c.配对节点==a.来源配对节点 && c.条件节点==a.来源条件节点
        && c.结果节点==a.来源结果节点 && c.执行分支节点==p.分支;
}

// 仅拟定本次可询问的对象。例证中的数值和比较符号不决定词义，也不作为回答。
std::optional<正式表达需求> 新学习查找回执::拟定方向询问(const 新任务方法执行组织& o,
    const 新任务治理条件筹办结果& b,const 新任务方法选择结果& s,
    std::optional<新任务结果获取方案>& 方案) const {
    方案.reset();
    if (!核同方向筹办(o,b,s)) return {};
    auto e=方向询问定义();
    if (!e || !核同方向询问(*e,*s.本能采用)) return {};
    方案=新任务结果获取方案::方向询问(定位.来源.D);
    return e;
}

std::optional<正式表达需求> 新学习查找回执::方向询问定义() const noexcept {
    if (!可建方向询问组织()) return {};
    const auto& k=定位.本次来源();
    const auto& x=*依据->资格.信息;
    const auto& n=x.需求.方向;
    const auto& u=*条件->比较;
    const auto& w=u.同窗;
    const auto i=std::ranges::find(x.已承接来源,k.来源序号,&新学习承接定位::来源序号);
    if (i==x.已承接来源.end() || i->步骤!=k.步骤 || i->交接号!=k.交接号
        || k.D!=定位.来源.D || k.T!=定位.来源.T || k.Vt!=定位.来源.Vt
        || i->来源.方向!=n || i->来源.原消息!=u.消息 || i->来源.阶段!=u.含义
        || i->来源.原窗!=w.外部窗口 || i->来源.受话者!=w.自我 || i->来源.说话者!=w.本窗对端
        || w.自我!=x.需求.自我 || w.关注版本->load()!=w.读到版本) return {};
    if (条件方法()->参数规格组.size()!=3 || 条件->询问准备->参数[0].信息节点!=k.D) return {};
    正式表达需求 e;
    e.表达对象=正式表达名称方向{k.T,x.需求.词条,n ? n->比较概念 : 稳定编码{},
        u.消息,u.含义,w.临时场景,u.左方,u.参照,u.类型,u.单位,x.所求.特征类型};
    e.说话者={新指称类别::存在,w.自我,{}};
    e.受话者={新指称类别::存在,w.本窗对端,{}};
    e.成文参数={n ? n->语言 : x.所求.适用范围,w.外部窗口,w.外设场景,条件->第三方指代,条件->第三方别名};
    e.来源关联={k.D,条件->方法,{}};
    if (!新_语言类::核名称方向表达定义(e)) return {};
    return e;
}

bool 新学习查找回执::核同方向询问(const 正式表达需求& e,const 新任务本能采用材料& a) const noexcept {
    const auto 定义=方向询问定义();
    if (!定义 || *定义!=e) return false;
    const auto& p=*条件->询问准备;
    const auto& m=*条件方法();
    if (m.条件结果组.size()!=1 || a.任务成员绑定 || a.来源方法节点!=条件->方法
        || a.执行分支节点!=p.分支 || a.参数要求组!=m.参数规格组
        || a.参数绑定组.size()!=p.参数.size()) return false;
    const auto& q=m.条件结果组.front();
    if (a.来源配对节点!=q.配对节点 || a.来源条件节点!=q.条件节点 || a.来源结果节点!=q.结果节点
        || a.来源执行分支节点组!=q.来源执行分支节点组 || a.原始条件!=q.条件 || a.结果!=q.结果) return false;
    for (size_t i=0;i<p.参数.size();++i)
        if (a.参数绑定组[i].有序引用!=p.参数[i]) return false;
    return true;
}

新学习激活读取结果 新_任务类::读取方向询问现场(const 新任务信息& t,const R& r,新方向比较读回& 例) const {
    if (!r.可建方向询问组织() || t.节点!=r.定位.来源.T || t.需求节点!=r.定位.来源.D
        || t.任务虚拟存在节点!=r.定位.来源.Vt || t.当前候选方法材料节点!=r.定位.当前材料)
        return {S::关联不符};
    if (!语言分界结果读取_) return {S::依赖未就绪};
    const auto 定义=r.方向询问定义();
    if (!定义 || 定义->来源关联.触发需求节点!=t.需求节点) return {S::需重读};
    const auto 问=语言分界结果读取_->读取学习询问(*定义);
    if (问.状态==新学习询问状态::材料不适用) return {S::依赖未就绪};
    if (问.状态==新学习询问状态::来源冲突) return {S::关联不符};
    if (!问.可发问()) return {S::需重读};
    auto q=读取学习资格内部(t.需求节点,t.节点,{},&r.定位,true);
    if (q.状态!=S::已读取) return q;
    if (!q.信息) return {S::结构不一致};
    const auto& x=*q.信息;
    const auto& 原=*r.依据->资格.信息;
    if (!x.需求.活动 || x.判断!=新学习激活判断::首次目标未满足 || (x.需求.方向 ? !x.方向参数 : !x.名称特征 || x.名称特征!=原.名称特征)
        || x.需求.方向!=原.需求.方向 || x.需求.目标!=原.需求.目标 || x.需求.自我!=原.需求.自我
        || x.需求.记录!=原.需求.记录 || x.实例号!=原.实例号 || x.记录修订!=原.记录修订
        || x.当前状态!=t.当前状态 || x.当前材料!=t.当前候选方法材料节点) return {S::需重读};
    const auto& k=r.定位.本次来源();
    const auto i=std::ranges::find(x.已承接来源,k.来源序号,&新学习承接定位::来源序号);
    const auto j=std::ranges::find(原.已承接来源,k.来源序号,&新学习承接定位::来源序号);
    if (i==x.已承接来源.end() || j==原.已承接来源.end() || i->步骤!=k.步骤
        || i->交接号!=k.交接号 || i->来源!=j->来源) return {S::关联不符};
    if (获取当前候选方法材料(t.节点)!=r.当前) return {S::需重读};
    const auto o=读取任务方法执行组织(t.节点);
    if (o.状态==O::尚未初始化) return {S::依赖未就绪};
    if (o.状态==O::定义前提已变化) return {S::需重读};
    if (o.状态!=O::已读取 || !o.组织 || o.组织->节点!=t.方法执行组织节点
        || !r.核同方向组织(*o.组织)) return {S::关联不符};
    例=r.复查方向比较();
    using G=新方向取材状态;
    switch (例.状态) {
    case G::未装配: return {S::依赖未就绪};
    case G::需重读: return {S::需重读};
    case G::来源不符: return {S::关联不符};
    case G::资源失败: return {S::资源失败};
    case G::无例证: case G::待原窗: return {S::材料未齐};
    case G::已读取: break;
    default: return {S::结构不一致};
    }
    if (!同一例证(*r.条件->比较,例) || !例.同窗.关注版本
        || 例.同窗.关注版本->load()!=例.同窗.读到版本) return {S::需重读};
    if (例.含义保护.empty() || 例.同窗.完整保护.empty()) return {S::结构不一致};
    return q;
}

// 结果阶段不再要求持有 W2 或维持原关注。原动作、X 上的单值引用与语言登记须三方一致。
bool 新_任务类::读取方向询问结果材料(const 新任务执行信息& x,新任务治理结果材料核验结果& r,
    新需求筹办资格结果* 目标) const {
    using M=新任务治理结果材料核验状态;
    const auto D=x.结果获取方案.方向询问需求节点;
    if (!D) return false;
    r={};
    if (!语言分界结果读取_ || !本能动作读取_) {r.状态=M::结构依赖未就绪;return true;}
    if (!x.本能采用 || x.本能采用->参数绑定组.size()!=3 || x.执行服务需求!=D
        || !x.结果获取方案.完整() || !x.实际状态节点组.empty() || !x.动作输出状态节点组.empty())
        return true;
    if (!x.普通动作节点 || !x.方向询问结果节点) {
        if (x.状态==新任务执行状态::执行中) r.状态=M::已接受但仍不足;
        return true;
    }
    const auto E=*x.方向询问结果节点;
    const auto& 语言=*语言分界结果读取_;
    const auto e=语言.读取正式表达需求(E);
    if (!e || e->来源关联.触发需求节点!=D || e->来源关联.触发方法节点!=x.方法节点) return true;
    const auto* 字段=std::get_if<正式表达信息字段>(&e->表达对象);
    const auto& p=x.本能采用->参数绑定组;
    const auto a=本能动作读取_->按来源查询动作(x.节点);
    if (a.状态==新动态操作状态::资源失败) {r.状态=M::资源失败;return true;}
    if (a.状态!=新动态操作状态::已完成 || !a.动作 || a.动作->节点!=x.普通动作节点
        || a.动作->动作来源节点!=x.节点 || a.动作->动作定义节点!=x.方法节点
        || a.动作->动作目标种类!=新动作目标种类::普通存在 || a.动作->动作目标特征节点
        || a.动作->主题存在节点!=e->说话者.节点 || !a.动作->动作时间
        || a.动作->动作时间->语义!=x.开始时间.语义 || a.动作->动作时间->纳秒<x.开始时间.纳秒
        || (x.结束时间 && a.动作->动作时间->纳秒>x.结束时间->纳秒)
        || !p[0].有序引用 || !p[1].有序引用 || !p[2].有序引用 || p[0].有序引用->信息节点!=*D
        || p[1].有序引用->信息节点!=e->说话者.节点 || p[2].有序引用->信息节点!=e->受话者.节点
        || e->受话者.节点!=a.动作->动作目标存在节点) return true;
    if (字段) {
        auto 核=需求服务_.复核筹办资格(*D);
        if (!核.需求 || 核.需求->节点!=*D || 核.需求->目标.引用内容定位!=新需求引用内容定位{字段->定位.信息节点,字段->定位.正式内容路径}
            || !核.当前满足 || 获取执行实例(x.节点)!=x) {
            r.状态=M::任务或执行已变化; return true;
        }
        if (目标) *目标=std::move(核);
        r.状态=M::材料已足够;
        return true;
    }
    if (!新_语言类::核名称方向表达定义(*e) || !语言.读取学习询问(*e).核同原问(E)) return true;
    const auto& n=std::get<正式表达名称方向>(e->表达对象);
    if (n.原任务!=x.任务节点) return true;
    const auto q=读取学习资格内部(*D,x.任务节点,{},nullptr,true,x.节点);
    if (q.状态==S::资源失败) {r.状态=M::资源失败;return true;}
    if (q.状态==S::依赖未就绪) {r.状态=M::结构依赖未就绪;return true;}
    if (q.状态==S::需重读 || q.状态==S::来源不适用 || q.状态==S::材料未齐) {
        r.状态=M::任务或执行已变化;return true;
    }
    if (q.状态!=S::已读取 || !q.信息) return true;
    const auto& l=*q.信息;
    const auto 名=n.首次名称() ? std::nullopt : std::optional{新学习方向定位{n.比较概念,n.词条,e->成文参数.语言节点}};
    if (n.词条!=l.需求.词条 || (n.首次名称() && (l.需求.子项 || l.所求.种类!=新学习缺口::首次名称
        || l.所求.适用范围!=e->成文参数.语言节点))) return true;
    if (!l.需求.活动 || (l.判断!=新学习激活判断::首次目标未满足
        && !(l.当前状态==新任务状态::等待条件 && l.判断==新学习激活判断::目标已满足)) || l.需求.方向!=名
        || l.所求.特征类型!=n.方向类型 || l.需求.自我!=e->说话者.节点
        || !std::ranges::any_of(l.已承接来源,[&](const auto& k){
            const auto& s=k.来源;
            return s.方向==名 && s.原消息==n.原消息 && s.阶段==n.采用含义
                && s.原窗==e->成文参数.交互窗口 && s.说话者==e->受话者.节点 && s.受话者==e->说话者.节点;
        })) return true;
    if (获取执行实例(x.节点)!=x) {r.状态=M::任务或执行已变化;return true;}
    if (目标) {
        auto& d=目标->需求.emplace();
        d.节点=*D; d.目标存在节点=n.词条; d.需求主体存在节点=l.需求.自我;
        d.目标=l.需求.目标; d.权重=l.需求.权重; d.执行域=l.需求.执行域;
        d.活动状态=新需求活动状态::活动;
        const bool 满足=l.判断==新学习激活判断::目标已满足;
        目标->当前满足=新需求当前满足结果{满足 ? 新需求当前满足状态::已满足 : 新需求当前满足状态::当前值不存在,l.名称特征};
        if (满足) {目标->状态=新需求筹办资格状态::目标已满足; r.状态=M::材料已足够;return true;}
        目标->状态=新需求筹办资格状态::允许筹办;
    }
    r.状态=M::材料已足够;
    return true;
}

// 原任务已结束发问动作并在等待。只读原 E 和实际交付，不能借用另一次执行的答据。
void 新_任务类::读取学习问答(新学习查找回执& r,std::stop_token 停) const {
    using M=新任务治理结果材料核验状态;
    using J=新学习查找判断;
    using A=新接收指代调用状态;
    const auto& p=r.定位;
    if (!p.问答 || p.用途!=新学习查找用途::等待复核 || p.等待依据 || p.检查票
        || p.来源.子项 || !p.当前材料 || !p.原查找号 || !r.工作号
        || p.原查找号==r.工作号 || !p.问答->交付工作号 || p.问答->交付工作号==r.工作号)
        throw S::输入不合法;
    if (停.stop_requested()) throw S::已停止;
    if (!语言分界结果读取_) throw S::依赖未就绪;
    const auto& k=p.来源;
    const auto& [X,E,交付号]=*p.问答;
    const auto t=获取任务(k.T);
    if (!t || t->当前状态!=新任务状态::等待条件 || t->任务虚拟存在节点!=k.Vt
        || t->需求节点!=k.D || t->最近执行实例节点!=X || t->当前候选方法材料节点!=p.当前材料)
        throw S::来源不适用;
    const auto x=获取执行实例(X);
    if (!x || x->状态!=新任务执行状态::已评估 || x->任务节点!=k.T
        || x->执行服务需求!=k.D || x->方向询问结果节点!=E || !x->影响评估节点
        || x->结果获取方案.方向询问需求节点!=k.D) throw S::关联不符;
    const auto te=查询表达需求任务(E);
    if (!te || *te==k.T) throw S::关联不符;
    const auto 表达=获取任务(*te);
    if (!表达 || 表达->表达需求节点!=E) throw S::关联不符;
    const auto& 语言=*语言分界结果读取_;
    const auto e=语言.读取正式表达需求(E);
    if (!e || e->来源关联.触发需求节点!=k.D || !语言.读取学习询问(*e).核同原问(E))
        throw S::关联不符;
    auto a=读取名称方向答据(语言,E,*e,停);
    if (停.stop_requested()) throw S::已停止;
    switch (a.状态) {
    case A::未找到:
        r.判断=J::等待本问回答;
        return;
    case A::已完成: break;
    case A::前提已变化: case A::材料未就绪: throw S::需重读;
    case A::资源失败: throw S::资源失败;
    case A::目标保护未装配: throw S::依赖未就绪;
    case A::引用失效: case A::输入拒绝: throw S::关联不符;
    default: throw S::结构不一致;
    }
    if (!a.信息 || a.信息->回答.表达需求!=E || !a.信息->输出.值
        || !a.信息->回答.发送消息.值 || !a.信息->回答.接收消息.值) throw S::结构不一致;
    // 先到答复不能替代原窗收件。未齐时沿正式扫描再读，不另行发问。
    if (!a.信息->窗口收件时间) throw S::材料未齐;
    新任务治理结果材料核验结果 核;
    if (!读取方向询问结果材料(*x,核)) throw S::关联不符;
    switch (核.状态) {
    case M::材料已足够: break;
    case M::资源失败: throw S::资源失败;
    case M::结构依赖未就绪: throw S::依赖未就绪;
    case M::任务或执行已变化: case M::已接受但仍不足: throw S::需重读;
    default: throw S::结构不一致;
    }
    // 回答成立和名称已确认是两项事实。原 W、C 在学习内部采用前仍须能独立读回。
    const auto* n=std::get_if<正式表达名称方向>(&e->表达对象);
    if (!n || !学习名称_) throw S::依赖未就绪;
    if (n->首次名称()!=a.信息->同义概念.has_value()) throw S::关联不符;
    if (!n->首次名称()) {
    const auto 现=学习名称_->读取词义方向保护(n->比较概念,n->词条);
    using C=概念名称关系查询状态;
    if (现.状态==C::资源失败) throw S::资源失败;
    if (现.状态==C::读取漂移 || 现.状态==C::依赖已变化 || 现.状态==C::读取未完成) throw S::需重读;
    if (现.状态!=C::已找到 || 现.类型!=n->方向类型 || 现.完整保护.empty())
        throw S::关联不符;
    if (现.当前值 && *现.当前值!=a.信息->方向) throw S::来源不适用;
#ifdef HY_EGO_DEBUG_LOG_TASK_SCHEDULING
    try {
        (void)调试日志<调试切片::TASK_SCHEDULING>(L"任务领域",L"原问答据与待采用目标",[&]{
            const auto& v=*a.信息;
            return L"T="+std::to_wstring(k.T.值)+L" D="+std::to_wstring(k.D.值)+L" E="+std::to_wstring(E.值)
                +L" send="+std::to_wstring(v.回答.发送消息.值)+L" recv="+std::to_wstring(v.回答.接收消息.值)
                +L" answer="+std::to_wstring(v.回答.节点.值)+L" W="+std::to_wstring(n->词条.值)+L" C="+std::to_wstring(n->比较概念.值)
                +L" answerSign="+std::to_wstring(v.方向)+L" named="+std::to_wstring(现.当前值.has_value());
        });
    } catch (...) {}
#endif
    }
    if (停.stop_requested()) throw S::已停止;
    if (获取任务(k.T)!=t || 查询表达需求任务(E)!=te) throw S::需重读;
    r.本问答据=std::make_shared<const 新名称方向答据>(std::move(*a.信息));
    r.判断=J::已核本问回答;
}

新需求筹办资格结果 新_任务类::读取方向询问执行目标(稳定编码 T,稳定编码 D,稳定编码 X) const {
    新需求筹办资格结果 r;
    新任务治理结果材料核验结果 m;
    const auto x=获取执行实例(X);
    if (!x || x->任务节点!=T || x->执行服务需求!=D || !读取方向询问结果材料(*x,m,&r))
        r.状态=新需求筹办资格状态::结构不一致;
    else if (m.状态==新任务治理结果材料核验状态::资源失败) throw std::bad_alloc{};
    else if (m.状态!=新任务治理结果材料核验状态::材料已足够)
        r.状态=m.状态==新任务治理结果材料核验状态::任务或执行已变化
            ? 新需求筹办资格状态::材料已变化 : 新需求筹办资格状态::结构不一致;
    return r;
}
} // namespace 海中鱼巣
