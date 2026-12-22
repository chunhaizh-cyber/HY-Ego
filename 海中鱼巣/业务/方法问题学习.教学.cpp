#include "方法问题学习.教学.h"
#include "../领域/新_语言类.h"
#include <algorithm>
#include <functional>
#include <map>
#include <set>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
using S=教学核验状态;
using 片=教学出现;
using 列=std::vector<片>;
using 文=std::string;
using 文组=std::vector<文>;

struct 原文 {
    新语言前置来源信息 锚;
    新外设消息信息 消息;
};
原文 取源(const 新_语言类& lang,const 新语言分界消息读取接口& port,const 新接收认知来源键& k) {
    const auto a=lang.读取前置来源(k,port);
    const auto b=port.读取分界消息正文(k.接收消息节点);
    using E=新语言分界工程状态;
    if (a.状态==E::资源失败 || b.状态==E::资源失败) throw S::资源失败;
    if (a.状态!=E::已完成 || b.状态!=E::已完成 || !a.信息 || !b.消息) throw S::来源读取失败;
    if (a.信息->来源!=k || b.消息->消息节点!=k.接收消息节点 ||
        b.消息->来源.方向!=新外设消息方向::接收 || !k.根出现路径.empty() ||
        k.原文起点 || a.信息->固定UTF8原文!=b.消息->UTF8正文) throw S::来源不符;
    return {*a.信息,*b.消息};
}
片 截(const 片& p,std::size_t i,std::size_t j) {
    return {p.内容.substr(i,j-i),p.起字节+i,p.起字节+j};
}
列 分隔(const 片& p,const 文& sep) {
    列 r;
    for (std::size_t i=0;i<p.内容.size();) {
        auto j=p.内容.find(sep,i);
        if (j==文::npos) j=p.内容.size();
        if (i==j) throw S::结构未定;
        r.push_back(截(p,i,j));
        i=j+sep.size();
    }
    return r;
}
文组 投影(const 列& a) {
    文组 r;
    for (const auto& p:a) r.push_back(p.内容);
    return r;
}
struct 示范句 {
    文组 连接;
    列 材料;
};
示范句 提取引文(const 片& p) {
    示范句 r;
    const 文 l="「",h="」";
    std::size_t i=0;
    for (;;) {
        const auto j=p.内容.find(l,i);
        const auto k=p.内容.find(h,i);
        if (j==文::npos && k==文::npos) break;
        if (j>=k || k==文::npos || p.内容.find(l,j+l.size())<k) throw S::结构未定;
        r.连接.push_back(截(p,i,j).内容);
        r.材料.push_back(截(p,j+l.size(),k));
        i=k+h.size();
    }
    r.连接.push_back(p.内容.substr(i));
    return r;
}
列 取组(const 片& p) {
    if (p.内容.ends_with("、") || p.内容.starts_with("、")) throw S::结构未定;
    auto g=分隔(p,"、");
    for (const auto& x:g) if (x.内容.find("…")!=文::npos || x.内容.find("...")!=文::npos)
        throw S::次序未定;
    return g;
}
void 核成员(const std::vector<列>& groups) {
    std::set<文> seen;
    for (const auto& g:groups) for (const auto& x:g)
        if (!seen.insert(x.内容).second) throw S::同一成员重复;
}

// 仅按所教序列分离完整记号。固定片段在对齐以后才有输入分隔和结果引导作用。
struct 出现列 { 列 角色,间隔; };
出现列 分出记号(const 片& p,const 列& order) {
    出现列 r;
    std::size_t end=0;
    for (std::size_t i=0;i<p.内容.size();) {
        std::size_t n=0;
        for (const auto& x:order)
            if (p.内容.compare(i,x.内容.size(),x.内容)==0)
                n=(std::max)(n,x.内容.size());
        if (!n) { ++i; continue; }
        if (!i || i>end) {
            if (i) r.间隔.push_back(截(p,end,i));
            r.角色.push_back(截(p,i,i+n));
            i+=n;
            end=i;
        } else throw S::结构未定;
    }
    if (end!=p.内容.size() || r.间隔.size()+1!=r.角色.size()) throw S::结构未定;
    return r;
}

