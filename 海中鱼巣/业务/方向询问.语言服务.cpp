#include "方向询问.语言服务.h"
#include "../核心/日志系统.h"
#include "表达.组织.h"
#include "转换.语言场景共同.h"
#include "../领域/语言.方向称名.h"
#include "../领域/语言.方向答语.h"
#include "../领域/概念_存在类.h"
#include "../领域/概念_名称关系类.h"
#include "../领域/新_词类.h"
#include <algorithm>
#include <set>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
using K=新语言知识角色种类;
using R=新语言知识参数角色;
using C=新语言知识角色类别;
using I=新指称类别;
using S=新字段询问文字状态;
using M=表达模式匹配状态;
using A=指代声明规则;
using 文本=std::optional<std::string>;

新语言结构概念定义 选择结构(稳定编码 FT) {
    // 局部槽只替换角色变量。三个方向及其引用关系沿用正式组织定义。
    auto 网=方向询问组织定义(FT).含义网模板;
    const auto 换=[](新表达指称& v) {
        using B=新组织绑定角色;
        switch (std::get<新规则角色变量>(v).角色) {
        case B::说话者: v=新模板局部指称{"H"}; break;
        case B::受话者: v=新模板局部指称{"L"}; break;
        case B::方向名称: v=新模板局部指称{"W"}; break;
        case B::所属比较: v=新模板局部指称{"C"}; break;
        case B::被比较方: v=新模板局部指称{"A"}; break;
        case B::参照方: v=新模板局部指称{"B"}; break;
        case B::比较类型: v=新模板局部指称{"K"}; break;
        case B::正式信息: v=新模板局部指称{"N"}; break;
        case B::字段特征类型: v=新模板局部指称{"F"}; break;
        default: throw std::logic_error("unbound direction question role");
        }
    };
    for (auto& 项:网.内容项组) {
        for (auto& r:项.角色映射) 换(r.指称);
        if (auto* 问=std::get_if<新内容算子>(&项.内容)) {
            for (auto& r:问->角色组) 换(r.指称);
        } else {
            auto& 叶=std::get<新静态含义单元>(项.内容);
            换(叶.主体);
            换(std::get<新特征值谓项>(叶.谓项).特征类型);
        }
    }
    return {"SC-名称方向-数值选择",新语言结构信息种类::特征值,新语言结构目的细目::选择问,{},
        {{"H",K::领域对象引用,R::询求者,{C::存在},true},
         {"L",K::领域对象引用,R::受询者,{C::存在},true},
         {"W",K::领域对象引用,R::主体,{C::正式信息节点}},
         {"C",K::概念引用,R::归类概念,{C::特征概念},true},
         {"A",K::领域对象引用,R::主体,{C::存在}},
         {"B",K::领域对象引用,R::主体,{C::存在}},
         {"K",K::特征类型引用,R::特征类型,{C::正式特征类型}},
         {"N",K::领域对象引用,R::主体,{C::正式信息节点},true},
         {"F",K::特征类型引用,R::特征类型,{C::正式特征类型},true}},
        新语言结构来源种类::种子,std::move(网)};
}
}

namespace {
void 登记方向模式(新_语言类& 语言,新_词类& 词,稳定编码 语种,const 新语言结构概念定义& d,
    const 新语言表达模式定义& m,const std::string& 来源) {
    using Z=新语言表达组成种类;
    using V=新语言知识状态;
    const auto 建=语言.建立或取得结构概念(d,来源);
    if (建.状态!=V::已完成 || !建.信息) throw std::logic_error("direction choice structure missing");
    const auto 核=语言.获取结构概念(建.信息->节点);
    if (核.状态!=V::已完成 || !核.信息 || 核.信息->节点!=建.信息->节点 || 核.信息->定义!=d)
        throw std::logic_error("direction choice structure mismatch");

    std::vector<稳定编码> 固定;
    for (const auto& 项:m.组成项组) {
        if (项.种类!=Z::固定词面) continue;
        const auto w=词.建立或取得词条({语种,严格UTF8字节精确规范化合同节点,项.词面,{}});
        if (!w.词条节点) throw std::logic_error("direction choice token unavailable");
        固定.push_back(*w.词条节点);
    }
    const auto p=语言.建立或取得表达模式(语种,核.信息->节点,m,来源,词);
    if (p.状态!=V::已完成 || !p.信息) throw std::logic_error("direction choice pattern missing");
    const auto back=语言.获取表达模式(p.信息->节点,词);
    if (back.状态!=V::已完成 || !back.信息 || back.信息->节点!=p.信息->节点
        || back.信息->结构概念节点!=核.信息->节点 || back.信息->语言节点!=语种
        || back.信息->定义!=m || back.信息->固定词条节点组!=固定)
        throw std::logic_error("direction choice pattern mismatch");
}

}

