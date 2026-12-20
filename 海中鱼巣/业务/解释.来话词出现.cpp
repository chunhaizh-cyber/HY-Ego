#include "解释.来话词出现.h"
#include "../领域/语言.方向称名.h"
#include "转换.语言场景共同.h"
#include "../领域/语言含义图.数据.h"
#include "../领域/新_特征类.h"
#include "../领域/新_特征值类.h"
#include <algorithm>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
using R=新前置语言读取状态;
using P=新语言知识参数角色;
using K=新语言知识状态;
using 快照=基础联合节点快照;
using namespace 语言场景转换内部;

void 合入(std::vector<快照>& 组,const std::vector<快照>& 来源) {
    if (来源.empty()) throw std::logic_error("missing word occurrence protection");
    for (const auto& x : 来源) {
        auto i=std::ranges::find_if(组,[&](const auto& y){return x.结构.节点.编码==y.结构.节点.编码;});
        if (i==组.end()) 组.push_back(x);
        else if (!依据快照相同(*i,x)) throw R::前提已变化;
    }
}

void 核读据(基础节点组追加状态 s) {
    using S=基础节点组追加状态;
    if (s==S::资源失败) throw R::资源失败;
    if (s==S::预期不符 || s==S::节点不存在) throw R::前提已变化;
    if (s!=S::已完成) throw std::logic_error("invalid word occurrence evidence");
}

struct 词条名称查验 final {
    std::optional<稳定编码> 首次;
    struct 待定项 final { 稳定编码 挂接特征, 名称关系, 概念, 方向特征, 方向类型; };
    std::vector<待定项> 待定;
};