struct 单位 {片 原项;std::size_t 角色,位置;};
using 材料组=std::vector<单位>;
材料组 原组(const 列& xs,std::size_t role) {
    材料组 g;
    for (const auto& x:xs) g.push_back({x,role,g.size()});
    return g;
}
材料组 按出现展开(const 片& x,std::size_t role,const 列& order) {
    材料组 g;
    for (const auto& label:order) {
        g.push_back({x,role,label.起字节});
        if (label.内容==x.内容) return g;
    }
    throw S::超出所教范围;
}
材料组 按次序收集(const std::vector<材料组>& groups,const std::vector<std::size_t>& path) {
    材料组 r;
    std::set<std::pair<std::size_t,std::size_t>> used;
    for (auto slot:path) for (const auto& u:groups.at(slot)) {
        if (!used.emplace(u.角色,u.位置).second) throw S::同一成员重复;
        r.push_back(u);
    }
    return r;
}
std::vector<教学对应> 一一对应(const 材料组& g,const 列& order) {
    auto cursor=order.begin();
    std::vector<教学对应> pairs;
    for (const auto& u:g) {
        if (cursor==order.end()) throw S::超出所教范围;
        pairs.push_back({u.原项,u.角色,u.位置,*cursor});
        ++cursor;
    }
    return pairs;
}
bool 相同顺序(const std::vector<教学对应>& pairs,const 列& seq) {
    return std::equal(pairs.begin(),pairs.end(),seq.begin(),seq.end(),
        [](const auto& a,const auto& b){return a.所配记号.内容==b.内容;});
}
bool 紧邻(const 片& x,const 片& y,const 列& seq) {
    auto it=std::find_if(seq.begin(),seq.end(),[&](const auto& a){return a.内容==x.内容;});
    return it!=seq.end() && ++it!=seq.end() && it->内容==y.内容;
}
}

// 只保留与整组演示一致的取项方向、材料次序、表记映射；无动作注册或方法仓库。
struct 教学候选内容 {
    教学归纳证据 证据;
    新语言前置来源信息 底稿;
    std::vector<std::size_t> 组次序;
    std::optional<片> 空组结果;
    // 仅在学习期组合已核的投影。没有调度/执行权限，不能写入世界或跨学习请求登记。
    using 推演=std::function<教学推演回执(const std::vector<材料组>&)>;
    推演 基层,上层;
};
const 教学归纳证据* 教学候选::读取证据() const noexcept {
    return 内容 ? &内容->证据 : nullptr;
}