void 登记方向询问模式(新_语言类& 语言,新_词类& 词,稳定编码 语种,稳定编码 方向类型) {
    using Z=新语言表达组成种类;
    const auto FT=词.读取已装配名称挂接类型();
    if (!FT) throw std::logic_error("name attachment type unavailable");
    const auto 规则=首次名称组织定义(*FT);
    const auto 写=语言.建立或取得表达组织知识(规则);
    const auto 回=语言.读取表达组织知识(写.节点);
    if (回.节点!=写.节点 || 回.定义!=规则 || 回.完整保护.empty()) throw std::logic_error("word question rule mismatch");
    新语言表达模式定义 问,答;
    问.模式标识="名称.询问所指";
    问.槽位表={{"W"}};
    问.映射组={{"W","W"}};
    问.组成项组={{Z::固定词面,"“",{}},{Z::模式槽位,{},"W"},{Z::固定词面,"”是什么？",{}}};
    答.模式标识="名称.明确别名";
    答.槽位表={{"W"},{"C"}};
    答.映射组={{"W","W"},{"C","C"}};
    答.组成项组={{Z::固定词面,"“",{}},{Z::模式槽位,{},"W"},{Z::固定词面,"”是“",{}},
        {Z::模式槽位,{},"C"},{Z::固定词面,"”的别名。",{}}};
    登记方向模式(语言,词,语种,首次名称结构(*FT,true),问,"首次名称所求");
    登记方向模式(语言,词,语种,首次名称结构(*FT,false),答,"交谈称名依据");
    新语言表达模式定义 m;
    m.模式标识="比较方向.有序数值选择";
    m.槽位表={{"W"},{"A"},{"K"},{"B"}};
    m.映射组={{"W","W"},{"A","A"},{"K","K"},{"B","B"}};
    m.组成项组={{Z::固定词面,"比较",{}},{Z::模式槽位,{},"A"},{Z::固定词面,"的",{}},
        {Z::模式槽位,{},"K"},{Z::固定词面,"和",{}},{Z::模式槽位,{},"B"},
        {Z::固定词面,"的",{}},{Z::模式槽位,{},"K"},{Z::固定词面,"时，“",{}},
        {Z::模式槽位,{},"W"},{Z::固定词面,"”指前者大于、等于还是小于后者？",{}}};
    登记方向模式(语言,词,语种,选择结构(方向类型),m,"比较方向名称询问");
    for (const auto& [值,关系]:std::array<std::pair<int,const char*>,3>{{{1,"大于"},{0,"等于"},{-1,"小于"}}}) {
        新语言表达模式定义 答;
        答.模式标识=std::string("比较方向.词义陈述.")+关系;
        答.槽位表={{"W"}};
        答.映射组={{"W","W"}};
        答.组成项组={{Z::固定词面,"“",{}},{Z::模式槽位,{},"W"},
            {Z::固定词面,std::string("”指前者")+关系+"后者。",{}}};
        登记方向模式(语言,词,语种,方向答语结构(方向类型,值),答,"比较方向名称答复");
    }
}

namespace {
using 保护组=std::vector<基础联合节点快照>;
struct 询问现场 {
    const 方向询问读口& 读;
    稳定编码 语种;
    新绑定指称 说话者,受话者;
    保护组& 保护;
    bool 漂移=false,多义=false;

    bool 纳入(const 保护组& 批) {
        if (批.empty()) throw std::logic_error("direction choice evidence missing");
        for (const auto& x:批) {
            const auto i=std::ranges::find_if(保护,[&](const auto& p){
                return p.结构.节点.编码==x.结构.节点.编码;
            });
            if (i==保护.end()) 保护.push_back(x);
            else if (!语言场景转换内部::依据快照相同(*i,x)) {
                漂移=true;
                return false;
            }
        }
        return true;
    }