// 词条挂接包含所有特征。逐个核头，不能取首个同类型成员当成唯一根。
词条名称查验 读取名称缺口(稳定编码 W,稳定编码 类型,const 新_词类& 词,
    const 概念_名称关系类& 名称,const 新_特征类& 特征,const 新_特征值类& 值,
    std::vector<快照>& 组,std::stop_token 停止) {
    const auto it=std::ranges::find_if(组,[&](const auto& x){return x.结构.节点.编码==W;});
    if (it==组.end()) throw std::logic_error("missing word snapshot");
    const auto 当前=词.解码词条快照(*it);
    if (当前.状态!=新词条快照解码状态::已解码 || !当前.信息 || 当前.信息->词条.节点!=W)
        throw std::logic_error("invalid word snapshot");
    if (!当前.信息->挂接) return {};
    std::optional<稳定编码> F;
    for (auto id : 当前.信息->挂接->特征节点组) {
        if (停止.stop_requested()) throw R::停止取消;
        const auto h=特征.读取特征头保护(id);
        using H=新特征头保护状态;
        if (h.状态==H::资源失败) throw R::资源失败;
        if (h.状态==H::前提已变化) throw R::前提已变化;
        if (h.状态!=H::已读取 || !h.信息 || h.信息->特征节点!=id)
            throw std::logic_error("invalid word feature head");
        合入(组,h.完整保护);
        if (h.信息->特征类型根!=类型) continue;
        if (F || h.信息->上级特征节点) throw std::logic_error("ambiguous word name root");
        F=id;
    }
    if (!F) return {};
    const auto f=特征.读取特征完整保护(*F);
    using S=新特征完整读取状态;
    if (f.状态==S::资源失败) throw R::资源失败;
    if (f.状态==S::前提已变化) throw R::前提已变化;
    if (f.状态!=S::已读取 || !f.信息 || f.信息->特征.节点!=F || f.信息->特征类型根!=类型)
        throw std::logic_error("invalid word name feature");
    合入(组,f.信息->完整保护组);
    const auto& 事实=f.信息->特征;
    if (停止.stop_requested()) throw R::停止取消;
    const auto n=名称.读取词条名称候选保护(W);
    using N=概念名称关系查询状态;
    if (n.状态==N::资源失败 || n.状态==N::读取未完成 || n.状态==N::工程未完成) throw R::资源失败;
    if (n.状态==N::依赖已变化 || n.状态==N::读取漂移) throw R::前提已变化;
    if (n.状态==N::已找到) {
        if (n.候选组.empty()) throw std::logic_error("missing name candidates");
        合入(组,n.完整保护);
        词条名称查验 结果;
        for (const auto& 行 : n.候选组) {
            if (停止.stop_requested()) throw R::停止取消;
            const auto* 名=std::get_if<概念名称关系信息>(&行);
            if (!名 || !名->方向待定()) continue;
            if (名->词条节点!=W || 名->角色!=概念名称角色::别名
                || !有效(名->节点) || !有效(名->概念节点))
                throw std::logic_error("invalid unresolved direction name");
            const auto 已挂接=std::ranges::any_of(事实.历史不同值,[&](const auto& 值项) {
                const auto* C=std::get_if<稳定编码>(&值项);
                return C && *C==名->概念节点;
            });
            if (!已挂接) {
                核读据(全局基础数据集.核验联合节点预期(组));
                throw std::logic_error("direction name missing from word attachment history");
            }
            const auto 方向=名称.读取名称方向保护(名->节点,名->概念节点,W);
            if (方向.状态==N::资源失败 || 方向.状态==N::读取未完成 || 方向.状态==N::工程未完成)
                throw R::资源失败;
            if (方向.状态==N::读取漂移 || 方向.状态==N::依赖已变化 || 方向.状态==N::未找到)
                throw R::前提已变化;
            if (方向.状态!=N::已找到) throw std::logic_error("invalid name direction evidence");
            合入(组,方向.完整保护);
            if (方向.名称!=*名 || 方向.当前值) throw R::前提已变化;
            结果.待定.push_back({*F,名->节点,名->概念节点,方向.特征,方向.类型});
        }
        return 结果;
    }
    if (n.状态!=N::未找到 || !n.候选组.empty()) throw std::logic_error("incomplete name candidates");
    合入(组,n.完整保护);
    if (事实.当前值 || !事实.历史不同值.empty() || !事实.历史值命中信息.empty()) return {};
    const auto 前态=名称.读取词条归类前态(W,*F,特征,值,[&]{return 停止.stop_requested();});
    using B=新词条归类前态读取状态;
    if (前态.状态==B::资源失败) throw R::资源失败;
    if (前态.状态==B::已停止) throw R::停止取消;
    if (前态.状态==B::需重新组织) throw R::前提已变化;
    if (前态.状态!=B::已读取 || !前态.信息 || 前态.信息->类型根!=类型
        || 前态.信息->词条.节点!=W || 前态.信息->特征.节点!=F)
        throw std::logic_error("unavailable word classification state");
    if (!前态.信息->名称组.empty() || 前态.信息->特征.当前值) throw R::前提已变化;
    return {F,{}};
}
} // namespace

