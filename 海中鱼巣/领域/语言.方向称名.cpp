#include "语言.方向称名.h"
#include "新_词类.h"
#include "概念_存在类.h"
#include "概念_名称关系类.h"
#include "新_特征类.h"
#include "新_自然语言世界树类.h"
#include "概念_二次特征类.h"
#include <algorithm>
#include <limits>
#include <set>
#include <stdexcept>

namespace 海中鱼巣 {
// count=1 为省略了被说明词的陈述，其余是同一特征的多个可选概念。
新语言结构概念定义 概念所指结构(稳定编码 F,std::size_t count) {
    using K=新语言知识角色种类;
    using R=新语言知识参数角色;
    using C=新语言知识角色类别;
    const bool 问=count>1;
    新语言结构概念定义 d{"SC-语境所指-"+std::to_string(count),新语言结构信息种类::特征值,
        问 ? 新语言结构目的细目::选择问 : 新语言结构目的细目::陈述,{},
        {{"W",K::领域对象引用,R::主体,{C::正式信息节点},!问}},新语言结构来源种类::种子};
    auto& g=d;
    g.固定特征类型=F;
    if (问) {
        g.算子=新内容算子种类::态度;
        g.根角色={"H","L"};
        d.含义角色组.push_back({"H",K::领域对象引用,R::询求者,{C::存在},true});
        d.含义角色组.push_back({"L",K::领域对象引用,R::受询者,{C::存在},true});
    }
    g.子项组.push_back({"特征值",{"W"}});
    for(size_t i=0;i<count;++i) {
        const auto key="C"+std::to_string(i);
        d.含义角色组.push_back({key,K::概念引用,R::归类概念,{C::存在概念}});
        g.子项组.front().局部组.push_back(key);
        g.角色映射名.emplace(key,"所指");
    }
    if (!count || !d.展开句型()) throw std::logic_error("concept reference composition incomplete");
    return d;
}

// 仅在本次候选的有源词条序列内解析整个名词短语。每个分段均须重新取得同语种正式身份。
std::optional<稳定编码> 解读所指成分(std::string_view text,const 新语境义项读据& ds,稳定编码 lang,
    const 新_词类& words,std::vector<基础联合节点快照>& guard,bool& changed,bool& ambiguous) {
    using T=新词条保护状态;
    std::optional<稳定编码> result;
    const auto match=[&](const std::vector<稳定编码>& parts) {
        auto rest=text;
        if (parts.empty()) return false;
        for(auto id:parts) {
            auto t=words.读取词条保护(id);
            if(t.状态==T::资源失败) throw std::bad_alloc{};
            if(t.状态==T::前提已变化 || t.状态==T::未找到) {changed=true;return false;}
            if(t.状态!=T::已读取 || !t.信息 || t.信息->节点!=id || t.完整保护.empty())
                throw std::logic_error("reference component lost");
            const auto& w=*t.信息;
            if(w.语言节点!=lang || w.规范化合同节点!=严格UTF8字节精确规范化合同节点
                 || w.规范化词面.empty() || !rest.starts_with(w.规范化词面)) return false;
            const auto back=words.按规范化词面查询保护(lang,w.规范化合同节点,std::string(rest.substr(0,w.规范化词面.size())));
            if(back.状态==T::资源失败) throw std::bad_alloc{};
            if(back.状态!=T::已读取 || !back.信息 || back.信息->节点!=id) {changed=true;return false;}
            guard.insert(guard.end(),back.完整保护.begin(),back.完整保护.end());
            rest.remove_prefix(w.规范化词面.size());
        }
        return rest.empty();
    };
    for(const auto& z:ds.候选) {
        if (!z.有区别依据()) continue; // 保留在原问范围内，不从缺证或排除推得所指。
        const bool named=std::ranges::any_of(z.独立称名,[&](auto w){return match({w});});
        if(!named && !(z.上位 && z.中心词条 && match({*z.中心词条}))
            && !(z.依据 && z.描述角色!=新释义称名角色::无 && match(z.描述词))) continue;
        if (result && *result!=z.概念) {ambiguous=true;return {};}
        result=z.概念;
    }
    return changed || ambiguous ? std::nullopt : result;
}

// 组织与文面引用同一组合定义。仅将声明中的局部角色投影到正式取材步骤。
新表达组织知识定义 名称取材(const 新语言结构概念定义& sc) {
    const bool 选择=sc.细目==新语言结构目的细目::选择问;
    if(选择 && sc.有句型子项() && sc.固定特征类型.值 && sc.句型展开
        && sc==概念所指结构(sc.固定特征类型,sc.句型展开->内容项组.size()-1)) {
        新表达组织知识定义 d;
        d.适用类型={新表达用途::疑问,10};
        d.句型展开=*sc.句型展开;
        return d;
    }
    if (!sc.有句型子项() || !sc.句型展开 || (选择 ? sc!=方向选择结构(sc.常量类型)
        : sc.细目!=新语言结构目的细目::填项问 || !有效(sc.固定特征类型)))
        throw std::logic_error("invalid reference composition");
    using R=新组织绑定角色;
    新表达组织知识定义 d;
    d.适用类型={新表达用途::疑问,static_cast<std::uint8_t>(选择 ? 8 : 9)};
    std::map<std::string,R> 绑定{
        {"H",R::说话者},{"L",R::受话者},{"W",选择 ? R::方向名称 : R::正式信息},
        {"C",R::所属比较},{"A",R::被比较方},{"B",R::参照方},{"K",R::比较类型},
        {"N",R::正式信息},{"F",R::字段特征类型}};
    if (!选择) {
        // 局部编号由语言知识命名。只按正式角色声明将句型编译为取材步骤。
        绑定.clear();
        using P=新语言知识参数角色;
        std::set<P> 已有;
        for (const auto& r:sc.含义角色组) {
            if (!已有.insert(r.参数角色).second) throw std::logic_error("ambiguous information role");
            switch(r.参数角色) {
            case P::询求者: 绑定.emplace(r.局部编号,R::说话者); break;
            case P::受询者: 绑定.emplace(r.局部编号,R::受话者); break;
            case P::主体: 绑定.emplace(r.局部编号,R::正式信息); break;
            case P::特征值:
                if(r.种类!=新语言知识角色种类::查询变量) throw std::logic_error("missing query role");
                break;
            default: throw std::logic_error("unsupported information role");
            }
        }
    }
    for (auto r:{R::说话者,R::受话者,R::正式信息,R::字段特征类型,
                 R::方向名称,R::所属比较,R::被比较方,R::参照方,R::比较类型}) {
        d.取材步骤组.push_back({static_cast<std::int64_t>(d.取材步骤组.size()+1),新组织取材算子::绑定角色,r});
        if (!选择 && r==R::字段特征类型) break;
    }
    d.句型展开=*sc.句型展开;
    const auto 换=[&](新表达指称& v) {
        if (const auto* p=std::get_if<新模板局部指称>(&v)) v=新规则角色变量{绑定.at(p->局部角色)};
    };
    for (auto& 项:d.句型展开.内容项组) {
        for (auto& r:项.角色映射) 换(r.指称);
        if (auto* op=std::get_if<新内容算子>(&项.内容)) {
            for (auto& r:op->角色组) 换(r.指称);
        } else {
            auto& 叶=std::get<新静态含义单元>(项.内容);
            换(叶.主体);
            auto& p=std::get<新特征值谓项>(叶.谓项);
            换(p.特征类型);
            if (!选择) p.值=新表达指称{新疑问代词实例{0,{},0,static_cast<std::int64_t>(d.取材步骤组.size())}};
        }
    }
    return d;
}

新语言结构概念定义 首次名称结构(稳定编码 F,bool 问) {
    using K=新语言知识角色种类;
    using R=新语言知识参数角色;
    using C=新语言知识角色类别;
    新语言结构概念定义 d{问 ? "SC-名称挂接-填项" : "SC-名称挂接-明确别名",新语言结构信息种类::特征值,
        问 ? 新语言结构目的细目::填项问 : 新语言结构目的细目::陈述,{},
        {{"W",K::领域对象引用,R::主体,{C::正式信息节点}}},新语言结构来源种类::种子};
    auto& g=d;
    g.固定特征类型=F;
    if (问) {
        新内容算子 op{新内容算子种类::态度};
        op.态度种类=新态度种类::询问;
        op.确认范围=新确认范围::填项内容;
        op.角色组={{"询问者",新模板局部指称{"H"}},{"受询者",新模板局部指称{"L"}}};
        g.作用域.push_back(std::move(op));
        g.子项组.push_back({"特征值",{"W","V"}});
        d.含义角色组.push_back({"V",K::查询变量,R::特征值,{C::查询特征值},true});
        d.含义角色组.push_back({"H",K::领域对象引用,R::询求者,{C::存在},true});
        d.含义角色组.push_back({"L",K::领域对象引用,R::受询者,{C::存在},true});
    } else {
        g.子项组.push_back({"特征值",{"W","C"}});
        d.含义角色组.push_back({"C",K::概念引用,R::归类概念,{C::存在概念,C::特征概念}});
    }
    if (!d.展开句型()) throw std::logic_error("name reference composition incomplete");
    return d;
}

bool 核名称填项原问(const 新关系实例树& 网,const 正式表达需求& e) {
    const auto* n=std::get_if<正式表达名称方向>(&e.表达对象);
    if (!n || !n->用词序() || !网.根 || 网.根->表达用途!=新表达用途::疑问
        || 网.根->语言出现编号 || 网.内容项组.size()!=2) return false;
    // 沿已生成的作用域和内容引用核实原需求，不为某类业务再造一份预期问句。
    const auto 找=[&](std::int64_t id){return std::ranges::find(网.内容项组,id,&新关系出现::编号);};
    const auto root=找(网.根->内容引用);
    if (root==网.内容项组.end() || !root->角色映射.empty()) return false;
    const auto* op=std::get_if<新内容算子>(&root->内容);
    if (!op || op->种类!=新内容算子种类::态度 || op->态度种类!=新态度种类::询问
        || op->确认范围!=新确认范围::填项内容 || op->内容引用组.size()!=1 || op->角色组.size()!=2
        || op->量化方式 || op->数量值域 || !op->共享角色映射.empty()
        || std::ranges::count(op->角色组,新含义具名角色{"询问者",e.说话者})!=1
        || std::ranges::count(op->角色组,新含义具名角色{"受询者",e.受话者})!=1) return false;
    const auto sub=找(op->内容引用组.front());
    if (sub==网.内容项组.end() || !sub->角色映射.empty()) return false;
    const auto* 叶=std::get_if<新静态含义单元>(&sub->内容);
    const auto* W=叶 ? std::get_if<新绑定指称>(&叶->主体):nullptr;
    if (!W || W->节点!=(n->求句义() ? n->采用含义 : n->词条) || W->类别!=新指称类别::正式信息
        || !有效(W->范围概念) || 叶->时间 || 叶->范围) return false;
    const auto* 谓=std::get_if<新特征值谓项>(&叶->谓项);
    return 谓 && *谓==新特征值谓项{新绑定指称{新指称类别::特征类型,n->方向类型},
        新表达指称{新疑问代词实例{0,n->方向类型,root->编号,{}}}};
}

std::optional<稳定编码> 读取同义答复概念(const 新关系实例树& 网,const 正式表达需求& e) {
    const auto* n=std::get_if<正式表达名称方向>(&e.表达对象);
    if (!n || !n->用词序() || 网.内容项组.size()!=1 || 网.根.has_value()==false
        || 网.根.value().表达用途!=新表达用途::陈述) return {};
    const auto& i=网.内容项组.front();
    const auto* a=std::get_if<新静态含义单元>(&i.内容);
    if (!a || a->时间 || a->范围 || i.所用知识组.size()!=1 || i.原文范围组.size()!=1) return {};
    const auto* w=std::get_if<新绑定指称>(&a->主体);
    const auto* f=std::get_if<新特征值谓项>(&a->谓项);
    if (!w || w->节点!=n->词条 || w->类别!=新指称类别::正式信息 || !有效(w->范围概念)
        || !f || f->统一关系 || f->特征类型!=新表达指称{新绑定指称{新指称类别::特征类型,n->方向类型}}) return {};
    const auto* v=std::get_if<新表达指称>(&f->值);
    const auto* c=v ? std::get_if<新绑定指称>(v) : nullptr;
    if (!c || c->类别!=新指称类别::概念 || !有效(c->节点)) return {};
    return c->节点;
}

// 填项的词义限制域共享同一个待求位置。只有列项问才逐个引用选项子句。
bool 核名称问项映射(const 正式表达需求& e,const 新关系实例树& tree,std::span<const 新提问单选绑定> rows) {
    const auto* x=std::get_if<正式表达名称方向>(&e.表达对象);
    if (!x || !新_语言类::核名称方向表达定义(e)) return false;
    if (!核名称填项原问(tree,e)) {
        const auto choices=取名称选择项(tree,e);
        return !choices.empty() && std::ranges::is_permutation(choices,rows);
    }
    if (x->开放询问()) return rows.empty();
    if (rows.size()<2) return false;
    const auto 叶=std::ranges::find_if(tree.内容项组,[](const auto& item){
        return std::holds_alternative<新静态含义单元>(item.内容);
    });
    if (叶==tree.内容项组.end()) return false;
    std::set<稳定编码> seen;
    for (const auto& row:rows) {
        const auto* c=std::get_if<稳定编码>(&row.成员.准确值);
        if (row.内容编号!=叶->编号 || row.成员.类型!=x->方向类型 || 有效(row.成员.单位)
            || !c || !有效(*c) || !seen.insert(*c).second) return false;
    }
    return true;
}

// “指哪一个”与比较方向使用相同的选择作用域。词义项只允许概念身份，不能以选项位置作值。
std::vector<新提问单选绑定> 取名称选择项(const 新关系实例树& tree,const 正式表达需求& e) {
    const auto* x=std::get_if<正式表达名称方向>(&e.表达对象);
    if (!x || !新_语言类::核名称方向表达定义(e) || x->开放询问()) return {};
    if (!x->限本次) return 取方向原问选项(tree,e);
    if (!tree.根 || tree.根->表达用途!=新表达用途::疑问 || tree.内容项组.size()<3) return {};
    const auto& root=tree.内容项组.front();
    const auto* op=std::get_if<新内容算子>(&root.内容);
    if (root.编号!=tree.根->内容引用 || !root.角色映射.empty() || !op) return {};
    新内容算子 ask{新内容算子种类::态度};
    ask.态度种类=新态度种类::询问;
    ask.确认范围=新确认范围::单项选择;
    ask.角色组={{"询问者",e.说话者},{"受询者",e.受话者}};
    std::vector<新提问单选绑定> out;
    std::set<稳定编码> seen;
    std::optional<稳定编码> scope;
    for (size_t i=1;i<tree.内容项组.size();++i) {
        const auto& row=tree.内容项组[i];
        const auto* atom=std::get_if<新静态含义单元>(&row.内容);
        if (!atom || atom->范围 || atom->时间 || row.角色映射.size()!=1) return {};
        const auto* word=std::get_if<新绑定指称>(&atom->主体);
        const auto* pred=std::get_if<新特征值谓项>(&atom->谓项);
        if (!word || word->类别!=新指称类别::正式信息 || word->节点!=x->词条
            || !有效(word->范围概念) || (scope && *scope!=word->范围概念) || !pred || pred->统一关系
            || pred->特征类型!=新表达指称{新绑定指称{新指称类别::特征类型,x->方向类型}}) return {};
        scope=word->范围概念;
        const auto* arg=std::get_if<新表达指称>(&pred->值);
        const auto* ref=arg ? std::get_if<新绑定指称>(arg) : nullptr;
        if (!ref || ref->类别!=新指称类别::概念 || !有效(ref->节点) || !seen.insert(ref->节点).second
            || row.角色映射.front()!=新含义具名角色{"所指",*ref}) return {};
        ask.内容引用组.push_back(row.编号);
        out.push_back({row.编号,{x->方向类型,{},ref->节点}});
    }
    if (ask!=*op) return {};
    return out;
}

新语言结构概念定义 方向选择结构(稳定编码 FT) {
    using K=新语言知识角色种类;
    using R=新语言知识参数角色;
    using C=新语言知识角色类别;
    新语言结构概念定义 d{"SC-名称方向-数值选择",新语言结构信息种类::特征值,新语言结构目的细目::选择问,{},
        {{"H",K::领域对象引用,R::询求者,{C::存在},true},
         {"L",K::领域对象引用,R::受询者,{C::存在},true},
         {"W",K::领域对象引用,R::主体,{C::正式信息节点}},
         {"C",K::概念引用,R::归类概念,{C::特征概念},true},
         {"A",K::领域对象引用,R::主体,{C::存在}},
         {"B",K::领域对象引用,R::主体,{C::存在}},
         {"K",K::特征类型引用,R::特征类型,{C::正式特征类型}},
         {"N",K::领域对象引用,R::主体,{C::正式信息节点},true},
         {"F",K::特征类型引用,R::特征类型,{C::正式特征类型},true}},
        新语言结构来源种类::种子};
    auto& g=d;
    g.算子=新内容算子种类::态度;
    g.根角色={"H","L"};
    g.角色映射名={{"W","方向名称"},{"C","所属比较"},{"A","被比较方"},{"B","参照方"},{"K","比较类型"}};
    g.子项组.push_back({"特征值",{"N","F"}});
    g.常量类型=FT;
    g.常量组={1,0,-1};
    if (!d.展开句型()) throw std::logic_error("direction choice composition incomplete");
    return d;
}

新表达组织知识定义 方向询问组织定义(稳定编码 方向类型) {
    return 名称取材(方向选择结构(方向类型));
}

std::vector<新提问单选绑定> 取方向原问选项(const 新关系实例树& 网, const 正式表达需求& e) {
    using C = 新指称类别;
    if (!新_语言类::核名称方向表达定义(e) || 网.根.has_value()==false
        || 网.根.value().表达用途!=新表达用途::疑问 || 网.内容项组.size()!=4) return {};
    const auto& x = std::get<正式表达名称方向>(e.表达对象);
    const auto 找 = [&](std::int64_t 号) -> const 新关系出现* {
        const auto i = std::ranges::find(网.内容项组,号,&新关系出现::编号);
        return i==网.内容项组.end() || 号<0 ? nullptr : &*i;
    };
    const auto* 根 = 找(网.根.value().内容引用);
    if (!根 || 根->角色映射.size()!=5) return {};
    const auto* w = std::get_if<新绑定指称>(&根->角色映射.front().指称);
    if (!w || !有效(w->范围概念) || 根->角色映射!=std::vector<新含义具名角色>{
            {"方向名称",新绑定指称{C::正式信息,x.词条,w->范围概念}},
            {"所属比较",新绑定指称{C::概念,x.比较概念}},
            {"被比较方",新绑定指称{C::存在,x.左方}},
            {"参照方",新绑定指称{C::存在,x.参照}},
            {"比较类型",新绑定指称{C::特征类型,x.比较类型}}}) return {};
    const auto* 问 = std::get_if<新内容算子>(&根->内容);
    if (!问 || 问->种类!=新内容算子种类::态度 || 问->态度种类!=新态度种类::询问
        || 问->确认范围!=新确认范围::单项选择 || 问->内容引用组.size()!=3
        || !问->共享角色映射.empty() || 问->量化方式 || 问->数量值域
        || 问->角色组!=std::vector<新含义具名角色>{{"询问者",e.说话者},{"受询者",e.受话者}}) return {};
    std::vector<新提问单选绑定> 选项;
    std::optional<稳定编码> 范围;
    std::set<std::int64_t> 方向;
    for (const auto 号 : 问->内容引用组) {
        const auto* 项 = 找(号);
        if (!项 || !项->角色映射.empty()) return {};
        const auto* 叶 = std::get_if<新静态含义单元>(&项->内容);
        if (!叶 || 叶->时间 || 叶->范围) return {};
        const auto* n = std::get_if<新绑定指称>(&叶->主体);
        const auto* p = std::get_if<新特征值谓项>(&叶->谓项);
        if (!n || n->类别!=C::正式信息 || n->节点!=x.词条 || !有效(n->范围概念)
            || (范围 && *范围!=n->范围概念) || !p || p->统一关系
            || p->特征类型!=新表达指称{新绑定指称{C::特征类型,x.方向类型}}) return {};
        范围 = n->范围概念;
        const auto* v = std::get_if<新类型化表达值>(&p->值);
        if (!v || v->类型!=x.方向类型 || 有效(v->单位)) return {};
        const auto* i = std::get_if<std::int64_t>(&v->准确值);
        if (!i || *i < -1 || *i > 1 || !方向.insert(*i).second) return {};
        选项.push_back({号,*v});
    }
    return 选项;
}

namespace {
// 只在明确的说明结构中按有序引用找两端；物理存储顺序不决定比较方向。
const 新类型化表达值* 方向角色(const 新关系出现& 项) {
    if (项.角色映射.size()!=3 || 项.角色映射.back().名称!="名称对应方向") return nullptr;
    const auto* 值=std::get_if<新类型化表达值>(&项.角色映射.back().指称);
    if (!值 || !有效(值->类型) || 有效(值->单位)) return nullptr;
    const auto* 方向=std::get_if<std::int64_t>(&值->准确值);
    return 方向 && *方向>=-1 && *方向<=1 ? 值 : nullptr;
}

struct 称名结构 {
    const 新关系出现 *根, *命名;
    std::array<const 新关系出现*,2> 叶{};
};
std::optional<称名结构> 定位称名(const 新关系实例树& 网) {
    if (网.根.has_value()==false || 网.根.value().表达用途!=新表达用途::陈述) return {};
    const auto 找=[&](std::int64_t id) -> const 新关系出现* {
        const auto i=std::ranges::find(网.内容项组,id,&新关系出现::编号);
        return i==网.内容项组.end() ? nullptr : &*i;
    };
    const auto* 根=找(网.根.value().内容引用);
    if (!根) return {};
    if (网.内容项组.size()==1) return 称名结构{根,根};
    if (网.内容项组.size()!=5 || !根->角色映射.empty() || !根->原文范围组.empty()) return {};
    const auto* 说明=std::get_if<新篇章组合>(&根->内容);
    if (!说明 || 说明->种类!=新篇章组合种类::说明 || 说明->有序子项组.size()!=2) return {};
    const auto* 名=找(说明->有序子项组[0]);
    const auto* 例=找(说明->有序子项组[1]);
    if (!名 || !例 || !名->所用知识组.empty() || !例->所用知识组.empty()
        || !例->原文范围组.empty() || !例->角色映射.empty()) return {};
    const auto* 对=std::get_if<新篇章组合>(&例->内容);
    if (!对 || 对->种类!=新篇章组合种类::并列 || 对->有序子项组.size()!=2) return {};
    const auto* 左=找(对->有序子项组[0]);
    const auto* 右=找(对->有序子项组[1]);
    if (!左 || !右 || 左==右 || !左->角色映射.empty() || !右->角色映射.empty()) return {};
    return 称名结构{根,名,{左,右}};
}
}

std::optional<std::array<std::string, 2>> 取方向称名模板角色(
    const 新语言结构概念定义& d, 稳定编码 挂接类型) {
    using K = 新语言知识角色种类;
    using R = 新语言知识参数角色;
    using C = 新语言知识角色类别;
    if (!有效(挂接类型) || d.细目!=新语言结构目的细目::陈述 || d.操作 || !d.句型展开 || !d.有句型子项()) return {};
    const auto& g=d;
    if (g.固定特征类型!=挂接类型 || !g.作用域.empty() || g.子项组.empty()
        || g.子项组.front().基元!="特征值" || g.子项组.front().局部组.size()!=2) return {};
    const auto& a=g.子项组.front().局部组;
    if (a[0]==a[1] || g.角色映射名!=std::map<std::string,std::string>{{a[0],"方向名称"},{a[1],"所属比较"}}
        || std::ranges::find(d.含义角色组,新语言结构含义角色{a[0],K::领域对象引用,R::主体,{C::正式信息节点}})==d.含义角色组.end()
        || std::ranges::find(d.含义角色组,新语言结构含义角色{a[1],K::概念引用,R::归类概念,{C::特征概念}})==d.含义角色组.end()) return {};
    if (g.一元()) {
        if (d.种类!=新语言结构信息种类::特征值 || d.含义角色组.size()!=2) return {};
        if (!g.常量组.empty() && (g.常量角色!="名称对应方向" || g.常量组.size()!=1
            || g.常量组.front() < -1 || g.常量组.front() > 1)) return {};
    } else if (g.篇章!=新篇章组合种类::说明 || d.种类!=新语言结构信息种类::复合含义
        || !g.常量组.empty() || g.子项组.size()!=2 || g.子项组.back().基元!="并列"
        || g.子项组.back().局部组.size()!=2 || d.含义角色组.size()!=4) return {};
    return std::array{a[0],a[1]};
}


std::optional<新方向称名端> 解码方向称名(const 新接收统一含义& 采用) {
    using I = 新指称类别;
    const auto& 网 = 采用.网;
    const auto 结构=定位称名(网);
    if (!结构 || 采用.来源.原文起点 || !采用.来源.原文终点
        || 采用.来源.原文终点 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)())) return {};
    const auto& 项=*结构->命名;
    const auto& 知识=结构->根->所用知识组;
    const auto* 方向=方向角色(项);
    if (项.角色映射.size()!=2 && (结构->叶[0] || !方向)) return {};
    if (项.原文范围组.size()!=2 || 知识.size()!=1 || !有效(知识.front())) return {};
    const auto* 单元 = std::get_if<新静态含义单元>(&项.内容);
    if (!单元 || 单元->时间 || 单元->范围) return {};
    const auto* 谓项 = std::get_if<新特征值谓项>(&单元->谓项);
    if (!谓项 || 谓项->统一关系) return {};
    const auto* W = std::get_if<新绑定指称>(&单元->主体);
    const auto* FT = std::get_if<新绑定指称>(&谓项->特征类型);
    const auto* 值 = std::get_if<新表达指称>(&谓项->值);
    const auto* C = 值 ? std::get_if<新绑定指称>(值) : nullptr;
    if (!W || W->类别 != I::正式信息 || !有效(W->节点) || !有效(W->范围概念)
        || !FT || FT->类别 != I::特征类型 || !有效(FT->节点) || 有效(FT->范围概念)
        || !C || C->类别 != I::概念 || !有效(C->节点) || 有效(C->范围概念)
        || 项.角色映射[0] != 新含义具名角色{"方向名称", 单元->主体}
        || 项.角色映射[1] != 新含义具名角色{"所属比较", *值}) return {};
    const auto 末 = static_cast<std::int64_t>(采用.来源.原文终点);
    const auto& a = 项.原文范围组[0];
    const auto& b = 项.原文范围组[1];
    for (const auto& 段 : 项.原文范围组)
        if (段.起始 < 0 || 段.长度 <= 0 || 段.长度 > 末 - 段.起始) return {};
    if (a.起始 < b.起始 + b.长度 && b.起始 < a.起始 + a.长度) return {};
    新方向称名端 端{知识.front(), FT->节点, *W, *C, {a,b}, {0,末}};
    if (方向) 端.明示方向=*方向;
    if (!结构->叶[0]) return 端;
    auto& 例=端.例证.emplace();
    auto 前末=(std::max)(a.起始+a.长度,b.起始+b.长度);
    for (std::size_t i=0;i<2;++i) {
        const auto& 叶=*结构->叶[i];
        const auto* 关系=std::get_if<新定义关系实例>(&叶.内容);
        if (!关系 || !有效(关系->定义) || 叶.原文范围组.size()!=4
            || 叶.所用知识组.size()!=1 || !有效(叶.所用知识组.front())) return {};
        const auto 段=叶.原文范围组.back();
        if (段.起始<前末 || 段.长度<=0 || 段.长度>末-段.起始) return {};
        前末=段.起始+段.长度;
        const auto 参=读取特征取值外参(*关系);
        if (!参 || 有效(参->值->待求单位)) return {};
        const auto* 值=std::get_if<新类型化表达值>(&参->值->取值);
        if (!值 || !有效(值->单位) || 值->类型!=参->类型->节点
            || !std::holds_alternative<std::int64_t>(值->准确值)) return {};
        if (i==0) {
            例.类型=值->类型;
            例.单位=值->单位;
            例.关系=关系->定义;
        } else if (例.类型!=值->类型 || 例.单位!=值->单位 || 例.关系!=关系->定义
            || 例.主体[0]==参->对象->节点) return {};
        例.主体[i]=参->对象->节点;
        例.子项[i]=叶.编号;
        例.模式[i]=叶.所用知识组.front();
        例.子句[i]=段;
        例.值[i]=std::get<std::int64_t>(值->准确值);
    }
    return 端;
}