    文本 指代(稳定编码 id) {
        using P=指代概念查询状态;
        using Q=指代名称读取状态;
        if (id!=说话者.节点 && id!=受话者.节点) return {};
        const auto 规则=id==说话者.节点 ? A::作用域说话者 : A::作用域受话者;
        const auto 定义=读.存在概念.查询指代概念({指代目标范围::单个已登记强类型信息节点,
            {{指代参数角色::目标,指代参数类型::强类型信息节点},{指代参数角色::作用域,指代参数类型::交互作用域}},
            规则,{}});
        if (定义.状态==P::资源失败) throw std::bad_alloc{};
        if (定义.状态==P::依赖已变化 || 定义.状态==P::读取漂移) { 漂移=true; return {}; }
        if (定义.状态==P::未找到) return {};
        if (定义.状态!=P::已找到 || !定义.信息) throw std::logic_error("direction pronoun unavailable");
        const auto 名=读.名称.查询指代概念名称(定义.信息->节点);
        if (名.状态==Q::资源失败) throw std::bad_alloc{};
        if (名.状态==Q::依赖已变化 || 名.状态==Q::读取漂移) { 漂移=true; return {}; }
        if (名.状态==Q::未找到) return {};
        if (名.状态!=Q::已读取) throw std::logic_error("direction pronoun name unavailable");
        文本 首选;
        for (const auto& 项:名.信息组) {
            if (项.词条.语言节点!=语种 || 项.角色!=指代名称角色::首选名称) continue;
            if (首选) { 多义=true; return {}; }
            首选=项.词条.规范化词面;
        }
        return 首选;
    }

    文本 取文面(const 新语言结构含义角色& r,const 正式成文角色材料& 材料) {
        const auto* p=std::get_if<新表达指称>(&材料);
        const auto* v=p ? std::get_if<新绑定指称>(p) : nullptr;
        if (!v) return {};
        if (v->类别==I::存在) return 指代(v->节点);
        if (r.局部编号=="W" && v->类别==I::正式信息) {
            using T=新词条保护状态;
            const auto w=读.词.读取词条保护(v->节点);
            if (w.状态==T::资源失败) throw std::bad_alloc{};
            if (w.状态==T::前提已变化) { 漂移=true; return {}; }
            if (w.状态==T::未找到) return {};
            if (w.状态!=T::已读取 || !w.信息) throw std::logic_error("direction word unreadable");
            if (w.信息->语言节点!=语种 || w.信息->规范化合同节点!=严格UTF8字节精确规范化合同节点
                || !纳入(w.完整保护)) return {};
            return w.信息->规范化词面;
        }
        if (r.局部编号!="K" || v->类别!=I::特征类型) return {};
        using namespace 语言场景转换内部;
        const auto 名=读取概念当前名称完整(v->节点,语种,读.词,读.名称,读.存在概念,读.特征概念);
        if (名.状态==读取状态::读取漂移) { 漂移=true; return {}; }
        if (名.状态==读取状态::额度不足) throw std::bad_alloc{};
        if (名.状态==读取状态::内部不一致 || 名.状态==读取状态::工程未完成)
            throw std::logic_error("comparison dimension name unreadable");
        if (名.状态!=读取状态::已完成 || 名.完整普通名称材料组.empty()) return {};
        if (名.完整普通名称材料组.size()!=1) { 多义=true; return {}; }
        return 名.完整普通名称材料组.front().词条.规范化词面;
    }

    std::vector<概念名称候选正式信息> 名称候选(稳定编码 词条) {
        using N=概念名称关系查询状态;
        auto 名=读.名称.读取词条名称候选保护(词条);
        if (名.状态==N::资源失败) throw std::bad_alloc{};
        if (名.状态==N::依赖已变化 || 名.状态==N::读取漂移) { 漂移=true; return {}; }
        if (名.状态==N::未找到) return {};
        if (名.状态!=N::已找到) throw std::logic_error("direction name candidates unreadable");
        if (!纳入(名.完整保护)) return {};
        return std::move(名.候选组);
    }