新前置语言读取状态 来话词出现::确认(const 新语言前置来源信息& 来源,const 新语言表达模式信息& 模式,
    const 新语言结构概念定义& 定义,const 新语言含义网& 网,std::span<const 接收语言已解释角色> 未绑定,
    const 新_词类& 词,std::stop_token 停止,std::optional<新接收词序凭据>& 结果,std::vector<快照>& 保护) try {
    结果.reset();
    if (未绑定.empty() || 未绑定.size()>2 || 来源.来源.原文起点!=0) return R::已读取;
    const auto 文=解码语言场景原文(来源.固定UTF8原文);
    if (!文 || 文->标量字节边界.size()!=来源.来源.原文终点+1)
        throw std::logic_error("inconsistent retained UTF8 text");
    const auto 匹配=匹配正式表达模式(文->原文,模式,true,停止);
    using M=表达模式匹配状态;
    if (匹配.状态==M::额度不足) return R::资源失败;
    if (匹配.状态==M::前提变化) return R::前提已变化;
    if (匹配.状态==M::停止) return R::停止取消;
    if (匹配.状态!=M::已完成 || 匹配.候选组.size()!=1) return R::已读取;
    const auto& 出现=匹配.候选组.front().出现组;
    const auto& 式=模式.定义;
    using Z=新语言表达组成种类;
    const auto 关系=std::ranges::find_if(网.内容项组,[](const auto& i){
        return std::holds_alternative<新关系含义单元>(i.内容);
    });
    if (关系==网.内容项组.end()) return R::已读取;
    const auto& 参数=std::get<新关系含义单元>(关系->内容).参数组;
    if (参数.size()!=3) return R::已读取;
    新接收词序凭据 凭据;
    auto& 序=凭据.序_;
    序.前置来源=来源.节点;
    序.模式=模式.节点;
    std::size_t 固定序=0;
    std::uint64_t 游标=0;
    for (std::size_t i=0;i<式.组成项组.size();++i) {
        const auto& 项=式.组成项组[i];
        const auto 固定=项.种类==Z::模式槽位 ? std::optional<稳定编码>{}
            : std::optional{模式.固定词条节点组.at(固定序++)};
        if (项.种类==Z::固定词面) continue;
        if (std::ranges::count(出现,i,&表达槽出现::模式项)!=1
            || std::ranges::count(式.映射组,项.槽位字母,&新语言槽位含义映射::槽位字母)!=1) return R::已读取;
        const auto& x=*std::ranges::find(出现,i,&表达槽出现::模式项);
        if (!x.字节长度) return R::已读取;
        const auto& y=*std::ranges::find(式.映射组,项.槽位字母,&新语言槽位含义映射::槽位字母);
        const auto a=std::ranges::find(定义.含义角色组,y.含义角色局部编号,&新语言结构含义角色::局部编号);
        if (a==定义.含义角色组.end()) return R::已读取;
        const auto 位置=static_cast<std::int64_t>(a-定义.含义角色组.begin());
        const auto r=std::ranges::find(未绑定,位置,&接收语言已解释角色::角色编号);
        if (r==未绑定.end()) continue;
        if (r->参数!=a->参数角色 || (r->参数!=P::目标存在 && r->参数!=P::特征类型)
            || r->值 || r->起始标量<游标 || r->起始标量>=r->结束标量 || r->结束标量>来源.来源.原文终点
            || 文->标量字节边界[r->起始标量]!=x.字节起点
            || 文->标量字节边界[r->结束标量]!=x.字节起点+x.字节长度
            || std::ranges::count(式.映射组,a->局部编号,&新语言槽位含义映射::含义角色局部编号)!=1)
            return R::已读取;
        if (!固定 && r->结束标量-r->起始标量!=1) continue;
        const 新含义原文范围 位置证据{static_cast<std::int64_t>(r->起始标量),
            static_cast<std::int64_t>(r->结束标量-r->起始标量)};
        if (std::ranges::count(关系->原文范围组,位置证据)!=1) return R::已读取;
        const auto 字面=读取语言场景原文范围(*文,{static_cast<std::size_t>(r->起始标量),
            static_cast<std::size_t>(r->结束标量)});
        const auto* 名=std::get_if<新名称描述指称>(&参数[r->参数==P::目标存在 ? 0 : 1].取值);
        if (!名 || 名->名称!=字面 || 名->描述内容) return R::已读取;
        const auto w=词.按规范化词面查询保护(模式.语言节点,严格UTF8字节精确规范化合同节点,字面);
        using S=新词条保护状态;
        if (w.状态==S::资源失败) return R::资源失败;
        if (w.状态==S::前提已变化) return R::前提已变化;
        if (w.状态==S::未找到 && !固定) continue;
        if (w.状态!=S::已读取 || !w.信息 || (固定 && 固定!=w.信息->节点))
            throw std::logic_error("inconsistent pattern word");
        合入(保护,w.完整保护);
        if (游标<r->起始标量) 序.词段组.push_back({游标,r->起始标量,{}});
        序.词段组.push_back({r->起始标量,r->结束标量,w.信息->节点});
        序.角色组.push_back(*r);
        游标=r->结束标量;
    }
    if (!序.角色组.empty()) {
        if (游标<来源.来源.原文终点) 序.词段组.push_back({游标,来源.来源.原文终点,{}});
        结果=std::move(凭据);
    }
    return R::已读取;
} catch (R s) {return s;}