方向称名取材结果 读取方向称名指称(bool 名称槽, 稳定编码 语种, const std::string& 词面,
    const 新_词类& 词, const 概念_存在类& 存在概念, const 概念_名称关系类& 名称,
    const 新_特征类& 特征, const 新_自然语言世界树类& 世界) {
    using S = 方向称名取材状态;
    using W = 新词条保护状态;
    auto 字 = 词.按规范化词面查询保护(语种, 严格UTF8字节精确规范化合同节点, 词面);
    if (字.状态 == W::资源失败) return {S::资源失败};
    if (字.状态 == W::前提已变化) return {S::前提变化};
    if (字.状态 == W::未找到) return {S::未命中};
    if (字.状态 != W::已读取 || !字.信息 || 字.完整保护.empty()
        || 字.信息->语言节点 != 语种 || 字.信息->规范化词面 != 词面
        || 字.信息->规范化合同节点 != 严格UTF8字节精确规范化合同节点)
        throw std::logic_error("naming word evidence invalid");
    auto& 保护 = 字.完整保护;
    const auto 加入 = [&](const auto& 批) {
        if (批.empty()) throw std::logic_error("naming evidence missing");
        保护.insert(保护.end(), 批.begin(), 批.end());
    };
    if (名称槽) {
        using R = 正式结构操作状态;
        const auto 范围 = 存在概念.读取词条身份范围概念保护();
        if (范围.状态 == R::前提已变化) return {S::前提变化};
        if (范围.状态 == R::依赖未就绪) return {S::资源失败};
        if (范围.状态 != R::已读取 || !范围.信息) throw std::logic_error("word scope unavailable");
        加入(范围.完整保护组);
        return {S::已读取, {新指称类别::正式信息, 字.信息->节点, 范围.信息->节点}, std::move(保护)};
    }
    using N = 概念名称关系查询状态;
    const auto 候选 = 名称.读取词条名称候选保护(字.信息->节点);
    if (候选.状态 == N::资源失败) return {S::资源失败};
    if (候选.状态 == N::读取漂移 || 候选.状态 == N::依赖已变化) return {S::前提变化};
    if (候选.状态 == N::未找到) return {S::未命中};
    if (候选.状态 != N::已找到) throw std::logic_error("comparison name evidence invalid");
    加入(候选.完整保护);
    std::set<稳定编码> 类型组;
    for (const auto& 项 : 候选.候选组) {
        const auto* 关系 = std::get_if<概念名称关系信息>(&项);
        if (!关系) continue;
        using T = 特征概念规则状态;
        const auto 类型 = 特征.读取正式特征类型保护(关系->概念节点);
        if (类型.状态 == T::资源失败) return {S::资源失败};
        if (类型.状态 == T::前提已变化) return {S::前提变化};
        if (类型.状态 == T::规则不支持 || 类型.状态 == T::值不存在 || 类型.状态 == T::材料类型不相容) continue;
        if (类型.状态 != T::已完成 || !类型.信息) throw std::logic_error("comparison dimension invalid");
        加入(类型.保护);
        类型组.insert(关系->概念节点);
    }
    if (类型组.empty()) return {S::未命中};
    if (类型组.size() != 1) return {S::多义};
    using B = 基础结构操作状态;
    const auto 比较 = 世界.按基础类型读取语言比较保护(*类型组.begin());
    if (比较.状态 == B::资源失败) return {S::资源失败};
    if (比较.前提已变化) return {S::前提变化};
    if (比较.状态 == B::节点不存在) return {S::未命中};
    if (比较.状态 != B::已完成 || !比较.信息) throw std::logic_error("comparison definition invalid");
    加入(比较.预期节点组);
    return {S::已读取, {新指称类别::概念, 比较.信息->节点}, std::move(保护), *类型组.begin()};
}
}