    std::optional<新绑定指称> 读指代(std::string_view 字面) {
        using T=新词条保护状态;
        const auto w=读.词.按规范化词面查询保护(语种,严格UTF8字节精确规范化合同节点,std::string(字面));
        if (w.状态==T::资源失败) throw std::bad_alloc{};
        if (w.状态==T::前提已变化) { 漂移=true; return {}; }
        if (w.状态==T::未找到) return {};
        if (w.状态!=T::已读取 || !w.信息) throw std::logic_error("pronoun word unreadable");
        if (!纳入(w.完整保护)) return {};
        std::optional<新绑定指称> 指向;
        for (const auto& 行:名称候选(w.信息->节点)) {
            const auto* p=std::get_if<指代名称关系信息>(&行);
            if (!p || p->词条.语言节点!=语种) continue;
            const auto a=p->概念.定义.规则;
            if (a!=A::作用域说话者 && a!=A::作用域受话者) continue;
            const auto& 值=a==A::作用域说话者 ? 说话者 : 受话者;
            if (指向 && *指向!=值) { 多义=true; return {}; }
            指向=值;
        }
        return 指向;
    }

    std::optional<方向称名取材结果> 读称名(bool 名称,std::string_view 字面) {
        using T=方向称名取材状态;
        auto 取=读取方向称名指称(名称,语种,std::string(字面),读.词,读.存在概念,读.名称,读.特征,读.世界);
        if (取.状态==T::资源失败) throw std::bad_alloc{};
        if (取.状态==T::前提变化) 漂移=true;
        if (取.状态==T::多义) 多义=true;
        if (取.状态!=T::已读取 || !纳入(取.保护)) return {};
        return 取;
    }

    // 解释只接正文和实际会话。先从明示槽恢复省略角色，再由正式全文解释器重建三项。
    正式含义文本解释结果 独读(std::string_view 正文) {
        const auto 名称类型=读.词.读取已装配名称挂接类型();
        if (!名称类型) return {M::含义未支持};
        const auto 填项=首次名称结构(*名称类型,true);
        const auto 取词模式=读.读选择模式(填项,保护,漂移);
        if (漂移) return {M::前提变化};
        if (取词模式.size()==1) {
            const 正式含义模式视图 模式{取词模式.front(),*填项.含义网模板,填项.含义角色组,false,true};
            const auto 取=[&](const 新语言结构含义角色& r,std::optional<std::string_view> 文面,
                std::span<const 新含义原文范围>)->std::optional<正式强类型角色取材>{
                if (文面) {
                    const auto w=读称名(true,*文面);
                    if (!w || r.参数角色!=R::主体) return {};
                    return 正式强类型角色取材{C::正式信息节点,w->指称};
                }
                if (r.种类==K::查询变量 && r.参数角色==R::特征值)
                    return 正式强类型角色取材{C::查询特征值,新疑问代词实例{0,*名称类型,0,{}}};
                if (r.参数角色==R::询求者) return 正式强类型角色取材{C::存在,说话者};
                if (r.参数角色==R::受询者) return 正式强类型角色取材{C::存在,受话者};
                return {};
            };
            auto 回=解释正式含义网文本(正文,std::span{&模式,1},取,{},nullptr);
            if (回.状态==M::已完成 || 回.状态==M::额度不足 || 回.状态==M::前提变化) return 回;
        }
        using P=正式结构操作状态;
        const auto 范围=读.存在概念.读取方向名称参数概念保护();
        if (范围.状态==P::前提已变化) return {M::前提变化};
        if (范围.状态!=P::已读取 || !范围.信息) throw std::logic_error("direction name scope missing");
        const auto& d=std::get<信息结构概念定义>(范围.信息->定义);
        if (d.新增项组.size()!=1) throw std::logic_error("direction name field missing");
        if (!纳入(范围.完整保护组)) return {M::前提变化};
        const auto FT=d.新增项组.front().特征类型;
        const auto 结构=选择结构(FT);
        const auto 模式组=读.读选择模式(结构,保护,漂移);
        if (漂移) return {M::前提变化};
        if (模式组.size()!=1) { 多义=模式组.size()>1; return {M::含义未支持}; }
        const auto& m=模式组.front();
        const 正式含义模式视图 视图{m,*结构.含义网模板,结构.含义角色组,false,true};
        const auto 匹配=匹配正式含义模式(正文,视图,false,{});
        if (匹配.状态!=M::已完成) return {匹配.状态};
        if (匹配.候选组.size()!=1) { 多义=匹配.候选组.size()>1; return {M::含义未支持}; }
        const auto 槽=绑定正式模式局部角色(m.定义,匹配.候选组.front().材料);
        if (!槽 || 槽->size()!=4 || !槽->contains("W") || !槽->contains("A")
            || !槽->contains("B") || !槽->contains("K")) return {M::含义未支持};
        const auto 左=读指代(槽->at("A")),右=读指代(槽->at("B"));
        if (!左 || !右 || *左==*右) return {M::含义未支持};
        const auto w=读称名(true,槽->at("W")),c=读称名(false,槽->at("K"));
        if (!w || !c) return {M::含义未支持};
        using Q=概念名称关系查询状态;
        const auto n=读.名称.读取词义方向保护(c->指称.节点,w->指称.节点);
        if (n.状态==Q::资源失败) return {M::额度不足};
        if (n.状态==Q::读取漂移 || n.状态==Q::依赖已变化 || n.状态==Q::未找到) return {M::前提变化};
        if (n.状态!=Q::已找到) throw std::logic_error("direction choice name unreadable");
        if (!纳入(n.完整保护)) return {M::前提变化};
        if (n.当前值 || n.类型!=FT) return {M::含义未支持};
        const std::map<std::string,新绑定指称> 取材{
            {"H",说话者},{"L",受话者},{"A",*左},{"B",*右},{"W",w->指称},{"C",c->指称},
            {"K",{I::特征类型,c->比较类型}},{"N",{I::正式信息,w->指称.节点,范围.信息->节点}},{"F",{I::特征类型,FT}}};
        const auto 解释=[&](const 新语言结构含义角色& r,std::optional<std::string_view> 文面,
            std::span<const 新含义原文范围>)->std::optional<正式强类型角色取材> {
            const auto i=槽->find(r.局部编号);
            if (i==槽->end() ? 文面.has_value() : 文面!=i->second) return {};
            return 正式强类型角色取材{r.允许类别组.at(0),取材.at(r.局部编号)};
        };
        return 解释正式含义网文本(正文,std::span{&视图,1},解释,{},nullptr);
    }
};
}