namespace {
// 教学只接受明示的有序列举、逐项示范和带引用的组合示范。引号内词、对象、书写符号均来自原文。
void 取演示(教学候选内容& c,const 片& sentence) {
    auto& d=c.证据;
    const auto [links,x]=提取引文(sentence);
    if (links==文组{"依次使用",""}) {
        if (!d.顺序.empty()) throw S::次序未定;
        d.顺序=取组(x.front());
        std::set<文> seen;
        for (const auto& item:d.顺序) if (!seen.insert(item.内容).second) throw S::次序未定;
        return;
    }
    if (x.empty() || x.front().内容.empty() || links.front()!="") throw S::结构未定;
    if (links==文组{"","遇到空组时得到",""}) {
        if (c.空组结果 || x.back().内容.empty()) throw S::结构未定;
        if (d.基层名称.内容.empty()) d.基层名称=x.front();
        if (x.front().内容!=d.基层名称.内容) throw S::未取得操作;
        c.空组结果=x.back();
        return;
    }
    if (d.顺序.empty()) throw S::次序未定;
    教学联合例 row;
    auto i=links.begin()+1;
    if (*i!="把") throw S::结构未定;
    do {
        if (i==links.end()-1) throw S::结构未定;
        auto g=取组(x.at(i-links.begin()));
        if (g.empty()) throw S::材料不足;
        row.组.push_back(std::move(g));
        ++i;
    } while (i!=links.end() && *i=="和");
    核成员(row.组);
    const auto next=[&](const 文& connective) -> 片 {
        if (i==links.end() || *i!=connective || i+1==links.end()) throw S::结构未定;
        const auto& a=x.at(i-links.begin());
        if (a.内容.empty()) throw S::材料不足;
        ++i;
        return a;
    };
    const auto finish=[&] {
        if (i!=links.end()-1 || !i->empty()) throw S::结构未定;
    };
    if (i==links.end()) throw S::结构未定;
    if (*i=="逐一配成") {
        if (row.组.size()!=1) throw S::结构未定;
        if (d.基层名称.内容.empty()) d.基层名称=x.front();
        if (x.front().内容!=d.基层名称.内容) throw S::未取得操作;
        row.中间材料=取组(next(*i));
        row.示范结果=next("，得到");
        finish();
        row.输出=row.示范结果;
        d.基层示范.push_back(std::move(row));
        return;
    }
    if (d.上层名称.内容.empty()) d.上层名称=x.front();
    if (d.上层名称.内容!=x.front().内容 || d.上层名称.内容==d.基层名称.内容)
        throw S::结构未定;
    row.中间材料=取组(next("合成"));
    if (next("，再用").内容!=d.基层名称.内容) throw S::未取得操作;
    row.示范结果=next("得到");
    auto alphabet=d.顺序;
    if (c.空组结果) alphabet.push_back(*c.空组结果);
    auto formula=分出记号(next("，写作"),alphabet);
    finish();
    if (formula.角色.size()!=row.组.size()+1) throw S::结构未定;
    row.输出=formula.角色.back();
    if (row.示范结果.内容!=row.输出.内容) throw S::证据冲突;
    formula.角色.pop_back();
    row.输入=std::move(formula.角色);
    row.固定片段=std::move(formula.间隔);
    d.联合示范.push_back(std::move(row));
}

void 确认子层(教学候选内容& c) {
    const auto& d=c.证据;
    if (d.顺序.size()<2 || d.基层示范.size()<2) throw S::材料不足;
    bool 首=true,末=true;
    std::set<文> outputs;
    for (const auto& row:d.基层示范) {
        auto pairs=一一对应(原组(row.组.front(),0),d.顺序);
        if (!相同顺序(pairs,row.中间材料)) throw S::证据冲突;
        首 &= row.中间材料.front().内容==row.输出.内容;
        末 &= row.中间材料.back().内容==row.输出.内容;
        outputs.insert(row.输出.内容);
    }
    if (!首 && !末) throw S::证据冲突;
    if (首==末 || outputs.size()<2) throw S::材料不足;
    if (c.空组结果 && std::any_of(d.顺序.begin(),d.顺序.end(),
            [&](const auto& x){return x.内容==c.空组结果->内容;})) throw S::证据冲突;
    // 输入和中间材料是两个不同角色。候选只捕获教学顺序与取项方向，不持有示范答案。
    c.基层=[order=d.顺序,empty=c.空组结果,useLast=末](const std::vector<材料组>& src) {
        if (src.size()!=1) throw S::结构未定;
        教学推演回执 r;
        r.对应=一一对应(src.front(),order);
        if (r.对应.empty()) {
            if (!empty) throw S::材料不足;
            r.结果=*empty;
        } else if (useLast) r.结果=r.对应.back().所配记号;
        else r.结果=r.对应.front().所配记号;
        r.状态=S::已推演;
        return r;
    };
}

std::vector<std::size_t> 从中间材料反查(const 教学联合例& row) {
    std::vector<std::size_t> slots;
    std::map<文,std::size_t> starts;
    for (std::size_t j=0;j<row.组.size();++j) starts.emplace(row.组[j].front().内容,j);
    auto cursor=row.中间材料.begin();
    while (cursor!=row.中间材料.end()) {
        auto m=starts.find(cursor->内容);
        if (m==starts.end()) throw S::证据冲突;
        slots.push_back(m->second);
        for (const auto& item:row.组[m->second])
            if (cursor==row.中间材料.end() || (cursor++)->内容!=item.内容) throw S::证据冲突;
        starts.erase(m);
    }
    if (!starts.empty()) throw S::证据冲突;
    return slots;
}

// 各位置跨所有实例的取值向量必须唯一对齐到演示组。单个等参例不能决定对应。
void 抽象角色(教学候选内容& c) {
    auto& d=c.证据;
    if (d.联合示范.size()<2) throw S::材料不足;
    d.公共组成=投影(d.联合示范.front().固定片段);
    const auto n=d.公共组成.size();
    if (n<2) throw S::材料不足;
    std::vector<文组> columns(n),observed(n);
    std::map<文组,文> prior;
    for (const auto& row:d.联合示范) {
        if (投影(row.固定片段)!=d.公共组成) throw S::结构未定;
        const auto path=从中间材料反查(row);
        if (c.组次序.empty()) c.组次序=path;
        if (path!=c.组次序) throw S::证据冲突;
        auto [prev,first]=prior.emplace(投影(row.输入),row.输出.内容);
        if (!first && prev->second!=row.输出.内容) throw S::证据冲突;
        for (std::size_t j=0;j<n;++j) {
            columns[j].push_back(row.输入[j].内容);
            observed[j].push_back(c.基层({原组(row.组[j],j)}).结果.内容);
        }
    }
    std::set<std::size_t> used;
    for (const auto& role:columns) {
        if (std::set<文>(role.begin(),role.end()).size()<2) throw S::材料不足;
        auto it=std::find(observed.begin(),observed.end(),role);
        if (it==observed.end()) throw S::证据冲突;
        const auto slot=static_cast<std::size_t>(it-observed.begin());
        if (std::find(it+1,observed.end(),role)!=observed.end() || !used.insert(slot).second)
            throw S::结构未定;
        d.输入角色对应组.push_back(slot);
    }
    for (const auto& token:d.顺序) {
        // 反向构造与正向取得必须在明示的每个位置互逆。
        const auto r=c.基层({按出现展开(token,0,d.顺序)});
        if (r.结果.内容!=token.内容) throw S::未取得操作;
    }
    c.上层=[path=c.组次序,child=c.基层](const std::vector<材料组>& src) {
        if (src.size()!=path.size()) throw S::结构未定;
        return child({按次序收集(src,path)});
    };
}

教学推演回执 逐层核对(const 教学候选内容& c,const 列& symbols,const std::vector<列>& groups) {
    const auto& d=c.证据;
    std::vector<材料组> units(c.组次序.size());
    if (!groups.empty()) {
        if (groups.size()!=units.size()) throw S::结构未定;
        核成员(groups);
        for (std::size_t j=0;j<groups.size();++j) units[j]=原组(groups[j],j);
    } else {
        if (symbols.size()!=units.size()) throw S::结构未定;
        for (std::size_t j=0;j<symbols.size();++j) {
            auto g=(c.空组结果 && c.空组结果->内容==symbols[j].内容)
                ? 材料组{} : 按出现展开(symbols[j],j,d.顺序);
            if (c.基层({g}).结果.内容!=symbols[j].内容) throw S::证据冲突;
            units[d.输入角色对应组[j]]=std::move(g);
        }
    }
    return c.上层(units);
}
void 核示范(教学候选内容& c) {
    auto& d=c.证据;
    for (std::size_t i=0;i<d.联合示范.size();++i) {
        const auto& row=d.联合示范[i];
        const auto a=逐层核对(c,row.输入,{});
        const auto b=逐层核对(c,{},row.组);
        if (a.结果.内容!=row.输出.内容 || b.结果.内容!=row.输出.内容 ||
            a.对应.size()!=b.对应.size()) throw S::证据冲突;
        for (std::size_t j=0;j<a.对应.size();++j)
            if (d.输入角色对应组[a.对应[j].角色]!=b.对应[j].角色 ||
                b.对应[j].输入.内容!=row.中间材料[j].内容) throw S::证据冲突;
        if (row.输入.size()==2) {
            auto& v=紧邻(row.输入.front(),row.输出,d.顺序)?d.相邻支持例:d.相邻反例;
            v.push_back(i);
        }
    }
}
}

