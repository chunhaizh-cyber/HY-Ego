#include "语言.方向答语.h"
#include "语言.方向称名.h"
#include "语言含义图.数据.h"
#include "概念_名称关系类.h"
#include "新_自然语言世界树类.h"
#include <algorithm>
#include <stdexcept>

namespace 海中鱼巣 {
新语言结构概念定义 方向答语结构(稳定编码 FT,std::int64_t 值) {
    using K=新语言知识角色种类;
    using R=新语言知识参数角色;
    using C=新语言知识角色类别;
    if (!有效(FT) || 值 < -1 || 值 > 1) throw std::logic_error("invalid direction statement");
    新语言含义网 网;
    网.顶层项组={{std::nullopt,新表达用途::陈述,0}};
    新特征值谓项 方向{新模板局部指称{"F"},新类型化表达值{FT,{},值}};
    网.内容项组.push_back({0,新静态含义单元{新模板局部指称{"N"},方向},{},{},
        {{"方向名称",新模板局部指称{"W"}}}});
    return {"SC-名称方向-词义陈述-"+std::to_string(值),新语言结构信息种类::特征值,
        新语言结构目的细目::陈述,{},
        {{"W",K::领域对象引用,R::主体,{C::正式信息节点}},
         {"N",K::领域对象引用,R::主体,{C::正式信息节点},true},
         {"F",K::特征类型引用,R::特征类型,{C::正式特征类型},true}},
        新语言结构来源种类::种子,std::move(网)};
}

namespace {
const 新含义内容项& 找项(const 新语言含义网& 网,std::int64_t 号) {
    const auto i=std::ranges::find(网.内容项组,号,&新含义内容项::编号);
    if (i==网.内容项组.end()) throw std::logic_error("direction statement reference missing");
    return *i;
}

std::uint64_t 标量长度(const std::string& 文) {
    if (!新_语言类::严格UTF8字节串有效(文)) throw std::logic_error("invalid direction text");
    return static_cast<std::uint64_t>(std::ranges::count_if(文,[](unsigned char c){return (c&0xc0)!=0x80;}));
}
}

// 原问限定“前者、后者”及被问义项。答语本身必须明说哪一个词，且陈述所选关系和准确值。
bool 方向答网核同(const 正式表达需求& e,const 新语言含义网& 原问,
    const 新提问单选绑定& 选,const 新语言含义网& 答) {
    const auto 组=取方向原问选项(原问,e);
    if (组.size()!=3 || std::ranges::find(组,选)==组.end() || 答.内容项组.size()!=1
        || 答.顶层项组.size()!=1 || 答.顶层项组.front().表达用途!=新表达用途::陈述) return false;
    const auto& 根=找项(原问,原问.顶层项组.front().内容引用);
    const auto& 项=答.内容项组.front();
    return 答.顶层项组.front().内容引用==项.编号 && 项.角色映射.size()==1
        && 项.角色映射.front()==根.角色映射.front()
        && 项.内容==找项(原问,选.内容编号).内容
        && 项.原文范围组.size()==1 && 项.原文范围组.front().起始==0
        && 项.原文范围组.front().长度>0 && 项.所用知识组.size()==1 && 有效(项.所用知识组.front());
}

基础节点组追加状态 新_语言类::核取方向回答(const 接收正式语言读取依赖& 读,
    const 正式表达需求& e,稳定编码 E,稳定编码 发送,稳定编码 接收,
    const 基础只读预期& 来源保护,std::stop_token 停止) {
    using S=基础节点组追加状态;
    using R=新接收指代调用状态;
    using U=新语言含义采用状态;
    using N=概念名称关系查询状态;
    using L=新来源子场景状态;
    const auto& x=std::get<正式表达名称方向>(e.表达对象);
    const auto 语种=e.成文参数.语言节点;
    const auto 原=读取正式消息角色(x.原消息,新外设消息方向::接收);
    const auto 回=读取正式消息角色(接收,新外设消息方向::接收);
    for (const auto* r:{&原,&回}) {
        if (r->状态==R::资源失败) return S::资源失败;
        if (r->状态==R::结构不一致 || r->状态==R::发布未知) return S::内部不一致;
        if (r->状态!=R::已完成 || !r->信息) return S::预期不符;
        const auto& a=*r->信息;
        if (!a.事实 || a.内部交互场景!=x.内部场景 || a.说话者!=e.受话者.节点
            || a.受话者!=e.说话者.节点 || a.消息.窗口节点!=e.成文参数.交互窗口
            || a.消息.场景节点!=e.成文参数.交互作用域) return S::入口拒绝;
    }
    const auto& m=原.信息->消息;
    const auto& 答=回.信息->消息;
    if (!答.回应消息节点 || m.消息节点!=x.原消息 || 答.消息节点!=接收
        || m.来源.公开宿主会话!=答.来源.公开宿主会话 || m.来源.对话框标识!=答.来源.对话框标识
        || m.正式记录时间.纳秒>=答.正式记录时间.纳秒) return S::入口拒绝;
    const 新接收认知来源键 键{x.原消息,0,标量长度(m.UTF8正文),{}};
    const auto u=读取正式接收统一含义(键);
    if (u.状态==U::资源失败) return S::资源失败;
    if (u.状态==U::前提已变化 || u.状态==U::未找到) return S::预期不符;
    if (u.状态!=U::已采用 || !u.信息 || u.完整保护.empty()) return S::内部不一致;
    const auto& a=*u.信息;
    const auto 端=解码方向称名(a);
    if (a.来源!=键 || a.节点!=x.采用含义 || a.网.身份!=a.节点 || a.原文材料!=m.正文材料节点
        || a.语言!=语种 || a.说话者!=原.信息->说话者 || a.受话者!=原.信息->受话者
        || !端 || 端->名称.节点!=x.词条 || 端->比较.节点!=x.比较概念 || !端->例证
        || 端->例证->主体[0]!=x.左方 || 端->例证->主体[1]!=x.参照
        || 端->例证->类型!=x.比较类型 || 端->例证->单位!=x.单位) return S::入口拒绝;
    const auto n=读.名称->读取名称方向保护(x.名称关系,x.比较概念,x.词条);
    if (n.状态==N::资源失败) return S::资源失败;
    if (n.状态==N::读取漂移 || n.状态==N::依赖已变化) return S::预期不符;
    if (n.状态==N::依赖不存在 || n.状态==N::未找到) return S::入口拒绝;
    if (n.状态!=N::已找到 || n.完整保护.empty()) return S::内部不一致;
    if (!n.名称.方向待定() || n.名称.角色!=概念名称角色::别名 || n.当前值
        || n.特征!=x.方向特征 || n.类型!=x.方向类型) return S::入口拒绝;

    std::vector<基础联合节点快照> 保护;
    std::vector<新正式提问单选项> 选项;
    const auto 问=读取提问原含义(E,保护,&选项);
    if (!问 || 保护.empty() || 选项.size()!=3 || 取方向原问选项(*问,e).size()!=3) return S::预期不符;
    const auto 出站=读.世界->读取出站表达解释场景(E);
    if (出站.状态==L::资源失败) return S::资源失败;
    if (出站.状态==L::前提已变化 || 出站.状态==L::未建立) return S::预期不符;
    if (出站.状态!=L::已存在 || !出站.绑定) return S::内部不一致;
    if (出站.绑定->场景()!=问->所属语言场景) return S::入口拒绝;
    const auto 纳入=[&](const auto& 批) { 保护.insert(保护.end(),批.begin(),批.end()); };
    纳入(u.完整保护);
    纳入(n.完整保护);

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
    新语言含义网 网;
    std::optional<稳定编码> 选中;
    for (const auto& m0:列表.信息组) {
        if (停止.stop_requested()) return S::预期不符;
        if (m0.定义.映射组.size()!=1 || m0.定义.映射组.front().含义角色局部编号!="W") continue;
        const auto k=获取结构概念(m0.结构概念节点);
        if (k.状态!=K::已完成) return 知识状态(k.状态);
        if (!k.信息 || k.完整保护.empty()) return S::内部不一致;
        const auto& d=k.信息->定义;
        if (std::ranges::find(结构组,d)==结构组.end()) continue;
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
        for (const auto& 解:匹配.候选组) {
            const auto 槽=绑定正式模式局部角色(m1.定义,解.材料);
            if (!槽 || 槽->size()!=1 || !槽->contains("W")) return S::内部不一致;
            const auto w=读取方向称名指称(true,语种,std::string(槽->at("W")),*读.词,
                *读.存在概念,*读.名称,*读.特征,*读.世界);
            if (w.状态==T::资源失败) return S::资源失败;
            if (w.状态==T::前提变化) return S::预期不符;
            if (w.状态!=T::已读取 || w.指称!=端->名称 || 选中) return S::入口拒绝;
            纳入(w.保护);

            // 从命中的陈述模板读值。只用原问补齐省略的关系和类型，不用例证数值推词义。
            网=*d.含义网模板;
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
    if (!选中) return S::入口拒绝;
    if (停止.stop_requested()) return S::预期不符;
    const auto 场景=读.世界->建立或取得接收来源场景(接收);
    if (场景.状态==L::资源失败) return S::资源失败;
    if (场景.状态==L::前提已变化) return S::预期不符;
    if ((场景.状态!=L::已存在 && 场景.状态!=L::已建立) || !场景.信息
        || 场景.信息->来源节点!=接收) return S::内部不一致;
    const auto 实读=读.世界->读取接收来源场景(接收);
    if (实读.状态==L::资源失败) return S::资源失败;
    if (实读.状态==L::前提已变化 || 实读.状态==L::未建立) return S::预期不符;
    if (实读.状态!=L::已存在 || !实读.信息 || 实读.完整保护.empty()) return S::内部不一致;
    if (实读.信息->场景节点!=场景.信息->场景节点 || 实读.信息->来源节点!=接收) return S::预期不符;
    网.所属语言场景=实读.信息->场景节点;
    纳入(实读.完整保护);
    const auto 写=保存已核提问回答(E,发送,接收,网,保护,来源保护,选中,&e,停止,
        {&原.信息->证据预期,&回.信息->证据预期,&出站.绑定->绑定预期()});
    if (写!=S::已完成) return 写;
    const auto 复核=读取名称方向回答(E);
    if (!复核 || 复核->发送消息!=发送 || 复核->接收消息!=接收) return S::预期不符;
    网.身份=复核->节点;
    return 复核->含义==网 ? S::已完成 : S::内部不一致;
}
} // namespace 海中鱼巣
