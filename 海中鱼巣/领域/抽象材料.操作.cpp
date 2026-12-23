#include "抽象材料.操作.h"
#include "新_方法类.h"
#include "新_任务类.h"
#include "../适配/适配器.UTC时钟.h"
#include "../业务/模拟学习.服务.h"
#include "新_模拟世界类.h"
#include "世界挂接.全局根.h"
#include "../业务/新_世界树类.h"
#include <set>
#include <stdexcept>
#include <algorithm>

namespace 海中鱼巣 {
extern thread_local int 模拟样例拒绝行;
namespace {
新状态强时间 实际时间() {
    auto t=UTC时钟适配器{}.读取当前UTC时间证据_v1({});
    if(!t.成功())throw std::runtime_error("material clock");
    return {新状态时间语义::实例绝对UTC,t.证据->UTC纳秒};
}
using O=材料操作;
using P=材料进展;
constexpr std::array 名称={"有序取项","单项标记","单项对应","合并引用","终项取材"};
void 核(bool ok,const char* why) { if(!ok) throw std::logic_error(why); }
void 核原文(新世界事实服务引用& env,const 材料出现& x) {
    const auto r=env.语言服务.读取材料范围原文(x.范围,env.特征值服务);
    核(r.信息&&x.起<x.止&&x.止<=r.信息->范围UTF8原文.size()
        &&r.信息->范围UTF8原文.substr(x.起,x.止-x.起)==x.原文,"material span disagrees with owner");
}
}

std::array<新方法信息,5> 抽象材料加工::确保登记(新_方法类& m,新世界事实服务引用& env) {
    const auto root=env.存在概念服务.读取存在根概念保护();
    核(root.状态==正式概念读取状态::已读取 && root.信息 && !root.完整保护组.empty(),"material EC root");
    const auto E=root.信息->节点;
    // 正式特征表示这一次步骤的交付状态。实际材料引用和位置仅在当次上下文解释。
    特征概念定义 def;
    def.材料类型=特征概念材料物理类型::I64标量;
    def.值域=std::vector<特征概念I64闭区间>{{0,15}};
    def.比较规则=特征概念比较规则::I64数值;
    def.聚合规则=特征概念聚合规则::不自动聚合;
    稳定编码 F{};
    for(auto name:名称) {
        const auto r=m.查询本能登记(name);
        if(r.状态==新方法操作状态::方法不存在)continue;
        核(r.状态==新方法操作状态::已找到&&r.方法节点,"operation lookup");
        const auto actual=m.获取方法(*r.方法节点).value();
        核(actual.登记结果组.size()==1,"operation result identity");
        const auto id=actual.登记结果组.front().特征类型概念节点;
        核(!F.值||F==id,"conflicting operation result roots");
        F=id;
    }
    if(!F.值)F=env.特征概念服务.建立或取得特征概念(def,env.特征值服务);
    const auto protectedType=env.特征概念服务.读取特征概念定义保护(F);
    核(protectedType.信息&&!protectedType.前提已变化&&!protectedType.预期节点组.empty()
        &&protectedType.信息->类型根==F,"operation result protection");
    const auto& t=protectedType.信息->定义;
    核(t.节点==F&&t.材料类型==def.材料类型&&t.单位==def.单位&&t.值域==def.值域
        &&t.比较规则==def.比较规则&&t.聚合规则==def.聚合规则,"operation result definition");
    核(F.值!=0,"material progress FC");
    std::array<新方法信息,5> out;
    std::set<稳定编码> seen;
    for(std::size_t i=0;i<名称.size();++i) {
        using T=新方法参数信息类型;
        新方法知识建立请求 q;
        q.行为=新方法行为::改变;
        q.方法头.作用存在概念组={E};
        q.方法头.涉及特征类型概念组={F};
        q.方法头.可能结果概念组={F};
        q.登记结果组={{1,{},F}};
        std::vector<新方法有序参数规格> args={{1,T::存在,E,{F},0},{2,T::特征,F,{},1},{3,T::存在,E,{},0}};
        if(i==std::size_t(O::合并引用))args.push_back({4,T::存在,E,{},0});
        // 末位是这次实际操作者，不能把输入材料或工作目标当成动作主体。
        args.push_back({std::uint32_t(args.size()+1),T::存在,E,{},0});
        for(const auto& a:args)q.参数规格组.emplace_back().有序规格=a;
        const auto old=m.查询本能登记(名称[i]);
        if(old.方法节点) {
            const auto prior=m.获取方法(*old.方法节点).value();
            核(prior.方法头==q.方法头&&prior.参数规格组==q.参数规格组&&prior.登记结果组==q.登记结果组,
                "operation formal declaration differs");
        }
        const auto result=old.方法节点 ? old : m.确保本能方法登记(名称[i],q);
        const auto id=m.查询本能登记(名称[i]).方法节点;
        if(!id||id!=result.方法节点)throw std::logic_error("material registration "+std::to_string(i)+" status="+std::to_string(int(result.状态)));
        const auto read=m.读取方法执行结构闭包({*id});
        核(read.状态==新_方法类::执行结构读取状态::已读取&&!read.完整保护组.empty()&&read.方法组.size()==1,"method closure");
        const auto& x=read.方法组.front();
        核(x.节点==*id && seen.insert(*id).second && x.方法头节点.值 && x.方法虚拟存在节点.值
            && x.方法头==q.方法头 && x.行为==q.行为 && x.本能函数登记名==名称[i] && x.登记结果组==q.登记结果组
            && x.作用域==q.作用域 && x.实现方式==q.实现方式 && !x.初始必要条件 && x.执行分支组.empty()
            && x.初始模拟关系组.empty() && x.初始模拟输入方案组.empty() && x.初始模拟事件参数组.empty()
            && x.参数规格组.size()==args.size() && x.启用状态==新方法启用状态::启用,"method independent read");
        for(std::size_t j=0;j<args.size();++j)核(x.参数规格组[j].有序规格==args[j],"method input");
        out[i]=x;
    }
    return out;
}

struct 抽象材料加工::工作 final {
    struct 组数据 final {
        材料出现 原始;
        std::size_t 角色{},游标{};
        std::vector<稳定编码> 成员;
        std::vector<std::pair<稳定编码,材料出现>> 对应;
        bool 合并{},封口{};
    };
    新_方法类& 方法;
    新世界事实服务引用& env;
    const 动作方法定义只读提供者& 投影;
    新_场景类& 视图;
    稳定编码 场景,依据;
    std::vector<材料出现> 顺序;
    std::optional<材料出现> 空项;
    std::array<新方法信息,5> 登记;
    std::map<稳定编码,组数据> 组;
    std::vector<std::shared_ptr<新_模拟世界类>> 样例;
    struct 调用材料 {
        O op;
        稳定编码 左;
        std::optional<稳定编码> 右;
        const 方法参数场景* 参数;
        材料步骤读据 out;
        组数据 结果;
    };
    模拟学习服务* 学习{};
    // 只投影操作实际读取的前态。工作组与序列均有未处理项时，不预判会得到哪个值。
    std::int64_t 前态(O op,const 组数据& g) const {
        std::int64_t bits=8;
        if(op==O::有序取项 && g.游标<顺序.size())bits|=1;
        if(op==O::单项标记 && g.成员.size()<g.游标)bits|=1;
        if(op==O::单项对应) {
            if(g.对应.size()<g.成员.size())bits|=1;
            if(g.对应.size()<顺序.size())bits|=2;
        }
        if(op==O::终项取材 && !g.对应.empty())bits|=1;
        if(op==O::终项取材 && g.对应.empty() && 空项)bits|=2;
        return bits;
    }
    稳定编码 现实{},外设{},X{},主体{},操作{};
    调用材料* 当前{};
    bool 故障{};
    void 核归属() const {
        const auto root=新_全局根类::查询世界根(世界类型登记键::抽象);
        const auto read=视图.读取指定场景范围保护(场景);
        核(root && !read.完整保护.empty() && read.范围.状态==新场景范围成员读取状态::已完成
            && read.范围.直接父场景节点==root,"abstract workspace");
    }
};
抽象材料加工::抽象材料加工(新_方法类& m,新世界事实服务引用& env,const 动作方法定义只读提供者& d,
        新_场景类& v,稳定编码 scene,稳定编码 unit,std::vector<材料出现> order,std::optional<材料出现> empty)
    : 数据_(new 工作{m,env,d,v,scene,unit,std::move(order),std::move(empty)}) {
    auto& w=*数据_;
    w.核归属();
    核(!w.顺序.empty() && env.存在概念服务.获取存在概念(unit).has_value(),"missing sequence or unit");
    std::size_t end=0;
    for(const auto& x:w.顺序) {
        核原文(env,x);
        核(x.范围==w.顺序.front().范围&&x.起>=end,"unordered positions");
        end=x.止;
    }
    if(w.空项)核原文(env,*w.空项);
    w.登记=确保登记(m,env);
}
抽象材料加工::~抽象材料加工() {
    if(当前执行_==this)当前执行_=nullptr;
}
void 抽象材料加工::绑定本次操作(稳定编码 op) {
    auto& w=*数据_;
    w.核归属();
    核(!当前执行_&&!w.学习&&!w.当前&&!w.故障&&op.值&&!w.组.empty(),"material scope");
    w.操作=op;
    当前执行_=this;
}
bool 抽象材料加工::本次已装配(稳定编码 op,const std::vector<新方法信息>& graph) {
    if(!当前执行_||graph.empty())return false;
    const auto& w=*当前执行_->数据_;
    if(w.故障||w.操作!=op)return false;
    for(const auto& m:graph) {
        if(m.启用状态!=新方法启用状态::启用||m.来源方法节点||m.实例根节点)return false;
        if(m.实现方式==新方法实现方式::组合)continue;
        const auto it=std::ranges::find(w.登记,m.节点,&新方法信息::节点);
        if(it==w.登记.end()||!m.本能函数登记名||it->本能函数登记名!=m.本能函数登记名||
            it->参数规格组!=m.参数规格组||新_本能函数管理类::检查可用(*m.本能函数登记名)!=新本能函数可用状态::可调用)return false;
    }
    return true;
}
void 抽象材料加工::使用模拟学习(模拟学习服务& s) {
    核(&s.方法_==&数据_->方法&&!数据_->当前&&数据_->样例.empty(),"learning owner");
    数据_->学习=&s;
}

稳定编码 抽象材料加工::新组(const 材料出现& x,std::size_t role) {
    auto& w=*数据_;
    w.核归属();
    核原文(w.env,x);
    for(const auto& [key,g]:w.组)if(g.原始==x && g.角色==role)return key;
    const auto id=w.视图.建立场景(w.场景).场景节点.value();
    w.组.emplace(id,工作::组数据{x,role});
    return id;
}

void 抽象材料加工::绑定已有成员(稳定编码 id,稳定编码 source,const std::vector<稳定编码>& items) {
    auto& w=*数据_;
    auto& g=w.组.at(id);
    const auto root=w.视图.读取指定场景范围保护(w.场景);
    const auto& r=root.范围;
    const auto it=std::ranges::find(r.场景成员组,source,&新场景范围成员项::场景节点);
    核(!w.当前&&!w.故障&&!g.封口&&!g.合并&&!g.游标&&!items.empty()&&
        !root.完整保护.empty()&&r.状态==新场景范围成员读取状态::已完成&&it!=r.场景成员组.end()
        &&std::is_permutation(items.begin(),items.end(),it->直接成员存在组.begin(),it->直接成员存在组.end())
        &&std::set<稳定编码>(items.begin(),items.end()).size()==items.size(),"input occurrence group");
    g.成员=items;
    g.游标=items.size();
    g.合并=true;
}

template<材料操作 op> 新本能函数本次条件结果对 抽象材料加工::入口(const 方法参数场景& s) noexcept {
    新本能函数本次条件结果对 r;
    using S=新本能函数执行状态;
    using A=新本能函数动作阶段;
    auto& res=r.结果;
    auto* world=s.用途()==新方法参数场景用途::模拟 ? dynamic_cast<新_模拟世界类*>(s.获取模拟运行接口()) : nullptr;
    auto* owner=world ? world->当次加工_ : (s.用途()==新方法参数场景用途::执行 ? 当前执行_ : nullptr);
    if(!owner){res.状态=S::依赖未装配;return r;}
    auto& w=*owner->数据_;
    auto* c=w.当前;
    if(!c||w.故障||c->参数!=&s||op!=c->op||c->out.动作.值||w.登记.at(std::size_t(op)).节点!=s.方法节点())return r;
    try {
        std::uint32_t actor=4;
        if constexpr(op==O::合并引用)actor=5;
        if(s.全部角色绑定().size()!=actor||(world&&!world->核验模拟参数(s.方法节点(),s.全部角色绑定())))return r;
        w.核归属();
        auto& g=c->结果;
        auto& out=c->out;
        out.方法=s.方法节点();
        if(world)out.调用=world->读取当前调用身份().调用节点;
        out.特征=s.查询参数(2)->信息节点;
        r.条件.执行分支节点=s.执行分支节点();
        for(const auto& x:s.全部角色绑定()) {
            auto& y=r.条件.参数角色组.emplace_back();
            y.有序引用=x.有序引用;
            y.世界场景节点=x.世界场景节点;
            if(x.有序引用->信息类型==新方法参数信息类型::特征) {
                const auto pre=s.读取绑定特征(out.特征);
                if(!pre||pre->当前值!=新特征准确值{w.前态(op,g)})return r;
                y.实际特征组.push_back({pre->节点,pre->当前值});
            }
        }
        out.进展=P::已交付;
        if constexpr(op==O::有序取项) {
            if(g.封口||g.合并||g.游标!=g.成员.size())return r;
            if(g.游标==w.顺序.size())out.进展=P::处理完毕;
            else out.取得=w.顺序.at(g.游标++);
        } else if constexpr(op==O::单项标记) {
            if(g.封口||g.合并||!g.游标||g.成员.size()>g.游标)return r;
            out.取得=w.顺序.at(g.游标-1);
        } else if constexpr(op==O::合并引用) {
            const auto& b=w.组.at(c->右.value());
            if(c->左==c->右||g.游标!=g.成员.size()||b.游标!=b.成员.size()
                ||!g.对应.empty()||!b.对应.empty())return r;
            std::set<稳定编码> unique(g.成员.begin(),g.成员.end());
            for(auto id:b.成员)if(!unique.insert(id).second)return r;
            g.成员.insert(g.成员.end(),b.成员.begin(),b.成员.end());
            g.游标=g.成员.size();
            g.合并=true;
        } else if constexpr(op==O::单项对应) {
            if(g.游标!=g.成员.size())return r;
            g.封口=true;
            const auto next=g.对应.size();
            if(next==g.成员.size())out.进展=P::处理完毕;
            else if(next==w.顺序.size())out.进展=P::对应不足;
            else {
                out.取得=w.顺序.at(next);
                g.对应.emplace_back(g.成员.at(next),*out.取得);
            }
        } else if constexpr(op==O::终项取材) {
            if(!g.封口||g.对应.size()!=g.成员.size())return r;
            for(std::size_t i=0;i<g.对应.size();++i)
                if(g.对应[i].first!=g.成员[i]||g.对应[i].second!=w.顺序.at(i))return r;
            if(!g.对应.empty())out.取得=g.对应.back().second;
            else if(w.空项)out.取得=w.空项;
            else out.进展=P::缺空项;
        }
        if(out.取得)核原文(w.env,*out.取得);
        res.动作阶段=A::已进入动作;
        if(world)out.动作=world->建立参数动作(s,{actor,1,2});
        else {
            const auto a=w.env.动态服务.建立动作动态({w.主体,s.方法节点(),out.调用,
                s.查询参数(1)->信息节点,out.特征,实际时间()});
            if(!a.动态节点)throw std::logic_error("step action "+std::to_string(int(a.状态)));
            out.动作=*a.动态节点;
            核(w.env.场景服务.添加动态(w.现实,out.动作)==新场景操作状态::已完成,"step action attachment");
        }
        核(out.动作.值!=0,"missing material action");
        res.动作动态节点=out.动作;
        if constexpr(op==O::单项标记) {
            // 每个独立模拟样例的工作目标是新的局部 E。已交付的位置不再次取用该 E。
            if(g.成员.size()<g.游标)g.成员.push_back(s.查询参数(1)->信息节点);
        }
        out.成员=g.成员;
        out.对应=g.对应;
        if(world)world->提交材料进展(s,out.动作,std::int64_t(out.进展));
        else {
            const auto posted=w.视图.更新场景内存在特征值(w.场景,s.查询参数(1)->信息节点,
                out.特征,新特征准确值{std::int64_t(out.进展)},实际时间());
            核(posted.状态节点.has_value(),"missing step state");
        }
        res.建议观察特征节点组={out.特征};
        res.状态=S::已按合同返回;
        res.动作阶段=A::已按函数合同返回;
        res.结果取得状态=新本能函数结果取得状态::已取得;
        return r;
    } catch(const std::bad_alloc&) {res.状态=S::资源失败;}
      catch(const std::exception& e) { std::fprintf(stderr,"material step: %s\n",e.what()); res.状态=S::内部错误; }
      catch(...) {res.状态=S::内部错误;}
    if(res.动作阶段!=A::未进入动作){res.状态=S::动作结果未知;res.动作阶段=A::结果未知;w.故障=true;}
    return r;
}
新本能函数登记状态 抽象材料加工::登记函数() noexcept {
    using S=新本能函数登记状态;
    constexpr 新本能函数 f[]={入口<O::有序取项>,入口<O::单项标记>,入口<O::单项对应>,入口<O::合并引用>,入口<O::终项取材>};
    bool changed=false;
    for(std::size_t i=0;i<名称.size();++i){
        const auto st=新_本能函数管理类::登记(名称[i],f[i]);
        if(st==S::已登记)changed=true;
        else if(st!=S::精确重复)return st;
    }
    return changed?S::已登记:S::精确重复;
}

// 仅按正式方法闭包调用。内部回边每次须有新的工作材料进度，不能把调用层级当步骤号。
材料步骤读据 抽象材料加工::按闭包调用(稳定编码 root,const std::vector<稳定编码>& inputs,
    const 新教学精确配对& query,std::int64_t prestate,std::vector<材料步骤读据>& history) {
    auto& w=*数据_;
    const auto graph=w.方法.读取方法执行结构闭包({root});
    核(!w.学习&&history.empty()&&新_方法类::组合调用结构闭合(graph),"material execution closure");
    using ID=稳定编码;
    using 参数=std::vector<ID>;
    auto resolve=[&](ID id)->const 新方法信息& {
        const auto it=std::ranges::find(graph.方法组,id,&新方法信息::节点);
        核(it!=graph.方法组.end(),"callee outside closure");
        return *it;
    };
    // 仅限本次已获准的根方法、实际题面与已核课源。子调用及有过程要求的任务不走投影。
    const auto& method=resolve(root);
    核(w.X.值&&method.实现方式==新方法实现方式::组合&&method.启用状态==新方法启用状态::启用
        &&query.量类型==w.依据&&query.输入.size()==inputs.size()&&query.输出.取值.empty()
        &&query.输出.角色.值&&query.父配对.值,"invalid projection scope");
    for(std::size_t i=0;i<inputs.size();++i) {
        const auto& g=w.组.at(inputs[i]);
        const auto& role=query.输入.at(g.角色);
        核原文(w.env,g.原始);
        核(role.实参位置==static_cast<std::int64_t>(i+3)&&role.取值==g.原始.原文&&
            role.起字节==static_cast<std::int64_t>(g.原始.起)&&g.成员.empty()&&!g.游标,"unbound question role");
    }
    const 新教学配对信息* hit=nullptr;
    for(const auto& entry:method.教学细分组) {
        const auto& d=entry.定义;
        if(!d.同条件(query))continue;
        核(!hit&&d.输出.角色==query.输出.角色&&d.定义范围==query.定义范围
            &&d.原消息==query.原消息&&d.示范范围==query.示范范围,"ambiguous or stale teaching evidence");
        hit=&entry;
    }
    auto occurrence=[&](const 新教学角色取值& v) {
        const auto start=static_cast<std::size_t>(v.起字节);
        const 材料出现 x{query.示范范围,start,start+v.取值.size(),v.取值};
        核原文(w.env,x);
        return x;
    };
    if(!hit) {
        // 未覆盖的输入才需要按所教对应展开工作材料。模拟只准备输入，不能提供所求输出。
        for(const auto group:inputs) {
            const auto value=w.组.at(group).原始.原文;
            if(w.空项&&value==w.空项->原文)continue;
            for(;;) {
                const auto pos=模拟一步(O::有序取项,group);
                核(pos.取得.has_value(),"input outside the learned sequence");
                const auto unit=模拟一步(O::单项标记,group);
                核(unit.取得==pos.取得&&!unit.成员.empty(),"input mapping changed");
                if(pos.取得->原文==value)break;
            }
        }
    }
    auto run=[&](auto&& call,ID id,参数 args)->材料步骤读据 {
        const auto& m=resolve(id);
        核(args.size()==m.参数规格组.size()&&args.size()>=4,"material roles");
        for(std::size_t i=2;i+1<args.size();++i)核(w.组.contains(args[i]),"missing bound material");
        std::int64_t before=0;
        材料步骤读据 result;
        if(id==root&&hit) {
            for(const auto& input:hit->定义.输入)(void)occurrence(input);
            result.取得=occurrence(hit->定义.输出);
            核((w.空项&&result.取得->原文==w.空项->原文)||
                std::ranges::count(w.顺序,result.取得->原文,&材料出现::原文)==1,"output outside the learned sequence");
            result.方法=id;
            before=prestate;
            result.进展=P::已交付;
        } else if(m.实现方式==新方法实现方式::本能) {
            const auto it=std::ranges::find(w.登记,id,&新方法信息::节点);
            核(it!=w.登记.end(),"unavailable material operation");
            auto op=O(it-w.登记.begin());
            before=w.前态(op,w.组.at(args.at(2)));
            result=执行一步(op,args[2],args.size()==5 ? std::optional<ID>{args[3]} : std::nullopt);
            核(result.方法==m.节点&&result.动作.值&&result.调用.值,"unproven operation");
        } else {
            auto step=m.组合入口步骤节点.value();
            std::set<std::tuple<ID,参数,std::size_t,std::size_t>> seen;
            for(;;) {
                const auto it=std::ranges::find(m.组合步骤组,step,&新方法组合步骤信息::步骤节点);
                核(it!=m.组合步骤组.end(),"invalid entry");
                const auto& s=*it;
                参数 child;
                for(auto pos:s.外参位置)child.push_back(args.at(pos-1));
                const auto& group=w.组.at(child.at(2));
                核(seen.emplace(step,child,group.游标,group.对应.size()).second,"no progress");
                auto r=call(call,s.调用方法节点,child);
                if(seen.size()==1)before=r.操作前态;
                const 新方法结果转移信息* next=nullptr;
                for(const auto& t:m.结果转移组)if(t.当前步骤节点==step&&t.当前结果节点==r.结果节点) {
                    核(!next&&!t.匹配结果概念节点,"ambiguous transition");
                    next=&t;
                }
                result=r;
                if(!next)break;
                args.at(s.外参位置.at(2)-1)=r.结果组;
                step=next->下一步骤节点;
            }
            result.方法=id;
            result.调用={};
            result.动作={};
        }
        result.操作前态=before;
        result.配对={};result.结果节点={};
        for(const auto& p:m.条件结果组) {
            const auto& pre=p.条件.条件项组;
            const auto& post=p.结果.结果项组;
            核(pre.size()==args.size()&&post.size()==1&&post.front().参数序号==2&&
                p.条件.参数关系组.empty()&&p.条件.场景事实限定组.empty()&&
                p.结果.参数关系组.empty()&&p.结果.场景事实限定组.empty()&&p.线性关系组.empty(),"unsupported pair");
            const auto a=std::ranges::find(pre,2u,&新方法条件项定义::参数序号);
            const auto b=std::int64_t(result.进展);
            if(a==pre.end()||a->精确数值域!=特征概念I64闭区间{before,before}||
                post.front().精确数值域!=特征概念I64闭区间{b,b})continue;
            核(!result.配对.值,"overlapping observed pairs");
            result.配对=p.配对节点;
            result.结果节点=p.结果节点;
        }
        核(result.配对.值&&result.结果节点.值,"unconfirmed result");
        history.push_back(result);
        return result;
    };
    参数 args(2);
    args.insert(args.end(),inputs.begin(),inputs.end());
    args.push_back({});
    auto r=run(run,root,args);
    const auto after=w.方法.读取方法执行结构闭包({root});
    核(新_方法类::组合调用结构闭合(after)&&after.方法组==graph.方法组,"changed method closure");
    return r;
}

材料步骤读据 抽象材料加工::执行一步(O op,稳定编码 left,std::optional<稳定编码> right) {
    auto& w=*数据_;
    w.核归属();
    const auto& m=w.登记.at(std::size_t(op));
    核(当前执行_==this&&!w.故障&&!w.当前&&w.X.值&&w.组.contains(left)
        &&(op==O::合并引用)==right.has_value(),"step scope");
    const auto ft=m.登记结果组.at(0).特征类型概念节点;
    const auto pre=w.前态(op,w.组.at(left));
    const auto obj=w.视图.建立成员存在(w.场景,{{},{{ft,pre}}},实际时间());
    const auto E=obj.存在节点.value();
    const auto F=w.env.存在服务.获取存在(E).value().特征节点组.at(0);
    std::vector<稳定编码> values={E,F,left};
    if(right)values.push_back(*right);
    values.push_back(w.主体);
    std::vector<新方法参数角色绑定> bindings;
    for(const auto& a:m.参数规格组) {
        const auto& spec=a.有序规格.value();
        bindings.emplace_back().有序引用=新方法有序参数引用{spec.序号,spec.信息类型,values.at(spec.序号-1)};
    }
    const auto ctx=w.方法.建立参数场景(m.节点,bindings);
    if(!ctx.参数场景)throw std::logic_error("step context "+std::to_string(int(ctx.状态)));
    const auto id=w.方法.建立直接调用身份(m.节点,bindings,w.现实,w.外设);
    工作::调用材料 step{op,left,right,ctx.参数场景.get(),{},w.组.at(left)};
    step.out.调用=id.节点;
    w.当前=&step;
    const auto r=w.方法.调用本能函数(m.节点,*ctx.参数场景);
    w.当前=nullptr;
    const auto& out=step.out;
    核(r.本次条件结果对&&r.本次条件结果对->结果.状态==新本能函数执行状态::已按合同返回
        &&out.动作.值&&r.本次条件结果对->结果.动作动态节点==out.动作,"failed step");
    w.方法.绑定直接调用动作(id.节点,out.动作);
    w.方法.收束直接调用身份(id.节点);
    const auto a=w.方法.读取直接调用身份(id.节点).value();
    const auto f=w.env.特征服务.获取特征(F).value();
    核(a.已收束&&a.动作节点==out.动作&&a.方法节点==m.节点&&f.当前值==新特征准确值{std::int64_t(out.进展)},"step read");
    if(op==O::合并引用) {
        step.out.结果组=w.视图.建立场景(w.场景).场景节点.value();
        w.组.emplace(step.out.结果组,std::move(step.结果));
    } else {
        step.out.结果组=left;
        w.组.at(left)=std::move(step.结果);
    }
    return std::move(step.out);
}

材料步骤读据 抽象材料加工::执行组合(新_任务类& tasks,const 新任务治理本能执行请求& req,
    const std::vector<稳定编码>& groups,const 新教学精确配对& query,
    std::vector<材料步骤读据>& trace,稳定编码 real,稳定编码 ext,
    稳定编码& X,稳定编码& output) {
    auto& w=*数据_;
    auto x=tasks.获取执行实例(X).value();
    const auto* p=新_任务类::加工_;
    核(p&&p->T==x.任务节点&&p->D==x.执行服务需求&&x.方法节点==req.方法节点
        &&x.本能采用&&x.本能采用==req.本能采用&&x.本能采用->参数绑定组==req.参数绑定组
        &&p->角色.size()==groups.size()+3&&req.参数绑定组.size()==p->角色.size()
        &&!x.结束时间&&当前执行_==this&&!w.X.值,"execution authority");
    for(std::size_t i=0;i<p->角色.size();++i) {
        核(req.参数绑定组[i].有序引用==p->角色[i],"fixed role");
        if(i>=2&&i<groups.size()+2)核(p->角色[i].信息节点==groups[i-2],"group order");
    }
    const auto E=p->角色.front().信息节点,F=p->角色.at(1).信息节点;
    w.现实=real;w.外设=ext;w.X=X;w.主体=req.自我存在节点;
    核(query.父配对==req.配对节点,"unselected condition");
    const auto prestate=w.env.特征服务.获取特征(F).value().当前值.value();
    auto result=按闭包调用(req.方法节点,groups,query,std::get<std::int64_t>(prestate),trace);
    核(result.取得&&result.进展==P::已交付&&result.配对==req.配对节点&&result.结果节点==req.结果节点,
        "delivery not proven");
    核原文(w.env,*result.取得);
    const auto before=w.env.特征服务.获取特征(F);
    核(before&&before->当前值==新特征准确值{result.操作前态},"stale delivery");
    const auto action=w.env.动态服务.建立动作动态({w.主体,req.方法节点,X,E,F,实际时间()});
    if(!action.动态节点)throw std::logic_error("root action "+std::to_string(int(action.状态)));
    核(w.env.场景服务.添加动态(w.现实,*action.动态节点)==新场景操作状态::已完成,"root action attachment");
    const auto rec=tasks.记录本能动作身份(p->T,X,*action.动态节点,w.env.动态服务);
    if(rec!=新任务操作状态::已修改)throw std::logic_error("record root "+std::to_string(int(rec)));
    特征概念定义 def;
    def.材料类型=特征概念材料物理类型::UTF8字符串;
    def.值域=特征概念全材料值域{};
    def.比较规则=特征概念比较规则::完整材料精确;
    def.聚合规则=特征概念聚合规则::不自动聚合;
    const auto text=w.env.特征概念服务.建立或取得特征概念(def,w.env.特征值服务);
    const auto V=w.env.特征值服务.保存或取得特征值(材料物理类型::UTF8字符串,result.取得->原文);
    const auto published=w.视图.添加场景内存在特征(w.场景,E,text,新特征准确值{V},实际时间());
    output=published.存在结果.value().特征节点.value();
    核(w.env.特征服务.获取特征(output).value().当前值==新特征准确值{V}&&
        std::get<std::string>(w.env.特征值服务.获取特征值(V).value().材料)==result.取得->原文,"read delivery");
    const auto post=w.视图.更新场景内存在特征值(w.场景,E,F,新特征准确值{std::int64_t(result.进展)},实际时间());
    if(!post.状态节点)throw std::logic_error("delivery state "+std::to_string(int(post.状态)));
    const auto out=tasks.记录方法动作输出(p->T,X,{*post.状态节点});
    if(out!=新任务操作状态::已修改)throw std::logic_error("bind state "+std::to_string(int(out)));
    return result;
}

材料步骤读据 抽象材料加工::模拟已知步骤(稳定编码 id,稳定编码 g) {
    const auto& regs=数据_->登记;
    const auto it=std::ranges::find(regs,id,&新方法信息::节点);
    核(it!=regs.end()&&it->参数规格组.size()==4,"unknown unary operation");
    return 模拟一步(O(it-regs.begin()),g);
}

材料步骤读据 抽象材料加工::模拟一步(O op,稳定编码 left,std::optional<稳定编码> right) {
    auto& w=*数据_;
    核(!w.当前&&!w.故障&&w.组.contains(left)&&(op==O::合并引用)==right.has_value()
        &&(!right||w.组.contains(*right)),"invalid operation scope");
    w.核归属();
    const auto& m=w.登记.at(std::size_t(op));
    auto world=std::make_shared<新_模拟世界类>(w.方法,w.投影,w.env.动态服务,w.env.动态概念服务);
    std::vector<新模拟有序参数输入> args;
    for(const auto& a:m.参数规格组) {
        auto& x=args.emplace_back();
        x.规格=a.有序规格.value();
        if(x.规格.信息类型==新方法参数信息类型::特征) {
            x.所属存在参数=x.规格.所属存在位置;
            x.值=w.前态(op,w.组.at(left));
        }
    }
    const auto built=world->建立有序样例(m.节点,args,{});
    if(built.状态!=新模拟世界状态::已完成)
        throw std::logic_error("sample "+std::to_string(int(built.状态))+" line="+std::to_string(模拟样例拒绝行));
    const auto bindings=world->读取参数绑定().value();
    const auto ctx=w.方法.建立模拟参数场景(m.节点,bindings,world);
    核(bool(ctx.参数场景),"parameter context");
    工作::调用材料 step{op,left,right,ctx.参数场景.get(),{},w.组.at(left)};
    w.样例.push_back(world);
    world->开始记录复制上下文读取();
    w.当前=&step;
    world->当次加工_=this;
    const auto r=w.方法.调用本能函数(m.节点,*ctx.参数场景);
    world->当次加工_=nullptr;
    w.当前=nullptr;
    (void)world->结束记录复制上下文读取();
    if(!r.本次条件结果对||r.本次条件结果对->结果.状态!=新本能函数执行状态::已按合同返回) {
        if(step.out.动作.值)w.故障=true;
        if(r.本次条件结果对&&r.本次条件结果对->结果.状态==新本能函数执行状态::入口拒绝)
            throw std::invalid_argument("material precondition");
        int status=-1;
        if(r.本次条件结果对)status=int(r.本次条件结果对->结果.状态);
        throw std::logic_error("material invocation "+std::to_string(int(r.状态))+" status="+
            std::to_string(status));
    }
    w.故障=true;
    const auto& out=step.out;
    const auto actual=world->读取已关闭调用证据();
    const auto f=world->读取模拟特征(out.特征);
    核(actual&&actual->身份.调用节点==out.调用&&actual->身份.主动作==out.动作
        &&actual->身份.方法节点==m.节点&&r.本次条件结果对->结果.动作动态节点==out.动作
        &&f&&f->当前值==新特征准确值{std::int64_t(out.进展)},"readback of method/action/progress");
    if(w.学习) {
        auto pair=w.学习->采用材料操作观察(*world,m,*r.本次条件结果对);
        step.out.配对=pair.配对节点;
        step.out.结果节点=pair.结果节点;
    }
    if(op==O::合并引用) {
        // 新组独立取材，原两组的成员及其身份仍在。
        const auto merged=w.视图.建立场景(w.场景).场景节点.value();
        step.out.结果组=merged;
        w.组.emplace(merged,std::move(step.结果));
    } else {
        step.out.结果组=left;
        w.组.at(left)=std::move(step.结果);
    }
    w.故障=false;
    return std::move(step.out);
}
}
