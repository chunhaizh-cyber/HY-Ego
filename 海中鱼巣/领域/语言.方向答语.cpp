#include "语言.方向答语.h"
#include "语言.方向称名.h"
#include "语言含义图.数据.h"
#include "概念_名称关系类.h"
#include "新_词类.h"
#include "概念_特征类.h"
#include "概念_存在类.h"
#include "新_自然语言世界树类.h"
#include <algorithm>
#include <stdexcept>

namespace 海中鱼巣 {
新语言结构概念定义 方向答语结构(稳定编码 FT,std::int64_t 值) {
    using K=新语言知识角色种类;
    using R=新语言知识参数角色;
    using C=新语言知识角色类别;
    if (!有效(FT) || 值 < -1 || 值 > 1) throw std::logic_error("invalid direction statement");
    新语言结构概念定义 d{"SC-名称方向-词义陈述-"+std::to_string(值),新语言结构信息种类::特征值,
        新语言结构目的细目::陈述,{},
        {{"W",K::领域对象引用,R::主体,{C::正式信息节点}},
         {"N",K::领域对象引用,R::主体,{C::正式信息节点},true},
         {"F",K::特征类型引用,R::特征类型,{C::正式特征类型},true}},
        新语言结构来源种类::种子};
    auto& g=d.组合.emplace();
    g.子项组.push_back({"特征值",{"N","F"}});
    g.角色映射名={{"W","方向名称"}};
    g.常量类型=FT;
    g.常量组={值};
    if (!d.展开组合()) throw std::logic_error("direction reply composition incomplete");
    return d;
}

namespace {
const 新关系出现& 找项(const 新关系实例树& 网,std::int64_t 号) {
    const auto i=std::ranges::find(网.内容项组,号,&新关系出现::编号);
    if (i==网.内容项组.end()) throw std::logic_error("direction statement reference missing");
    return *i;
}

std::uint64_t 标量长度(const std::string& 文) {
    if (!新_语言类::严格UTF8字节串有效(文)) throw std::logic_error("invalid direction text");
    return static_cast<std::uint64_t>(std::ranges::count_if(文,[](unsigned char c){return (c&0xc0)!=0x80;}));
}
}

// 原问限定“前者、后者”及被问义项。答语本身必须明说哪一个词，且陈述所选关系和准确值。
bool 方向答网核同(const 正式表达需求& e,const 新关系实例树& 原问,
    const 新提问单选绑定& 选,const 新关系实例树& 答) {
    const auto 组=取名称选择项(原问,e);
    if (组.empty() || std::ranges::find(组,选)==组.end() || 答.内容项组.size()!=1
        || 答.根.has_value()==false || 答.根.value().表达用途!=新表达用途::陈述) return false;
    const auto& 根=找项(原问,原问.根.value().内容引用);
    const auto& 项=答.内容项组.front();
    return 答.根.value().内容引用==项.编号 && 项.角色映射.size()==1
        && (std::get<正式表达名称方向>(e.表达对象).限本次
            ? 项.角色映射==找项(原问,选.内容编号).角色映射 : 项.角色映射.front()==根.角色映射.front())
        && 项.内容==找项(原问,选.内容编号).内容
        && 项.原文范围组.size()==1 && 项.原文范围组.front().起始==0
        && 项.原文范围组.front().长度>0 && 项.所用知识组.size()==1 && 有效(项.所用知识组.front());
}

namespace {
bool 同方向角色(const 正式表达需求& e,const 新正式消息角色材料& a,bool 发送) {
    const auto& x=std::get<正式表达名称方向>(e.表达对象);
    return a.事实 && a.内部交互场景==x.内部场景
        && a.说话者==(发送 ? e.说话者.节点 : e.受话者.节点)
        && a.受话者==(发送 ? e.受话者.节点 : e.说话者.节点)
        && a.消息.窗口节点==e.成文参数.交互窗口 && a.消息.场景节点==e.成文参数.交互作用域;
}

bool 同会话(const 新外设消息信息& a,const 新外设消息信息& b) {
    return a.来源.公开宿主会话==b.来源.公开宿主会话 && a.来源.对话框标识==b.来源.对话框标识;
}

std::optional<新方向称名端> 原称名(const 正式表达需求& e,const 新接收认知来源键& 键,
    const 新正式消息角色材料& 原,const 新接收统一含义& a) {
    const auto& x=std::get<正式表达名称方向>(e.表达对象);
    const auto 端=解码方向称名(a);
    if (a.来源!=键 || a.节点!=x.采用含义 || a.网.身份!=a.节点 || a.原文材料!=原.消息.正文材料节点
        || a.语言!=e.成文参数.语言节点 || a.说话者!=原.说话者 || a.受话者!=原.受话者
        || !端 || 端->名称.节点!=x.词条 || 端->比较.节点!=x.比较概念 || !端->例证
        || 端->例证->主体[0]!=x.左方 || 端->例证->主体[1]!=x.参照
        || 端->例证->类型!=x.比较类型 || 端->例证->单位!=x.单位) return {};
    return 端;
}
}

新接收指代调用状态 方向答语内部::核答复来源(const 新_语言类& 语言,const 正式表达需求& e,
    新名称方向答据& 据,std::vector<基础联合节点快照>& 原含义保护,std::stop_token 停止) {
    using R=新接收指代调用状态;
    using U=新语言含义采用状态;
    const auto& x=std::get<正式表达名称方向>(e.表达对象);
    const auto& a=据.回答;
    const auto 原=语言.读取正式消息角色(x.原消息,新外设消息方向::接收);
    const auto 发=语言.读取正式消息角色(a.发送消息,新外设消息方向::发送);
    const auto 收=语言.读取正式消息角色(a.接收消息,新外设消息方向::接收);
    for (const auto* r:{&原,&发,&收}) {
        if (r->状态!=R::已完成) return r->状态;
        if (!r->信息) return R::结构不一致;
        if (!同方向角色(e,*r->信息,r==&发)) return R::输入拒绝;
        const auto& p=r->信息->证据预期;
        if (p.节点组.empty() || p.字段集合组.empty()) return R::目标保护未装配;
        auto& t=据.消息保护;
        t.节点组.insert(t.节点组.end(),p.节点组.begin(),p.节点组.end());
        t.字段集合组.insert(t.字段集合组.end(),p.字段集合组.begin(),p.字段集合组.end());
        t.外部关系集合组.insert(t.外部关系集合组.end(),p.外部关系集合组.begin(),p.外部关系集合组.end());
    }
    const auto& m=原.信息->消息;
    const auto& s=发.信息->消息;
    const auto& r=收.信息->消息;
    const auto& o=发.信息->对应待发输出;
    if (!o || !有效(o->消息节点) || o->表达需求!=a.表达需求 || s.对应输出消息节点!=o->消息节点
        || (r.回应消息节点 && r.回应消息节点!=o->消息节点) || !同会话(m,s) || !同会话(s,r)
        || m.正式记录时间.纳秒>=s.正式记录时间.纳秒 || s.正式记录时间.纳秒>=r.正式记录时间.纳秒)
        return R::输入拒绝;

    // 读字段答复已逐项核对原问和所选绑定。只解码答语本身，不取例证的比较符号。
    if (a.含义.内容项组.size()!=1 || a.含义.内容项组.front().原文范围组.size()!=1)
        return R::结构不一致;
    const auto& 项=a.含义.内容项组.front();
    const auto& 范围=项.原文范围组.front();
    if (范围.长度!=static_cast<std::int64_t>(标量长度(r.UTF8正文))) return R::输入拒绝;
    if (x.用词序()) {
        据.同义概念=读取同义答复概念(a.含义,e);
        if (!据.同义概念) return R::结构不一致;
        const 新接收认知来源键 键{x.原消息,0,标量长度(m.UTF8正文),{}};
        auto u=语言.读取名称学习词序(键,*原.信息,x.采用含义,e.成文参数.语言节点);
        if (u.状态==U::资源失败) return R::资源失败;
        if (u.状态==U::前提已变化) return R::前提已变化;
        if (u.词序节点!=x.采用含义 || !u.词序 || u.完整保护.empty()
            || std::ranges::count_if(u.词序->词段组,[&](const auto& p){return p.词条==x.词条;})!=1)
            return R::输入拒绝;
        原含义保护=std::move(u.完整保护);
        据.输出=o->消息节点;
        据.窗口收件时间=o->窗口收件时间;
        return R::已完成;
    }
    const auto& 叶=std::get<新静态含义单元>(项.内容);
    const auto& 值=std::get<新类型化表达值>(std::get<新特征值谓项>(叶.谓项).值);
    const auto* v=std::get_if<std::int64_t>(&值.准确值);
    if (!v || *v < -1 || *v > 1 || 值.类型!=x.方向类型 || 有效(值.单位)) return R::结构不一致;
    if (停止.stop_requested()) return R::前提已变化;
    const 新接收认知来源键 键{x.原消息,0,标量长度(m.UTF8正文),{}};
    auto u=语言.读取正式接收统一含义(键);
    if (u.状态==U::资源失败) return R::资源失败;
    if (u.状态==U::前提已变化 || u.状态==U::未找到) return R::前提已变化;
    if (u.状态!=U::已采用 || !u.信息 || u.完整保护.empty()) return R::结构不一致;
    if (!原称名(e,键,*原.信息,*u.信息)) return R::输入拒绝;
    原含义保护=std::move(u.完整保护);
    据.输出=o->消息节点;
    据.窗口收件时间=o->窗口收件时间;
    据.方向=*v;
    return R::已完成;
}

基础节点组追加状态 新_语言类::核取方向回答(const 接收正式语言读取依赖& 读,
    const 正式表达需求& e,稳定编码 E,稳定编码 发送,稳定编码 接收,
    方向省略匹配& 匹配结果,std::stop_token 停止) {
    using S=基础节点组追加状态;
    using R=新接收指代调用状态;
    using U=新语言含义采用状态;
    using N=概念名称关系查询状态;
    using L=新来源子场景状态;
    const auto& x=std::get<正式表达名称方向>(e.表达对象);
    const auto 语种=e.成文参数.语言节点;
    const auto 原=读取正式消息角色(x.原消息,新外设消息方向::接收);
    const auto 回=读取正式消息角色(接收,新外设消息方向::接收);
    const auto 发=读取正式消息角色(发送,新外设消息方向::发送);
    for (const auto* r:{&原,&发,&回}) {
        if (r->状态==R::资源失败) return S::资源失败;
        if (r->状态==R::结构不一致 || r->状态==R::发布未知) return S::内部不一致;
        if (r->状态!=R::已完成 || !r->信息) return S::预期不符;
        if (!同方向角色(e,*r->信息,r==&发)) return S::入口拒绝;
    }
    const auto& m=原.信息->消息;
    const auto& 答=回.信息->消息;
    const auto& 实发=发.信息->消息;
    const auto& 输出=发.信息->对应待发输出;
    if (m.消息节点!=x.原消息 || 答.消息节点!=接收 || 实发.消息节点!=发送
        || !输出 || 输出->表达需求!=E || 实发.对应输出消息节点!=输出->消息节点
        || (答.回应消息节点 && 答.回应消息节点!=输出->消息节点)
        || !同会话(m,实发) || !同会话(实发,答)
        || m.正式记录时间.纳秒>=实发.正式记录时间.纳秒
        || 实发.正式记录时间.纳秒>=答.正式记录时间.纳秒) return S::入口拒绝;
    const 新接收认知来源键 键{x.原消息,0,标量长度(m.UTF8正文),{}};
    const auto u=x.用词序() ? 读取名称学习词序(键,*原.信息,x.采用含义,语种) : 读取正式接收统一含义(键);
    if (u.状态==U::资源失败) return S::资源失败;
    if (u.状态==U::前提已变化 || u.完整保护.empty()) return S::预期不符;
    std::optional<新方向称名端> 端;
    新名称方向读取结果 n;
    const bool 首次=x.首次名称();
    bool 特征=false;
    if (x.用词序()) {
        if (u.词序节点!=x.采用含义 || !u.词序
            || (首次 && 读.词->读取已装配名称挂接类型()!=x.方向类型)) return S::入口拒绝;
        size_t pos=0,次数=0;
        for (const auto& p:u.词序->词段组) if (p.词条) {
            const auto& 角色=u.词序->角色组.at(pos++);
            if (p.词条!=x.词条) continue;
            if (u.待决材料) {
                if (角色.参数!=新语言知识参数角色::特征类型 && 角色.参数!=新语言知识参数角色::目标存在) return S::入口拒绝;
                特征=角色.参数==新语言知识参数角色::特征类型;
            } else {
                using C=新语言知识角色类别;
                using K=新语言知识状态;
                const auto 模式=获取表达模式(u.词序->模式,*读.词);
                if (模式.状态==K::工程未完成 || 模式.状态==K::额度不足) return S::资源失败;
                if (!模式.信息 || 模式.状态!=K::已完成) return S::预期不符;
                const auto 结构=获取结构概念(模式.信息->结构概念节点);
                if (结构.状态==K::工程未完成 || 结构.状态==K::额度不足) return S::资源失败;
                if (!结构.信息 || 结构.状态!=K::已完成) return S::预期不符;
                const auto& 组=结构.信息->定义.含义角色组;
                if (角色.角色编号<0 || static_cast<size_t>(角色.角色编号)>=组.size()) return S::入口拒绝;
                const auto& a=组.at(static_cast<size_t>(角色.角色编号));
                if (a.参数角色!=角色.参数 || a.允许类别组.size()!=1) return S::入口拒绝;
                const auto 类别=a.允许类别组.front();
                特征=类别==C::正式特征类型 || 类别==C::I64标量特征类型;
                if (!特征 && 类别!=C::存在概念) return S::入口拒绝;
            }
            ++次数;
        }
        if (次数!=1) return S::入口拒绝;
    } else {
        if (u.状态!=U::已采用 || !u.信息 || u.完整保护.empty()) return S::内部不一致;
        端=原称名(e,键,*原.信息,*u.信息);
        if (!端) return S::入口拒绝;
        n=读.名称->读取词义方向保护(x.比较概念,x.词条);
        if (n.状态==N::资源失败) return S::资源失败;
        if (n.状态==N::读取漂移 || n.状态==N::依赖已变化) return S::预期不符;
        if (n.状态==N::依赖不存在 || n.状态==N::未找到) return S::入口拒绝;
        if (n.状态!=N::已找到 || n.完整保护.empty()) return S::内部不一致;
        if (n.当前值
            || n.类型!=x.方向类型) return S::入口拒绝;
    }

    auto& 保护=匹配结果.保护;
    std::vector<新正式提问单选项> 选项;
    const auto 问=读取提问原含义(E,保护,&选项);
    if (!问 || 保护.empty()) return S::预期不符;
    if (首次 ? (!选项.empty() || !核首次名称原问(*问,e))
             : (选项.empty() || 取名称选择项(*问,e).size()!=选项.size())) return S::预期不符;
    const auto 出站=读.世界->读取出站表达解释场景(E);
    if (出站.状态==L::资源失败) return S::资源失败;
    if (出站.状态==L::前提已变化 || 出站.状态==L::未建立) return S::预期不符;
    if (出站.状态!=L::已存在 || !出站.绑定) return S::内部不一致;
    if (出站.绑定->场景()!=问->所属语言场景) return S::入口拒绝;
    const auto 纳入=[&](const auto& 批) { 保护.insert(保护.end(),批.begin(),批.end()); };
    纳入(u.完整保护);
    纳入(n.完整保护);

    std::optional<新语境义项读据> ds;
    if (x.限本次) {
        auto 当前=读取单次词义候选(u.词序->前置来源,x.采用含义,*读.词,*读.名称,*读.存在概念);
        if(当前.状态==新语言分界工程状态::资源失败) return S::资源失败;
        if(!当前.信息 || 当前.信息->词条!=x.词条 || 当前.信息->候选.size()!=选项.size()) return S::预期不符;
        for(const auto& c:当前.信息->候选) {
            if(!c.有区别依据() || std::ranges::count_if(选项,[&](const auto& t){
                return t.绑定.成员==新类型化表达值{x.方向类型,{},c.概念};
            })!=1) return S::预期不符;
        }
        纳入(当前.信息->保护);
        ds=std::move(*当前.信息);
    }
    using K=新语言知识状态;
    using P=表达模式匹配状态;
    using T=方向称名取材状态;
    const auto 知识状态=[](K s){
        if (s==K::已完成) return S::已完成;
        if (s==K::额度不足 || s==K::工程未完成) return S::资源失败;
        if (s==K::读取漂移 || s==K::未找到) return S::预期不符;
        return S::内部不一致;
    };
    if (停止.stop_requested()) return S::预期不符;
    const auto 列表=枚举全部表达模式(语种,*读.词,true);
    if (列表.状态!=K::已完成) return 知识状态(列表.状态);
    const std::array 结构组{方向答语结构(x.方向类型,1),方向答语结构(x.方向类型,0),
        方向答语结构(x.方向类型,-1)};
    auto& 网=匹配结果.网;
    auto& 选中=匹配结果.选中;
    for (const auto& m0:列表.信息组) {
        if (停止.stop_requested()) return S::预期不符;
        if (m0.定义.映射组.size()!=(首次 ? 2u : 1u)) continue;
        const auto k=获取结构概念(m0.结构概念节点);
        if (k.状态!=K::已完成) return 知识状态(k.状态);
        if (!k.信息 || k.完整保护.empty()) return S::内部不一致;
        const auto& d=k.信息->定义;
        if (ds ? d!=概念所指结构(x.方向类型,1) : 首次 ? d!=首次名称结构(x.方向类型,false) : std::ranges::find(结构组,d)==结构组.end()) continue;
        const auto 模式=获取表达模式(m0.节点,*读.词);
        if (模式.状态!=K::已完成) return 知识状态(模式.状态);
        if (!模式.信息 || 模式.完整保护.empty()) return S::内部不一致;
        const auto& m1=*模式.信息;
        if (m1.语言节点!=语种 || m1.结构概念节点!=k.信息->节点 || m1.定义!=m0.定义)
            return S::预期不符;
        纳入(k.完整保护);
        纳入(模式.完整保护);
        const auto 匹配=匹配正式表达模式(答.UTF8正文,m1,false,停止);
        if (匹配.状态==P::停止 || 匹配.状态==P::前提变化) return S::预期不符;
        if (匹配.状态==P::额度不足) return S::资源失败;
        if (匹配.状态!=P::已完成) return S::内部不一致;
        if (匹配.候选组.size()>1) { 匹配结果.歧义=true; return S::入口拒绝; }
        for (const auto& 解:匹配.候选组) {
            const auto 槽=绑定正式模式局部角色(m1.定义,解.材料);
            if (ds) {
                if (!槽 || !槽->contains("C0")) return S::内部不一致;
                bool 漂移=false;
                const auto c=解读所指成分(槽->at("C0"),*ds,语种,*读.词,保护,漂移,匹配结果.歧义);
                if (漂移) return S::预期不符;
                if (匹配结果.歧义) return S::入口拒绝;
                if (!c) continue;
                if (选中) {匹配结果.歧义=true;return S::入口拒绝;}
                const auto i=std::ranges::find_if(选项,[&](const auto& t){
                    return t.绑定.成员==新类型化表达值{x.方向类型,{},*c};});
                if(i==选项.end()) return S::预期不符;
                const auto 范围=读.存在概念->读取词条身份范围概念保护();
                if (范围.状态==正式结构操作状态::依赖未就绪) return S::预期不符;
                if (范围.状态!=正式结构操作状态::已读取 || !范围.信息) return S::预期不符;
                纳入(范围.完整保护组);
                网=*d.句型展开;
                auto& 项=网.内容项组.front();
                auto& 叶=std::get<新静态含义单元>(项.内容);
                叶.主体=新绑定指称{新指称类别::正式信息,x.词条,范围.信息->节点};
                const 新绑定指称 所指{新指称类别::概念,*c};
                std::get<新特征值谓项>(叶.谓项).值=新表达指称{所指};
                项.角色映射.front().指称=所指;
                项.所用知识组={m1.节点};
                项.原文范围组={{0,static_cast<std::int64_t>(标量长度(答.UTF8正文))}};
                if(!方向答网核同(e,*问,i->绑定,网)) return S::入口拒绝;
                选中=i->节点;
                continue;
            }
            if (!槽 || !槽->contains("W")) return S::内部不一致;
            const auto w=读取方向称名指称(true,语种,std::string(槽->at("W")),*读.词,
                *读.存在概念,*读.名称,*读.特征,*读.世界);
            if (w.状态==T::资源失败) return S::资源失败;
            if (w.状态==T::前提变化) return S::预期不符;
            if (w.状态==T::多义 || 选中) { 匹配结果.歧义=true; return S::入口拒绝; }
            if (w.状态!=T::已读取 || w.指称.节点!=x.词条) continue;
            if (首次) {
                if (!槽->contains("C")) return S::内部不一致;
                const auto other=读取方向称名指称(true,语种,std::string(槽->at("C")),*读.词,
                    *读.存在概念,*读.名称,*读.特征,*读.世界);
                if (other.状态==T::资源失败) return S::资源失败;
                if (other.状态==T::前提变化) return S::预期不符;
                if (other.状态!=T::已读取 || other.指称.节点==x.词条) continue;
                const auto names=读.名称->读取词条名称候选保护(other.指称.节点);
                if (names.状态==N::资源失败 || names.状态==N::读取未完成 || names.状态==N::工程未完成) return S::资源失败;
                if (names.状态==N::读取漂移 || names.状态==N::依赖已变化) return S::预期不符;
                if (names.状态==N::未找到) continue;
                if (names.状态!=N::已找到 || names.完整保护.empty()) return S::内部不一致;
                std::optional<稳定编码> C;
                for (const auto& row:names.候选组) {
                    const auto* 普通=std::get_if<概念名称关系信息>(&row);
                    if (!普通 || 普通->词条节点!=other.指称.节点) continue;
                    const auto id=普通->概念节点;
                    const auto 概念=特征 ? 读.特征概念->读取正式概念身份保护(id) : 读.存在概念->读取正式概念身份保护(id);
                    using O=正式概念读取状态;
                    if (概念.状态==O::非本提供者概念) continue;
                    if (概念.状态!=O::已读取 || !概念.身份 || 概念.身份->完整保护组.empty()) return S::预期不符;
                    if (概念.身份->定义待完善) return S::入口拒绝;
                    if (C && *C!=id) { 匹配结果.歧义=true; return S::入口拒绝; }
                    C=id;
                    纳入(概念.身份->完整保护组);
                }
                if (!C) continue;
                if (!网.内容项组.empty()) { 匹配结果.歧义=true;return S::入口拒绝; }
                纳入(w.保护);纳入(other.保护);纳入(names.完整保护);
                网=*d.句型展开;
                auto& 项=网.内容项组.front();
                auto& 叶=std::get<新静态含义单元>(项.内容);
                叶.主体=w.指称;
                std::get<新特征值谓项>(叶.谓项).值=新表达指称{新绑定指称{新指称类别::概念,*C}};
                项.所用知识组={m1.节点};
                项.原文范围组={{0,static_cast<std::int64_t>(标量长度(答.UTF8正文))}};
                continue;
            }
            if (w.指称!=端->名称) continue;
            纳入(w.保护);

            // 从命中的陈述模板读值。只用原问补齐省略的关系和类型，不用例证数值推词义。
            网=*d.句型展开;
            auto& 项=网.内容项组.front();
            auto& 叶=std::get<新静态含义单元>(项.内容);
            auto& p=std::get<新特征值谓项>(叶.谓项);
            const auto& 值=std::get<新类型化表达值>(p.值);
            const auto i=std::ranges::find_if(选项,[&](const auto& t){return t.绑定.成员==值;});
            if (i==选项.end()) return S::内部不一致;
            const auto& 据=std::get<新静态含义单元>(找项(*问,i->绑定.内容编号).内容);
            叶.主体=据.主体;
            p.特征类型=std::get<新特征值谓项>(据.谓项).特征类型;
            项.角色映射.front().指称=w.指称;
            项.所用知识组={m1.节点};
            项.原文范围组={{0,static_cast<std::int64_t>(标量长度(答.UTF8正文))}};
            if (!方向答网核同(e,*问,i->绑定,网)) return S::入口拒绝;
            选中=i->节点;
        }
    }
    if (首次 ? !读取同义答复概念(网,e) : !选中) return S::入口拒绝;
    if (停止.stop_requested()) return S::预期不符;
    匹配结果.原消息=原.信息->证据预期;
    匹配结果.回话=回.信息->证据预期;
    匹配结果.出站=出站.绑定->绑定预期();
    return S::已完成;
}
} // namespace 海中鱼巣
