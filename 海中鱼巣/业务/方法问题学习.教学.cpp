#include "方法问题学习.教学.h"
#include "../线程/新_自我线程类.h"
#include "../领域/新_任务类.h"
#include "../适配/适配器.UTC时钟.h"
#include "新_外设世界树类.h"
#include "../领域/任务.学习查找.h"
#include "../领域/学习.需求治理.h"
#include "方法问题学习.服务.h"
#include "../领域/新_方法类.h"
#include "../领域/抽象材料.操作.h"
#include "../领域/新_语言类.h"
#include <algorithm>
#include "../核心/日志系统.h"
#include <functional>
#include "新_世界树类.h"
#include "../领域/新_场景类.h"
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
        (b.消息->来源.方向!=新外设消息方向::接收 && b.消息->来源.方向!=新外设消息方向::文件读取) || !k.根出现路径.empty() ||
        k.原文起点 || a.信息->固定UTF8原文!=b.消息->UTF8正文) throw S::来源不符;
    return {*a.信息,*b.消息};
}
片 截(const 片& p,std::size_t i,std::size_t j) {
    return {p.内容.substr(i,j-i),p.起字节+i,p.起字节+j};
}
列 分隔(const 片& p,const 文& sep) {
    列 r;
    for (std::size_t i=0;i<p.内容.size();) {
        if (sep=="。") {
            if(!i && p.内容.starts_with("\xEF\xBB\xBF")) i+=3;
            while(i<p.内容.size() && (p.内容[i]=='\r'||p.内容[i]=='\n')) ++i;
            if(i==p.内容.size())break;
        }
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
    bool 取末投影=false;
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
    c.取末投影=末;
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

namespace 海中鱼巣 {
namespace {
using ID=稳定编码;
using 环境=新世界事实服务引用;
void 必须(bool ok,const char* reason) {
    if (!ok) throw std::logic_error(reason);
}
新语言材料范围信息 来源范围(环境& env,ID range,const 新语言前置来源信息& source) {
    auto read=env.语言服务.读取材料范围原文(range,env.特征值服务);
    必须(read.信息 && read.信息->范围.定位.前置来源节点==source.节点 &&
        read.信息->固定正文材料==source.固定文本材料 &&
        read.信息->范围UTF8原文==source.固定UTF8原文,"source changed");
    return read.信息->范围;
}
}


namespace {
// 定义材料和引用均从概念树回读。局部变量不持有第二份知识。
struct 释义 {
    文 名;
    std::map<文,文> 属性;
    std::vector<ID> 引用;
    friend bool operator==(const 释义&,const 释义&)=default;
};
释义 读义(环境& e,ID id) {
    const auto x=e.存在概念服务.获取存在概念(id);
    必须(x && x->名称关系.size()==1,"concept name");
    const auto n=e.名称关系服务.获取名称关系(x->名称关系.front());
    必须(n.信息 && n.信息->概念节点==id,"concept name link");
    释义 d;
    d.名=e.词服务.获取词条(n.信息->词条节点).信息.value().规范化词面;
    for (const auto& t:x->特征组) {
        const auto f=e.特征概念服务.获取特征概念(t.具体特征概念).value();
        if (auto ref=std::get_if<特征概念存在引用值域>(&f.值域)) {
            d.引用.push_back(ref->存在概念节点);
            continue;
        }
        const auto& domain=std::get<std::vector<ID>>(f.值域);
        必须(domain.size()==1,"not a singleton");
        const auto value=e.特征值服务.获取特征值(domain.front()).value();
        const auto& pair=std::get<文>(value.材料);
        auto split=pair.find('=');
        必须(split!=文::npos && split && d.属性.emplace(pair.substr(0,split),pair.substr(split+1)).second,
            "duplicate property");
    }
    std::sort(d.引用.begin(),d.引用.end());
    return d;
}
ID 定义类别(环境& e,const 新语言材料范围信息& range,释义 d) {
    std::sort(d.引用.begin(),d.引用.end());
    const auto& loc=range.定位;
    auto w=e.词服务.建立或取得词条({loc.语言节点,loc.规范化合同节点,d.名,range.节点});
    必须(w.词条节点.has_value(),"term");
    auto candidates=e.名称关系服务.查询词条候选概念(*w.词条节点);
    if (candidates.状态==概念名称关系查询状态::已找到) {
        必须(candidates.名称关系节点组.size()==1,"ambiguous term");
        const auto id=e.名称关系服务.获取名称关系(candidates.名称关系节点组.front()).信息.value().概念节点;
        必须(读义(e,id)==d,"conflicting definition");
        return id;
    }
    必须(candidates.状态==概念名称关系查询状态::未找到,"name lookup");
    std::vector<ID> fields;
    for (const auto& [k,v]:d.属性) {
        const auto atom=e.特征值服务.保存或取得特征值(材料物理类型::UTF8字符串,新特征值材料{k+"="+v});
        必须(有效(atom),"property");
        特征概念定义 f;
        f.材料类型=特征概念材料物理类型::UTF8字符串;
        f.比较规则=特征概念比较规则::完整材料精确;
        f.聚合规则=特征概念聚合规则::完整材料精确集合;
        f.值域=std::vector<ID>{atom};
        auto fc=e.特征概念服务.建立或取得特征概念(f,e.特征值服务);
        必须(有效(fc),"property domain");
        fields.push_back(fc);
    }
    for (auto ref:d.引用) {
        特征概念定义 f;
        f.材料类型=特征概念材料物理类型::存在节点引用;
        f.比较规则=特征概念比较规则::存在身份精确;
        f.值域=特征概念存在引用值域{ref};
        auto fc=e.特征概念服务.建立或取得特征概念(f,e.特征值服务);
        必须(有效(fc),"reference domain");
        fields.push_back(fc);
    }
    auto root=e.存在概念服务.读取存在根概念保护();
    auto a=e.存在概念服务.建立或取得根下特征定义存在类别(root.信息.value().节点,fields,{});
    必须(a.概念节点.has_value(),"category");
    const auto id=*a.概念节点;
    auto name=e.名称关系服务.建立或取得名称关系(id,*w.词条节点);
    必须(name.名称关系节点 && 读义(e,id)==d,"definition readback");
    return id;
}
文组 拆列(const 文& s) {
    return 投影(取组({s,0,s.size()}));
}
struct 课义 {
    释义 字,量,操作,方法,输出;
    std::vector<释义> 输入;
    文组 记号,读法;
};
课义 复读(环境& e,const 教学概念定位& k) {
    课义 r{读义(e,k.符号),读义(e,k.量),读义(e,k.操作),读义(e,k.方法),读义(e,k.输出)};
    auto refs=std::vector<ID>{k.操作,k.输出};
    for (auto id:k.输入) {
        auto a=读义(e,id);
        必须(a.引用==std::vector<ID>{k.量} && a.属性.at("输入")==std::to_string(r.输入.size()),"input");
        r.输入.push_back(a);
        refs.push_back(id);
    }
    std::sort(refs.begin(),refs.end());
    必须(r.方法.引用==refs && r.量.引用==std::vector<ID>{k.符号} &&
        r.输出.引用==std::vector<ID>{k.量} && r.输出.属性.contains("输出") &&
        r.操作.引用==std::vector<ID>{k.量},"concept dependencies");
    r.记号=拆列(r.字.属性.at("书写"));
    r.读法=拆列(r.字.属性.at("读音"));
    for (const auto* a:{&r.操作,&r.输出,&r.方法}) {
        r.记号.push_back(a->属性.at("表记"));
        r.读法.push_back(a->属性.at("读音"));
    }
    for (const auto* a:{&r.记号,&r.读法})
        必须(std::set<文>(a->begin(),a->end()).size()==a->size(),"ambiguous correspondence");
    必须(r.记号.size()==r.读法.size(),"alignment");
    return r;
}
}

static bool 符号定义(const 文组& l) { return l==文组{"","是书写符号，包括","，依次读作",""}; }

static bool 计量释义(const 文组& l){
    return l==文组{"","是","的计量单位，计量口径为",""};
}

// 只采用原文明确给出的定义。仅有序列、换组例子或同名词条均不授予计量资格。
std::vector<稳定编码> 形成教学计量概念(环境& e,const 新语言分界消息读取接口& port,
    const 新接收认知来源键& key,ID range) {
    const auto src=取源(e.语言服务,port,key);
    const auto loc=来源范围(e,range,src.锚).定位;
    const auto& text=src.锚.固定UTF8原文;
    std::vector<稳定编码> codes;
    for(const auto& p:分隔({text,0,text.size()},"。")){
        const auto [l,x]=提取引文(p);
        if(!计量释义(l))continue;
        const auto& name=x.at(0).内容;
        const auto& target=x.at(1).内容;
        const auto& basis=x.at(2).内容;
        if(name.empty()||target.empty()||basis.empty())throw S::结构未定;
        const auto id=e.特征概念服务.建立或取得计量概念(e.特征值服务,target,basis);
        必须(有效(id),"measurement definition");
        const auto w=e.词服务.建立或取得词条({loc.语言节点,loc.规范化合同节点,name,range});
        必须(w.词条节点.has_value(),"measurement term");
        const auto a=e.名称关系服务.建立或取得名称关系(id,*w.词条节点);
        必须(a.名称关系节点.has_value(),"measurement name link");
        std::vector<基础联合节点快照> proof;
        const auto read=e.语言服务.读取量词候选保护(loc.语言节点,*w.词条节点,proof,target);
        if(read.状态==新语言知识状态::工程未完成)throw S::资源失败;
        if(read.状态==新语言知识状态::读取漂移)throw S::来源不符;
        必须(read.状态==新语言知识状态::已完成 && !proof.empty()
            && std::ranges::find(read.候选,id)!=read.候选.end(),"measurement name readback");
        codes.push_back(id);
    }
    if(codes.empty())throw S::结构未定;
    return codes;
}

// 已定位被计量对象。数词按所学符号的书写/读音对应解释，只取单一已明确的整数量。
std::optional<新语言显式带单位I64> 读取教学数量短语(环境& e,const 新语言分界消息读取接口& port,
    const 新接收认知来源键& key,ID range,std::string_view phrase,std::string_view object) {
    if(object.empty()||!phrase.ends_with(object))return {};
    const auto src=取源(e.语言服务,port,key);
    const auto loc=来源范围(e,range,src.锚).定位;
    const auto& text=src.锚.固定UTF8原文;
    std::optional<新语言显式带单位I64> result;
    phrase.remove_suffix(object.size());
    for(const auto& p:分隔({text,0,text.size()},"。")){
        const auto [l,x]=提取引文(p);
        if(!符号定义(l))continue;
        const auto digits=拆列(x.at(1).内容),sounds=拆列(x.at(2).内容);
        if(digits.size()!=sounds.size())throw S::结构未定;
        for(std::size_t i=0;i<sounds.size();++i){
            if(!phrase.starts_with(sounds[i])||phrase.size()==sounds[i].size())continue;
            const auto n=新_语言类::读取无单位整数答语(digits[i]);
            if(!n)continue;
            const auto w=e.词服务.按规范化词面查询保护(loc.语言节点,loc.规范化合同节点,文(phrase.substr(sounds[i].size())));
            if(w.状态==新词条保护状态::未找到)continue;
            if(!w.信息)throw S::来源读取失败;
            std::vector<基础联合节点快照> proof;
            const auto a=e.语言服务.读取量词候选保护(loc.语言节点,w.信息->节点,proof,object);
            if(a.状态==新语言知识状态::未找到)continue;
            if(a.状态!=新语言知识状态::已完成)throw S::来源读取失败;
            if(!a.匹配节点||result)return {};
            result=新语言显式带单位I64{*n,*a.匹配节点,w.信息->节点,std::move(proof)};
        }
    }
    return result;
}

教学文本作用 识别教学文本(环境& env,const std::string& raw,const 教学概念定位* k) {
    using A=教学文本作用;
    if(k) {
        const auto defs=复读(env,*k);
        if(raw.ends_with(defs.输出.属性.at("表记")+defs.方法.属性.at("表记")))return A::明确求解;
    }
    try {
        const auto parts=分隔({raw,0,raw.size()},"。");
        if(!parts.empty()) {
            const auto [l,x]=提取引文(parts.front());
            if(符号定义(l))return A::定义;
            if(计量释义(l))return A::计量定义;
            if(k && !x.empty() && x.front().内容==复读(env,*k).操作.名)return A::组合演示;
            教学候选内容 c;
            取演示(c,parts.front());
            if(!c.证据.顺序.empty())return A::演示;
        }
    } catch(S s) {
        if(s==S::来源读取失败||s==S::资源失败)throw;
    }
    return A::其它;
}

教学概念定位 形成教学概念(环境& e,const 新语言分界消息读取接口& port,
    const 新接收认知来源键& key,ID range) {
    const auto s=取源(e.语言服务,port,key);
    auto loc=来源范围(e,range,s.锚);
    const auto& text=s.锚.固定UTF8原文;
    教学概念定位 k{key.接收消息节点,range};
    std::map<文,ID> names;
    for (const auto& p:分隔({text,0,text.size()},"。")) {
        auto [l,x]=提取引文(p);
        auto arg=[&](std::size_t i){return x.at(i).内容;};
        if (x.empty() || std::ranges::any_of(x,[](const auto& a){return a.内容.empty();}) ||
            names.contains(arg(0))) throw S::结构未定;
        ID id{};
        if (符号定义(l) && !有效(k.符号)) {
            必须(拆列(arg(1)).size()==拆列(arg(2)).size(),"alphabet");
            k.符号=id=定义类别(e,loc,{arg(0),{{"书写",arg(1)},{"读音",arg(2)}},{}});
        } else if (l==文组{"","用","表示，空组记为","，其余依次与成员一一对应，取末项，用这种办法叫",""} &&
            names.at(arg(1))==k.符号 && !有效(k.量)) {
            k.量=id=定义类别(e,loc,{arg(0),{{"对应","逐项取末"},{"空组",arg(2)},{"取法",arg(3)}},{k.符号}});
        } else if (l==文组{"","作用于","，表示","，写作","，读作",""} && names.at(arg(1))==k.量 && !有效(k.操作)) {
            k.操作=id=定义类别(e,loc,{arg(0),{{"作用",arg(2)},{"表记",arg(3)},{"读音",arg(4)}},{k.量}});
        } else if (l==文组{"","是","的第","个输入，类型为",""} &&
            names.at(arg(1))==k.操作 && names.at(arg(3))==k.量) {
            for (auto prev:k.输入) 必须(读义(e,prev).属性.at("序位")!=arg(2),"role position");
            id=定义类别(e,loc,{arg(0),{{"输入",std::to_string(k.输入.size())},{"序位",arg(2)},{"所属",arg(1)}},{k.量}});
            k.输入.push_back(id);
        } else if (l==文组{"","是","的输出，类型为","，前面写","，读作",""} &&
            names.at(arg(1))==k.操作 && names.at(arg(2))==k.量 && !有效(k.输出)) {
            k.输出=id=定义类别(e,loc,{arg(0),{{"输出",arg(1)},{"表记",arg(3)},{"读音",arg(4)}},{k.量}});
        } else if (l==文组{"","是","的方法，输入依次为","，求","，问号","读作","，反过来可以写回"}) {
            auto list=拆列(arg(2));
            必须(list.size()==k.输入.size() && list.size()>=2 && names.at(arg(1))==k.操作 &&
                names.at(arg(3))==k.输出 && !有效(k.方法),"signature");
            for (std::size_t j=0;j<list.size();++j) 必须(names.at(list[j])==k.输入[j],"input order");
            auto refs=k.输入;refs.push_back(k.操作);refs.push_back(k.输出);
            k.方法=id=定义类别(e,loc,{arg(0),{{"表记",arg(4)},{"读音",arg(5)},{"逆向","完整对应"}},refs});
        } else throw S::结构未定;
        names.emplace(arg(0),id);
    }
    必须(有效(k.方法),"missing definition");
    (void)复读(e,k);
    return k;
}

static 教学候选内容 核课(环境& env,const 新语言分界消息读取接口& port,
    const 教学概念定位& k,const 分课教学材料& base,const 分课教学材料* combined,
    std::string& first,std::string& second) {
    const auto a=取源(env.语言服务,port,base.来源);
    来源范围(env,base.范围,a.锚);
    const auto material=env.语言服务.读取材料范围原文(k.范围,env.特征值服务);
    if (!material.信息) throw S::来源读取失败;
    const auto& loc=material.信息->范围.定位;
    const auto source=取源(env.语言服务,port,{k.来源,loc.起始标量,loc.结束标量,{}});
    来源范围(env,k.范围,source.锚);
    const auto before=[](const 新外设消息信息& x,const 新外设消息信息& y) {
        if(x.来源.方向!=y.来源.方向)return false;
        if(x.来源.方向==新外设消息方向::文件读取)
            return x.读取主体.值 && x.读取主体==y.读取主体 && x.文件交互者!=y.文件交互者 &&
                x.读取动作!=y.读取动作 && x.来源.来源序号<y.来源.来源序号;
        return x.来源.方向==新外设消息方向::接收 && x.来源.来源序号<y.来源.来源序号 &&
            x.窗口节点==y.窗口节点 && x.场景节点==y.场景节点 && x.接纳会话绑定人==y.接纳会话绑定人;
    };
    if (!before(source.消息,a.消息)) throw S::来源不符;
    const auto defs=复读(env,k);
    教学候选内容 c;
    auto& d=c.证据;
    d.来源=base.来源;
    d.固定材料=a.锚.固定文本材料;
    first=a.锚.固定UTF8原文;
    for (const auto& p:分隔({first,0,first.size()},"。")) 取演示(c,p);
    if (!d.联合示范.empty()) throw S::结构未定;
    确认子层(c);
    auto alphabet=投影(d.顺序);
    if (!c.空组结果 || c.空组结果->内容!=defs.量.属性.at("空组") ||
        !c.取末投影 || defs.量.属性.at("对应")!="逐项取末" ||
        d.基层名称.内容!=defs.量.属性.at("取法")) throw S::证据冲突;
    alphabet.insert(alphabet.begin(),c.空组结果->内容);
    if (alphabet!=拆列(defs.字.属性.at("书写"))) throw S::次序未定;
    second.clear();
    if(combined) {
        const auto b=取源(env.语言服务,port,combined->来源);
        来源范围(env,combined->范围,b.锚);
        if(!before(a.消息,b.消息))throw S::来源不符;
        second=b.锚.固定UTF8原文;
        for (const auto& p:分隔({second,0,second.size()},"。")) {
            const auto n=d.联合示范.size();
            取演示(c,p);
            if (d.联合示范.size()!=n+1) throw S::结构未定;
        }
        抽象角色(c);
        核示范(c);
        if (d.上层名称.内容!=defs.操作.名 || d.输入角色对应组.size()!=k.输入.size() ||
            d.公共组成!=文组{defs.操作.属性.at("表记"),defs.输出.属性.at("表记")}) throw S::证据冲突;
    }

    return c;
}

static 新学习来源 读取课源(环境& env,const 新_外设世界树类& port,const 教学概念定位& k,
    const 分课教学材料& base,const 分课教学材料* combined,ID self) {
    std::string first,second;
    (void)核课(env,port,k,base,combined,first,second);
    const auto& current=combined ? *combined : base;
    const auto msg=取源(env.语言服务,port,current.来源).消息;
    ID speaker{};
    if(msg.来源.方向==新外设消息方向::文件读取){
        if(msg.读取主体!=self||!msg.读取动作.值)throw S::来源不符;
        speaker=msg.文件交互者;
    } else {
        const auto scene=port.按场景读取交互场景(msg.场景节点);
        if(!scene||!scene->交互者节点)throw S::来源不符;
        speaker=*scene->交互者节点;
    }
    if(!speaker.值||speaker==self||!self.值)throw S::来源不符;
    新学习来源 s;
    s.材料=current.范围;
    s.阶段=k.范围;
    s.原消息=msg.消息节点;
    s.原窗=msg.窗口节点;
    s.说话者=speaker;
    s.受话者=self;
    s.起始标量=current.来源.原文起点;
    s.结束标量=current.来源.原文终点;
    s.查验依据={combined ? k.方法 : k.量,k.量,k.来源,k.符号,k.操作,k.方法,k.输出,base.范围,base.来源.接收消息节点};
    s.查验依据.insert(s.查验依据.end(),k.输入.begin(),k.输入.end());
    return s;
}

新学习登记结果 方法问题学习服务::提交教学来源(新_世界树类& world,const 新_外设世界树类& port,
    const 教学概念定位& k,const 分课教学材料& base,新_学习类& queue,ID self,const 分课教学材料* combined) try {
    auto env=world.获取事实服务引用();
    const auto q=queue.读取自我学习队列(env.存在服务,self);
    if(q.状态!=新学习治理状态::已读取)return {q.状态,{}};
    const auto slot=env.特征概念服务.读取当前先天特征类型槽(先天特征类型槽::待学习方法信息引用);
    if(!slot.类型根)return {新学习治理状态::未就绪,{}};
    新学习提交 x;
    x.来源=读取课源(env,port,k,base,combined,self);
    x.所求={新学习缺口::方法,x.来源.查验依据.front(),*slot.类型根,k.量};
    x.自我=self;
    x.队列=q.队列;
    x.实例号=q.实例号;
    x.教学=新教学来源凭据(x.所求,x.来源);
    return queue.登记或补充(x);
} catch(S s){
    if(s==S::资源失败)return {新学习治理状态::资源失败,{}};
    return {s==S::来源读取失败 ? 新学习治理状态::结构不一致 : 新学习治理状态::输入不合法,{}};
} catch(const std::bad_alloc&){return {新学习治理状态::资源失败,{}};}

std::shared_ptr<const 教学学习回执> 方法问题学习服务::读取教学回执(ID t) const {
    std::lock_guard lock(互斥_);
    auto it=教学回执_.find(t);
    return it==教学回执_.end() ? nullptr : it->second;
}

using 激活=新学习激活读取状态;
新学习激活读取状态 方法问题学习服务::处理教学(const 新学习查找回执& work,新_世界树类& world,
    const 新_外设世界树类& port,模拟学习服务& sim,const 动作方法定义只读提供者& actions,std::stop_token stop) try {
    const auto& x=*work.依据->资格.信息;
    const auto& key=work.定位.来源;
    auto env=world.获取事实服务引用();
    const auto it=std::ranges::find_if(x.已承接来源,[&](const auto& item){
        return item.来源序号==key.来源序号&&item.交接号==key.交接号;
    });
    if(it==x.已承接来源.end())return 激活::关联不符;
    const auto& s=it->来源;
    const auto& v=s.查验依据;
    if(v.size()<=9||v[0]!=x.所求.对象||v[1]!=x.所求.适用范围||v[1]==v[5])return 激活::关联不符;
    const 教学概念定位 k{v[2],s.阶段,v[3],v[1],v[4],v[5],v[6],{v.begin()+9,v.end()}};
    const auto read=env.语言服务.读取材料范围原文(v[7],env.特征值服务);
    if(!read.信息)return 激活::结构不一致;
    const auto& loc=read.信息->范围.定位;
    const 分课教学材料 a{{v[8],loc.起始标量,loc.结束标量,{}},v[7]};
    const 分课教学材料 b{{s.原消息,s.起始标量,s.结束标量,{}},s.材料};
    const auto* next=v[0]==k.方法 ? &b : nullptr;
    if(读取课源(env,port,k,a,next,x.需求.自我)!=s)return 激活::关联不符;
    std::shared_ptr<const 教学学习回执> prior;
    {
        std::lock_guard lock(互斥_);
        for(const auto& [id,r]:教学回执_) {
            if(id==key.T)return r->原消息==s.原消息&&r->需求==key.D ? 激活::已读取 : 激活::关联不符;
            if(next&&r->目标==k.量&&r->原消息==v[8]&&r->归纳.来源.教学.概念==k) {
                if(prior)return 激活::关联不符;
                prior=r;
            }
        }
    }
    if(next&&!prior)return 激活::材料未齐;
    if(stop.stop_requested())return 激活::已停止;
    auto r=std::make_shared<教学学习回执>();
    r->任务=key.T;r->需求=key.D;r->目标=v[0];r->原消息=s.原消息;r->工作号=work.工作号;
    r->归纳=归纳教学步骤(world,port,k,a,sim,actions,next,prior ? &prior->归纳 : nullptr);
    if(stop.stop_requested())return 激活::已停止;
    const auto& learned=r->归纳;
    auto steps=learned.基层步骤;
    auto edges=learned.基层去向;
    std::vector<std::pair<ID,ID>> traces;
    if(!prior) {
        for(const auto& row:learned.来源.投影轨迹)
            traces.emplace_back(row.front().配对,row.back().结果节点);
    } else {
        if(!prior->正式方法.值||learned.前置.size()!=1||learned.来源.组合轨迹.empty())return 激活::材料未齐;
        const auto& prefix=learned.前置.front();
        const auto lower=方法_.获取方法(prior->正式方法);
        if(!lower||lower->组合步骤组.size()!=steps.size()||lower->条件结果组.empty()
            ||prefix.后继!=learned.基层入口)return 激活::关联不符;
        for(std::size_t i=0;i<steps.size();++i) {
            auto old=lower->组合步骤组.at(i);
            old.步骤节点={};
            if(old!=steps.at(i))return 激活::需重读;
        }
        // 位置3为本次输入组的工作引用。交付后绑定新组，禁止读回未合并的输入。
        steps={{{},prefix.方法,0,prefix.配对,{1,2,3,4,5}},
            {{},prior->正式方法,1,lower->条件结果组.front().配对节点,{1,2,3,5}}};
        edges={{0,prefix.结果节点,1}};
        for(const auto& pair:lower->条件结果组)edges.push_back({1,pair.结果节点,std::nullopt});
        const auto closure=方法_.读取方法执行结构闭包({prior->正式方法});
        if(!新_方法类::组合调用结构闭合(closure))return 激活::结构不一致;
        auto pairFor=[&](const 教学操作见证& seen)->const 新方法条件结果信息& {
            const auto method=std::ranges::find(closure.方法组,seen.方法,&新方法信息::节点);
            if(method==closure.方法组.end())throw S::来源不符;
            const auto pair=std::ranges::find(method->条件结果组,seen.配对,&新方法条件结果信息::配对节点);
            if(pair==method->条件结果组.end()||pair->结果节点!=seen.结果节点)throw S::来源不符;
            return *pair;
        };
        for(const auto& row:learned.来源.组合轨迹) {
            if(row.size()<2||row.front().方法!=prefix.方法||row.at(1).方法!=learned.基层入口
                ||row.front().交付组!=row.at(1).输入组)return 激活::关联不符;
            const auto& before=pairFor(row.at(1)).条件;
            const auto& after=pairFor(row.back()).结果;
            auto match=[&](const auto& p){return p.条件==before&&p.结果==after;};
            if(std::ranges::count_if(lower->条件结果组,match)!=1)return 激活::关联不符;
            traces.emplace_back(row.front().配对,std::ranges::find_if(lower->条件结果组,match)->结果节点);
        }
    }
    std::set<ID> ids(v.begin(),v.end());
    ids.insert({key.T,key.D,s.材料,s.阶段,s.原消息,s.原窗,s.说话者,s.受话者});
    const auto guard=全局基础数据集.查询节点组完整结构(std::vector<ID>(ids.begin(),ids.end()));
    if(guard.状态!=基础结构操作状态::已完成||guard.节点组.size()!=ids.size())return 激活::资源失败;
    std::vector<基础联合节点快照> evidence;
    for(const auto& n:guard.节点组) {
        if(!n.快照)return 激活::需重读;
        evidence.push_back(*n.快照);
    }
    if(读取课源(env,port,k,a,next,x.需求.自我)!=s)return 激活::需重读;
    if(stop.stop_requested())return 激活::已停止;
    const auto saved=方法_.按配对组合方法(steps,edges,traces,evidence);
    if(!saved.方法节点) {
        (void)记录运行日志(L"方法学习",L"教学组合未发表",std::to_wstring(unsigned(saved.状态)));
        return saved.状态==新方法操作状态::定义前提已变化 ? 激活::需重读 :
            saved.状态==新方法操作状态::资源失败 ? 激活::资源失败 : 激活::结构不一致;
    }
    r->正式方法=*saved.方法节点;
    const auto tree=方法_.读取方法执行结构闭包({r->正式方法});
    if(!新_方法类::组合调用结构闭合(tree))return 激活::结构不一致;
    const auto m=std::ranges::find(tree.方法组,r->正式方法,&新方法信息::节点);
    if(m==tree.方法组.end()||!m->方法头节点.值||!m->方法虚拟存在节点.值||m->条件结果组.empty()
        ||m->组合步骤组.size()!=steps.size())return 激活::结构不一致;
    if(next) {
        // 逐个重新取得被教的输入与结果。轨迹只证明示范适用的父条件，不能给示范填答案。
        std::string baseText,text;
        const auto lesson=核课(env,port,k,a,next,baseText,text);
        const auto& examples=lesson.证据.联合示范;
        if(examples.empty()||examples.size()!=traces.size()||k.输入.size()!=learned.实参顺序.size())
            return 激活::关联不符;
        const auto first=方法_.获取方法(steps.front().调用方法节点);
        if(!first)return 激活::需重读;
        auto term=[&](ID role,std::int64_t pos,const 教学出现& v)->新教学角色取值 {
            if(v.止字节>text.size()||v.起字节>=v.止字节||text.substr(v.起字节,v.止字节-v.起字节)!=v.内容)
                throw S::来源不符;
            return {role,pos,static_cast<std::int64_t>(v.起字节),v.内容};
        };
        std::vector<新教学精确配对> rows;
        for(std::size_t i=0;i<examples.size();++i) {
            const auto& ex=examples[i];
            const auto original=std::ranges::find(first->条件结果组,traces[i].first,&新方法条件结果信息::配对节点);
            if(original==first->条件结果组.end()||ex.输入.size()!=k.输入.size())return 激活::关联不符;
            const auto parent=std::ranges::find(m->条件结果组,original->条件,&新方法条件结果信息::条件);
            if(parent==m->条件结果组.end()||parent->结果.结果项组.size()!=1)return 激活::结构不一致;
            新教学精确配对 d{parent->配对节点,k.操作,k.量,k.范围,s.原消息,s.材料};
            for(std::size_t j=0;j<ex.输入.size();++j) {
                const auto slot=std::ranges::find(learned.实参顺序,j);
                if(slot==learned.实参顺序.end())return 激活::关联不符;
                // 沿已核定的组合入口映射，前两位是工作存在和进展特征。
                const auto pos=steps.front().外参位置.at(2+(slot-learned.实参顺序.begin()));
                d.输入.push_back(term(k.输入.at(j),pos,ex.输入.at(j)));
            }
            d.输出=term(k.输出,0,ex.输出); // 结果属于所教输出角色，不是进展特征实参。
            rows.push_back(std::move(d));
        }
        if(stop.stop_requested())return 激活::已停止;
        if(读取课源(env,port,k,a,next,x.需求.自我)!=s)return 激活::需重读;
        const auto result=方法_.发布教学精确配对(*m,rows,evidence);
        using Status=新方法学习发布状态;
        switch(result.状态) {
        case Status::已发布: case Status::精确重复: break;
        case Status::同条件结果冲突:return 激活::材料未齐;
        case Status::资源失败:return 激活::资源失败;
        case Status::前提已变化:return 激活::需重读;
        default:return 激活::结构不一致;
        }
    }
    const auto& specs=m->参数规格组;
    const auto& actor=specs.back().有序规格.value();
    const auto& target=specs.front().有序规格.value();
    const auto& attr=specs.at(1).有序规格.value();
    const 动作方法投影请求 req{m->节点,actor.范围概念节点,target.范围概念节点,attr.范围概念节点};
    const auto projection=actions.读取动作方法投影(req);
    if(projection.抽象方法节点!=m->节点||projection.能力定义节点!=m->节点)return 激活::关联不符;
    const auto op=env.动态服务.确保动作定义概念(req);
    if(!op.概念节点)return 激活::结构不一致;
    for(const auto& pair:m->条件结果组) {
        if(stop.stop_requested())return 激活::已停止;
        const auto status=world.关联组合实现(*op.概念节点,m->节点,pair.配对节点,方法_);
        if(status==动态实现状态::前提变化)return 激活::需重读;
        if(status==动态实现状态::资源失败)return 激活::资源失败;
        if(status!=动态实现状态::全部暂不可用&&status!=动态实现状态::无变化&&status!=动态实现状态::已关联)
            return 激活::关联不符;
    }
    if(读取课源(env,port,k,a,next,x.需求.自我)!=s)return 激活::需重读;
    std::lock_guard lock(互斥_);
    r->操作=*op.概念节点;
    return 教学回执_.emplace(key.T,r).second ? 激活::已读取 : 激活::需重读;
} catch(S s){
    if(s==S::资源失败)return 激活::资源失败;
    if(s==S::来源读取失败)return 激活::结构不一致;
    return 激活::材料未齐;
} catch(const std::bad_alloc&){return 激活::资源失败;}
catch(...){return 激活::结构不一致;}

教学调用观察 方法问题学习服务::承接服务求解(新_世界树类& world,const 新_外设世界树类& port,
    新_自我线程类& self,新_任务类& tasks,const 分课教学材料& question,const 动作方法定义只读提供者& actions) const {
    auto env=world.获取事实服务引用();
    const auto input=取源(env.语言服务,port,question.来源);
    if(input.消息.来源.方向!=新外设消息方向::接收)throw S::来源不符;
    const auto reader=self.读取快照().自我存在;
    std::vector<std::shared_ptr<const 教学学习回执>> learned;
    {
        std::lock_guard lock(互斥_);
        for(const auto& [id,item]:教学回执_)if(item->归纳.来源.教学.组合)learned.push_back(item);
    }
    std::shared_ptr<const 教学学习回执> receipt;
    for(const auto& item:learned) {
        const auto& entry=item->归纳.来源.教学;
        const auto src=取源(env.语言服务,port,entry.组合->来源);
        if(src.消息.来源.方向==新外设消息方向::文件读取){
            if(!reader||*reader!=src.消息.读取主体)continue;
        } else if(src.消息.窗口节点!=input.消息.窗口节点||src.消息.场景节点!=input.消息.场景节点)continue;
        const auto def=复读(env,entry.概念);
        if(!input.锚.固定UTF8原文.ends_with(def.输出.属性.at("表记")+def.方法.属性.at("表记")))continue;
        if(receipt)throw S::证据冲突;
        receipt=item;
    }
    if(!receipt||!receipt->正式方法.值)throw S::未取得操作;
    const auto& a=receipt->归纳.来源.教学;
    const auto& k=a.概念;
    if(!a.组合||receipt->目标!=k.方法)throw S::未取得操作;
    const auto latest=取源(env.语言服务,port,a.组合->来源);
    来源范围(env,question.范围,input.锚);
    if(latest.消息.来源.方向==新外设消息方向::文件读取) {
        if(!reader||*reader!=latest.消息.读取主体||!latest.消息.读取动作.值)throw S::来源不符;
    } else if(input.消息.来源.来源序号<=latest.消息.来源.来源序号||latest.消息.窗口节点!=input.消息.窗口节点||
        latest.消息.场景节点!=input.消息.场景节点||latest.消息.接纳会话绑定人!=input.消息.接纳会话绑定人)
        throw S::来源不符;
    const auto defs=复读(env,k);
    const auto& text=input.锚.固定UTF8原文;
    const auto suffix=defs.输出.属性.at("表记")+defs.方法.属性.at("表记");
    if(!text.ends_with(suffix)||text.size()==suffix.size())throw S::结构未定;
    const auto stop=text.size()-suffix.size();
    const auto& d=a.归纳;
    auto alphabet=d.顺序;
    alphabet.push_back(a.空项);
    const auto expr=分出记号({text.substr(0,stop),0,stop},alphabet);
    auto fixed=投影(expr.间隔);
    fixed.push_back(defs.输出.属性.at("表记"));
    if(fixed!=d.公共组成||expr.角色.size()!=k.输入.size())throw S::结构未定;
    for(const auto& row:d.联合示范)if(投影(row.输入)==投影(expr.角色))throw S::证据冲突;
    const auto abstractWorld=world.准备抽象世界();
    if(!abstractWorld.世界树根场景)throw std::logic_error("abstract world missing");
    auto root=*abstractWorld.世界树根场景;
    新_场景类 view(root,env.存在服务,env.状态服务,env.动态服务);
    const auto created=view.建立场景(root);
    if(!created.场景节点||*created.场景节点==a.加工场景)throw S::来源读取失败;
    教学调用观察 o;
    o.题源=question.来源.接收消息节点;
    o.场景=*created.场景节点;

    const auto span=[](ID src,const 教学出现& x){return 材料出现{src,x.起字节,x.止字节,x.内容};};
    std::vector<材料出现> seq;
    for(const auto& x:d.顺序)seq.push_back(span(a.基层.范围,x));
    const auto empty=span(a.基层.范围,a.空项);
    抽象材料加工 work(方法_,env,actions,view,o.场景,k.量,seq,empty);
    // 仅在示范证明顺序逐项对应、末项投影及其空组约定后，沿同一对应反向取得输入材料。
    std::vector<ID> groups;
    for(auto role:receipt->归纳.实参顺序) {
        const auto& in=expr.角色.at(role);
        const auto group=work.新组(span(question.范围,in),role);
        groups.push_back(group);
        if(in.内容==empty.原文)continue;
        for(;;) {
            const auto pos=work.模拟一步(材料操作::有序取项,group);
            if(!pos.取得)throw S::超出所教范围;
            const auto unit=work.模拟一步(材料操作::单项标记,group);
            if(unit.取得!=pos.取得||unit.成员.empty())throw S::证据冲突;
            if(pos.取得->原文==in.内容)break;
        }
    }
    const auto identity=self.读取快照();
    if(!identity.自我存在||!identity.安全根需求||!identity.服务根需求||!identity.自我所在场景)
        throw std::logic_error("self identity unavailable");
    const auto me=*identity.自我存在;
    const auto ft=work.确保登记(方法_,env).front().登记结果组.at(0).特征类型概念节点;
    const auto protection=env.特征概念服务.读取特征概念定义保护(ft);
    if(!protection.信息||protection.前提已变化)throw std::logic_error("delivery definition stale");
    const auto& t=protection.信息->定义;
    特征概念定义 target{t.材料类型,{},t.单位,t.比较规则,t.聚合规则};
    const auto done=std::int64_t(材料进展::已交付);
    target.值域=std::vector<特征概念I64闭区间>{{done,done}};
    const auto goal=env.特征概念服务.建立或取得特征概念(target,env.特征值服务,ft);
    if(!goal.值||goal==ft)throw std::logic_error("delivery domain");
    auto& comparison=env.二次特征概念服务;
    const auto cmp=comparison.建立或取得默认二次特征概念(二次特征算法::有向特征差值,
        {{0,二次特征输入角色::左输入,二次特征输入来源种类::特征准确值,ft},
        {1,二次特征输入角色::右输入,二次特征输入来源种类::特征准确值,ft}},goal);
    if(!cmp.概念节点)throw std::logic_error("delivery comparator "+std::to_string(int(cmp.状态)));
    const auto ref=comparison.建立或取得参照结果域概念(*cmp.概念节点,二次特征结果域种类::包含于参照值域);
    if(!ref.概念节点)throw std::logic_error("delivery comparison "+std::to_string(int(ref.状态)));
    const auto now=UTC时钟适配器{}.读取当前UTC时间证据_v1({});
    if(!now.成功())throw S::来源读取失败;
    const auto object=view.建立成员存在(o.场景,{{},{{ft,std::int64_t{8}}}},
        {新状态时间语义::实例绝对UTC,now.证据->UTC纳秒});
    if(!object.存在节点)throw std::logic_error("workspace "+std::to_string(int(object.状态)));
    const auto E=*object.存在节点;
    const auto carrier=env.存在服务.获取存在(E);
    if(!carrier||carrier->特征节点组.empty())throw std::logic_error("missing progress feature");
    const auto F=carrier->特征节点组.front();
    新普通需求建立请求 q;
    q.目标存在节点=E;
    q.目标={ft,新需求目标形式::值,goal,ref.概念节点,{}};
    const auto d0=self.承接明确求解(port,input.消息,q);
    if(!d0.需求节点)throw std::logic_error("solve demand "+std::to_string(int(d0.状态)));
    o.需求=*d0.需求节点;
    const auto createdTask=tasks.建立或取得任务(o.需求);
    if(!createdTask.任务节点)throw std::logic_error("solve task "+std::to_string(int(createdTask.状态)));
    const auto T=o.任务=*createdTask.任务节点;
    std::printf("SOLVE source=%llu operation=%llu scene=%llu E=%llu F=%llu D=%llu T=%llu\n",
        o.题源.值,receipt->操作.值,o.场景.值,E.值,F.值,o.需求.值,T.值);
    std::fflush(stdout);
    新_任务类::材料实参 frame{T,o.需求,o.题源,{},{}};
    work.绑定本次操作(receipt->操作);
    const auto impl=env.动态概念服务.按概念读取实现(receipt->操作,方法_);
    if(impl.状态!=动态实现状态::已读取)throw S::未取得操作;
    for(const auto& p:impl.关联组)if(p.概念==receipt->操作&&p.实现已装配)frame.实现.insert(p.方法);
    std::printf("SCOPED operation=%llu ready=%zu T=%llu\n",receipt->操作.值,frame.实现.size(),T.值);
    using I=新方法参数信息类型;
    frame.角色={{1,I::存在,E},{2,I::特征,F}};
    for(const auto g:groups)frame.角色.push_back({std::uint32_t(frame.角色.size()+1),I::存在,g});
    frame.角色.push_back({std::uint32_t(frame.角色.size()+1),I::存在,me});
    if(新_任务类::加工_)throw std::logic_error("nested dispatch");
    struct 释放 { ~释放(){新_任务类::加工_=nullptr;} } release;
    新_任务类::加工_=&frame;
    const auto r=tasks.准备任务查找方法(T);
    if(r!=新任务操作状态::已修改)throw std::logic_error("prepare "+std::to_string(int(r)));
    const auto found=tasks.查询任务方法候选并发布(T);
    if(!found.候选材料节点||!found.方法查询||found.方法查询->方法节点组.size()!=1)
        throw std::logic_error("lookup "+std::to_string(int(found.状态))+" publication "+
            std::to_string(found.发布结果 ? int(found.发布结果->状态) : -1)+" count "+
            std::to_string(found.方法查询 ? int(found.方法查询->方法节点组.size()) : -1));
    const auto chosen=tasks.消费任务方法候选(T,*found.候选材料节点);
    if(chosen.状态!=新任务治理候选消费状态::已进入条件检查)throw std::logic_error("consume "+std::to_string(int(chosen.状态)));
    std::printf("RECALL T=%llu M=%llu\n",T.值,found.方法查询->方法节点组.front().值);std::fflush(stdout);
    const auto def=tasks.交付候选方法执行组织(T);
    if(!def.组织)throw std::logic_error("closure "+std::to_string(int(def.状态)));
    const auto args=tasks.筹办任务条件和参数(T);
    for(const auto& item:args.方法筹办组)std::printf("PREP M=%llu status=%u roles=%zu pairs=%zu\n",
        item.方法节点.值,unsigned(item.状态),item.参数绑定组.size(),item.条件结果组.size());
    if(args.状态!=新任务治理条件筹办状态::已完成)throw std::logic_error("args "+std::to_string(int(args.状态)));
    const auto pick=tasks.选择任务方法结果(T);
    if(pick.状态!=新任务方法选择状态::已选定||!pick.本能采用)throw std::logic_error("select "+std::to_string(int(pick.状态)));
    const auto dir=tasks.核验任务执行方向(T,*pick.本能采用,me,*identity.安全根需求,*identity.服务根需求);
    if(dir.状态!=新任务治理执行方向核验状态::已核验可执行||!dir.结果获取方案||!frame.实现.contains(dir.方法节点))
        throw std::logic_error("direction "+std::to_string(int(dir.状态)));
    o.方法=dir.方法节点;
    std::vector<材料步骤读据> trace;
    新任务治理本能执行请求 req{T,dir.方法节点,dir.配对节点,dir.结果节点,me,*identity.安全根需求,*identity.服务根需求,
        pick.本能采用->参数绑定组,dir.预计变化阶段组,*dir.结果获取方案,pick.本能采用};
    材料步骤读据 result;
    frame.展开=[&](ID X) {
        o.执行=X;
        result=work.执行组合(tasks,req,groups,trace,identity.自我所在场景.value(),input.消息.场景节点,o.执行,o.交付特征);
    };
    const auto exec=tasks.执行任务本能方法(req);
    if(exec.状态!=新任务治理本能执行状态::动作已发出等待结果||!exec.执行开始||exec.执行开始->执行实例节点!=o.执行)
        throw std::logic_error("invoke "+std::to_string(int(exec.状态)));
    const auto actual=tasks.获取执行实例(o.执行).value();
    const auto read=tasks.获取任务本能结果({T,o.执行,actual.动作输出状态节点组});
    if(read.状态!=新任务治理结果获取状态::已完成影响评估||!read.影响评估||!read.影响评估->评估)
        throw std::logic_error("observation "+std::to_string(int(read.状态)));
    if(!result.取得||result.方法!=o.方法||result.进展!=材料进展::已交付)throw S::材料不足;
    for(const auto& t:trace) {
        o.路径.push_back(t.方法);
        o.配对.push_back(t.配对);
        if(t.调用.值&&t.动作.值)o.调用.push_back(t.调用);
    }
    o.结果=result.取得->原文;
    o.结果来源=result.取得->范围;
    o.结果起=result.取得->起;
    o.结果止=result.取得->止;
    return o;
}

static 抽象教学实证 组织分课推演(新_世界树类& world,const 新语言分界消息读取接口& port,
    const 教学概念定位& k,const 分课教学材料& base,const 分课教学材料* combined) {
    auto env=world.获取事实服务引用();
    std::string first,second;
    auto c=核课(env,port,k,base,combined,first,second);
    auto& d=c.证据;
    const auto ready=world.准备抽象世界();
    if (!ready.世界树根场景) throw ready.状态==新世界初始化状态::资源失败 ? S::资源失败 : S::来源读取失败;
    auto root=*ready.世界树根场景;
    新_场景类 view(root,env.存在服务,env.状态服务,env.动态服务);
    auto child=[&](ID parent) {
        const auto r=view.建立场景(parent);
        if (r.状态!=新场景操作状态::已完成 || !r.场景节点)
            throw r.状态==新场景操作状态::资源失败 ? S::资源失败 : S::来源读取失败;
        return *r.场景节点;
    };
    抽象教学实证 out{k,base};
    if(combined)out.组合=*combined;
    out.空项=c.空组结果.value();
    out.加工场景=child(root);
    // 位置来自两课的原始出现。相同词面跨示范不能复用单位身份。
    std::set<ID> all;
    for (const auto& row:d.联合示范) {
        const auto branch=child(out.加工场景);
        auto& sample=out.示例.emplace_back();
        for (const auto& items:row.组) {
            auto& g=sample.emplace_back();
            g.场景=child(branch);
            for (const auto& x:items) {
                if (second.substr(x.起字节,x.止字节-x.起字节)!=x.内容) throw S::来源不符;
                const auto unit=view.建立区间成员存在(g.场景,{});
                if (unit.状态!=新场景操作状态::已完成 || !unit.存在节点)
                    throw unit.状态==新场景操作状态::资源失败 ? S::资源失败 : S::来源读取失败;
                if (!all.insert(*unit.存在节点).second) throw S::同一成员重复;
                g.单位出现.push_back(*unit.存在节点);
            }
            const auto read=view.读取指定场景范围保护(g.场景);
            const auto& r=read.范围;
            if (read.完整保护.empty() || r.状态!=新场景范围成员读取状态::已完成 ||
                r.根场景节点!=root || r.直接父场景节点!=branch || r.起始场景节点!=g.场景 ||
                r.场景成员组.size()!=1 || !std::is_permutation(g.单位出现.begin(),g.单位出现.end(),
                    r.范围成员存在组.begin(),r.范围成员存在组.end())) throw S::来源读取失败;
        }
    }
    // 在同一次完整范围中核分支隔离。教学顺序决定成员的出现次序，场景只核实际所属。
    const auto protection=view.读取指定场景范围保护(out.加工场景);
    const auto& r=protection.范围;
    if (protection.完整保护.empty() || r.状态!=新场景范围成员读取状态::已完成 ||
        r.根场景节点!=root || r.直接父场景节点!=root || r.起始场景节点!=out.加工场景 ||
        !std::is_permutation(all.begin(),all.end(),r.范围成员存在组.begin(),r.范围成员存在组.end()))
        throw S::来源读取失败;
    for (const auto& row:out.示例) for (const auto& group:row) {
        const auto it=std::ranges::find(r.场景成员组,group.场景,&新场景范围成员项::场景节点);
        if (it==r.场景成员组.end() || !std::ranges::is_permutation(it->直接成员存在组,group.单位出现))
            throw S::来源不符;
    }
    // 沿示范反查出的次序取各组。每个计量成员须从本次保护范围中消耗恰好一次。
    // 不把角色位置当成组位置，也不把结构读回的遍历顺序用作教学顺序。
    for (std::size_t i=0;i<out.示例.size();++i) {
        const auto& sample=out.示例[i];
        const auto& lesson=d.联合示范.at(i);
        auto& trace=out.对应见证.emplace_back();
        auto item=lesson.中间材料.begin();
        auto symbol=d.顺序.begin();
        for (const auto slot:c.组次序) {
            const auto it=std::ranges::find(d.输入角色对应组,slot);
            if (it==d.输入角色对应组.end()) throw S::结构未定;
            const auto role=static_cast<std::size_t>(it-d.输入角色对应组.begin());
            const auto& group=sample.at(slot).单位出现;
            for (std::size_t j=0;j<group.size();++j) {
                if (all.erase(group[j])!=1) throw S::同一成员重复;
                if (item==lesson.中间材料.end() || item->内容!=lesson.组.at(slot).at(j).内容)
                    throw S::证据冲突;
                if (symbol==d.顺序.end()) throw S::超出所教范围;
                if (first.substr(symbol->起字节,symbol->止字节-symbol->起字节)!=symbol->内容 ||
                    second.substr(item->起字节,item->止字节-item->起字节)!=item->内容) throw S::来源不符;
                trace.push_back({group[j],role,j,static_cast<std::size_t>(symbol-d.顺序.begin())});
                ++item;
                ++symbol;
            }
        }
        if (item!=lesson.中间材料.end() || trace.empty() ||
            d.顺序.at(trace.back().记号位置).内容!=lesson.示范结果.内容) throw S::证据冲突;
    }
    if (!all.empty()) throw S::证据冲突;
    out.归纳=std::move(d);
    out.组次序=std::move(c.组次序);
    return out;
}

static 教学操作归纳 学习示范操作(新_世界树类& world,const 新语言分界消息读取接口& port,
    const 教学概念定位& k,const 分课教学材料& base,const 分课教学材料* combined,
    const 教学步骤归纳* prior,新_方法类& methods,模拟学习服务& learning,const 动作方法定义只读提供者& actions) {
    教学操作归纳 result;
    auto& a=result.教学;
    a=组织分课推演(world,port,k,base,combined);
    auto env=world.获取事实服务引用();
    auto root=world.准备抽象世界().世界树根场景.value();
    新_场景类 view(root,env.存在服务,env.状态服务,env.动态服务);
    const auto span=[](ID src,const 教学出现& x){return 材料出现{src,x.起字节,x.止字节,x.内容};};
    std::vector<材料出现> order;
    for(const auto& x:a.归纳.顺序)order.push_back(span(base.范围,x));
    const auto empty=span(base.范围,a.空项);
    抽象材料加工 work(methods,env,actions,view,a.加工场景,k.量,order,empty);
    work.使用模拟学习(learning);
    using Op=材料操作;
    using P=材料进展;
    using Trace=std::vector<教学操作见证>;
    auto record=[](Trace& t,const 材料步骤读据& r,ID g,std::optional<ID> other) {
        const auto progress=t.empty() ? std::size_t{} : t.back().处理后;
        t.push_back({r.方法,r.配对,r.结果节点,r.调用,r.动作,g,r.结果组,other,r.成员.size(),progress,r.对应.size()});
    };
    auto observe=[&](Trace& t,Op op,ID g,std::optional<ID> other={}) {
        const auto r=work.模拟一步(op,g,other);
        record(t,r,g,other);
        return r;
    };
    // 从有次序的逐项对应示范取操作依据。只有示范同时排除首项投影时才能采用末项投影。
    auto align=[&](Trace& t,ID g,const std::vector<教学出现>& labels,const 教学出现& expected) {
        for(const auto& x:labels) {
            const auto r=observe(t,Op::单项对应,g);
            if(!r.取得||r.取得->原文!=x.内容||r.进展!=P::已交付)throw S::证据冲突;
        }
        if(observe(t,Op::单项对应,g).进展!=P::处理完毕)throw S::证据冲突;
        const auto end=observe(t,Op::终项取材,g);
        if(!end.取得||end.取得->原文!=expected.内容)throw S::证据冲突;
    };
    if(prior) {
        const auto& old=prior->来源.教学;
        if(old.组合||old.概念!=k||old.基层.来源!=base.来源||old.基层.范围!=base.范围
            ||old.归纳.固定材料!=a.归纳.固定材料||old.归纳.顺序!=a.归纳.顺序
            ||old.空项!=a.空项||prior->来源.投影轨迹.size()!=a.归纳.基层示范.size()+1)
            throw S::来源不符;
        result.投影轨迹=prior->来源.投影轨迹;
    } else {
        align(result.投影轨迹.emplace_back(),work.新组(empty,0),{},a.空项);
        for(const auto& row:a.归纳.基层示范) {
            const auto& items=row.组.at(0);
            const auto g=work.新组(span(base.范围,items.at(0)),0);
            std::vector<ID> members;
            for(const auto& x:items) {
                if(x.内容.empty())throw S::来源不符;
                members.push_back(view.建立区间成员存在(g,{}).存在节点.value());
            }
            work.绑定已有成员(g,g,members);
            align(result.投影轨迹.emplace_back(),g,row.中间材料,row.示范结果);
        }
    }
    for(std::size_t i=0;i<a.示例.size();++i) {
        const auto& example=a.归纳.联合示范.at(i);
        auto& trace=result.组合轨迹.emplace_back();
        std::map<std::size_t,ID> groups;
        for(std::size_t j=0;j<example.输入.size();++j) {
            const auto slot=a.归纳.输入角色对应组.at(j);
            const auto& src=a.示例.at(i).at(slot);
            const auto g=work.新组(span(combined->范围,example.输入[j]),j);
            work.绑定已有成员(g,src.场景,src.单位出现);
            if(!groups.emplace(slot,g).second)throw S::结构未定;
        }
        auto it=a.组次序.begin();
        if(it==a.组次序.end())throw S::结构未定;
        auto g=groups.at(*it++);
        for(;it!=a.组次序.end();++it) {
            const auto joined=observe(trace,Op::合并引用,g,groups.at(*it));
            g=joined.结果组;
        }
        // 第二课仅给出交付组，不从示范结果或标签数决定下一步。
        const auto& proof=a.对应见证.at(i);
        auto current=prior->基层入口;
        std::set<std::pair<ID,std::size_t>> seen;
        for(;;) {
            const auto before=trace.back().处理后;
            if(!seen.emplace(current,before).second)throw S::次序未定;
            const auto r=work.模拟已知步骤(current,g);
            record(trace,r,g,{});
            const auto edge=std::ranges::find(prior->基层,r.结果节点,&教学转移证据::结果节点);
            if(edge==prior->基层.end()||edge->方法!=current||r.配对!=edge->配对||r.结果组!=g)
                throw S::证据冲突;
            if(r.对应.size()!=before) {
                const auto& x=proof.at(before);
                if(r.对应.size()!=before+1||r.对应.back().first!=x.成员
                    ||r.对应.back().second!=order.at(x.记号位置))throw S::证据冲突;
            }
            if(!edge->后继) {
                if(r.对应.size()!=proof.size()||!r.取得||r.取得->原文!=example.示范结果.内容)
                    throw S::证据冲突;
                break;
            }
            current=*edge->后继;
        }
    }
    return result;
}

教学步骤归纳 方法问题学习服务::归纳教学步骤(新_世界树类& world,const 新语言分界消息读取接口& port,
    const 教学概念定位& k,const 分课教学材料& base,模拟学习服务& learning,
    const 动作方法定义只读提供者& actions,const 分课教学材料* combined,const 教学步骤归纳* prior) {
    if(bool(combined)!=bool(prior))throw S::来源不符;
    教学步骤归纳 out;
    out.来源=学习示范操作(world,port,k,base,combined,prior,方法_,learning,actions);
    const auto& lower=out.来源.投影轨迹;
    const auto& upper=out.来源.组合轨迹;
    if(lower.size()<2||(combined&&upper.size()<2)||lower.front().empty())throw S::材料不足;
    const auto& d=out.来源.教学;
    for(const auto slot:d.组次序) {
        const auto it=std::ranges::find(d.归纳.输入角色对应组,slot);
        if(it==d.归纳.输入角色对应组.end())throw S::结构未定;
        out.实参顺序.push_back(std::size_t(it-d.归纳.输入角色对应组.begin()));
    }
    if(combined&&out.实参顺序.size()!=k.输入.size())throw S::结构未定;
    out.基层入口=lower.front().front().方法;
    std::set<ID> roots,actionsSeen,calls;
    for(const auto* table:{&lower,&upper})for(const auto& row:*table)for(const auto& x:row) {
        if(!x.动作.值||!x.调用.值||!actionsSeen.insert(x.动作).second||!calls.insert(x.调用).second)
            throw S::来源不符;
        roots.insert(x.方法);
    }
    const auto closure=方法_.读取方法执行结构闭包(std::vector<ID>(roots.begin(),roots.end()));
    if(!新_方法类::组合调用结构闭合(closure)||closure.完整保护组.empty())throw S::来源读取失败;
    std::set<ID> exits;
    // 逐次轨迹按（当前方法、实际结果）归并。任何冲突或未见过的后继都不借示范顺序猜测。
    auto consume=[&](const std::vector<教学操作见证>& row,bool compound) {
        const auto first=std::ranges::find(row,out.基层入口,&教学操作见证::方法);
        if(first==row.end()||compound==(first==row.begin()))throw S::证据冲突;
        for(auto it=row.begin();it!=row.end();++it) {
            const auto& x=*it;
            const auto m=std::ranges::find(closure.方法组,x.方法,&新方法信息::节点);
            if(m==closure.方法组.end()||m->实现方式!=新方法实现方式::本能)throw S::未取得操作;
            const auto p=std::ranges::find(m->条件结果组,x.配对,&新方法条件结果信息::配对节点);
            if(p==m->条件结果组.end()||p->结果节点!=x.结果节点||p->知识来源!=新方法知识来源种类::模拟)
                throw S::来源不符;
            const auto next=std::next(it);
            std::optional<ID> to;
            if(next!=row.end()) {
                if(x.交付组!=next->输入组||x.成员!=next->成员||x.处理后!=next->处理前)throw S::证据冲突;
                to=next->方法;
                if(*to==x.方法 && (x.处理后<=x.处理前||x.处理后>x.成员))throw S::次序未定;
            } else if(x.处理后!=x.成员)throw S::材料不足;
            auto& graph=it<first ? out.前置 : out.基层;
            const auto known=std::ranges::find(graph,x.结果节点,&教学转移证据::结果节点);
            if(known==graph.end()) {
                if(compound && it>=first)throw S::未取得操作;
                graph.push_back({x.方法,x.配对,x.结果节点,to,1});
            } else {
                if(known->方法!=x.方法||known->配对!=x.配对||known->后继!=to)throw S::证据冲突;
                ++known->支持次数;
            }
            if(!to)exits.insert(x.方法);
        }
    };
    for(const auto& row:lower)consume(row,false);
    if(prior&&prior->基层!=out.基层)throw S::证据冲突;
    // 将同一输入组上的操作映射到同一工作目标、进展、输入和操作者。
    // 组合课另有前置交付，不能把原始第一组代替归并结果。
    std::map<ID,std::size_t> index;
    const auto& specs=std::ranges::find(closure.方法组,out.基层入口,&新方法信息::节点)->参数规格组;
    for(const auto& e:out.基层) {
        if(!index.emplace(e.方法,index.size()).second)continue;
        const auto& m=*std::ranges::find(closure.方法组,e.方法,&新方法信息::节点);
        if(!std::ranges::equal(m.参数规格组,specs,std::ranges::equal_to{},
            &新方法参数规格::有序规格,&新方法参数规格::有序规格))throw S::结构未定;
        新方法组合步骤信息 s{{},e.方法,std::int64_t(out.基层步骤.size()),e.配对,{}};
        for(const auto& spec:specs) {
            if(!spec.有序规格||spec.有序规格->序号!=s.外参位置.size()+1)throw S::结构未定;
            s.外参位置.push_back(spec.有序规格->序号);
        }
        out.基层步骤.push_back(std::move(s));
    }
    for(const auto& e:out.基层) {
        std::optional<std::size_t> next;
        if(e.后继)next=index.at(*e.后继);
        out.基层去向.push_back({index.at(e.方法),e.结果节点,next});
    }
    if(index.at(out.基层入口)!=0||!新_方法类::核组合结果去向(closure,out.基层步骤,out.基层去向)
        ||(prior&&(prior->基层步骤!=out.基层步骤||prior->基层去向!=out.基层去向)))throw S::证据冲突;
    for(const auto& row:upper)consume(row,true);
    // 内部转移须能到达实见的结束分支。缺失结果不建立默认出口。
    for(bool changed=true;changed;) {
        changed=false;
        for(const auto* graph:{&out.基层,&out.前置})for(const auto& e:*graph)
            if(e.后继&&exits.contains(*e.后继)&&exits.insert(e.方法).second)changed=true;
    }
    if(exits!=roots)throw S::次序未定;
    return out;
}


}