新字段询问文字结果 方向询问成文(const 正式表达需求& e,新表达结构组织结果 组织,const 方向询问读口& 读) {
    if (组织.状态!=新表达结构组织状态::已组织 || (!核首次名称原问(组织.含义网,e) && 取方向原问选项(组织.含义网,e).size()!=3)
            ) return {S::范围未支持};
    const auto& x=std::get<正式表达名称方向>(e.表达对象);
    const auto 参与=[&](稳定编码 id){return id==e.说话者.节点 || id==e.受话者.节点;};
    if (!x.首次名称() && (x.左方==x.参照 || !参与(x.左方) || !参与(x.参照))) return {S::缺指称};
    询问现场 现场{读,e.成文参数.语言节点,e.说话者,e.受话者,组织.完整保护};
    const auto 结构=x.首次名称() ? 首次名称结构(x.方向类型,true) : 选择结构(x.方向类型);
    const auto 模式组=读.读选择模式(结构,现场.保护,现场.漂移);
    if (现场.漂移) return {S::前提已变化};
    if (模式组.empty()) return {S::缺知识};
    if (模式组.size()!=1) return {S::多义};
    const auto& m=模式组.front();
    const 正式含义模式视图 视图{m,*结构.含义网模板,结构.含义角色组,false,true};
    auto 文=按正式含义模板成文并回读(组织.含义网,std::span{&视图,1},
        [&](const auto& r,const auto& v){return 现场.取文面(r,v);},
        [&](std::string_view 正文){return 现场.独读(正文);});
    (void)调试日志<调试切片::PARAM_BINDING>(L"表达任务",L"称名提问双向核对",[&]{
        return L"pattern="+std::to_wstring(m.节点.值)+L" status="+std::to_wstring(int(文.状态))
            +L" read="+std::to_wstring(bool(文.独立回读));
    });
    if (文.状态==M::额度不足) throw std::bad_alloc{};
    if (现场.漂移 || 文.状态==M::前提变化) return {S::前提已变化};
    if (现场.多义) return {S::多义};
    if (文.状态!=M::已完成 || !文.独立回读) return {S::缺名称};
    if (文.独立回读->模式!=m.节点) return {S::前提已变化};
    auto& 网=文.独立回读->含义网;
    auto 绑定=取方向原问选项(网,e);
    if (x.首次名称() ? !核首次名称原问(网,e) : 绑定.size()!=3) throw std::logic_error("direction choice readback mismatch");
    return {S::已生成且唯一回读,std::move(文.正文),{m.节点,m.结构概念节点},
        std::move(网),组织.所用组织知识节点,std::move(组织.完整保护),std::move(绑定)};
}
} // namespace 海中鱼巣