新来话模式段结果 来话词出现::复核(const 新来话模式段& q,const 新_语言类& 语言,const 新_词类& 词,
    const 概念_特征类& 类型,const 概念_名称关系类& 名称,const 新_特征类& 特征,
    const 新_特征值类& 值,std::stop_token 停止) try {
    const auto& p=q.定位;
    const bool 称名=q.工序==新来话模式工序::称名复核;
    if (有效(q.待决)==称名 || 有效(q.词序)==称名
        || 有效(q.称名含义)!=称名 || 有效(q.称名关系)!=称名)
        throw std::logic_error("missing word occurrence identity");
    auto u=称名 ? 语言.读取正式接收统一含义(p.来源) : 语言.读取接收需求含义(p.来源,true);
    using A=新语言含义采用状态;
    if (u.状态==A::资源失败) return {R::资源失败};
    if (u.状态==A::前提已变化) return {R::前提已变化};
    std::optional<新方向称名端> 端;
    if (称名) {
        if (u.状态==A::未找到) return {R::前提已变化};
        if (u.状态!=A::已采用 || !u.信息) throw std::logic_error("invalid naming source");
        if (u.信息->节点!=q.称名含义 || u.信息->网.身份!=q.称名含义
            || !(端=解码方向称名(*u.信息))) return {R::前提已变化};
    } else {
        if (u.信息) return {R::前提已变化};
        if (u.状态!=A::未找到) throw std::logic_error("invalid pending demand status");
        if (!u.待决材料 || u.待决材料->节点!=q.待决 || !u.词序 || u.词序节点!=q.词序
            || u.词序->前置来源!=p.前置来源节点) return {R::前提已变化};
    }
    const auto& 原=称名 ? *u.信息 : *u.待决材料;
    const auto 角色=语言.读取正式消息角色(p.来源.接收消息节点,新外设消息方向::接收);
    using J=新接收指代调用状态;
    if (角色.状态==J::资源失败) return {R::资源失败};
    if (角色.状态==J::结构不一致) throw std::logic_error("inconsistent inbound roles");
    if (角色.状态!=J::已完成 || !角色.信息 || !角色.信息->事实) return {R::前提已变化};
    const auto& r=*角色.信息;
    const auto& m=r.消息;
    if (原.来源!=p.来源 || 原.原文材料!=p.固定文本材料 || 原.语言!=p.语言节点
        || 原.受话者!=p.自我存在节点 || 原.说话者!=r.说话者 || 原.受话者!=r.受话者
        || m.消息节点!=p.来源.接收消息节点 || m.来源!=p.外设来源 || m.窗口节点!=p.窗口
        || m.正文材料节点!=p.固定文本材料 || m.场景节点!=p.外设场景) return {R::前提已变化};
    if (端) {
        const auto ft=类型.读取先天特征类型槽(先天特征类型槽::概念名称挂接);
        using S=特征概念规则状态;
        if (ft.状态==S::资源失败) return {R::资源失败};
        if (ft.状态==S::前提已变化) return {R::前提已变化};
        if (ft.状态!=S::已完成 || !ft.类型根) throw std::logic_error("missing naming type");
        if (*ft.类型根!=端->挂接类型) return {R::前提已变化};
        std::vector<快照> 保护;
        合入(保护,u.完整保护);
        合入(保护,ft.完整保护组);
        const auto W=端->名称.节点;
        const auto 查=读取名称缺口(W,*ft.类型根,词,名称,特征,值,保护,停止);
        const auto& 段=端->范围.front();
        auto 证=std::make_shared<新来话名称读据>();
        证->说话者=原.说话者;
        证->受话者=原.受话者;
        证->角色事实=*r.事实;
        证->模式=端->模式;
        证->名称类型=*ft.类型根;
        for (const auto& 名 : 查.待定)
            if (名.名称关系==q.称名关系 && 名.概念==端->比较.节点)
                证->待定方向.push_back({W,名.挂接特征,名.名称关系,名.概念,
                    名.方向特征,名.方向类型,static_cast<std::uint64_t>(段.起始),
                    static_cast<std::uint64_t>(段.起始+段.长度)});
        if (证->待定方向.size()!=1) return {R::前提已变化};
        if (停止.stop_requested()) return {R::停止取消};
        核读据(全局基础数据集.核验联合节点预期(保护));
        核读据(全局基础数据集.核验只读预期(r.证据预期));
        return {R::已读取,q.前段,{},std::move(证)};
    }
    const auto& 序=*u.词序;
    const auto 核知识=[](K s){
        if (s==K::工程未完成 || s==K::额度不足) throw R::资源失败;
        if (s==K::读取漂移 || s==K::未找到) throw R::前提已变化;
        if (s!=K::已完成) throw std::logic_error("unavailable occurrence knowledge");
    };
    const auto 模式=语言.获取表达模式(序.模式,词);
    核知识(模式.状态);
    if (!模式.信息 || 模式.信息->语言节点!=原.语言) return {R::前提已变化};
    const auto 结构=语言.获取结构概念(模式.信息->结构概念节点);
    核知识(结构.状态);
    if (!结构.信息 || !结构.信息->定义.含义网模板
        || 结构.信息->定义.种类!=新语言结构信息种类::需求
        || 结构.信息->定义.细目!=新语言结构目的细目::陈述) return {R::前提已变化};
    std::vector<快照> 保护;
    std::optional<新接收词序凭据> 重核;
    const auto s=确认({p.前置来源节点,p.固定文本材料,p.来源,m.UTF8正文},*模式.信息,
        结构.信息->定义,原.网,序.角色组,词,停止,重核,保护);
    if (s!=R::已读取) return {s};
    if (!重核 || 重核->词序()!=序) return {R::前提已变化};
    const auto ft=类型.读取先天特征类型槽(先天特征类型槽::概念名称挂接);
    using S=特征概念规则状态;
    if (ft.状态==S::资源失败) return {R::资源失败};
    if (ft.状态==S::前提已变化) return {R::前提已变化};
    if (ft.状态!=S::已完成 || !ft.类型根) throw std::logic_error("missing word name type");
    合入(保护,ft.完整保护组);
    auto 证=std::make_shared<新来话名称读据>();
    证->说话者=原.说话者;
    证->受话者=原.受话者;
    证->角色事实=*r.事实;
    证->模式=序.模式;
    证->名称类型=*ft.类型根;
    std::map<稳定编码,词条名称查验> 已查;
    std::size_t i=0;
    for (const auto& 段 : 序.词段组) if (段.词条) {
        const auto& 定位=序.角色组.at(i++);
        auto [项,新增]=已查.try_emplace(*段.词条);
        if (新增) 项->second=读取名称缺口(*段.词条,*ft.类型根,词,名称,特征,值,保护,停止);
        for (const auto& 名 : 项->second.待定)
            证->待定方向.push_back({*段.词条,名.挂接特征,名.名称关系,名.概念,
                名.方向特征,名.方向类型,段.起始标量,段.结束标量});
        if (!项->second.首次) continue;
        using L=新语言知识角色类别;
        const auto 类别=定位.参数==P::目标存在 ? L::存在 : L::正式特征类型;
        证->首次.push_back({{*段.词条,序.模式,类别,段.起始标量,段.结束标量},*项->second.首次});
    }
    if (停止.stop_requested()) return {R::停止取消};
    合入(保护,模式.完整保护);
    合入(保护,结构.完整保护);
    合入(保护,u.完整保护);
    核读据(全局基础数据集.核验联合节点预期(保护));
    核读据(全局基础数据集.核验只读预期(r.证据预期));
    return {R::已读取,q.前段,{},std::move(证)};
} catch (R s) {return {s};}

} // namespace 海中鱼巣