教学候选 归纳教学(const 新_语言类& lang,const 新语言分界消息读取接口& port,const 新接收认知来源键& k) {
    try {
        const auto lesson=取源(lang,port,k);
        auto c=std::make_shared<教学候选内容>();
        c->底稿=lesson.锚;
        c->证据.来源=k;
        c->证据.固定材料=lesson.锚.固定文本材料;
        const auto& s=lesson.锚.固定UTF8原文;
        for (const auto& p:分隔({s,0,s.size()},"。")) 取演示(*c,p);
        确认子层(*c);
        if (!c->证据.联合示范.empty()) {
            抽象角色(*c);
            核示范(*c);
        }
        return {S::候选成立,std::move(c)};
    } catch(S e) {return {e,{}};}
    catch(const std::bad_alloc&) {return {S::资源失败,{}};}
    catch(const std::length_error&) {return {S::资源失败,{}};}
}

教学推演回执 核验推演(const 新_语言类& lang,const 新语言分界消息读取接口& port,
    const 教学候选& c,const 新接收认知来源键& key) {
    教学推演回执 fail;
    fail.题源=key;
    try {
        if (c.状态!=S::候选成立 || !c.内容) throw S::材料不足;
        const auto& d=c.内容->证据;
        const auto a=取源(lang,port,d.来源);
        const auto b=取源(lang,port,key);
        if (a.锚.节点!=c.内容->底稿.节点 || a.锚.固定文本材料!=d.固定材料 ||
            a.锚.固定UTF8原文!=c.内容->底稿.固定UTF8原文 ||
            a.消息.窗口节点!=b.消息.窗口节点 || a.消息.场景节点!=b.消息.场景节点 ||
            a.消息.接纳会话绑定人!=b.消息.接纳会话绑定人 ||
            a.消息.来源.来源序号>=b.消息.来源.来源序号) throw S::来源不符;
        const auto& s=b.锚.固定UTF8原文;
        const 文 end="？";
        if (!s.ends_with(end)) throw S::结构未定;
        const 片 p{s.substr(0,s.size()-end.size()),0,s.size()-end.size()};
        const auto q=提取引文(p);
        if (q.材料.size()==2 && q.材料.front().内容==d.基层名称.内容 &&
            q.连接==文组{"","用于",""}) {
            const auto group=取组(q.材料.back());
            核成员({group});
            auto r=c.内容->基层({原组(group,0)});
            r.题源=key;
            return r;
        }
        if (!c.内容->上层) throw S::未取得操作;
        列 symbols;
        std::vector<列> groups;
        if (q.材料.empty()) {
            auto alphabet=d.顺序;
            if (c.内容->空组结果) alphabet.push_back(*c.内容->空组结果);
            auto expr=分出记号(p,alphabet);
            if (expr.角色.size()!=d.公共组成.size() ||
                !std::equal(expr.间隔.begin(),expr.间隔.end(),d.公共组成.begin(),
                    [](const auto& x,const auto& word){return x.内容==word;})) throw S::结构未定;
            symbols=std::move(expr.角色);
        } else {
            if (q.连接.front()!="" || q.材料.front().内容!=d.上层名称.内容 ||
                q.连接.back()!="" || q.材料.size()!=d.公共组成.size()+1) throw S::结构未定;
            for (std::size_t i=1;i<q.材料.size();++i) {
                if (q.连接[i]!=(i==1?"用于":"和")) throw S::结构未定;
                groups.push_back(取组(q.材料[i]));
            }
        }
        auto r=逐层核对(*c.内容,symbols,groups);
        r.题源=key;
        return r;
    } catch(S e) {fail.状态=e;}
    catch(const std::bad_alloc&) {fail.状态=S::资源失败;}
    catch(const std::length_error&) {fail.状态=S::资源失败;}
    return fail;
}
}
