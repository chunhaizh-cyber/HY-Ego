#include "新_语言类.h"
#include "结构键.绑定.h"
#include "语言.方向称名.h"
#include "语言.方向答语.h"
#include "概念_二次特征类.h"
#include "../核心/日志系统.h"
#include "新_词类.h"
#include "概念_存在类.h"
#include "概念_动态类.h"
#include "概念_名称关系类.h"
#include "语言含义图.数据.h"
#include "新_特征类.h"
#include "新_特征值类.h"
#include "新_存在类.h"
#include "新_场景类.h"
#include "新_状态类.h"
#include "新_自然语言世界树类.h"
#include "数据操作.执行结果参与.h"
#include "关系概念类.h"
#include "关系处理服务.h"
#include "../核心/容错检查.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <charconv>
#include <cwchar>
#include <initializer_list>
#include <limits>
#include <map>
#include <mutex>
#include <new>
#include <set>
#include <stdexcept>
#include <string_view>
#include <tuple>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

namespace 海中鱼巣 {

// 同质子句直接保存按含义位置排列的角色序列，不展开为固定数量的分支字段。
static bool 全子句篇章(const 新语言结构概念定义& g) {
    return g.篇章 && !g.子项组.empty() && std::ranges::all_of(g.子项组,[](const 新句型子项& x){
        return x.基元=="子句" && !x.外层 && x.局部组.size()==1;
    });
}

// 三项及以上同构并列共用首项的正式基元、外层及元数，后续项仅保存各自的角色映射。
// 纯子句继续使用无分支的子句序列。异构分支不可按首项推断。
static bool 同构并列序列(const 新语言结构概念定义& g) {
    if (g.篇章!=新篇章组合种类::并列 || g.子项组.size()<3 || 全子句篇章(g)) return false;
    const auto& a=g.子项组.front();
    return !a.局部组.empty() && a.基元!="子句" && std::ranges::all_of(g.子项组,[&](const auto& b) {
        return b.基元==a.基元 && b.局部组.size()==a.局部组.size() && b.关系==a.关系
            && b.外层==a.外层 && b.方向==a.方向;
    });
}

// 按子项的语义次序展开。局部角色相同才共享；内容编号只在本次展开内有效。
bool 新语言结构概念定义::展开句型() {
    using O=新内容算子种类;
    using A=新态度种类;
    using L=新模板局部指称;
    using C=新语言知识角色类别;
    if (!有句型子项() || 操作) return false;
    const auto& g=*this;
    const bool 问=g.算子==O::态度;
    const bool 量=g.算子==O::量化;
    const bool 固定=有效(g.固定特征类型), 列举=g.选项展开();
    const bool 常量=有效(g.常量类型);
    if (常量!=!g.常量组.empty() || (!常量 && !g.常量角色.empty())
        || (常量 && (列举 ? g.常量组.size()<2 : g.常量组.size()!=1))
        || (常量 && (固定!=!g.常量角色.empty() || (固定 && 问)))
        || std::set<std::int64_t>(g.常量组.begin(),g.常量组.end()).size()!=g.常量组.size()) return false;
    if (固定 || 常量 || !g.角色映射名.empty()) {
        if ((!固定 && !常量) || g.子项组.empty() || g.子项组.front().基元!="特征值"
            || g.子项组.front().外层 || (!g.一元() && !列举 && g.篇章!=新篇章组合种类::说明)) return false;
    }
    const bool 并列组=g.篇章==新篇章组合种类::并列 && (全子句篇章(g) || 同构并列序列(g));
    using D=新语言结构目的细目;
    const bool 外问=细目==D::是非问 || 细目==D::填项问;
    // 用途只作用于本次整句。要求受话者设想，不改变前提的提出者和内部量化。
    const bool 设想请求=细目==D::指令 && 量 && g.作用域.size()==1
        && g.作用域.front().种类==O::态度 && g.作用域.front().态度种类==A::假设;
    if (g.一元()) {
        if (g.子项组.size()!=1 || g.子项组.front().外层 || g.子项组.front().基元=="关系"
            || !g.根角色.empty() || g.量化 || (!外问 && 细目!=D::陈述)) return false;
    } else if ((!g.作用域.empty() && (!量 || g.作用域.size()!=1 ||
            (g.作用域.front()!=新内容算子{O::否定} && g.作用域.front().态度种类!=A::假设))) || 量!=g.量化.has_value() || (并列组 ? g.子项组.size()<2 : g.子项组.size()!=((量 || 列举) ? 1u:2u))
        || 细目!=(问 ? D::选择问 : 设想请求 ? D::指令 : D::陈述)
        || (量 ? (g.根角色.empty() || g.根角色.size()>2) : g.根角色.size()!=(问 ? 2u:0u))
        || (g.篇章 ? g.算子!=O{} : !问 && !量 && g.算子!=O::条件)) return false;
    std::set<std::string> 用过;
    const auto 角色=[&](const std::string& id,C 类别) {
        const auto r=std::ranges::find(含义角色组,id,&新语言结构含义角色::局部编号);
        return r!=含义角色组.end() && !r->说明外参 && r->允许类别组==std::vector{类别};
    };
    const auto 普通=[&](const std::string& id) {
        if (id=="-" || id=="$" || id.empty()) return false;
        用过.insert(id);
        return std::ranges::find(含义角色组,id,&新语言结构含义角色::局部编号)!=含义角色组.end();
    };
    if (!std::ranges::all_of(g.根角色,普通)) return false;
    std::vector<新含义具名角色> 映射;
    std::set<std::string> 名组;
    for (const auto& r:含义角色组) {
        const auto it=g.角色映射名.find(r.局部编号);
        if (it==g.角色映射名.end()) continue;
        if (it->second.empty() || (!(固定 && 列举) && !名组.insert(it->second).second) || !普通(r.局部编号)) return false;
        映射.push_back({it->second,L{r.局部编号}});
    }
    if (映射.size()!=g.角色映射名.size()) return false;
    if (!g.常量角色.empty()) {
        if (!名组.insert(g.常量角色).second) return false;
        映射.push_back({g.常量角色,新类型化表达值{g.常量类型,{},g.常量组.front()}});
    }
    新关系实例树 网;
    网.根=新关系根定位{{},问 || 外问 ? 新表达用途::疑问 : 设想请求 ? 新表达用途::祈使 : 新表达用途::陈述,0};
    新内容算子 根{g.算子};
    // 限制域和谓词来自同一个子问。登记只保存组合与角色，具体定义和参数在使用时独读。
    const bool 投影=量 && 角色(g.根角色.front(),C::子含义);
    if (投影 && (g.子项组.front().基元!="子句" || g.子项组.front().外层
        || g.子项组.front().局部组!=g.根角色 || g.量化!=新量化方式::存在)) return false;
    if (量 && !g.作用域.empty() && 投影!=(g.作用域.front().种类==O::否定)) return false;
    if (量 && g.根角色.size()==2 && (投影 || !角色(g.根角色[1],C::I64标量))) return false;
    const std::int64_t 根号=g.一元()?0:static_cast<std::int64_t>(g.作用域.size());
    if (问) {
        if (!角色(g.根角色[0],C::存在) || !角色(g.根角色[1],C::存在) || g.根角色[0]==g.根角色[1]) return false;
        根.态度种类=A::询问;
        根.确认范围=新确认范围::单项选择;
        根.角色组={{"询问者",L{g.根角色[0]}},{"受询者",L{g.根角色[1]}}};
    } else if (量) {
        if (!投影 && !角色(g.根角色.front(),C::存在概念)) return false;
        根.量化方式=g.量化;
        根.角色组={{"变量",新限域变量{根号,0,{}}},{"限制域",L{g.根角色.front()}}};
        if (g.根角色.size()==2) 根.角色组.push_back({"数量",L{g.根角色[1]}});
    }
    std::set<std::string> 子句角色;
    bool 引用变量=投影;
    std::int64_t 号=0;
    if (外问 && (g.作用域.empty() || g.作用域.front().态度种类!=A::询问)) return false;
    for (auto op:g.作用域) {
        if (!op.内容引用组.empty() || !op.共享角色映射.empty() || op.量化方式 || op.数量值域
            || (op.种类==O::态度)!=op.态度种类.has_value()
            || (op.态度种类==A::询问)!=op.确认范围.has_value()) return false;
        const auto 对应=[&](std::size_t j,std::string_view 名) {
            const auto& r=op.角色组[j];
            const auto* x=std::get_if<L>(&r.指称);
            return r.名称==名 && x && 普通(x->局部角色) && 角色(x->局部角色,C::存在);
        };
        const auto n=op.角色组.size();
        if (op.种类==O::否定) {
            if (n) return false;
        } else if (op.种类==O::引述) {
            if (n!=1 || !对应(0,"原说话者")) return false;
        } else if (op.态度种类==A::询问) {
            if (!号) {
                if (!外问 || n!=2 || !对应(0,"询问者") || !对应(1,"受询者")
                    || op.角色组.front().指称==op.角色组.back().指称
                    || op.确认范围!=(细目==D::是非问 ? 新确认范围::真值 : 新确认范围::填项内容)) return false;
            } else {
                const auto 上层=g.作用域[号-1].态度种类;
                if (n || op.确认范围!=新确认范围::真值 || (上层!=A::知道 && 上层!=A::理解)) return false;
            }
        } else if (op.态度种类==A::假设) {
            if (n!=1 || !对应(0,"提出者")) return false;
        } else if (op.态度种类==A::知道 || op.态度种类==A::理解 || op.态度种类==A::期望 || op.态度种类==A::需要) {
            if (n!=1 || !对应(0,"持有者")) return false;
        } else return false;
        op.内容引用组.push_back(号+1);
        网.内容项组.push_back({号++,std::move(op)});
    }
    if (!g.一元()) ++号;
    for (const auto& 子:g.子项组) {
        const auto& a=子.局部组;
        const bool 关系=子.基元=="关系";
        if (关系!=有效(子.关系) || (子.方向 && 子.基元!="变化")) return false;
        for (const auto& x:a) if (!(关系 && (x=="-" || x=="$")) && !(量 && 子.基元=="类属" && &x==&a.front() && x=="$")
            && !(子.基元=="特征值" && &x==&a.back() && x=="-") && !普通(x)) return false;
        根.内容引用组.push_back(号);
        std::size_t i=0;
        if (子.外层) {
            新内容算子 包{*子.外层};
            if (*子.外层==O::态度) {
                if (a.empty() || !角色(a[0],C::存在)) return false;
                包.态度种类=A::期望;
                包.角色组.push_back({"持有者",L{a[i++]}});
            } else if (*子.外层!=O::否定) return false;
            包.内容引用组.push_back(号+1);
            网.内容项组.push_back({号++,std::move(包)});
        }
        const auto n=a.size()-i;
        if (子.基元=="特征值" && (固定 || 常量)) {
            if (&子!=&g.子项组.front() || !n || !角色(a[0],C::正式信息节点)) return false;
            // 单选的每个引用都有独立局部形参。共享主体和特征类型，保留有序子出现。
            if (固定 && 列举) {
                if (n<3 || 映射.size()!=n-1 || 常量 || std::set<std::string>(a.begin(),a.end()).size()!=n) return false;
                for(size_t j=1;j<n;++j) {
                    const auto role=g.角色映射名.find(a[j]);
                    if(role==g.角色映射名.end() || role->second!=映射.front().名称 || !角色(a[j],C::存在概念)) return false;
                    if (j>1) 根.内容引用组.push_back(号);
                    网.内容项组.push_back({号++,新静态含义单元{L{a[0]},新特征值谓项{
                        新绑定指称{新指称类别::特征类型,g.固定特征类型},新表达指称{L{a[j]}}}},{},{},{{role->second,L{a[j]}}}});
                }
                continue;
            }
            if(n!=2) return false;
            if (固定) {
                const auto r=std::ranges::find(含义角色组,a[1],&新语言结构含义角色::局部编号);
                if (r==含义角色组.end() || (外问 ? !角色(a[1],C::查询特征值)
                    : r->种类!=新语言知识角色种类::概念引用 || r->允许类别组.empty()
                      || !std::ranges::all_of(r->允许类别组,[](auto c){return c==C::特征概念 || c==C::存在概念;}))) return false;
                网.内容项组.push_back({号++,新静态含义单元{L{a[0]},新特征值谓项{
                    新绑定指称{新指称类别::特征类型,g.固定特征类型},新表达指称{L{a[1]}}}},{},{},映射});
            } else {
                if (!角色(a[1],C::正式特征类型)) return false;
                for (const auto v:g.常量组) {
                    if (列举 && 号!=根.内容引用组.front()) 根.内容引用组.push_back(号);
                    新关系出现 项{号++,新静态含义单元{L{a[0]},
                        新特征值谓项{L{a[1]},新类型化表达值{g.常量类型,{},v}}}};
                    if (!列举) 项.角色映射=映射;
                    网.内容项组.push_back(std::move(项));
                }
            }
        } else if (子.基元=="并列" && n>=2 && !子.外层 && g.篇章 && &子==&g.子项组.back()) {
            新篇章组合 组{新篇章组合种类::并列};
            const auto 序号=号++;
            for (const auto& id:a) {
                const auto r=std::ranges::find(含义角色组,id,&新语言结构含义角色::局部编号);
                if (!角色(id,C::子含义) || r->种类!=新语言知识角色种类::子含义引用 || r->可选
                    || !子句角色.insert(id).second) return false;
                组.有序子项组.push_back(号++);
            }
            网.内容项组.push_back({序号,std::move(组)});
            for (std::size_t j=0;j<n;++j)
                网.内容项组.push_back({序号+1+static_cast<std::int64_t>(j),新模板子含义槽{a[j]}});
        } else if (关系 && n) {
            新定义关系实例 r{子.关系};
            for (std::size_t j=0;j<n;++j) {
                const auto& x=a[i+j];
                新表达指称 v=L{x};
                if (x=="$") {
                    if (!量) return false;
                    引用变量=true;
                    v=新限域变量{根号,0,{}};
                } else if (x=="-") v=新明确未知{};
                r.参数组.push_back({static_cast<std::int64_t>(j),std::move(v)});
            }
            网.内容项组.push_back({号++,std::move(r)});
        } else if ((子.基元=="子句" || 子.基元=="原文") && n==1) {
            const auto r=std::ranges::find(含义角色组,a[i],&新语言结构含义角色::局部编号);
            if (r==含义角色组.end() || r->可选 || r->种类!=新语言知识角色种类::子含义引用
                || r->允许类别组!=std::vector{C::子含义}
                || (r->说明外参 && 种类!=新语言结构信息种类::方法)
                || !子句角色.insert(a[i]).second) return false;
            if (子.基元=="原文") 网.内容项组.push_back({号++,新模板原文槽{a[i]}});
            else 网.内容项组.push_back({号++,新模板子含义槽{a[i]}});
        }
        else if (子.基元=="同一" && n==2 && 角色(a[i],C::存在) && 角色(a[i+1],C::存在))
            网.内容项组.push_back({号++,新静态含义单元{L{a[i]},新同一指认谓项{L{a[i+1]}}}});
        else if (子.基元=="当前无法履行服务" && n==2 && 角色(a[i],C::存在) && 角色(a[i+1],C::正式信息节点))
            网.内容项组.push_back({号++,新当前无法履行服务{},{},{},{{"主体",L{a[i]}},{"目标内容",L{a[i+1]}}}});
        else if (子.基元=="特征值" && n==3
            && ((角色(a[i],C::存在) && 角色(a[i+1],C::特征概念)) ||
                ((角色(a[i],C::查询存在) || 角色(a[i],C::正式信息节点)) && 角色(a[i+1],C::正式特征类型)))
            && (a[i+2]=="-" || 角色(a[i+2],C::查询特征值))) {
            新表达指称 值=新明确未知{};
            if (a[i+2]!="-") 值=L{a[i+2]};
            网.内容项组.push_back({号++,新静态含义单元{L{a[i]},新特征值谓项{L{a[i+1]},std::move(值)}}});
        }
        else if (量 && 子.基元=="类属" && n==2 && !子.外层 && a[0]=="$" && 角色(a[1],C::存在概念)) {
            引用变量=true;
            网.内容项组.push_back({号++,新静态含义单元{新限域变量{根号,0,{}},新概念归属谓项{L{a[1]}}}});
        }
        else if (子.基元=="类属" && (n==2 || (n==3 && 角色(a[i+2],C::子含义) && 种类==新语言结构信息种类::上下位))
            && (角色(a[i],C::存在) || 角色(a[i],C::查询存在) || 角色(a[i],C::存在概念)) && 角色(a[i+1],C::存在概念))
            网.内容项组.push_back({号++,新静态含义单元{L{a[i]},新概念归属谓项{L{a[i+1]}}}});
        else if (子.基元=="需要" && n==2 && 角色(a[i],C::存在)
            && (角色(a[i+1],C::存在) || 角色(a[i+1],C::查询存在) || 角色(a[i+1],C::正式信息节点))) {
            新内容算子 op{O::态度};
            op.态度种类=A::需要;
            op.角色组={{"持有者",L{a[i]}},{角色(a[i+1],C::正式信息节点) ? "目标内容":"目标存在",L{a[i+1]}}};
            网.内容项组.push_back({号++,std::move(op)});
        } else if (子.基元=="变化" && n==2 && 角色(a[i],C::存在) && 角色(a[i+1],C::正式特征类型)) {
            新事件含义单元 e;
            e.状态变化=新状态变化含义{L{a[i]}};
            if (子.方向) e.状态变化->后值或方向=*子.方向;
            新关系出现 item{号++,std::move(e)};
            item.角色映射.push_back({状态变化特征类型模板槽,L{a[i+1]}});
            网.内容项组.push_back(std::move(item));
        } else if ((子.基元=="完成" || 子.基元=="尝试") && n==3 && 角色(a[i],C::动作概念)
            && 角色(a[i+1],C::存在) && 角色(a[i+2],C::存在)) {
            新事件含义单元 e;
            e.动作发生=新动作发生含义{L{a[i+1]},{},{{"作用目标",L{a[i+2]}}},子.基元=="完成" ? 新动作表达方式::完成 : 新动作表达方式::尝试};
            新关系出现 item{号++,std::move(e)};
            item.角色映射.push_back({动作概念模板槽,L{a[i]}});
            网.内容项组.push_back(std::move(item));
        } else return false;
    }
    if (用过.size()!=含义角色组.size() || 量!=引用变量) return false;
    if (!g.一元()) {
        新关系出现 首{根号,根};
        if (列举 && !固定) 首.角色映射=std::move(映射);
        if (g.篇章) 首.内容=新篇章组合{*g.篇章,根.内容引用组};
        网.内容项组.insert(网.内容项组.begin()+根号,std::move(首));
    }
    句型展开=std::move(网);
    return true;
}

std::optional<服务需求问位置> 读服务需求问位置(const 新关系实例树& 网) {
    if (网.根.has_value()==false || 网.根.value().表达用途!=新表达用途::疑问
        || 网.内容项组.size()!=2) return {};
    const auto 找=[&](std::int64_t id,新态度种类 t)->const 新内容算子* {
        const auto i=std::ranges::find(网.内容项组,id,&新关系出现::编号);
        if (i==网.内容项组.end() || !i->角色映射.empty()) return nullptr;
        const auto* p=std::get_if<新内容算子>(&i->内容);
        return p && p->种类==新内容算子种类::态度 && p->态度种类==t && p->角色组.size()==2
            && p->共享角色映射.empty() && !p->量化方式 && !p->数量值域 ? p : nullptr;
    };
    const auto id=网.根.value().内容引用;
    const auto* q=找(id,新态度种类::询问);
    if (!q || q->确认范围!=新确认范围::填项内容 || q->内容引用组.size()!=1) return {};
    const auto* n=找(q->内容引用组.front(),新态度种类::需要);
    if (!n || n->确认范围 || !n->内容引用组.empty()) return {};
    const auto 取=[](const 新内容算子* p,const char* k)->const 新表达指称* {
        const auto i=std::ranges::find(p->角色组,k,&新含义具名角色::名称);
        return i==p->角色组.end()?nullptr:&i->指称;
    };
    服务需求问位置 r{id,取(q,"询问者"),取(q,"受询者"),取(n,"持有者"),取(n,"目标内容")};
    if (!r.询问者 || !r.受询者 || !r.主体 || !r.内容) return {};
    return r;
}

bool 服务需求原问核同(const 新关系实例树& 网,const 正式表达需求& e) {
    const auto* d=std::get_if<正式表达服务需求内容>(&e.表达对象);
    const auto r=读服务需求问位置(网);
    if (!r || !d) return false;
    const auto* x=std::get_if<新疑问代词实例>(r->内容);
    return *r->询问者==新表达指称{e.说话者} && *r->受询者==新表达指称{e.受话者}
        && *r->主体==新表达指称{新绑定指称{新指称类别::存在,d->服务对象,{}}}
        && x && x->询问内容==r->问 && x->局部指称编号>=0 && !x->类型取材步骤
        && x->待求类型概念==d->需求范围概念;
}

std::optional<双栏位置> 读双栏位置(const 新关系实例树& 网) {
    if (网.根.has_value()==false || 网.根.value().表达用途!=新表达用途::疑问
        || 网.内容项组.size()!=3) return {};
    const auto 找=[&](std::int64_t id)->const 新关系出现* {
        const auto it=std::ranges::find(网.内容项组,id,&新关系出现::编号);
        return it!=网.内容项组.end() && it->角色映射.empty() ? &*it : nullptr;
    };
    const auto 态度=[&](std::int64_t id,新态度种类 种类)->const 新内容算子* {
        const auto* 项=找(id);
        const auto* p=项 ? std::get_if<新内容算子>(&项->内容) : nullptr;
        return p && p->种类==新内容算子种类::态度 && p->态度种类==种类
            && p->内容引用组.size()==1 && p->共享角色映射.empty() && !p->量化方式 && !p->数量值域
            ? p : nullptr;
    };
    const auto 问号=网.根.value().内容引用;
    const auto* 问=态度(问号,新态度种类::询问);
    if (!问 || 问->确认范围!=新确认范围::填项内容 || 问->角色组.size()!=2) return {};
    const auto A=std::ranges::find(问->角色组,"询问者",&新含义具名角色::名称);
    const auto B=std::ranges::find(问->角色组,"受询者",&新含义具名角色::名称);
    if (A==问->角色组.end() || B==问->角色组.end()) return {};
    const auto 需号=问->内容引用组.front();
    const auto* 需=态度(需号,新态度种类::需要);
    if (!需 || 需->确认范围 || 需->角色组.size()!=1 || 需->角色组.front().名称!="持有者") return {};
    const auto 目标号=需->内容引用组.front();
    const auto* 项=找(目标号);
    const auto* 目标=项 ? std::get_if<新静态含义单元>(&项->内容) : nullptr;
    if (!目标 || 目标->时间 || 目标->范围) return {};
    const auto* 谓项=std::get_if<新特征值谓项>(&目标->谓项);
    const auto* 值=谓项 ? std::get_if<新表达指称>(&谓项->值) : nullptr;
    if (!值 || !std::holds_alternative<新明确未知>(*值) || 谓项->统一关系) return {};
    return 双栏位置{问号,需号,目标号,&A->指称,&B->指称,&需->角色组.front().指称,
        &目标->主体,&谓项->特征类型};
}

std::optional<双栏原问所求> 读取双栏原问所求(const 新关系实例树& 网) {
    核验关系实例树结构(网);
    const auto p=读双栏位置(网);
    if (!p) return {};
    const auto 存在=[](const 新表达指称* 指称) {
        const auto* x=std::get_if<新绑定指称>(指称);
        return x && x->类别==新指称类别::存在 ? x->节点 : 稳定编码{};
    };
    const auto A=存在(p->询问者),B=存在(p->受询者),H=存在(p->主体);
    if (!有效(A) || !有效(B) || !有效(H) || A==B) return {};
    const auto* X=std::get_if<新疑问代词实例>(p->对象);
    const auto* Y=std::get_if<新疑问代词实例>(p->类型);
    for (const auto* 问项 : {X,Y})
        if (!问项 || 问项->询问内容!=p->问 || 问项->局部指称编号<0
            || !有效(问项->待求类型概念) || 问项->类型取材步骤) return {};
    if (X->局部指称编号==Y->局部指称编号) return {};
    return 双栏原问所求{A,B,H,p->问,p->需要,p->目标,*X,*Y};
}

稳定编码 自然语言组织根节点{};
稳定编码 语言组织根节点{};

namespace {

bool 新语言含义操作是招呼(新语言知识含义操作 操作) noexcept {
    return 操作==新语言知识含义操作::招呼发起||操作==新语言知识含义操作::招呼维持||操作==新语言知识含义操作::招呼结束;
}

// 仅接收已经通过严格UTF8校验的非空剩余字节；推进一个完整码点。
std::uint32_t 读取已校验码点(const std::string& 文本,
    std::size_t& 字节位置) noexcept {
    const auto 首字节 = static_cast<unsigned char>(文本[字节位置++]);
    if (首字节 <= 0x7F) return 首字节;
    const std::size_t 后续数量 = 首字节 <= 0xDF ? 1 : (首字节 <= 0xEF ? 2 : 3);
    std::uint32_t 码点 = 首字节 & (后续数量 == 1 ? 0x1F : (后续数量 == 2 ? 0x0F : 0x07));
    for (std::size_t i = 0; i < 后续数量; ++i) {
        码点 = (码点 << 6) | (static_cast<unsigned char>(文本[字节位置++]) & 0x3F);
    }
    return 码点;
}

// 正式来源已严格校验 UTF-8；范围由调用方从正式记录取得。
std::string 截取已校验UTF8标量范围(const std::string& 文本,
    std::uint64_t 起始标量, std::uint64_t 结束标量) {
    std::size_t 字节位置 = 0;
    std::size_t 起始字节 = 0;
    for (std::uint64_t 位置 = 0; 位置 < 结束标量; ++位置) {
        if (位置 == 起始标量) 起始字节 = 字节位置;
        if (字节位置 >= 文本.size())
            throw std::logic_error("fixed text does not cover its scalar range");
        (void)读取已校验码点(文本, 字节位置);
    }
    return 文本.substr(起始字节, 字节位置 - 起始字节);
}

struct 本次词面匹配节点 final {
    std::map<std::uint32_t, std::size_t> 后继;
    std::optional<稳定编码> 词条节点;
};

std::mutex 新语言互斥;
std::map<std::string, 稳定编码> 语言索引;

稳定编码 节点类型字段{};
稳定编码 自然语言组织根类型{};
稳定编码 语言组织根类型{};
稳定编码 语言节点类型{};
稳定编码 语言登记键字段{};
稳定编码 创建来源字段{};

enum class 接收含义键 : std::size_t {
    采用类型, 定义图类型, 出现类型, 角色类型, 定位类型,
    来源消息, 来源范围, 来源路径, 语言, 场景, 现实根, 原文材料,
    根出现编号, 定义图, 出现成员, 定位成员, 语言采用登记,
    出现宿主, 出现编号, 出现知识, 出现定义编号, 出现作用域, 出现路径, 出现范围, 出现角色,
    角色宿主, 角色编号, 值标签, 引用类别, 实际角色特征, 引用节点, 来源概念, 选用名称,
    整数文本, 整数单位, 子出现,
    定位宿主, 定位出现, 定位角色, 定位范围,
    关系根采用类型, 关系根, 说话者, 受话者, 关系根待决类型, 待决来源消息, 总数
};
std::array<稳定编码, static_cast<std::size_t>(接收含义键::总数)> 接收含义句柄{};
constexpr std::array<结构键内部::键定义, static_cast<std::size_t>(接收含义键::总数)> 接收含义结构键{{
    {"HY-Ego/7232/接收含义/采用类型/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::采用类型)]},
    {"HY-Ego/7232/接收含义/定义图类型/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::定义图类型)]},
    {"HY-Ego/7232/接收含义/出现类型/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::出现类型)]},
    {"HY-Ego/7232/接收含义/角色类型/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::角色类型)]},
    {"HY-Ego/7232/接收含义/定位类型/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::定位类型)]},
    {"HY-Ego/7232/接收含义/来源消息/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::来源消息)]},
    {"HY-Ego/7232/接收含义/来源范围/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::来源范围)]},
    {"HY-Ego/7232/接收含义/来源路径/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::来源路径)]},
    {"HY-Ego/7232/接收含义/语言/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::语言)]},
    {"HY-Ego/7232/接收含义/场景/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::场景)]},
    {"HY-Ego/7232/接收含义/现实根/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::现实根)]},
    {"HY-Ego/7232/接收含义/原文材料/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::原文材料)]},
    {"HY-Ego/7232/接收含义/根出现编号/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::根出现编号)]},
    {"HY-Ego/7232/接收含义/定义图/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::定义图)]},
    {"HY-Ego/7232/接收含义/出现成员/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::出现成员)]},
    {"HY-Ego/7232/接收含义/定位成员/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::定位成员)]},
    {"HY-Ego/7232/接收含义/语言采用登记/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::语言采用登记)]},
    {"HY-Ego/7232/接收含义/出现宿主/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::出现宿主)]},
    {"HY-Ego/7232/接收含义/出现编号/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::出现编号)]},
    {"HY-Ego/7232/接收含义/出现知识/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::出现知识)]},
    {"HY-Ego/7232/接收含义/出现定义编号/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::出现定义编号)]},
    {"HY-Ego/7232/接收含义/出现作用域/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::出现作用域)]},
    {"HY-Ego/7232/接收含义/出现路径/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::出现路径)]},
    {"HY-Ego/7232/接收含义/出现范围/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::出现范围)]},
    {"HY-Ego/7232/接收含义/出现角色/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::出现角色)]},
    {"HY-Ego/7232/接收含义/角色宿主/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::角色宿主)]},
    {"HY-Ego/7232/接收含义/角色编号/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::角色编号)]},
    {"HY-Ego/7232/接收含义/值标签/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::值标签)]},
    {"HY-Ego/7232/接收含义/引用类别/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::引用类别)]},
    {"HY-Ego/7232/接收含义/实际角色特征/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::实际角色特征)]},
    {"HY-Ego/7232/接收含义/引用节点/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::引用节点)]},
    {"HY-Ego/7232/接收含义/来源概念/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::来源概念)]},
    {"HY-Ego/7232/接收含义/选用名称/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::选用名称)]},
    {"HY-Ego/7232/接收含义/整数文本/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::整数文本)]},
    {"HY-Ego/7232/接收含义/整数单位/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::整数单位)]},
    {"HY-Ego/7232/接收含义/子出现/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::子出现)]},
    {"HY-Ego/7232/接收含义/定位宿主/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::定位宿主)]},
    {"HY-Ego/7232/接收含义/定位出现/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::定位出现)]},
    {"HY-Ego/7232/接收含义/定位角色/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::定位角色)]},
    {"HY-Ego/7232/接收含义/定位范围/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::定位范围)]},
    {"HY-Ego/7232/接收含义/关系根采用类型/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::关系根采用类型)]},
    {"HY-Ego/7232/接收含义/关系根/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::关系根)]},
    {"HY-Ego/7232/接收含义/说话者/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::说话者)]},
    {"HY-Ego/7232/接收含义/受话者/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::受话者)]},
    {"HY-Ego/7232/接收含义/关系根待决类型/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::关系根待决类型)]},
    {"HY-Ego/7232/接收含义/待决来源消息/v1", &接收含义句柄[static_cast<std::size_t>(接收含义键::待决来源消息)]},
}};
enum class 语言分界键 : std::size_t {
    角色, 所属语言组织, 来源消息, 来源根范围, 来源根路径,
    来源正文材料, 来源登记, 范围登记, 范围来源, 范围语言, 范围合同, 范围场景,
    范围区间, 范围候选F, 范围依据F, 范围结果F, 范围准入F,
    范围材料登记, 材料范围, 材料定义, 范围采用登记,
    采用来源, 采用种类, 采用材料, 采用特征类型, 采用特征, 采用状态, 采用状态时间,
    接收候选采用登记, 正式依据采用登记, 接收准入采用登记, 总数
};
std::array<稳定编码, static_cast<std::size_t>(语言分界键::总数)> 语言分界句柄{};
constexpr std::array<结构键内部::键定义, static_cast<std::size_t>(语言分界键::总数)> 分界结构键{{
    {"HY-Ego/7230/语言分界/角色/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::角色)]},
    {"HY-Ego/7230/语言分界/所属语言组织/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::所属语言组织)]},
    {"HY-Ego/7230/语言分界/来源消息/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::来源消息)]},
    {"HY-Ego/7230/语言分界/来源根范围/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::来源根范围)]},
    {"HY-Ego/7230/语言分界/来源根路径/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::来源根路径)]},
    {"HY-Ego/7230/语言分界/来源正文材料/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::来源正文材料)]},
    {"HY-Ego/7230/语言分界/来源登记/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::来源登记)]},
    {"HY-Ego/7230/语言分界/范围登记/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::范围登记)]},
    {"HY-Ego/7230/语言分界/范围来源/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::范围来源)]},
    {"HY-Ego/7230/语言分界/范围语言/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::范围语言)]},
    {"HY-Ego/7230/语言分界/范围合同/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::范围合同)]},
    {"HY-Ego/7230/语言分界/范围场景/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::范围场景)]},
    {"HY-Ego/7230/语言分界/范围区间/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::范围区间)]},
    {"HY-Ego/7230/语言分界/范围候选F/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::范围候选F)]},
    {"HY-Ego/7230/语言分界/范围依据F/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::范围依据F)]},
    {"HY-Ego/7230/语言分界/范围结果F/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::范围结果F)]},
    {"HY-Ego/7230/语言分界/范围准入F/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::范围准入F)]},
    {"HY-Ego/7230/语言分界/范围材料登记/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::范围材料登记)]},
    {"HY-Ego/7230/语言分界/材料范围/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::材料范围)]},
    {"HY-Ego/7230/语言分界/材料定义/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::材料定义)]},
    {"HY-Ego/7230/语言分界/范围采用登记/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::范围采用登记)]},
    {"HY-Ego/7230/语言分界/采用来源/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::采用来源)]},
    {"HY-Ego/7230/语言分界/采用种类/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::采用种类)]},
    {"HY-Ego/7230/语言分界/采用材料/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::采用材料)]},
    {"HY-Ego/7230/语言分界/采用特征类型/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::采用特征类型)]},
    {"HY-Ego/7230/语言分界/采用特征/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::采用特征)]},
    {"HY-Ego/7230/语言分界/采用状态/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::采用状态)]},
    {"HY-Ego/7230/语言分界/采用状态时间/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::采用状态时间)]},
    {"HY-Ego/7230/语言分界/接收候选采用登记/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::接收候选采用登记)]},
    {"HY-Ego/7230/语言分界/正式依据采用登记/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::正式依据采用登记)]},
    {"HY-Ego/7230/语言分界/接收准入采用登记/v1", &语言分界句柄[static_cast<std::size_t>(语言分界键::接收准入采用登记)]},
}};
std::atomic<std::uint64_t> 分界身份范围{0};
std::mutex 新语言分界采用互斥;
constexpr std::int64_t 首个分界材料角色 = 3;
constexpr std::int64_t 末个分界材料角色 = 6;

constexpr std::array 范围特征键组{语言分界键::范围候选F, 语言分界键::范围依据F,
    语言分界键::范围结果F, 语言分界键::范围准入F};

稳定编码 分界键(语言分界键 键) noexcept {
    return 语言分界句柄[static_cast<std::size_t>(键)];
}
稳定编码 采用键(接收含义键 键) noexcept {
    return 接收含义句柄[static_cast<std::size_t>(键)];
}
bool 核语言键快照(const 基础节点结构& 结构, const 结构键内部::键定义& 定义) {
    if (结构.节点.编码 != *定义.节点 || 结构.字段组.size() != 1) return false;
    const auto& 字段 = 结构.字段组.front();
    const auto* 值 = std::get_if<基础值>(&字段.内容);
    const auto* 标记 = 值 ? std::get_if<std::string>(&值->材料) : nullptr;
    return 字段.所属节点 == *定义.节点 && 字段.字段节点 == *定义.节点
        && 标记 && *标记 == 定义.标记;
}

bool 初始化接收含义结构已加锁() {
    return 结构键内部::绑定字段键(全局基础数据集, 接收含义结构键);
}

bool 节点仍存在(稳定编码 节点) noexcept {
    return 有效(节点) && 全局基础数据集.查询节点(节点).has_value();
}

std::optional<稳定编码> 读取唯一节点字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    if (字段组.size() != 1) return std::nullopt;
    const auto* 值 = std::get_if<稳定编码>(&字段组.front().内容);
    return 值 ? std::optional<稳定编码>{*值} : std::nullopt;
}

const std::string* 唯一字符串值(const std::vector<基础字段关系>& 字段组) noexcept {
    if (字段组.size() != 1) return nullptr;
    const auto* 值 = std::get_if<基础值>(&字段组.front().内容);
    return 值 ? std::get_if<std::string>(&值->材料) : nullptr;
}

std::optional<std::string> 读取唯一字符串字段(
    稳定编码 节点, 稳定编码 字段) {
    const auto 字段组 = 全局基础数据集.查询字段(节点, 字段);
    const auto* 文本 = 唯一字符串值(字段组);
    return 文本 ? std::optional<std::string>{*文本} : std::nullopt;
}

bool 有唯一父节点(稳定编码 节点, 稳定编码 父节点) {
    const auto 关系组 = 全局基础数据集.查询目标关系(
        节点, 基础外部关系类型::父子);
    return 关系组.size() == 1
        && 关系组.front().源节点 == 父节点
        && 关系组.front().角色或顺序 == 0;
}

bool 类型为(稳定编码 节点, 稳定编码 类型) {
    const auto 实际类型 = 读取唯一节点字段(节点, 节点类型字段);
    return 实际类型 && *实际类型 == 类型;
}

bool 结构句柄完整() noexcept {
    const std::array 节点组{
        自然语言组织根节点, 语言组织根节点, 节点类型字段,
        自然语言组织根类型, 语言组织根类型, 语言节点类型,
        语言登记键字段, 创建来源字段};
    return std::all_of(节点组.begin(), 节点组.end(), [](稳定编码 节点) {
        return 有效(节点);
    });
}

bool 结构仍存在() {
    if (!结构句柄完整()) return false;
    const std::array 节点组{
        自然语言组织根节点, 语言组织根节点, 节点类型字段,
        自然语言组织根类型, 语言组织根类型, 语言节点类型,
        语言登记键字段, 创建来源字段};
    return std::all_of(节点组.begin(), 节点组.end(), 节点仍存在)
        && 类型为(自然语言组织根节点, 自然语言组织根类型)
        && 类型为(语言组织根节点, 语言组织根类型)
        && 有唯一父节点(语言组织根节点, 自然语言组织根节点);
}

std::optional<新语言信息> 读取语言信息(稳定编码 节点) {
    if (!节点仍存在(节点) || !类型为(节点, 语言节点类型)
        || !有唯一父节点(节点, 语言组织根节点)) {
        return std::nullopt;
    }
    const auto 登记键 = 读取唯一字符串字段(节点, 语言登记键字段);
    if (!登记键 || !新_语言类::严格UTF8字节串有效(*登记键)) {
        return std::nullopt;
    }

    const auto 来源组 = 全局基础数据集.查询字段(节点, 创建来源字段);
    std::optional<稳定编码> 来源;
    if (!来源组.empty()) {
        if (来源组.size() != 1) return std::nullopt;
        const auto* 值 = std::get_if<稳定编码>(&来源组.front().内容);
        if (!值 || !节点仍存在(*值)) return std::nullopt;
        来源 = *值;
    }
    return 新语言信息{节点, *登记键, 来源};
}

bool 删除父子关系并删除节点(稳定编码 父节点, 稳定编码 节点) noexcept {
    bool 成功 = true;
    for (const auto& 关系 : 全局基础数据集.查询目标关系(
        节点, 基础外部关系类型::父子)) {
        if (关系.源节点 == 父节点) {
            成功 = 全局基础数据集.删除关系(关系.编码) && 成功;
        }
    }
    return 全局基础数据集.删除节点(节点) && 成功;
}

bool 重建语言索引() {
    std::map<std::string, 稳定编码> 新索引;
    for (const auto& 关系 : 全局基础数据集.查询源关系(
        语言组织根节点, 基础外部关系类型::父子)) {
        if (关系.角色或顺序 != 0) return false;
        const auto 信息 = 读取语言信息(关系.目标节点);
        if (!信息) return false;
        const auto [位置, 已插入] = 新索引.emplace(信息->登记键, 信息->节点);
        if (!已插入 && 位置->second != 信息->节点) return false;
    }
    // 每个已读成员都已核唯一类型和父边。反查还有其它同类型记录时不可把缺边当作空组织。
    if (全局基础数据集.查询目标字段(语言节点类型, 节点类型字段).size() != 新索引.size())
        return false;
    语言索引.swap(新索引);
    return true;
}

void 回滚语言节点(稳定编码 节点,
    const std::vector<稳定编码>& 字段组) noexcept {
    for (auto 位置 = 字段组.rbegin(); 位置 != 字段组.rend(); ++位置) {
        if (有效(*位置)) (void)全局基础数据集.删除字段(*位置);
    }
    (void)删除父子关系并删除节点(语言组织根节点, 节点);
}

} // namespace

namespace {
struct 分界来源记录 final {
    稳定编码 节点, 正文材料;
    新接收认知来源键 来源;
};
struct 分界来源闭包 final {
    基础节点结构 语言组织;
    std::vector<分界来源记录> 来源组;
    std::vector<基础节点结构> 键结构;
};
// 只在本文件传递正常的中性前提变化，不进入工程异常或业务值域。
struct 分界前提变化 final {};
struct 分界输入拒绝 final {};

[[noreturn]] void 分界来源工程终止(const wchar_t* 入口, 稳定编码 消息,
    std::optional<稳定编码> 来源, const char* 异常说明) noexcept {
    wchar_t 原因[192]{};
    (void)swprintf_s(原因, L"来源工程不变量破坏；M=%llu，已发表来源=%llu。",
        static_cast<unsigned long long>(消息.值),
        static_cast<unsigned long long>(来源 ? 来源->值 : 0));
    工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, 入口, 原因, 异常说明);
}

const 基础联合节点快照& 取分界快照(
    const 基础联合节点查询结果& 批, 稳定编码 节点) {
    const auto 项 = std::find_if(批.节点组.begin(), 批.节点组.end(),
        [节点](const auto& 值) { return 值.查询节点 == 节点; });
    if (项 == 批.节点组.end() || !项->快照 || 项->快照->结构.节点.编码 != 节点)
        throw std::logic_error("preunderstanding source endpoint disappeared");
    return *项->快照;
}

基础联合节点查询结果 读取分界节点组(const std::vector<稳定编码>& 节点组) {
    auto 批 = 全局基础数据集.查询节点组完整结构(节点组);
    if (批.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 节点组.size())
        throw std::logic_error("preunderstanding source joint read failed");
    for (const auto 节点 : 节点组) (void)取分界快照(批, 节点);
    return 批;
}

bool 分界句柄已建立() {
    const auto 数量 = std::count_if(语言分界句柄.begin(), 语言分界句柄.end(),
        [](auto 节点) { return 有效(节点); });
    if (!数量) return false;
    if (static_cast<std::size_t>(数量) != 语言分界句柄.size()
        || std::set<稳定编码>(语言分界句柄.begin(), 语言分界句柄.end()).size() != 语言分界句柄.size())
        throw std::logic_error("preunderstanding source schema handles incomplete");
    return true;
}

void 核验分界组织(const 基础联合节点快照& 根) {
    if (!结构句柄完整() || 根.结构.节点.编码 != 语言组织根节点)
        throw std::logic_error("preunderstanding source language organization unavailable");
    std::size_t 类型数 = 0, 父数 = 0;
    for (const auto& 字段 : 根.结构.字段组) if (字段.字段节点 == 节点类型字段) {
        if (字段.内容 != 基础字段内容{语言组织根类型})
            throw std::logic_error("preunderstanding source language organization type corrupt");
        ++类型数;
    }
    for (const auto& 边 : 根.入向外部关系组) if (边.类型 == 基础外部关系类型::父子) {
        if (边.源节点 != 自然语言组织根节点 || 边.角色或顺序 != 0)
            throw std::logic_error("preunderstanding source language organization parent corrupt");
        ++父数;
    }
    if (类型数 != 1 || 父数 != 1)
        throw std::logic_error("preunderstanding source language organization identity corrupt");
}

void 核验分界基础批(const 基础联合节点查询结果& 批) {
    核验分界组织(取分界快照(批, 语言组织根节点));
    for (const auto& 定义 : 分界结构键)
        if (!核语言键快照(取分界快照(批, *定义.节点).结构, 定义))
            throw std::logic_error("preunderstanding source schema key corrupt");
}

bool 分界结构就绪已加锁() {
    if (!分界句柄已建立()) return false;
    if (!结构句柄完整())
        throw std::logic_error("preunderstanding source base handles lost");
    std::vector<稳定编码> 节点组{语言组织根节点};
    节点组.insert(节点组.end(), 语言分界句柄.begin(), 语言分界句柄.end());
    核验分界基础批(读取分界节点组(节点组));
    return true;
}

std::uint64_t 计数分界原文标量(const std::string& 文本) {
    std::uint64_t 数量 = 0;
    for (std::size_t 位置 = 0; 位置 < 文本.size(); ++数量) {
        if (数量 == (std::numeric_limits<std::uint64_t>::max)())
            throw 分界输入拒绝{};
        (void)读取已校验码点(文本, 位置);
    }
    return 数量;
}

分界来源记录 解析分界来源(const 基础节点结构& 结构) {
    if (结构.字段组.size() != 6)
        throw std::logic_error("preunderstanding source requires six fields");
    const auto 取 = [&](语言分界键 键) -> const 基础字段内容& {
        const 基础字段关系* 命中 = nullptr;
        for (const auto& 字段 : 结构.字段组) if (字段.字段节点 == 分界键(键)) {
            if (命中) throw std::logic_error("preunderstanding source field duplicated");
            命中 = &字段;
        }
        if (!命中) throw std::logic_error("preunderstanding source field missing");
        return 命中->内容;
    };
    if (std::get<std::int64_t>(std::get<基础值>(取(语言分界键::角色)).材料) != 1
        || std::get<稳定编码>(取(语言分界键::所属语言组织)) != 语言组织根节点)
        throw std::logic_error("preunderstanding source role or organization corrupt");
    分界来源记录 结果{结构.节点.编码, std::get<稳定编码>(取(语言分界键::来源正文材料)), {}};
    结果.来源.接收消息节点 = std::get<稳定编码>(取(语言分界键::来源消息));
    const auto& 范围 = std::get<std::vector<std::uint64_t>>(
        std::get<基础值>(取(语言分界键::来源根范围)).材料);
    结果.来源.根出现路径 = std::get<std::vector<std::int64_t>>(
        std::get<基础值>(取(语言分界键::来源根路径)).材料);
    if (!有效(结果.节点) || !有效(结果.正文材料) || !有效(结果.来源.接收消息节点)
        || 范围.size() != 2 || 范围[0] != 0 || !范围[1] || !结果.来源.根出现路径.empty())
        throw std::logic_error("preunderstanding source root locator corrupt");
    结果.来源.原文起点 = 范围[0];
    结果.来源.原文终点 = 范围[1];
    return 结果;
}

bool 分界消息投影相符(const 基础只读预期& 预期, const 基础联合节点查询结果& 批) {
    for (const auto& 节点 : 预期.节点组) (void)取分界快照(批, 节点.编码);
    for (const auto& 选择 : 预期.字段集合组) {
        const auto& 字段组 = 取分界快照(批, 选择.节点).结构.字段组;
        std::vector<基础字段关系> 当前;
        for (const auto& 字段 : 字段组)
            if ((!选择.字段节点 || 字段.字段节点 == *选择.字段节点)
                && std::find(选择.排除字段键组.begin(), 选择.排除字段键组.end(), 字段.字段节点)
                    == 选择.排除字段键组.end()) 当前.push_back(字段);
        if (当前 != 选择.字段组) return false;
    }
    return true;
}

std::vector<稳定编码> 读取分界登记(const 基础节点结构& 根) {
    std::vector<稳定编码> 登记;
    for (const auto& 字段 : 根.字段组) if (字段.字段节点 == 分界键(语言分界键::来源登记)) {
        const auto* 节点 = std::get_if<稳定编码>(&字段.内容);
        if (!节点 || !有效(*节点)) throw std::logic_error("preunderstanding source registry corrupt");
        登记.push_back(*节点);
    }
    std::sort(登记.begin(), 登记.end());
    if (std::adjacent_find(登记.begin(), 登记.end()) != 登记.end())
        throw std::logic_error("preunderstanding source registered twice");
    return 登记;
}

分界来源闭包 读取分界来源闭包已加锁(const 基础只读预期& 预期) {
    const auto 发现 = 读取分界节点组({语言组织根节点});
    const auto 登记 = 读取分界登记(取分界快照(发现, 语言组织根节点).结构);
    std::vector<稳定编码> 节点组{语言组织根节点};
    节点组.insert(节点组.end(), 语言分界句柄.begin(), 语言分界句柄.end());
    节点组.insert(节点组.end(), 登记.begin(), 登记.end());
    for (const auto& 节点 : 预期.节点组) 节点组.push_back(节点.编码);
    std::sort(节点组.begin(), 节点组.end());
    节点组.erase(std::unique(节点组.begin(), 节点组.end()), 节点组.end());
    const auto 批 = 读取分界节点组(节点组);
    核验分界基础批(批);
    const auto& 根 = 取分界快照(批, 语言组织根节点).结构;
    if (读取分界登记(根) != 登记)
        throw std::logic_error("preunderstanding source registry changed under language lock");
    分界来源闭包 结果{根, {}, {}};
    for (const auto 键 : 语言分界句柄)
        结果.键结构.push_back(取分界快照(批, 键).结构);
    std::set<std::tuple<稳定编码, std::uint64_t, std::uint64_t, std::vector<std::int64_t>>> 来源键组;
    for (const auto 节点 : 登记) {
        auto 来源 = 解析分界来源(取分界快照(批, 节点).结构);
        const auto& 键 = 来源.来源;
        if (!来源键组.emplace(键.接收消息节点, 键.原文起点, 键.原文终点, 键.根出现路径).second)
            throw std::logic_error("preunderstanding source key duplicated");
        结果.来源组.push_back(std::move(来源));
    }
    if (!分界消息投影相符(预期, 批)) throw 分界前提变化{};
    return 结果;
}

void 核验分界消息端口(const 新分界消息读取结果& 读取, 稳定编码 消息节点) {
    switch (读取.状态) {
    case 新语言分界工程状态::已完成: case 新语言分界工程状态::未找到:
    case 新语言分界工程状态::未初始化: case 新语言分界工程状态::输入拒绝:
    case 新语言分界工程状态::未支持: case 新语言分界工程状态::前提已变化:
    case 新语言分界工程状态::资源失败: break;
    default: throw std::logic_error("boundary message unknown engineering state");
    }
    if (读取.状态 != 新语言分界工程状态::已完成) {
        if (读取.消息 || !读取.发布前提.节点组.empty() || !读取.发布前提.字段集合组.empty()
            || !读取.发布前提.外部关系集合组.empty())
            throw std::logic_error("boundary message failure carries success payload");
        return;
    }
    if (!读取.消息) throw std::logic_error("boundary message success without message");
    const auto& 消息 = *读取.消息;
    const auto& 预期 = 读取.发布前提;
    if (消息.来源.方向 == 新外设消息方向::文件读取) {
        std::set<稳定编码> required{消息节点,消息.窗口节点,消息.场景节点,消息.正文材料节点,
            消息.文件交互者,消息.读取主体,消息.读取动作,消息.文件定位材料};
        const bool segment=有效(消息.文件全文消息);
        if (segment) required.insert(消息.文件全文消息);
        if (消息.消息节点!=消息节点 || required.size()!=(segment?9u:8u) || 消息.接纳会话绑定人 || 消息.回应消息节点 ||
            消息.本窗身份自述语言定义 || !消息.来源.来源序号 || 消息.UTF8正文.empty() ||
            !新_语言类::严格UTF8字节串有效(消息.UTF8正文) || (segment ? (消息.文件起字节>=消息.文件止字节 ||
                消息.文件止字节-消息.文件起字节!=消息.UTF8正文.size()
                || (预期.节点组.size()!=10 && 预期.节点组.size()!=11)) : 预期.节点组.size()!=9) ||
            预期.字段集合组.size()!=预期.节点组.size() || !预期.外部关系集合组.empty())
            throw std::logic_error("file source projection corrupt");
        std::set<稳定编码> selected;
        for (const auto& n:预期.节点组) {
            if (!有效(n.编码) || !selected.insert(n.编码).second)
                throw std::logic_error("file source duplicate node");
            required.erase(n.编码);
        }
        if (!required.empty()) throw std::logic_error("file endpoint missing");
        for (const auto& f:预期.字段集合组)
            if (f.字段节点 || !f.排除字段键组.empty() || !selected.erase(f.节点))
                throw std::logic_error("file fields not protected");
        return;
    }
    if (消息.消息节点 != 消息节点 || 消息.来源.方向 != 新外设消息方向::接收
        || !有效(消息.正文材料节点) || !有效(消息.场景节点) || !有效(消息.窗口节点)
        || (消息.接纳会话绑定人 && !有效(*消息.接纳会话绑定人))
        || (消息.本窗身份自述语言定义 && !有效(*消息.本窗身份自述语言定义))
        || !新_语言类::严格UTF8字节串有效(消息.UTF8正文)
        || 预期.字段集合组.size() != 1 || !预期.外部关系集合组.empty())
        throw std::logic_error("boundary message success contract corrupt");
    std::set<稳定编码> 节点组;
    for (const auto& 节点 : 预期.节点组)
        if (!有效(节点.编码) || !节点组.insert(节点.编码).second)
            throw std::logic_error("boundary message endpoint projection duplicated");
    for (const auto 节点 : {消息节点, 消息.正文材料节点, 消息.场景节点, 消息.窗口节点})
        if (!节点组.contains(节点)) throw std::logic_error("boundary message endpoint projection missing");
    const auto& 选择 = 预期.字段集合组.front();
    if (节点组.size() != 5 || 选择.节点 != 消息节点 || 选择.字段节点
        || !选择.排除字段键组.empty()
        || 选择.字段组.size() != 10 + static_cast<std::size_t>(消息.回应消息节点.has_value())
            + static_cast<std::size_t>(消息.接纳会话绑定人.has_value())
            + static_cast<std::size_t>(消息.本窗身份自述语言定义.has_value()))
        throw std::logic_error("boundary message field selector contract corrupt");
    std::set<稳定编码> 字段码组, 字段键组;
    for (const auto& 字段 : 选择.字段组)
        if (字段.所属节点 != 消息节点 || !有效(字段.编码) || !有效(字段.字段节点)
            || !字段码组.insert(字段.编码).second || !字段键组.insert(字段.字段节点).second
            || 字段.内容.valueless_by_exception())
            throw std::logic_error("boundary message neutral field projection corrupt");
}

void 访问分界来源(const 新接收认知来源键& 来源, const 新语言分界消息读取接口& 端口,
    bool 允许建立, 新语言分界调用结果<新语言前置来源信息>& 结果,
    std::optional<新外设消息信息>* 已核验消息 = nullptr) {
    using 状态 = 新语言分界工程状态;
    if (!有效(来源.接收消息节点) || 来源.原文起点 != 0 || !来源.原文终点) return;
    if (!来源.根出现路径.empty()) { 结果.状态 = 状态::未支持; return; }
    {
        std::lock_guard 锁(新语言互斥);
        if (!分界结构就绪已加锁()) { 结果.状态 = 状态::未初始化; return; }
    }
    // 跨owner调用严格放在语言锁外；只借用本次调用，不保存端口。
    auto 读取 = 端口.读取分界消息正文(来源.接收消息节点);
    核验分界消息端口(读取, 来源.接收消息节点);
    if (读取.状态 != 状态::已完成 && 读取.状态 != 状态::未找到) {
        结果.状态 = 读取.状态;
        return;
    }
    if (读取.消息 && 计数分界原文标量(读取.消息->UTF8正文) != 来源.原文终点) return;
    std::lock_guard 锁(新语言互斥);
    if (!分界句柄已建立()) throw std::logic_error("preunderstanding source schema lost during callback");
    auto 闭包 = 读取分界来源闭包已加锁(读取.发布前提);
    const auto 查找 = [&](const 分界来源闭包& 值) {
        return std::find_if(值.来源组.begin(), 值.来源组.end(),
            [&](const auto& 记录) { return 记录.来源 == 来源; });
    };
    auto 已有 = 查找(闭包);
    if (!读取.消息) {
        if (已有 != 闭包.来源组.end()) throw std::logic_error("registered source message is no longer readable");
        结果.状态 = 状态::未找到;
        return;
    }
    const auto& 消息 = *读取.消息;
    for (const auto& 记录 : 闭包.来源组)
        if (记录.来源.接收消息节点 == 来源.接收消息节点
            && (记录.来源 != 来源 || 记录.正文材料 != 消息.正文材料节点))
            throw std::logic_error("preunderstanding source root/body disagrees with formal message");
    if (已有 != 闭包.来源组.end()) {
        if (已有->正文材料 != 消息.正文材料节点)
            throw std::logic_error("preunderstanding source immutable body identity changed");
        结果.信息 = 新语言前置来源信息{已有->节点, 已有->正文材料, 已有->来源, 消息.UTF8正文};
        if (已核验消息) *已核验消息 = std::move(读取.消息);
        结果.状态 = 状态::已完成;
        return;
    }
    if (!允许建立) { 结果.状态 = 状态::未找到; return; }
    // 发布前准备载荷；发表身份的无分配保存先于完整正式读回。
    新语言前置来源信息 信息{{}, 消息.正文材料节点, 来源, 消息.UTF8正文};
    基础节点组追加请求 请求;
    请求.新节点组.push_back({{
        {分界键(语言分界键::角色), 基础值{std::int64_t{1}}},
        {分界键(语言分界键::所属语言组织), 语言组织根节点},
        {分界键(语言分界键::来源消息), 来源.接收消息节点},
        {分界键(语言分界键::来源根范围), 基础值{std::vector<std::uint64_t>{0, 来源.原文终点}}},
        {分界键(语言分界键::来源根路径), 基础值{std::vector<std::int64_t>{}}},
        {分界键(语言分界键::来源正文材料), 消息.正文材料节点}
    }});
    请求.追加字段组.push_back({语言组织根节点, 分界键(语言分界键::来源登记), 基础组内节点引用{0}});
    请求.预期既有节点组.push_back(闭包.语言组织);
    请求.只读预期 = 读取.发布前提;
    for (auto& 结构 : 闭包.键结构) {
        const auto 键 = 结构.节点.编码;
        请求.只读预期.节点组.push_back({键});
        请求.只读预期.字段集合组.push_back({键, std::nullopt, {}, std::move(结构.字段组)});
    }
    const auto 发表 = 全局基础数据集.原子追加节点组(请求);
    if (发表.状态 == 基础节点组追加状态::预期不符) { 结果.状态 = 状态::前提已变化; return; }
    if (发表.状态 == 基础节点组追加状态::资源失败) { 结果.状态 = 状态::资源失败; return; }
    if (发表.状态 != 基础节点组追加状态::已完成 || 发表.新节点组.size() != 1)
        throw std::logic_error("preunderstanding source atomic publication failed");
    结果.本次已发表身份 = 发表.新节点组.front();
    if (!有效(*结果.本次已发表身份) || 发表.新节点初始字段关系组.size() != 1
        || 发表.新节点初始字段关系组.front().size() != 6 || 发表.追加字段关系组.size() != 1)
        throw std::logic_error("preunderstanding source publication receipt corrupt");
    闭包 = 读取分界来源闭包已加锁(读取.发布前提);
    已有 = 查找(闭包);
    if (已有 == 闭包.来源组.end() || 已有->节点 != *结果.本次已发表身份
        || 已有->正文材料 != 信息.固定文本材料)
        throw std::logic_error("preunderstanding source formal readback failed");
    信息.节点 = 已有->节点;
    信息.来源 = 已有->来源;
    结果.信息 = std::move(信息);
    结果.状态 = 状态::已完成;
}

新语言材料范围信息 解码语言范围(const 基础节点结构& 结构) {
    const auto 取 = [&](语言分界键 键) -> const 基础字段内容* {
        const 基础字段内容* 结果 = nullptr;
        for (const auto& 项 : 结构.字段组) if (项.字段节点 == 分界键(键)) {
            if (结果) throw std::logic_error("language range field duplicated");
            结果 = &项.内容;
        }
        return 结果;
    };
    const auto 节点值 = [&](语言分界键 键) {
        const auto* 内容 = 取(键);
        if (!内容) throw std::logic_error("language range metadata missing");
        return std::get<稳定编码>(*内容);
    };
    const auto* 角色 = 取(语言分界键::角色);
    if (!角色 || std::get<std::int64_t>(std::get<基础值>(*角色).材料) != 2
        || 节点值(语言分界键::所属语言组织) != 语言组织根节点)
        throw 分界输入拒绝{};
    新语言材料范围信息 结果;
    结果.节点 = 结构.节点.编码;
    结果.定位.前置来源节点 = 节点值(语言分界键::范围来源);
    结果.定位.语言节点 = 节点值(语言分界键::范围语言);
    结果.定位.规范化合同节点 = 节点值(语言分界键::范围合同);
    结果.定位.所属语言场景 = 节点值(语言分界键::范围场景);
    const auto* 区间内容 = 取(语言分界键::范围区间);
    if (!区间内容) throw std::logic_error("language range interval missing");
    const auto& 区间 = std::get<std::vector<std::uint64_t>>(std::get<基础值>(*区间内容).材料);
    if (区间.size() != 2 || 区间[0] >= 区间[1])
        throw std::logic_error("language range interval corrupt");
    结果.定位.起始标量 = 区间[0];
    结果.定位.结束标量 = 区间[1];
    for (std::size_t i = 0; i < 范围特征键组.size(); ++i) {
        if (const auto* 内容 = 取(范围特征键组[i]))
            结果.特征节点组[i] = std::get<稳定编码>(*内容);
    }
    return 结果;
}

class 语言空特征持有 final : public 新空特征持有参与接口 {
public:
    语言空特征持有(稳定编码 R, 稳定编码 键) : 范围_(R), 键_(键) {}
    基础节点组追加请求 构造空特征持有(基础组内节点引用 F) const override {
        基础节点组追加请求 请求;
        请求.只读预期.节点组 = {{范围_}, {键_}};
        请求.只读预期.字段集合组.push_back({范围_, 键_, {}, {}});
        请求.当前追加字段键组.push_back({范围_, 键_});
        请求.追加字段组.push_back({范围_, 键_, F});
        return 请求;
    }
private:
    稳定编码 范围_, 键_;
};

class 语言分界稳定身份读取 final : public 新信息对象身份读取接口 {
public:
    新信息对象身份读取结果 读取信息对象身份(稳定编码 节点) const noexcept override {
        using S = 新信息对象身份读取状态;
        try {
            const 稳定编码 范围{分界身份范围.load(std::memory_order_acquire)};
            if (!有效(范围)) return {S::依赖未就绪, {}};
            if (!有效(节点)) return {S::信息不存在, {}};
            const auto 批 = 全局基础数据集.查询节点组完整结构({节点});
            if (批.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}};
            if (批.状态 == 基础结构操作状态::节点不存在) return {S::信息不存在, {}};
            if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 1)
                throw std::logic_error("language range identity read failed");
            if (!批.节点组.front().快照) return {S::信息不存在, {}};
            const auto& 字段组 = 批.节点组.front().快照->结构.字段组;
            const auto 有字段 = [&](语言分界键 键, const 基础字段内容& 值) {
                return std::any_of(字段组.begin(), 字段组.end(), [&](const auto& 字段) {
                    return 字段.字段节点 == 分界键(键) && 字段.内容 == 值;
                });
            };
            if (!有字段(语言分界键::所属语言组织, 语言组织根节点))
                return {S::信息不存在, {}};
            const bool 是范围或材料 = std::any_of(字段组.begin(), 字段组.end(), [](const auto& 字段) {
                if (字段.字段节点 != 分界键(语言分界键::角色)) return false;
                const auto* 值 = std::get_if<基础值>(&字段.内容);
                const auto* 角色 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
                return 角色 && *角色 >= 2 && *角色 <= 末个分界材料角色;
            });
            if (!是范围或材料) return {S::信息不存在, {}};
            return {S::已读取, 新信息对象身份投影{节点,
                {范围, 新信息引用范围形状::语言分界材料身份}}};
        } catch (const std::bad_alloc&) {
            return {S::资源失败, {}};
        } catch (const std::length_error&) {
            return {S::资源失败, {}};
        } catch (const std::exception& 异常) {
            分界来源工程终止(L"读取语言分界稳定身份", 节点, {}, 异常.what());
        } catch (...) {
            分界来源工程终止(L"读取语言分界稳定身份", 节点, {}, nullptr);
        }
    }
};

std::optional<新语言材料范围信息> 读取当前语言范围(
    稳定编码 节点, 基础联合节点快照* 范围快照 = nullptr) {
    if (!有效(节点)) return std::nullopt;
    const auto 批 = 全局基础数据集.查询节点组完整结构({节点});
    if (批.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (批.状态 == 基础结构操作状态::节点不存在) return std::nullopt;
    if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 1)
        throw std::logic_error("language range read failed");
    if (!批.节点组.front().快照) return std::nullopt;
    const auto& 快照 = 取分界快照(批, 节点);
    auto 内容 = 解码语言范围(快照.结构);
    if (范围快照) *范围快照 = 快照;
    return 内容;
}

} // namespace

bool 新_语言类::严格UTF8字节串有效(const std::string& 文本) noexcept {
    if (文本.empty()) return false;
    const auto* 字节 = reinterpret_cast<const unsigned char*>(文本.data());
    std::size_t 位置 = 0;
    while (位置 < 文本.size()) {
        const auto 首字节 = 字节[位置];
        std::uint32_t 码点 = 0;
        std::size_t 长度 = 0;
        if (首字节 <= 0x7F) {
            码点 = 首字节;
            长度 = 1;
        } else if (首字节 >= 0xC2 && 首字节 <= 0xDF) {
            码点 =首字节 & 0x1F;
            长度 = 2;
        } else if (首字节 >= 0xE0 && 首字节 <= 0xEF) {
            码点 = 首字节 & 0x0F;
            长度 = 3;
        } else if (首字节 >= 0xF0 && 首字节 <= 0xF4) {
            码点 = 首字节 & 0x07;
            长度 = 4;
        } else {
            return false;
        }
        if (位置 + 长度 > 文本.size()) return false;
        for (std::size_t i = 1; i < 长度; ++i) {
            const auto 后续 = 字节[位置 + i];
            if ((后续 & 0xC0) != 0x80) return false;
            码点 = (码点 << 6) | (后续 & 0x3F);
        }
        if ((长度 == 2 && 码点 < 0x80)
            || (长度 == 3 && 码点 < 0x800)
            || (长度 == 4 && 码点 < 0x10000)
            || (码点 >= 0xD800 && 码点 <= 0xDFFF)
            || 码点 > 0x10FFFF
            || 码点 == 0xFEFF
            || 码点 == 0xFFFD) {
            return false;
        }
        位置 += 长度;
    }
    return true;
}

std::optional<std::vector<bool>> 读取原文引号外侧(std::span<const std::uint32_t> 标量) {
    constexpr std::array<std::pair<std::uint32_t, std::uint32_t>, 8> 引号{{
        {0x201C, 0x201D}, {0x2018, 0x2019}, {0x300C, 0x300D}, {0x300E, 0x300F},
        {0x3008, 0x3009}, {0x300A, 0x300B}, {0x22, 0x22}, {0x27, 0x27}
    }};
    const auto 是英文词内字符 = [](std::uint32_t 字) {
        return (字 >= U'a' && 字 <= U'z') || (字 >= U'A' && 字 <= U'Z') || (字 >= U'0' && 字 <= U'9');
    };
    std::vector<bool> 外侧(标量.size());
    std::vector<std::uint32_t> 待闭合;
    for (std::size_t i = 0; i < 标量.size(); ++i) {
        const auto 字 = 标量[i];
        if (字 == 0x27 && i > 0 && i + 1 < 标量.size()
            && 是英文词内字符(标量[i - 1]) && 是英文词内字符(标量[i + 1])) {
            外侧[i] = 待闭合.empty();
            continue;
        }
        if (!待闭合.empty() && 待闭合.back() == 字) {
            待闭合.pop_back();
            continue;
        }
        const auto 开引号 = std::ranges::find_if(引号, [字](const auto& 对) { return 对.first == 字; });
        if (开引号 != 引号.end()) {
            待闭合.push_back(开引号->second);
            continue;
        }
        if (std::ranges::any_of(引号, [字](const auto& 对) { return 对.second == 字; })) return {};
        外侧[i] = 待闭合.empty();
    }
    if (!待闭合.empty()) return {};
    return 外侧;
}

std::optional<std::vector<新含义原文范围>> 读取外层句号范围(
    const std::string& 正文, std::int64_t 原文起点) {
    if (原文起点 < 0 || 正文.size() > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)() - 原文起点)
        || (!正文.empty() && !新_语言类::严格UTF8字节串有效(正文))) return {};
    std::vector<std::uint32_t> 标量;
    for (std::size_t 位置 = 0; 位置 < 正文.size();) 标量.push_back(读取已校验码点(正文, 位置));
    const auto 外侧 = 读取原文引号外侧(标量);
    if (!外侧) return {};
    std::vector<新含义原文范围> 句号;
    for (std::size_t i = 0; i < 标量.size(); ++i)
        if ((*外侧)[i] && 标量[i] == U'。') 句号.push_back({原文起点 + static_cast<std::int64_t>(i), 1});
    return 句号;
}

bool 新_语言类::初始化() noexcept {
    try {
        std::lock_guard 锁(新语言互斥);
        constexpr std::array<结构键内部::键定义, 1> 类型键{{
            {"HY-Ego/1100/语言结构/节点类型字段/v1", &节点类型字段},
        }};
        constexpr std::array<结构键内部::键定义, 5> 语言键{{
            {"HY-Ego/1100/语言结构/自然语言组织根类型/v1", &自然语言组织根类型},
            {"HY-Ego/1100/语言结构/语言组织根类型/v1", &语言组织根类型},
            {"HY-Ego/1100/语言结构/语言节点类型/v1", &语言节点类型},
            {"HY-Ego/1100/语言结构/语言登记键字段/v1", &语言登记键字段},
            {"HY-Ego/1100/语言结构/创建来源字段/v1", &创建来源字段},
        }};
        if (!结构键内部::绑定字段键(全局基础数据集, 类型键)
            || !结构键内部::绑定字段键(全局基础数据集, 语言键, true,
                结构键内部::组织入口{&自然语言组织根节点, 节点类型字段, &自然语言组织根类型})
            || !结构键内部::绑定下级组织成员(全局基础数据集, 自然语言组织根节点,
                节点类型字段, 语言组织根类型, 语言组织根节点, false))
            return false;
        return 结构仍存在() && 初始化接收含义结构已加锁() && 重建语言索引();
    } catch (...) {
        return false;
    }
}

std::optional<稳定编码> 新_语言类::读取离散数量类型(稳定编码 单位) const {
    for (const auto& [u,t]:离散数量类型_) if (u==单位) return t;
    return {};
}
std::optional<稳定编码> 新_语言类::读取共同离散数量类型() const noexcept {
    if (离散数量类型_.empty()) return {};
    const auto id=离散数量类型_.front().second;
    for (const auto& [u,t]:离散数量类型_)
        if (!有效(u) || !有效(t) || t!=id) return {};
    return id;
}

bool 新_语言类::装配离散数量(稳定编码 单位,稳定编码 类型) {
    if (!有效(单位) || !有效(类型)) return false;
    if (auto t=读取离散数量类型(单位)) return t==类型;
    离散数量类型_.emplace_back(单位,类型);
    return true;
}
bool 新_语言类::装配计量取名(const 概念_名称关系类& names,const 概念_特征类& fc,const 新_词类& words) noexcept {
    if(计量名称_ && (计量名称_!=&names || 计量定义_!=&fc || 计量词条_!=&words))return false;
    计量名称_=&names;计量定义_=&fc;计量词条_=&words;
    return true;
}

namespace {
新语言知识状态 名称读取结果(概念名称关系查询状态 s){
    using Q=概念名称关系查询状态;
    using S=新语言知识状态;
    switch(s){
    case Q::已找到:return S::已完成;
    case Q::未找到:return S::未找到;
    case Q::依赖已变化:case Q::读取漂移:return S::读取漂移;
    case Q::资源失败:case Q::工程未完成:case Q::读取未完成:return S::工程未完成;
    case Q::依赖不存在:return S::引用不可读;
    default:return S::内部不一致;
    }
}
}

新语言计量单位名称结果 新_语言类::读取量词候选保护(
    稳定编码 L,稳定编码 W,std::vector<基础联合节点快照>& 输出,std::string_view 对象) const noexcept {
    using S=新语言知识状态;
    using B=基础结构操作状态;
    try {
        if (!计量名称_) return {S::尚未初始化};
        const auto 词=计量词条_->读取词条保护(W);
        using P=新词条保护状态;
        if(词.状态==P::前提已变化)return {S::读取漂移};
        if(词.状态==P::资源失败)return {S::工程未完成};
        if(!词.信息)return {S::引用不可读};
        if(词.信息->语言节点!=L)return {S::输入拒绝};
        auto q=计量名称_->读取词条名称候选保护(W);
        auto state=名称读取结果(q.状态);
        if(state!=S::已完成 && state!=S::未找到)return {state};
        auto p=std::move(q.完整保护);
        if(p.empty())return {S::内部不一致};
        新语言计量单位名称结果 r{S::未找到};
        for(const auto& item:q.候选组){
            const auto* a=std::get_if<概念名称关系信息>(&item);
            if(!a)continue;
            const auto b=计量定义_->读取计量依据保护(a->概念节点,p,对象);
            if(b==B::入口拒绝)continue;
            if(b==B::资源失败)return {S::工程未完成};
            if(b==B::引用不存在)return {S::读取漂移};
            if(b!=B::已完成)return {S::内部不一致};
            if(std::ranges::find(r.候选,a->概念节点)==r.候选.end())r.候选.push_back(a->概念节点);
        }
        if(!r.候选.empty())r.状态=S::已完成;
        if(r.候选.size()==1)r.匹配节点=r.候选.front();
        输出=std::move(p);
        return r;
    } catch(const std::bad_alloc&){return {S::工程未完成};}
      catch(const std::length_error&){return {S::工程未完成};}
      catch(...){return {S::内部不一致};}
}

新语言计量单位名称结果 新_语言类::选取计量名称(稳定编码 L,稳定编码 U,std::string_view 对象) const {
    using S=新语言知识状态;
    if(!计量名称_)return {S::尚未初始化};
    const auto q=计量名称_->查询概念名称(U);
    if(auto s=名称读取结果(q.状态);s!=S::已完成)return {s};
    std::optional<稳定编码> first,other;
    std::string alias;
    for(auto n:q.名称关系节点组){
        auto a=计量名称_->获取名称关系(n);
        if(!a.信息){
            if(a.状态==概念名称关系查询状态::未找到)return {S::读取漂移};
            return {名称读取结果(a.状态)};
        }
        const auto word=a.信息->词条节点;
        const auto w=计量词条_->读取词条保护(word);
        if(w.状态==新词条保护状态::资源失败)return {S::工程未完成};
        if(!w.信息)return {S::读取漂移};
        if(w.信息->语言节点!=L)continue;
        std::vector<基础联合节点快照> p;
        auto reverse=读取量词候选保护(L,word,p,对象);
        if(reverse.状态!=S::已完成&&reverse.状态!=S::未找到)return {reverse.状态};
        if(reverse.匹配节点!=U)continue;
        if(a.信息->角色==概念名称角色::首选名称){
            if(first&&*first!=word)return {S::内部不一致};
            first=word;
        }else{
            // 这里只对已独立消歧到同一概念的可用别名确定稳定输出顺序。
            const auto& form=w.信息->规范化词面;
            if(!other||form.size()<alias.size()||(form.size()==alias.size()&&form<alias)){
                other=word;alias=form;
            }
        }
    }
    if(first)return {S::已完成,first};
    if(other)return {S::已完成,other};
    return {S::未找到};
}

std::string_view 新_语言类::读取短答词面(std::string_view 正文) noexcept {
    const auto 去外围间隔 = [](std::string_view 文面) -> std::string_view {
        const auto 首 = 文面.find_first_not_of(" \t");
        if (首 == std::string_view::npos) return {};
        return 文面.substr(首,文面.find_last_not_of(" \t")-首+1);
    };
    auto 词面 = 去外围间隔(正文);
    for (const std::string_view 句止 : {"。","！","？",".","!","?"})
        if (词面.ends_with(句止)) return 去外围间隔(词面.substr(0,词面.size()-句止.size()));
    return 词面;
}

std::optional<std::int64_t> 新_语言类::读取无单位整数答语(std::string_view 词面) {
    if (词面.empty()) return {};
    if (词面.front() == '+') {
        词面.remove_prefix(1);
        if (词面.empty() || 词面.front() < '0' || 词面.front() > '9') return {};
    }
    std::int64_t 数值{};
    const auto [末尾,状态] = std::from_chars(词面.data(),词面.data()+词面.size(),数值);
    if (状态 != std::errc{} || 末尾 != 词面.data()+词面.size()) return {};
    return 数值;
}
新语言分界调用结果<新语言显式带单位I64> 新_语言类::读取显式带单位I64(
    稳定编码 语言, std::string_view 词面, const 新_词类& 词服务) const {
    using S = 新语言分界工程状态;
    using W = 新词条保护状态;
    using K = 新语言知识状态;
    if (!有效(语言) || 词面.empty()) return {S::输入拒绝};
    if (词面.front() == '+') {
        词面.remove_prefix(1);
        if (词面.empty() || 词面.front() < '0' || 词面.front() > '9') return {S::输入拒绝};
    }
    std::int64_t 值{};
    const auto [末尾,状态] = std::from_chars(词面.data(),词面.data()+词面.size(),值);
    if (状态 != std::errc{}) return {S::输入拒绝};
    const std::string_view 余文(末尾,词面.data()+词面.size());
    const auto 首 = 余文.find_first_not_of(" \t");
    if (首 == std::string_view::npos) return {S::输入拒绝};
    const auto 单位词面 = 余文.substr(首,余文.find_last_not_of(" \t")-首+1);

    try {
        auto 词 = 词服务.按规范化词面查询保护(语言,严格UTF8字节精确规范化合同节点,std::string(单位词面));
        if (词.状态 == W::资源失败) return {S::资源失败};
        if (词.状态 == W::前提已变化) return {S::前提已变化};
        if (词.状态 == W::未找到) return {S::未找到};
        if (词.状态 != W::已读取 || !词.信息 || 词.完整保护.empty())
            throw std::logic_error("formal unit word evidence unavailable");

        std::vector<基础联合节点快照> protection;
        auto 单位=读取量词候选保护(语言,词.信息->节点,protection);
        if(单位.状态==K::读取漂移)return {S::前提已变化};
        if(单位.状态==K::工程未完成)return {S::资源失败};
        if(单位.状态==K::尚未初始化)return {S::未初始化};
        if(单位.状态==K::未找到||(单位.状态==K::已完成&&!单位.匹配节点))return {S::未找到};
        if(单位.状态!=K::已完成)throw std::logic_error("measure name unavailable");
        return {S::已完成,新语言显式带单位I64{值,*单位.匹配节点,词.信息->节点,std::move(protection)}};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    }
}

新语言分界工程状态 新_语言类::初始化分界结构() {
    using 状态 = 新语言分界工程状态;
    try {
        std::lock_guard 锁(新语言互斥);
        const bool 已有 = 分界句柄已建立();
        if (!结构句柄完整()) {
            if (已有) throw std::logic_error("preunderstanding source base handles lost");
            return 状态::未初始化;
        }
        核验分界组织(取分界快照(读取分界节点组({语言组织根节点}), 语言组织根节点));
        if (!结构键内部::绑定字段键(全局基础数据集, 分界结构键))
            throw std::logic_error("preunderstanding source schema binding failed");
        if (!分界结构就绪已加锁())
            throw std::logic_error("preunderstanding source schema initialization incomplete");
        return 状态::已完成;
    } catch (const std::bad_alloc&) { return 状态::资源失败; }
    catch (const std::length_error&) { return 状态::资源失败; }
    catch (const std::exception& 异常) {
        分界来源工程终止(L"初始化分界结构", {}, {}, 异常.what());
    } catch (...) { 分界来源工程终止(L"初始化分界结构", {}, {}, nullptr); }
}

新语言分界调用结果<新语言前置来源信息> 新_语言类::建立或取得前置来源(
    const 新语言前置来源请求& 请求, const 新语言分界消息读取接口& 端口) {
    新语言分界调用结果<新语言前置来源信息> 结果;
    try {
        访问分界来源(请求.来源, 端口, true, 结果);
    } catch (const 分界前提变化&) { 结果.状态 = 新语言分界工程状态::前提已变化; }
    catch (const 分界输入拒绝&) { 结果.状态 = 新语言分界工程状态::输入拒绝; }
    catch (const std::bad_alloc&) { 结果.状态 = 新语言分界工程状态::资源失败; }
    catch (const std::length_error&) { 结果.状态 = 新语言分界工程状态::资源失败; }
    catch (const std::exception& 异常) {
        分界来源工程终止(L"建立或取得前置来源", 请求.来源.接收消息节点, 结果.本次已发表身份, 异常.what());
    } catch (...) {
        分界来源工程终止(L"建立或取得前置来源", 请求.来源.接收消息节点, 结果.本次已发表身份, nullptr);
    }
    if (结果.状态 != 新语言分界工程状态::已完成) 结果.信息.reset();
    return 结果;
}

新语言分界调用结果<新语言前置来源信息> 新_语言类::读取前置来源(
    const 新接收认知来源键& 来源, const 新语言分界消息读取接口& 端口) const {
    新语言分界调用结果<新语言前置来源信息> 结果;
    try {
        访问分界来源(来源, 端口, false, 结果);
    } catch (const 分界前提变化&) { 结果.状态 = 新语言分界工程状态::前提已变化; }
    catch (const 分界输入拒绝&) { 结果.状态 = 新语言分界工程状态::输入拒绝; }
    catch (const std::bad_alloc&) { 结果.状态 = 新语言分界工程状态::资源失败; }
    catch (const std::length_error&) { 结果.状态 = 新语言分界工程状态::资源失败; }
    catch (const std::exception& 异常) {
        分界来源工程终止(L"读取前置来源", 来源.接收消息节点, {}, 异常.what());
    } catch (...) { 分界来源工程终止(L"读取前置来源", 来源.接收消息节点, {}, nullptr); }
    if (结果.状态 != 新语言分界工程状态::已完成) 结果.信息.reset();
    return 结果;
}

新语言分界工程状态 新_语言类::配置分界范围特征(
    const 新语言分界特征配置& 配置, 新_特征类& 特征) {
    using S = 新语言分界工程状态;
    try {
        std::lock_guard 锁(新语言互斥);
        if (!分界结构就绪已加锁()) return S::未初始化;
        auto 类型组 = 配置.特征类型组;
        std::sort(类型组.begin(), 类型组.end());
        if (!有效(配置.信息身份范围) || !有效(类型组.front())
            || std::adjacent_find(类型组.begin(), 类型组.end()) != 类型组.end())
            return S::输入拒绝;
        if (分界特征服务_)
            return 分界特征服务_ == &特征 && 分界特征配置_ == 配置 ? S::已完成 : S::输入拒绝;
        const 稳定编码 已登记范围{分界身份范围.load(std::memory_order_relaxed)};
        if (有效(已登记范围) && 已登记范围 != 配置.信息身份范围) return S::输入拒绝;
        分界特征配置_ = 配置;
        分界特征服务_ = &特征;
        分界身份范围.store(配置.信息身份范围.值, std::memory_order_release);
        分界配置就绪_.store(true, std::memory_order_release);
        return S::已完成;
    } catch (const std::bad_alloc&) {
        return S::资源失败;
    } catch (const std::length_error&) {
        return S::资源失败;
    } catch (const std::exception& 异常) {
        分界来源工程终止(L"配置分界范围特征", {}, {}, 异常.what());
    } catch (...) {
        分界来源工程终止(L"配置分界范围特征", {}, {}, nullptr);
    }
}

const 新信息对象身份读取接口& 新_语言类::取得分界稳定身份读取接口() noexcept {
    static const 语言分界稳定身份读取 读取;
    return 读取;
}

新语言分界调用结果<新语言范围特征信息> 新_语言类::读取材料范围特征(稳定编码 节点) const {
    using S = 新语言分界工程状态;
    try {
        if (!分界配置就绪_.load(std::memory_order_acquire)) return {S::未初始化, {}, {}};
        基础联合节点快照 范围快照;
        auto 当前 = 读取当前语言范围(节点, &范围快照);
        if (!当前) return {S::未找到, {}, {}};
        if (!std::all_of(当前->特征节点组.begin(), 当前->特征节点组.end(),
            [](稳定编码 F) { return 有效(F); })) return {S::材料未就绪, {}, {}};
        return {S::已完成, 新语言范围特征信息{std::move(*当前),
            分界特征配置_.特征类型组, std::move(范围快照)}, {}};
    } catch (const 分界输入拒绝&) {
        return {S::未找到, {}, {}};
    } catch (const std::bad_alloc&) {
        return {S::资源失败, {}, {}};
    } catch (const std::length_error&) {
        return {S::资源失败, {}, {}};
    } catch (const std::exception& 异常) {
        分界来源工程终止(L"读取语言材料范围", 节点, {}, 异常.what());
    } catch (...) {
        分界来源工程终止(L"读取语言材料范围", 节点, {}, nullptr);
    }
}

新语言分界调用结果<新语言材料范围信息> 新_语言类::读取材料范围(稳定编码 节点) const {
    auto 读 = 读取材料范围特征(节点);
    新语言分界调用结果<新语言材料范围信息> 结果{读.状态, {}, 读.本次已发表身份};
    if (读.信息) 结果.信息 = std::move(读.信息->范围);
    return 结果;
}

正式信息参数读取结果 新_语言类::读取分界参数保护(
    稳定编码 节点, 稳定编码 范围) const noexcept {
    using S = 正式信息参数读取状态;
    using R = 新语言分界工程状态;
    using F = 新特征完整读取状态;
    try {
        if (!分界配置就绪_.load(std::memory_order_acquire)) return {S::依赖未就绪, {}, {}};
        const auto 参数结构范围 = 分界特征配置_.参数结构范围;
        if (范围 != 分界特征配置_.信息身份范围
            && (!有效(参数结构范围) || 范围 != 参数结构范围)) return {S::范围未支持, {}, {}};
        auto 读 = 读取材料范围特征(节点);
        switch (读.状态) {
        case R::未找到: return {S::信息不存在, {}, {}};
        case R::未初始化:
        case R::材料未就绪: return {S::依赖未就绪, {}, {}};
        case R::资源失败: return {S::资源失败, {}, {}};
        case R::前提已变化: return {S::前提已变化, {}, {}};
        case R::已完成: break;
        default: throw std::logic_error("unexpected language range projection status");
        }
        if (!读.信息) throw std::logic_error("language range projection missing");
        auto& 范围信息 = *读.信息;
        正式信息参数投影 输出{节点, 范围, {}, {}};
        输出.直接内容组.reserve(范围信息.特征类型组.size());
        输出.特征定位组.reserve(范围信息.特征类型组.size());
        std::vector<基础联合节点快照> 保护;
        保护.push_back(std::move(范围信息.范围快照));
        for (std::size_t i = 0; i < 范围信息.特征类型组.size(); ++i) {
            auto 特征 = 分界特征服务_->读取特征完整保护(范围信息.范围.特征节点组[i]);
            switch (特征.状态) {
            case F::前提已变化: return {S::前提已变化, {}, {}};
            case F::资源失败: return {S::资源失败, {}, {}};
            case F::特征不存在:
            case F::依赖未就绪: return {S::依赖未就绪, {}, {}};
            case F::类型未支持: return {S::范围未支持, {}, {}};
            case F::已读取: break;
            }
            if (!特征.信息) throw std::logic_error("language range feature projection missing");
            正式内容值 值{正式内容值种类::信息对象引用, 正式内容值状态::当前未知, {}};
            if (const auto& 当前 = 特征.信息->特征.当前值; 当前) {
                值.值 = 正式内容准确值{std::get<稳定编码>(*当前)};
                值.状态 = 正式内容值状态::已知;
            }
            输出.直接内容组.push_back({范围信息.特征类型组[i], std::move(值)});
            输出.特征定位组.push_back({范围信息.特征类型组[i], 范围信息.范围.特征节点组[i]});
            // 保护材料只传给需要建立L1写入前提的调用者。
            for (auto& 项 : 特征.信息->完整保护组) {
                const auto 编码 = 项.结构.节点.编码;
                if (std::none_of(保护.begin(), 保护.end(), [编码](const auto& 已有) {
                        return 已有.结构.节点.编码 == 编码;
                    }))
                    保护.push_back(std::move(项));
            }
        }
        return {S::已读取, std::move(输出), std::move(保护)};
    } catch (const std::bad_alloc&) {
        return {S::资源失败, {}, {}};
    } catch (const std::length_error&) {
        return {S::资源失败, {}, {}};
    } catch (const std::exception& 异常) {
        分界来源工程终止(L"读取语言分界正式参数", 节点, {}, 异常.what());
    } catch (...) {
        分界来源工程终止(L"读取语言分界正式参数", 节点, {}, nullptr);
    }
}

新语言分界调用结果<新语言材料范围信息> 新_语言类::建立或取得材料范围(
    const 新语言材料范围请求& 输入, const 新_场景类& 场景) {
    using S = 新语言分界工程状态;
    using L1 = 基础节点组追加状态;
    新语言分界调用结果<新语言材料范围信息> 结果;
    try {
        if (!有效(输入.前置来源节点) || 输入.起始标量 >= 输入.结束标量
            || 输入.规范化合同节点 != 严格UTF8字节精确规范化合同节点) return 结果;
        const auto 语言 = 获取语言(输入.语言节点);
        if (语言.状态 == 新语言查询状态::资源失败) return {S::资源失败, {}, {}};
        if (语言.状态 != 新语言查询状态::已找到
            || !场景.是场景节点(输入.所属语言场景)) return 结果;
        新_特征类* 特征 = nullptr;
        新语言分界特征配置 配置;
        稳定编码 范围;
        // 同一范围的登记和唯一键读取由语言所有者在同一锁域内完成。
        for (int 尝试 = 0; 尝试 < 2; ++尝试) {
            std::lock_guard 锁(新语言互斥);
            if (!分界特征服务_) return {S::未初始化, {}, {}};
            if (输入.前置来源节点 == 语言组织根节点) return 结果;
            特征 = 分界特征服务_;
            配置 = 分界特征配置_;
            const auto 批 = 全局基础数据集.查询节点组完整结构({语言组织根节点, 输入.前置来源节点});
            if (批.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
            const auto& 根 = 取分界快照(批, 语言组织根节点).结构;
            const auto 来源 = std::find_if(批.节点组.begin(), 批.节点组.end(), [&](const auto& 项) {
                return 项.查询节点 == 输入.前置来源节点;
            });
            const auto 登记 = 读取分界登记(根);
            if (来源 == 批.节点组.end() || !来源->快照
                || !std::binary_search(登记.begin(), 登记.end(), 输入.前置来源节点))
                return {S::未找到, {}, {}};
            if (输入.结束标量 > 解析分界来源(来源->快照->结构).来源.原文终点) return 结果;
            for (const auto& 字段 : 根.字段组) {
                if (字段.字段节点 != 分界键(语言分界键::范围登记)) continue;
                const auto 已有 = 读取当前语言范围(std::get<稳定编码>(字段.内容));
                if (!已有 || 已有->定位.前置来源节点 != 输入.前置来源节点
                    || 已有->定位.起始标量 != 输入.起始标量 || 已有->定位.结束标量 != 输入.结束标量)
                    continue;
                if (已有->定位 != 输入) return 结果;
                范围 = 已有->节点;
                break;
            }
            if (有效(范围)) break;

            基础节点组追加请求 请求;
            基础组内新节点 新范围;
            新范围.字段组 = {
                {分界键(语言分界键::角色), 基础值{std::int64_t{2}}},
                {分界键(语言分界键::所属语言组织), 语言组织根节点},
                {分界键(语言分界键::范围来源), 输入.前置来源节点},
                {分界键(语言分界键::范围语言), 输入.语言节点},
                {分界键(语言分界键::范围合同), 输入.规范化合同节点},
                {分界键(语言分界键::范围场景), 输入.所属语言场景},
                {分界键(语言分界键::范围区间),
                    基础值{std::vector<std::uint64_t>{输入.起始标量, 输入.结束标量}}}};
            请求.新节点组.push_back(std::move(新范围));
            请求.追加字段组.push_back({
                语言组织根节点, 分界键(语言分界键::范围登记), 基础组内节点引用{0}});
            请求.当前追加字段键组.push_back({语言组织根节点, 分界键(语言分界键::范围登记)});
            for (const auto 节点 : {语言组织根节点, 输入.前置来源节点, 输入.语言节点,
                输入.规范化合同节点, 输入.所属语言场景})
                请求.只读预期.节点组.push_back({节点});
            for (const auto 键 : 语言分界句柄) 请求.只读预期.节点组.push_back({键});
            const auto 发布 = 全局基础数据集.原子追加节点组(请求);
            if (发布.状态 == L1::资源失败) throw std::bad_alloc{};
            if (发布.状态 == L1::预期不符 || 发布.状态 == L1::节点不存在
                || 发布.状态 == L1::引用不存在)
                continue;
            if (发布.状态 != L1::已完成 || 发布.新节点组.size() != 1)
                throw std::logic_error("language range publication failed");
            范围 = 发布.新节点组.front();
            break;
        }
        if (!有效(范围)) return {S::材料未就绪, {}, {}};

        结果.本次已发表身份 = 范围;
        for (std::size_t i = 0; i < 范围特征键组.size(); ++i) {
            const auto 当前 = 读取当前语言范围(范围);
            if (!当前) return {S::未找到, {}, {}};
            if (有效(当前->特征节点组[i])) continue;
            const 语言空特征持有 持有{范围, 分界键(范围特征键组[i])};
            const auto 建立 = 特征->建立并挂接空信息引用特征(配置.特征类型组[i], 持有);
            if (建立.状态 == 新特征写入状态::前提已变化) {
                const auto 重读 = 读取当前语言范围(范围);
                if (!重读) return {S::未找到, {}, {}};
                if (有效(重读->特征节点组[i])) continue;
                return {S::材料未就绪, {}, 范围};
            }
            if (建立.状态 == 新特征写入状态::资源失败) throw std::bad_alloc{};
            if (建立.状态 != 新特征写入状态::已完成 || !建立.特征节点)
                throw std::logic_error("language range empty feature publication failed");
        }
        auto 当前 = 读取材料范围(范围);
        if (当前.状态 != S::未找到) 当前.本次已发表身份 = 范围;
        return 当前;
    } catch (const std::bad_alloc&) {
        结果.状态 = S::资源失败;
    } catch (const std::length_error&) {
        结果.状态 = S::资源失败;
    } catch (const std::exception& 异常) {
        分界来源工程终止(L"建立或取得语言材料范围", {}, 结果.本次已发表身份, 异常.what());
    } catch (...) {
        分界来源工程终止(L"建立或取得语言材料范围", {}, 结果.本次已发表身份, nullptr);
    }
    return 结果;
}

新语言建立结果 新_语言类::建立或取得语言(
    const 新语言建立请求& 请求) noexcept {
    新语言建立结果 结果;
    try {
        std::lock_guard 锁(新语言互斥);
        if (!严格UTF8字节串有效(请求.登记键)) return 结果;
        if (!结构句柄完整()) {
            结果.状态 = 新语言建立状态::依赖不存在;
            return 结果;
        }
        if (!结构仍存在()) {
            结果.状态 = 新语言建立状态::结构不一致;
            return 结果;
        }
        if (请求.创建来源节点
            && !节点仍存在(*请求.创建来源节点)) {
            结果.状态 = 新语言建立状态::依赖不存在;
            return 结果;
        }
        const auto 已有 = 语言索引.find(请求.登记键);
        if (已有 != 语言索引.end()) {
            const auto 信息 = 读取语言信息(已有->second);
            if (!信息 || 信息->登记键 != 请求.登记键) {
                结果.状态 = 新语言建立状态::结构不一致;
                return 结果;
            }
            结果.状态 = 新语言建立状态::已复用;
            结果.语言节点 = 已有->second;
            return 结果;
        }

        const auto 节点 = 全局基础数据集.新建节点(语言组织根节点);
        if (!有效(节点)) {
            结果.状态 = 新语言建立状态::资源失败;
            return 结果;
        }
        std::vector<稳定编码> 字段组;
        字段组.push_back(全局基础数据集.添加字段节点(
            节点, 节点类型字段, 语言节点类型));
        if (有效(字段组.back())) {
            字段组.push_back(全局基础数据集.添加字段值(
                节点, 语言登记键字段, 基础值{请求.登记键}));
        }
        if (请求.创建来源节点 && 有效(字段组.back())) {
            字段组.push_back(全局基础数据集.添加字段节点(
                节点, 创建来源字段, *请求.创建来源节点));
        }
        if (std::any_of(字段组.begin(), 字段组.end(), [](稳定编码 字段) {
                return !有效(字段);
            })) {
            回滚语言节点(节点, 字段组);
            结果.状态 = 新语言建立状态::资源失败;
            return 结果;
        }
        const auto 信息 = 读取语言信息(节点);
        if (!信息 || 信息->登记键 != 请求.登记键
            || 信息->创建来源节点 != 请求.创建来源节点) {
            回滚语言节点(节点, 字段组);
            结果.状态 = 新语言建立状态::结构不一致;
            return 结果;
        }
        const auto [_, 已插入] = 语言索引.emplace(请求.登记键, 节点);
        if (!已插入) {
            回滚语言节点(节点, 字段组);
            结果.状态 = 新语言建立状态::结构不一致;
            return 结果;
        }
        结果.状态 = 新语言建立状态::已建立;
        结果.语言节点 = 节点;
        return 结果;
    } catch (...) {
        结果.状态 = 新语言建立状态::资源失败;
        return 结果;
    }
}

新语言查询结果 新_语言类::获取语言(稳定编码 语言节点) const noexcept {
    新语言查询结果 结果;
    try {
        std::lock_guard 锁(新语言互斥);
        if (!有效(语言节点)) return 结果;
        if (!结构仍存在()) {
            结果.状态 = 新语言查询状态::结构不一致;
            return 结果;
        }
        if (!节点仍存在(语言节点)) {
            结果.状态 = 新语言查询状态::未找到;
            return 结果;
        }
        if (!类型为(语言节点, 语言节点类型)) {
            结果.状态 = 新语言查询状态::输入不合法;
            return 结果;
        }
        const auto 信息 = 读取语言信息(语言节点);
        if (!信息) {
            结果.状态 = 新语言查询状态::结构不一致;
            return 结果;
        }
        结果.状态 = 新语言查询状态::已找到;
        结果.信息 = 信息;
        return 结果;
    } catch (...) {
        结果.状态 = 新语言查询状态::资源失败;
        return 结果;
    }
}

新语言查询状态 新_语言类::判断语言登记键保护(
    稳定编码 L, const std::string& 键, bool& 匹配,
    std::vector<基础联合节点快照>& 输出) const noexcept {
    using S = 新语言查询状态;
    using B = 基础结构操作状态;
    try {
        匹配 = false;
        if (!有效(L) || !严格UTF8字节串有效(键)) return S::输入不合法;
        std::lock_guard 锁(新语言互斥);
        if (!结构仍存在()) return S::结构不一致;
        if (!节点仍存在(L)) return S::未找到;
        if (!类型为(L,语言节点类型)) return S::输入不合法;
        const auto 实际 = 读取语言信息(L);
        if (!实际) return S::结构不一致;
        const auto 正式 = 语言索引.find(实际->登记键);
        if (正式 == 语言索引.end() || 正式->second != L) return S::结构不一致;
        std::set<稳定编码> ids{语言组织根节点,L};
        if (实际->创建来源节点) ids.insert(*实际->创建来源节点);
        const auto 查询 = 语言索引.find(键);
        if (查询 != 语言索引.end()) {
            const auto 指定 = 读取语言信息(查询->second);
            if (!指定 || 指定->登记键 != 键) return S::结构不一致;
            ids.insert(指定->节点);
            if (指定->创建来源节点) ids.insert(*指定->创建来源节点);
        }
        auto 批 = 全局基础数据集.查询节点组完整结构({ids.begin(),ids.end()});
        if (批.状态 == B::资源失败) return S::资源失败;
        if (批.状态 != B::已完成 || 批.节点组.size() != ids.size()) return S::结构不一致;
        std::vector<基础联合节点快照> P;
        for (auto& 项 : 批.节点组) {
            if (!项.快照 || !ids.contains(项.查询节点)) return S::结构不一致;
            P.push_back(std::move(*项.快照));
        }
        if (读取语言信息(L) != 实际) return S::结构不一致;
        匹配 = 查询 != 语言索引.end() && 查询->second == L;
        输出 = std::move(P);
        return S::已找到;
    } catch (const std::bad_alloc&) { return S::资源失败; }
    catch (const std::length_error&) { return S::资源失败; }
    catch (...) { return S::结构不一致; }
}

新语言查询结果 新_语言类::按登记键查询(
    const std::string& 登记键) const noexcept {
    新语言查询结果 结果;
    try {
        std::lock_guard 锁(新语言互斥);
        if (!严格UTF8字节串有效(登记键)) return 结果;
        if (!结构仍存在()) {
            结果.状态 = 新语言查询状态::结构不一致;
            return 结果;
        }
        const auto 位置 = 语言索引.find(登记键);
        if (位置 == 语言索引.end()) {
            结果.状态 = 新语言查询状态::未找到;
            return 结果;
        }
        const auto 信息 = 读取语言信息(位置->second);
        if (!信息 || 信息->登记键 != 登记键) {
            结果.状态 = 新语言查询状态::结构不一致;
            return 结果;
        }
        结果.状态 = 新语言查询状态::已找到;
        结果.信息 = 信息;
        return 结果;
    } catch (...) {
        结果.状态 = 新语言查询状态::资源失败;
        return 结果;
    }
}

bool 新_语言类::是语言节点(稳定编码 节点) const noexcept {
    const auto 结果 = 获取语言(节点);
    return 结果.状态 == 新语言查询状态::已找到;
}

namespace {
新语言查询状态 读取本次词面匹配树(稳定编码 语言节点, const 新_词类& 词服务,
    std::vector<本次词面匹配节点>& 匹配树) {
    using S = 新语言查询状态;
    using W = 新词条查询状态;
    for (int 尝试 = 0; 尝试 < 2; ++尝试) {
        const auto 词组 = 词服务.查询语言词条(语言节点);
        switch (词组.状态) {
        case W::已找到:
            if (词组.词条节点组.empty()) return S::结构不一致;
            break;
        case W::未找到:
            if (!词组.词条节点组.empty()) return S::结构不一致;
            break;
        case W::输入不合法: return S::输入不合法;
        case W::资源失败: return S::资源失败;
        default: return S::结构不一致;
        }

        std::vector<本次词面匹配节点> 当前树(1);
        std::set<稳定编码> 已读词条;
        bool 需重读词表 = false;
        for (const auto W编号 : 词组.词条节点组) {
            if (!有效(W编号) || !已读词条.insert(W编号).second) return S::结构不一致;
            const auto 词 = 词服务.获取词条(W编号);
            if (词.状态 == W::未找到) {
                if (尝试 != 0) continue;
                需重读词表 = true;
                break;
            }
            if (词.状态 == W::资源失败) return S::资源失败;
            if (词.状态 != W::已找到 || !词.信息 || 词.信息->语言节点 != 语言节点)
                return S::结构不一致;

            std::size_t 树位置 = 0;
            std::size_t 字节位置 = 0;
            while (字节位置 < 词.信息->规范化词面.size()) {
                const auto 码点 = 读取已校验码点(词.信息->规范化词面, 字节位置);
                const auto 已有 = 当前树[树位置].后继.find(码点);
                if (已有 != 当前树[树位置].后继.end()) {
                    树位置 = 已有->second;
                } else {
                    const auto 新位置 = 当前树.size();
                    当前树[树位置].后继.emplace(码点, 新位置);
                    当前树.emplace_back();
                    树位置 = 新位置;
                }
            }
            if (当前树[树位置].词条节点) return S::结构不一致;
            当前树[树位置].词条节点 = W编号;
        }
        if (需重读词表) continue;
        匹配树 = std::move(当前树);
        return S::已找到;
    }
    return S::未找到;
}
} // namespace

新语言词条匹配结果 新_语言类::按已登记词条最长匹配(
    稳定编码 语言节点, const std::string& 文本,
    const 新_词类& 词服务) const noexcept {
    try {
        if (!有效(语言节点) || (!文本.empty() && !严格UTF8字节串有效(文本))) {
            return {};
        }
        // 各领域读取各自持锁并返回副本；此处不能持新语言互斥再调词服务。
        const auto 语言 = 获取语言(语言节点);
        if (语言.状态 != 新语言查询状态::已找到) return {语言.状态, {}};
        if (!语言.信息) {
            return {新语言查询状态::结构不一致, {}};
        }
        if (文本.empty()) return {新语言查询状态::已找到, {}};

        std::vector<本次词面匹配节点> 匹配树;
        const auto 词面状态 = 读取本次词面匹配树(语言节点, 词服务, 匹配树);
        if (词面状态 != 新语言查询状态::已找到) return {词面状态, {}};

        std::vector<std::uint32_t> 码点组;
        std::vector<std::size_t> 字节边界{0};
        std::size_t 字节位置 = 0;
        while (字节位置 < 文本.size()) {
            码点组.push_back(读取已校验码点(文本, 字节位置));
            字节边界.push_back(字节位置);
        }
        新语言词条匹配结果 结果{新语言查询状态::已找到, {}};
        std::size_t 起点 = 0;
        while (起点 < 码点组.size()) {
            std::size_t 树位置 = 0;
            std::size_t 终点 = 起点 + 1;
            std::optional<稳定编码> 命中;
            for (auto i = 起点; i < 码点组.size(); ++i) {
                const auto 后继 = 匹配树[树位置].后继.find(码点组[i]);
                if (后继 == 匹配树[树位置].后继.end()) break;
                树位置 = 后继->second;
                if (匹配树[树位置].词条节点) {
                    命中 = 匹配树[树位置].词条节点;
                    终点 = i + 1;
                }
            }
            if (!命中 && !结果.片段组.empty() && !结果.片段组.back().词条节点) {
                auto& 末段 = 结果.片段组.back();
                末段.原文.append(文本, 字节边界[起点], 字节边界[终点] - 字节边界[起点]);
                末段.原文字节长度 += 字节边界[终点] - 字节边界[起点];
                ++末段.原文码点数量;
            } else {
                const auto 字节长度 = 字节边界[终点] - 字节边界[起点];
                结果.片段组.push_back({命中, 字节边界[起点], 字节长度,
                    起点, 终点 - 起点, 文本.substr(字节边界[起点], 字节长度)});
            }
            起点 = 终点;
        }
        return 结果;
    } catch (...) {
        return {新语言查询状态::资源失败, {}};
    }
}

namespace {

using 知识状态 = 新语言知识状态;
enum class 知识标识 : std::size_t {
    知识类型, 来源类型, 目标类型, 角色类型, 约束类型, 含义类型, 参数类型, 结构类型, 项类型, 关联类型,
    核心目标, 核心结构, 来源种类, 来源语言, 来源原文,
    目标目的, 目标角色, 目标含义, 目标条件,
    角色编号, 角色种类, 角色数量, 角色约束, 约束角色, 约束类别,
    含义编号, 含义操作, 含义作用域, 含义参数, 含义分支, 参数名, 参数角色,
    结构类别, 结构语言, 结构项, 项编号, 项词, 项角色, 项方式,
    关联知识, 关联来源, 关联起始, 关联结束,
    含义子项, 含义确认范围, 项子知识, 项子映射, 项指代定义,
    缺口类型, 缺口语言, 缺口编号, 缺口标签, 缺口词面, 缺口版本,
    // 结构概念 / 表达模式 / 语法 / 对应表 / 量词（LANGUAGE-STRUCTURE-CONCEPT）
    结构概念类型, 结构概念宿主, 结构概念标识, 结构概念种类, 结构概念细目, 结构概念操作,
    结构概念来源, 结构概念版本, 结构概念角色编号, 结构概念角色种类,
    结构概念角色参数, 结构概念角色类别, 结构概念角色可选,
    表达模式类型, 表达模式语言, 表达模式结构概念, 表达模式标识, 表达模式版本,
    表达模式槽字母, 表达模式槽可选, 表达模式组成种类, 表达模式组成词面,
    表达模式组成槽, 表达模式映射槽, 表达模式映射角色, 表达模式语法编号,
    表达模式修饰槽,
    语法规则类型, 语法规则语言, 语法规则编号, 语法规则种类, 语法规则条件,
    语法规则结果, 语法规则版本, 语法规则来源,
    量词搭配类型, 量词搭配语言, 量词搭配词面, 量词搭配回退, 量词搭配版本,
    量词缺口类型, 量词缺口语言, 量词缺口词面, 量词缺口样例, 量词缺口版本,
    对应表类型, 对应表语言, 对应表结构概念, 对应表模式, 对应表种类,
    对应表细目, 对应表状态, 对应表来源, 对应表版本, 对应表语法,
    对应表概念标识, 对应表模式标识,
    结构概念布局格式, 结构概念角色节点, 结构含义角色类型,
    结构含义角色宿主, 结构含义角色编号, 结构含义角色种类,
    结构含义角色参数, 结构含义角色可选, 结构含义角色类别组,
    表达模式固定词条,
    结构定义集类型, 结构定义集语言, 结构定义集版本, 结构定义集来源,
    结构定义集概念, 结构定义集模式, 结构定义集语法, 结构定义集量词, 结构定义集缺口,
    结构缺口声明类型, 结构缺口声明语言, 结构缺口声明种类, 结构缺口声明细目, 结构缺口声明版本,
    结构对应视图类型, 结构对应视图语言, 结构对应视图来源集, 结构对应视图行,
    当前结构定义集, 当前结构对应视图,
    目标图格式,目标图根编号,目标图成员,图含义类型,图含义宿主,图含义编号,图含义操作,图含义作用域,
    图含义角色,图含义参数,图含义分支,图含义确认,图含义方向,图子边类型,图子边宿主,图子边角色,
    图子边用途,图子边目标编号,图子边映射,图映射类型,图映射宿主,图映射源含义,图映射源角色,
    图映射目标含义,图映射目标角色,图角色宿主,图参数宿主,图项源含义,图项角色,图项子知识,
    图项映射,模式实现知识,模式知识角色映射,模式知识映射类型,模式知识映射宿主,模式知识映射含义角色,
    模式知识映射图角色,对应表实现知识,
    图项指代概念,图项指代名称,图项概念前词,图项概念后词,图项查询词,
    模式知识映射含义编号, 已退役结构整网位, 表达模式槽配对边界,
    语法角色出现约束角色, 语法角色出现约束范围,
    语法子项根约束角色, 语法子项根约束算子,
    语法子项引用相同左角色, 语法子项引用相同右角色, 语法子项引用相同端点,
    语法依据规则,
    语法子项模式约束角色, 语法子项模式约束模式,
    模式短语约束, 模式短语约束类型, 模式短语约束宿主, 模式短语约束角色, 模式短语约束描述,
    特征短语词义类型, 特征短语词义词条, 特征短语词义来源, 特征短语词义模式,
    特征短语词义被释词范围, 特征短语词义定义范围,
    结构含义角色说明关系, 结构含义角色说明位置,
    结构基础关系, 结构角色外参位置组,
    结构作用域种类组, 结构作用域态度组, 结构作用域确认组, 结构明确未知位,
    结构持有层, 结构询问层, 结构受询层,
    组合算子,组合量化方式,组合篇章种类,组合根角色位,组合角色序,
    前项基元,前项关系,前项作用域,前项方向,前项角色位,
    后项基元,后项关系,后项作用域,后项方向,后项角色位,
    组合固定类型,组合常量类型,组合常量组,组合常量角色,组合角色映射名,
    语法前角色,语法后角色,
    局部投影, 局部限定,
    总数
};
constexpr auto 知识句柄数 = static_cast<std::size_t>(知识标识::总数);
std::array<稳定编码, 知识句柄数> 知识句柄{};
constexpr std::array<结构键内部::键定义, static_cast<std::size_t>(知识标识::总数)> 语言知识结构键{{
    {"HY-Ego/7232/语言知识/知识类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::知识类型)]},
    {"HY-Ego/7232/语言知识/来源类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::来源类型)]},
    {"HY-Ego/7232/语言知识/目标类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::目标类型)]},
    {"HY-Ego/7232/语言知识/角色类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::角色类型)]},
    {"HY-Ego/7232/语言知识/约束类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::约束类型)]},
    {"HY-Ego/7232/语言知识/含义类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::含义类型)]},
    {"HY-Ego/7232/语言知识/参数类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::参数类型)]},
    {"HY-Ego/7232/语言知识/结构类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构类型)]},
    {"HY-Ego/7232/语言知识/项类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::项类型)]},
    {"HY-Ego/7232/语言知识/关联类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::关联类型)]},
    {"HY-Ego/7232/语言知识/核心目标/v1", &知识句柄[static_cast<std::size_t>(知识标识::核心目标)]},
    {"HY-Ego/7232/语言知识/核心结构/v1", &知识句柄[static_cast<std::size_t>(知识标识::核心结构)]},
    {"HY-Ego/7232/语言知识/来源种类/v1", &知识句柄[static_cast<std::size_t>(知识标识::来源种类)]},
    {"HY-Ego/7232/语言知识/来源语言/v1", &知识句柄[static_cast<std::size_t>(知识标识::来源语言)]},
    {"HY-Ego/7232/语言知识/来源原文/v1", &知识句柄[static_cast<std::size_t>(知识标识::来源原文)]},
    {"HY-Ego/7232/语言知识/目标目的/v1", &知识句柄[static_cast<std::size_t>(知识标识::目标目的)]},
    {"HY-Ego/7232/语言知识/目标角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::目标角色)]},
    {"HY-Ego/7232/语言知识/目标含义/v1", &知识句柄[static_cast<std::size_t>(知识标识::目标含义)]},
    {"HY-Ego/7232/语言知识/目标条件/v1", &知识句柄[static_cast<std::size_t>(知识标识::目标条件)]},
    {"HY-Ego/7232/语言知识/角色编号/v1", &知识句柄[static_cast<std::size_t>(知识标识::角色编号)]},
    {"HY-Ego/7232/语言知识/角色种类/v1", &知识句柄[static_cast<std::size_t>(知识标识::角色种类)]},
    {"HY-Ego/7232/语言知识/角色数量/v1", &知识句柄[static_cast<std::size_t>(知识标识::角色数量)]},
    {"HY-Ego/7232/语言知识/角色约束/v1", &知识句柄[static_cast<std::size_t>(知识标识::角色约束)]},
    {"HY-Ego/7232/语言知识/约束角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::约束角色)]},
    {"HY-Ego/7232/语言知识/约束类别/v1", &知识句柄[static_cast<std::size_t>(知识标识::约束类别)]},
    {"HY-Ego/7232/语言知识/含义编号/v1", &知识句柄[static_cast<std::size_t>(知识标识::含义编号)]},
    {"HY-Ego/7232/语言知识/含义操作/v1", &知识句柄[static_cast<std::size_t>(知识标识::含义操作)]},
    {"HY-Ego/7232/语言知识/含义作用域/v1", &知识句柄[static_cast<std::size_t>(知识标识::含义作用域)]},
    {"HY-Ego/7232/语言知识/含义参数/v1", &知识句柄[static_cast<std::size_t>(知识标识::含义参数)]},
    {"HY-Ego/7232/语言知识/含义分支/v1", &知识句柄[static_cast<std::size_t>(知识标识::含义分支)]},
    {"HY-Ego/7232/语言知识/参数名/v1", &知识句柄[static_cast<std::size_t>(知识标识::参数名)]},
    {"HY-Ego/7232/语言知识/参数角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::参数角色)]},
    {"HY-Ego/7232/语言知识/结构类别/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构类别)]},
    {"HY-Ego/7232/语言知识/结构语言/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构语言)]},
    {"HY-Ego/7232/语言知识/结构项/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构项)]},
    {"HY-Ego/7232/语言知识/项编号/v1", &知识句柄[static_cast<std::size_t>(知识标识::项编号)]},
    {"HY-Ego/7232/语言知识/项词/v1", &知识句柄[static_cast<std::size_t>(知识标识::项词)]},
    {"HY-Ego/7232/语言知识/项角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::项角色)]},
    {"HY-Ego/7232/语言知识/项方式/v1", &知识句柄[static_cast<std::size_t>(知识标识::项方式)]},
    {"HY-Ego/7232/语言知识/关联知识/v1", &知识句柄[static_cast<std::size_t>(知识标识::关联知识)]},
    {"HY-Ego/7232/语言知识/关联来源/v1", &知识句柄[static_cast<std::size_t>(知识标识::关联来源)]},
    {"HY-Ego/7232/语言知识/关联起始/v1", &知识句柄[static_cast<std::size_t>(知识标识::关联起始)]},
    {"HY-Ego/7232/语言知识/关联结束/v1", &知识句柄[static_cast<std::size_t>(知识标识::关联结束)]},
    {"HY-Ego/7232/语言知识/含义子项/v1", &知识句柄[static_cast<std::size_t>(知识标识::含义子项)]},
    {"HY-Ego/7232/语言知识/含义确认范围/v1", &知识句柄[static_cast<std::size_t>(知识标识::含义确认范围)]},
    {"HY-Ego/7232/语言知识/项子知识/v1", &知识句柄[static_cast<std::size_t>(知识标识::项子知识)]},
    {"HY-Ego/7232/语言知识/项子映射/v1", &知识句柄[static_cast<std::size_t>(知识标识::项子映射)]},
    {"HY-Ego/7232/语言知识/项指代定义/v1", &知识句柄[static_cast<std::size_t>(知识标识::项指代定义)]},
    {"HY-Ego/7232/语言知识/缺口类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::缺口类型)]},
    {"HY-Ego/7232/语言知识/缺口语言/v1", &知识句柄[static_cast<std::size_t>(知识标识::缺口语言)]},
    {"HY-Ego/7232/语言知识/缺口编号/v1", &知识句柄[static_cast<std::size_t>(知识标识::缺口编号)]},
    {"HY-Ego/7232/语言知识/缺口标签/v1", &知识句柄[static_cast<std::size_t>(知识标识::缺口标签)]},
    {"HY-Ego/7232/语言知识/缺口词面/v1", &知识句柄[static_cast<std::size_t>(知识标识::缺口词面)]},
    {"HY-Ego/7232/语言知识/缺口版本/v1", &知识句柄[static_cast<std::size_t>(知识标识::缺口版本)]},
    {"HY-Ego/7232/语言知识/结构概念类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念类型)]},
    {"HY-Ego/7232/语言知识/结构概念宿主/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念宿主)]},
    {"HY-Ego/7232/语言知识/结构概念标识/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念标识)]},
    {"HY-Ego/7232/语言知识/结构概念种类/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念种类)]},
    {"HY-Ego/7232/语言知识/结构概念细目/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念细目)]},
    {"HY-Ego/7232/语言知识/结构概念操作/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念操作)]},
    {"HY-Ego/7232/语言知识/结构概念来源/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念来源)]},
    {"HY-Ego/7232/语言知识/结构概念版本/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念版本)]},
    {"HY-Ego/7232/语言知识/结构概念角色编号/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念角色编号)]},
    {"HY-Ego/7232/语言知识/结构概念角色种类/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念角色种类)]},
    {"HY-Ego/7232/语言知识/结构概念角色参数/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念角色参数)]},
    {"HY-Ego/7232/语言知识/结构概念角色类别/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念角色类别)]},
    {"HY-Ego/7232/语言知识/结构概念角色可选/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念角色可选)]},
    {"HY-Ego/7232/语言知识/表达模式类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式类型)]},
    {"HY-Ego/7232/语言知识/表达模式语言/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式语言)]},
    {"HY-Ego/7232/语言知识/表达模式结构概念/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式结构概念)]},
    {"HY-Ego/7232/语言知识/表达模式标识/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式标识)]},
    {"HY-Ego/7232/语言知识/表达模式版本/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式版本)]},
    {"HY-Ego/7232/语言知识/表达模式槽字母/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式槽字母)]},
    {"HY-Ego/7232/语言知识/表达模式槽可选/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式槽可选)]},
    {"HY-Ego/7232/语言知识/表达模式组成种类/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式组成种类)]},
    {"HY-Ego/7232/语言知识/表达模式组成词面/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式组成词面)]},
    {"HY-Ego/7232/语言知识/表达模式组成槽/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式组成槽)]},
    {"HY-Ego/7232/语言知识/表达模式映射槽/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式映射槽)]},
    {"HY-Ego/7232/语言知识/表达模式映射角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式映射角色)]},
    {"HY-Ego/7232/语言知识/表达模式语法编号/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式语法编号)]},
    {"HY-Ego/7232/语言知识/表达模式修饰槽/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式修饰槽)]},
    {"HY-Ego/7232/语言知识/语法规则类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法规则类型)]},
    {"HY-Ego/7232/语言知识/语法规则语言/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法规则语言)]},
    {"HY-Ego/7232/语言知识/语法规则编号/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法规则编号)]},
    {"HY-Ego/7232/语言知识/语法规则种类/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法规则种类)]},
    {"HY-Ego/7232/语言知识/语法规则条件/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法规则条件)]},
    {"HY-Ego/7232/语言知识/语法规则结果/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法规则结果)]},
    {"HY-Ego/7232/语言知识/语法规则版本/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法规则版本)]},
    {"HY-Ego/7232/语言知识/语法规则来源/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法规则来源)]},
    {"HY-Ego/7232/语言知识/量词搭配类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::量词搭配类型)]},
    {"HY-Ego/7232/语言知识/量词搭配语言/v1", &知识句柄[static_cast<std::size_t>(知识标识::量词搭配语言)]},
    {"HY-Ego/7232/语言知识/量词搭配词面/v1", &知识句柄[static_cast<std::size_t>(知识标识::量词搭配词面)]},
    {"HY-Ego/7232/语言知识/量词搭配回退/v1", &知识句柄[static_cast<std::size_t>(知识标识::量词搭配回退)]},
    {"HY-Ego/7232/语言知识/量词搭配版本/v1", &知识句柄[static_cast<std::size_t>(知识标识::量词搭配版本)]},
    {"HY-Ego/7232/语言知识/量词缺口类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::量词缺口类型)]},
    {"HY-Ego/7232/语言知识/量词缺口语言/v1", &知识句柄[static_cast<std::size_t>(知识标识::量词缺口语言)]},
    {"HY-Ego/7232/语言知识/量词缺口词面/v1", &知识句柄[static_cast<std::size_t>(知识标识::量词缺口词面)]},
    {"HY-Ego/7232/语言知识/量词缺口样例/v1", &知识句柄[static_cast<std::size_t>(知识标识::量词缺口样例)]},
    {"HY-Ego/7232/语言知识/量词缺口版本/v1", &知识句柄[static_cast<std::size_t>(知识标识::量词缺口版本)]},
    {"HY-Ego/7232/语言知识/对应表类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::对应表类型)]},
    {"HY-Ego/7232/语言知识/对应表语言/v1", &知识句柄[static_cast<std::size_t>(知识标识::对应表语言)]},
    {"HY-Ego/7232/语言知识/对应表结构概念/v1", &知识句柄[static_cast<std::size_t>(知识标识::对应表结构概念)]},
    {"HY-Ego/7232/语言知识/对应表模式/v1", &知识句柄[static_cast<std::size_t>(知识标识::对应表模式)]},
    {"HY-Ego/7232/语言知识/对应表种类/v1", &知识句柄[static_cast<std::size_t>(知识标识::对应表种类)]},
    {"HY-Ego/7232/语言知识/对应表细目/v1", &知识句柄[static_cast<std::size_t>(知识标识::对应表细目)]},
    {"HY-Ego/7232/语言知识/对应表状态/v1", &知识句柄[static_cast<std::size_t>(知识标识::对应表状态)]},
    {"HY-Ego/7232/语言知识/对应表来源/v1", &知识句柄[static_cast<std::size_t>(知识标识::对应表来源)]},
    {"HY-Ego/7232/语言知识/对应表版本/v1", &知识句柄[static_cast<std::size_t>(知识标识::对应表版本)]},
    {"HY-Ego/7232/语言知识/对应表语法/v1", &知识句柄[static_cast<std::size_t>(知识标识::对应表语法)]},
    {"HY-Ego/7232/语言知识/对应表概念标识/v1", &知识句柄[static_cast<std::size_t>(知识标识::对应表概念标识)]},
    {"HY-Ego/7232/语言知识/对应表模式标识/v1", &知识句柄[static_cast<std::size_t>(知识标识::对应表模式标识)]},
    {"HY-Ego/7232/语言知识/结构概念布局格式/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念布局格式)]},
    {"HY-Ego/7232/语言知识/结构概念角色节点/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构概念角色节点)]},
    {"HY-Ego/7232/语言知识/结构含义角色类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构含义角色类型)]},
    {"HY-Ego/7232/语言知识/结构含义角色宿主/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构含义角色宿主)]},
    {"HY-Ego/7232/语言知识/结构含义角色编号/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构含义角色编号)]},
    {"HY-Ego/7232/语言知识/结构含义角色种类/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构含义角色种类)]},
    {"HY-Ego/7232/语言知识/结构含义角色参数/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构含义角色参数)]},
    {"HY-Ego/7232/语言知识/结构含义角色可选/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构含义角色可选)]},
    {"HY-Ego/7232/语言知识/结构含义角色类别组/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构含义角色类别组)]},
    {"HY-Ego/7232/语言知识/表达模式固定词条/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式固定词条)]},
    {"HY-Ego/7232/语言知识/结构定义集类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构定义集类型)]},
    {"HY-Ego/7232/语言知识/结构定义集语言/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构定义集语言)]},
    {"HY-Ego/7232/语言知识/结构定义集版本/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构定义集版本)]},
    {"HY-Ego/7232/语言知识/结构定义集来源/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构定义集来源)]},
    {"HY-Ego/7232/语言知识/结构定义集概念/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构定义集概念)]},
    {"HY-Ego/7232/语言知识/结构定义集模式/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构定义集模式)]},
    {"HY-Ego/7232/语言知识/结构定义集语法/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构定义集语法)]},
    {"HY-Ego/7232/语言知识/结构定义集量词/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构定义集量词)]},
    {"HY-Ego/7232/语言知识/结构定义集缺口/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构定义集缺口)]},
    {"HY-Ego/7232/语言知识/结构缺口声明类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构缺口声明类型)]},
    {"HY-Ego/7232/语言知识/结构缺口声明语言/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构缺口声明语言)]},
    {"HY-Ego/7232/语言知识/结构缺口声明种类/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构缺口声明种类)]},
    {"HY-Ego/7232/语言知识/结构缺口声明细目/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构缺口声明细目)]},
    {"HY-Ego/7232/语言知识/结构缺口声明版本/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构缺口声明版本)]},
    {"HY-Ego/7232/语言知识/结构对应视图类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构对应视图类型)]},
    {"HY-Ego/7232/语言知识/结构对应视图语言/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构对应视图语言)]},
    {"HY-Ego/7232/语言知识/结构对应视图来源集/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构对应视图来源集)]},
    {"HY-Ego/7232/语言知识/结构对应视图行/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构对应视图行)]},
    {"HY-Ego/7232/语言知识/当前结构定义集/v1", &知识句柄[static_cast<std::size_t>(知识标识::当前结构定义集)]},
    {"HY-Ego/7232/语言知识/当前结构对应视图/v1", &知识句柄[static_cast<std::size_t>(知识标识::当前结构对应视图)]},
    {"HY-Ego/7232/语言知识/目标图格式/v1", &知识句柄[static_cast<std::size_t>(知识标识::目标图格式)]},
    {"HY-Ego/7232/语言知识/目标图根编号/v1", &知识句柄[static_cast<std::size_t>(知识标识::目标图根编号)]},
    {"HY-Ego/7232/语言知识/目标图成员/v1", &知识句柄[static_cast<std::size_t>(知识标识::目标图成员)]},
    {"HY-Ego/7232/语言知识/图含义类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::图含义类型)]},
    {"HY-Ego/7232/语言知识/图含义宿主/v1", &知识句柄[static_cast<std::size_t>(知识标识::图含义宿主)]},
    {"HY-Ego/7232/语言知识/图含义编号/v1", &知识句柄[static_cast<std::size_t>(知识标识::图含义编号)]},
    {"HY-Ego/7232/语言知识/图含义操作/v1", &知识句柄[static_cast<std::size_t>(知识标识::图含义操作)]},
    {"HY-Ego/7232/语言知识/图含义作用域/v1", &知识句柄[static_cast<std::size_t>(知识标识::图含义作用域)]},
    {"HY-Ego/7232/语言知识/图含义角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::图含义角色)]},
    {"HY-Ego/7232/语言知识/图含义参数/v1", &知识句柄[static_cast<std::size_t>(知识标识::图含义参数)]},
    {"HY-Ego/7232/语言知识/图含义分支/v1", &知识句柄[static_cast<std::size_t>(知识标识::图含义分支)]},
    {"HY-Ego/7232/语言知识/图含义确认/v1", &知识句柄[static_cast<std::size_t>(知识标识::图含义确认)]},
    {"HY-Ego/7232/语言知识/图含义方向/v1", &知识句柄[static_cast<std::size_t>(知识标识::图含义方向)]},
    {"HY-Ego/7232/语言知识/图子边类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::图子边类型)]},
    {"HY-Ego/7232/语言知识/图子边宿主/v1", &知识句柄[static_cast<std::size_t>(知识标识::图子边宿主)]},
    {"HY-Ego/7232/语言知识/图子边角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::图子边角色)]},
    {"HY-Ego/7232/语言知识/图子边用途/v1", &知识句柄[static_cast<std::size_t>(知识标识::图子边用途)]},
    {"HY-Ego/7232/语言知识/图子边目标编号/v1", &知识句柄[static_cast<std::size_t>(知识标识::图子边目标编号)]},
    {"HY-Ego/7232/语言知识/图子边映射/v1", &知识句柄[static_cast<std::size_t>(知识标识::图子边映射)]},
    {"HY-Ego/7232/语言知识/图映射类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::图映射类型)]},
    {"HY-Ego/7232/语言知识/图映射宿主/v1", &知识句柄[static_cast<std::size_t>(知识标识::图映射宿主)]},
    {"HY-Ego/7232/语言知识/图映射源含义/v1", &知识句柄[static_cast<std::size_t>(知识标识::图映射源含义)]},
    {"HY-Ego/7232/语言知识/图映射源角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::图映射源角色)]},
    {"HY-Ego/7232/语言知识/图映射目标含义/v1", &知识句柄[static_cast<std::size_t>(知识标识::图映射目标含义)]},
    {"HY-Ego/7232/语言知识/图映射目标角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::图映射目标角色)]},
    {"HY-Ego/7232/语言知识/图角色宿主/v1", &知识句柄[static_cast<std::size_t>(知识标识::图角色宿主)]},
    {"HY-Ego/7232/语言知识/图参数宿主/v1", &知识句柄[static_cast<std::size_t>(知识标识::图参数宿主)]},
    {"HY-Ego/7232/语言知识/图项源含义/v1", &知识句柄[static_cast<std::size_t>(知识标识::图项源含义)]},
    {"HY-Ego/7232/语言知识/图项角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::图项角色)]},
    {"HY-Ego/7232/语言知识/图项子知识/v1", &知识句柄[static_cast<std::size_t>(知识标识::图项子知识)]},
    {"HY-Ego/7232/语言知识/图项映射/v1", &知识句柄[static_cast<std::size_t>(知识标识::图项映射)]},
    {"HY-Ego/7232/语言知识/模式实现知识/v1", &知识句柄[static_cast<std::size_t>(知识标识::模式实现知识)]},
    {"HY-Ego/7232/语言知识/模式知识角色映射/v1", &知识句柄[static_cast<std::size_t>(知识标识::模式知识角色映射)]},
    {"HY-Ego/7232/语言知识/模式知识映射类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::模式知识映射类型)]},
    {"HY-Ego/7232/语言知识/模式知识映射宿主/v1", &知识句柄[static_cast<std::size_t>(知识标识::模式知识映射宿主)]},
    {"HY-Ego/7232/语言知识/模式知识映射含义角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::模式知识映射含义角色)]},
    {"HY-Ego/7232/语言知识/模式知识映射图角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::模式知识映射图角色)]},
    {"HY-Ego/7232/语言知识/对应表实现知识/v1", &知识句柄[static_cast<std::size_t>(知识标识::对应表实现知识)]},
    {"HY-Ego/7232/语言知识/图项指代概念/v1", &知识句柄[static_cast<std::size_t>(知识标识::图项指代概念)]},
    {"HY-Ego/7232/语言知识/图项指代名称/v1", &知识句柄[static_cast<std::size_t>(知识标识::图项指代名称)]},
    {"HY-Ego/7232/语言知识/图项概念前词/v1", &知识句柄[static_cast<std::size_t>(知识标识::图项概念前词)]},
    {"HY-Ego/7232/语言知识/图项概念后词/v1", &知识句柄[static_cast<std::size_t>(知识标识::图项概念后词)]},
    {"HY-Ego/7232/语言知识/图项查询词/v1", &知识句柄[static_cast<std::size_t>(知识标识::图项查询词)]},
    {"HY-Ego/7232/语言知识/模式知识映射含义编号/v1", &知识句柄[static_cast<std::size_t>(知识标识::模式知识映射含义编号)]},
    {"HY-Ego/7232/语言知识/已退役结构整网位/v1", &知识句柄[static_cast<std::size_t>(知识标识::已退役结构整网位)]},
    {"HY-Ego/7232/语言知识/表达模式槽配对边界/v1", &知识句柄[static_cast<std::size_t>(知识标识::表达模式槽配对边界)]},
    {"HY-Ego/7232/语言知识/语法角色出现约束角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法角色出现约束角色)]},
    {"HY-Ego/7232/语言知识/语法角色出现约束范围/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法角色出现约束范围)]},
    {"HY-Ego/7232/语言知识/语法子项根约束角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法子项根约束角色)]},
    {"HY-Ego/7232/语言知识/语法子项根约束算子/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法子项根约束算子)]},
    {"HY-Ego/7232/语言知识/语法子项引用相同左角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法子项引用相同左角色)]},
    {"HY-Ego/7232/语言知识/语法子项引用相同右角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法子项引用相同右角色)]},
    {"HY-Ego/7232/语言知识/语法子项引用相同端点/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法子项引用相同端点)]},
    {"HY-Ego/7232/语言知识/语法依据规则/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法依据规则)]},
    {"HY-Ego/7232/语言知识/语法子项模式约束角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法子项模式约束角色)]},
    {"HY-Ego/7232/语言知识/语法子项模式约束模式/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法子项模式约束模式)]},
    {"HY-Ego/7232/语言知识/模式短语约束/v1", &知识句柄[static_cast<std::size_t>(知识标识::模式短语约束)]},
    {"HY-Ego/7232/语言知识/模式短语约束类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::模式短语约束类型)]},
    {"HY-Ego/7232/语言知识/模式短语约束宿主/v1", &知识句柄[static_cast<std::size_t>(知识标识::模式短语约束宿主)]},
    {"HY-Ego/7232/语言知识/模式短语约束角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::模式短语约束角色)]},
    {"HY-Ego/7232/语言知识/模式短语约束描述/v1", &知识句柄[static_cast<std::size_t>(知识标识::模式短语约束描述)]},
    {"HY-Ego/7232/语言知识/特征短语词义类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::特征短语词义类型)]},
    {"HY-Ego/7232/语言知识/特征短语词义词条/v1", &知识句柄[static_cast<std::size_t>(知识标识::特征短语词义词条)]},
    {"HY-Ego/7232/语言知识/特征短语词义来源/v1", &知识句柄[static_cast<std::size_t>(知识标识::特征短语词义来源)]},
    {"HY-Ego/7232/语言知识/特征短语词义模式/v1", &知识句柄[static_cast<std::size_t>(知识标识::特征短语词义模式)]},
    {"HY-Ego/7232/语言知识/特征短语词义被释词范围/v1", &知识句柄[static_cast<std::size_t>(知识标识::特征短语词义被释词范围)]},
    {"HY-Ego/7232/语言知识/特征短语词义定义范围/v1", &知识句柄[static_cast<std::size_t>(知识标识::特征短语词义定义范围)]},
    {"HY-Ego/7232/语言知识/结构含义角色说明关系/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构含义角色说明关系)]},
    {"HY-Ego/7232/语言知识/结构含义角色说明位置/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构含义角色说明位置)]},
    {"HY-Ego/7232/语言知识/结构基础关系/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构基础关系)]},
    {"HY-Ego/7232/语言知识/结构角色外参位置组/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构角色外参位置组)]},
    {"HY-Ego/7232/语言知识/结构作用域种类组/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构作用域种类组)]},
    {"HY-Ego/7232/语言知识/结构作用域态度组/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构作用域态度组)]},
    {"HY-Ego/7232/语言知识/结构作用域确认组/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构作用域确认组)]},
    {"HY-Ego/7232/语言知识/结构明确未知位/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构明确未知位)]},
    {"HY-Ego/7232/语言知识/结构持有层/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构持有层)]},
    {"HY-Ego/7232/语言知识/结构询问层/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构询问层)]},
    {"HY-Ego/7232/语言知识/结构受询层/v1", &知识句柄[static_cast<std::size_t>(知识标识::结构受询层)]},
    {"HY-Ego/7232/语言知识/组合算子/v1", &知识句柄[static_cast<std::size_t>(知识标识::组合算子)]},
    {"HY-Ego/7232/语言知识/组合量化方式/v1", &知识句柄[static_cast<std::size_t>(知识标识::组合量化方式)]},
    {"HY-Ego/7232/语言知识/组合篇章种类/v1", &知识句柄[static_cast<std::size_t>(知识标识::组合篇章种类)]},
    {"HY-Ego/7232/语言知识/组合根角色位/v1", &知识句柄[static_cast<std::size_t>(知识标识::组合根角色位)]},
    {"HY-Ego/7232/语言知识/组合角色序/v1", &知识句柄[static_cast<std::size_t>(知识标识::组合角色序)]},
    {"HY-Ego/7232/语言知识/前项基元/v1", &知识句柄[static_cast<std::size_t>(知识标识::前项基元)]},
    {"HY-Ego/7232/语言知识/前项关系/v1", &知识句柄[static_cast<std::size_t>(知识标识::前项关系)]},
    {"HY-Ego/7232/语言知识/前项作用域/v1", &知识句柄[static_cast<std::size_t>(知识标识::前项作用域)]},
    {"HY-Ego/7232/语言知识/前项方向/v1", &知识句柄[static_cast<std::size_t>(知识标识::前项方向)]},
    {"HY-Ego/7232/语言知识/前项角色位/v1", &知识句柄[static_cast<std::size_t>(知识标识::前项角色位)]},
    {"HY-Ego/7232/语言知识/后项基元/v1", &知识句柄[static_cast<std::size_t>(知识标识::后项基元)]},
    {"HY-Ego/7232/语言知识/后项关系/v1", &知识句柄[static_cast<std::size_t>(知识标识::后项关系)]},
    {"HY-Ego/7232/语言知识/后项作用域/v1", &知识句柄[static_cast<std::size_t>(知识标识::后项作用域)]},
    {"HY-Ego/7232/语言知识/后项方向/v1", &知识句柄[static_cast<std::size_t>(知识标识::后项方向)]},
    {"HY-Ego/7232/语言知识/后项角色位/v1", &知识句柄[static_cast<std::size_t>(知识标识::后项角色位)]},
    {"HY-Ego/7232/语言知识/组合固定类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::组合固定类型)]},
    {"HY-Ego/7232/语言知识/组合常量类型/v1", &知识句柄[static_cast<std::size_t>(知识标识::组合常量类型)]},
    {"HY-Ego/7232/语言知识/组合常量组/v1", &知识句柄[static_cast<std::size_t>(知识标识::组合常量组)]},
    {"HY-Ego/7232/语言知识/组合常量角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::组合常量角色)]},
    {"HY-Ego/7232/语言知识/组合角色映射名/v1", &知识句柄[static_cast<std::size_t>(知识标识::组合角色映射名)]},
    {"HY-Ego/7232/语言知识/语法前角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法前角色)]},
    {"HY-Ego/7232/语言知识/语法后角色/v1", &知识句柄[static_cast<std::size_t>(知识标识::语法后角色)]},
    {"HY-Ego/7232/语言知识/局部投影/v1", &知识句柄[static_cast<std::size_t>(知识标识::局部投影)]},
    {"HY-Ego/7232/语言知识/局部限定/v1", &知识句柄[static_cast<std::size_t>(知识标识::局部限定)]},
}};
稳定编码 知识键(知识标识 标识) noexcept { return 知识句柄[static_cast<std::size_t>(标识)]; }

struct 语言知识候选快照 final {
    std::vector<新语言知识信息> 信息组;
    std::map<稳定编码, 基础节点结构> 结构组;
};
struct 语言知识词端点快照 final {
    新词条信息 信息;
    基础节点结构 结构;
};
using 语言知识指代端点快照 = std::map<稳定编码, 指代概念信息>;

bool 是作用域说话者定义(const 指代概念定义& 定义) {
    return 定义.目标范围 == 指代目标范围::单个已登记强类型信息节点
        && 定义.规则 == 指代声明规则::作用域说话者
        && 定义.参数组 == std::vector<指代参数定义>{
            {指代参数角色::目标, 指代参数类型::强类型信息节点},
            {指代参数角色::作用域, 指代参数类型::交互作用域}}
        && 定义.特征约束组.empty();
}
bool 是作用域受话者定义(const 指代概念定义& 定义) {
    return 定义.目标范围 == 指代目标范围::单个已登记强类型信息节点
        && 定义.规则 == 指代声明规则::作用域受话者
        && 定义.参数组 == std::vector<指代参数定义>{
            {指代参数角色::目标, 指代参数类型::强类型信息节点},
            {指代参数角色::作用域, 指代参数类型::交互作用域}}
        && 定义.特征约束组.empty();
}
bool 基础结构相等(const 基础节点结构& 左, const 基础节点结构& 右) noexcept {
    return 左.节点 == 右.节点 && 左.字段组 == 右.字段组;
}
bool 同一联合(const 基础联合节点快照& 左, const 基础联合节点快照& 右) {
    return 基础结构相等(左.结构,右.结构) && 左.入向字段组==右.入向字段组
        && 左.入向外部关系组==右.入向外部关系组 && 左.出向外部关系组==右.出向外部关系组;
}
bool 知识信息相等(const 新语言知识信息& 左, const 新语言知识信息& 右) {
    return 左.节点 == 右.节点 && 左.目标节点 == 右.目标节点 && 左.结构节点 == 右.结构节点
        && 左.定义 == 右.定义 && 左.来源组 == 右.来源组;
}
知识状态 基础知识状态(基础结构操作状态 状态) noexcept {
    switch (状态) {
    case 基础结构操作状态::已完成: return 知识状态::已完成;
    case 基础结构操作状态::节点不存在:
    case 基础结构操作状态::引用不存在: return 知识状态::引用不可读;
    case 基础结构操作状态::资源失败: return 知识状态::工程未完成;
    default: return 知识状态::内部不一致;
    }
}
bool 知识来源UTF8有效(const std::string& 原文, std::int64_t& 标量数) noexcept {
    标量数 = 0;
    if (原文.empty()) return false;
    for (std::size_t 位置 = 0; 位置 < 原文.size();) {
        const auto 首 = static_cast<unsigned char>(原文[位置]);
        std::uint32_t 值 = 0;
        std::size_t 长度 = 0;
        if (首 < 0x80) { 值 = 首; 长度 = 1; }
        else if (首 >= 0xC2 && 首 <= 0xDF) { 值 = 首 & 0x1F; 长度 = 2; }
        else if (首 >= 0xE0 && 首 <= 0xEF) { 值 = 首 & 0x0F; 长度 = 3; }
        else if (首 >= 0xF0 && 首 <= 0xF4) { 值 = 首 & 0x07; 长度 = 4; }
        else return false;
        if (原文.size() - 位置 < 长度) return false;
        for (std::size_t i = 1; i < 长度; ++i) {
            const auto 后续 = static_cast<unsigned char>(原文[位置 + i]);
            if ((后续 & 0xC0) != 0x80) return false;
            值 = (值 << 6) | (后续 & 0x3F);
        }
        if ((长度 == 2 && 值 < 0x80) || (长度 == 3 && 值 < 0x800)
            || (长度 == 4 && 值 < 0x10000) || (值 >= 0xD800 && 值 <= 0xDFFF)
            || 值 > 0x10FFFF || 标量数 == (std::numeric_limits<std::int64_t>::max)()) return false;
        ++标量数;
        位置 += 长度;
    }
    return true;
}

新语言知识含义图 取知识含义图(const 新语言知识定义& 定义) {
    if(定义.目标.含义图)return *定义.目标.含义图;
    新语言知识含义图 图{1,{}};
    if(定义.目标.含义组.size()!=1)return 图;
    const auto& 原=定义.目标.含义组.front();
    新语言图含义节点 根{1,原.操作,原.作用域,定义.目标.角色组,原.参数组,原.特征值分支,原.确认范围,{},{}};
    if(原.被询含义) {
        const auto& 子=*原.被询含义;
        新语言图含义节点 内{2,子.操作,子.作用域,定义.目标.角色组,子.参数组,子.特征值分支,{},{},{}};
        根.角色组.clear();根.参数组={{新语言知识参数角色::被询内容,0}};
        根.角色组.push_back({0,新语言知识角色种类::子含义引用,新语言知识角色数量::单项,
            {{0,{新语言知识角色类别::子含义}}}});
        根.子含义组.push_back({0,2,新语言子含义用途::被询内容,{}});
        图.节点组.push_back(std::move(内));
    }
    图.节点组.push_back(std::move(根));
    std::sort(图.节点组.begin(),图.节点组.end(),[](const auto& 左,const auto& 右){return 左.局部编号<右.局部编号;});
    return 图;
}
bool 规范含义图(新语言知识定义& 定义,std::string& 诊断) {
    const auto 拒绝=[&](const char* 原因){诊断=原因;return false;};
    if((定义.目标.目的!=新语言知识表达目的::陈述&&定义.目标.目的!=新语言知识表达目的::提问
            &&定义.目标.目的!=新语言知识表达目的::提出需求&&定义.目标.目的!=新语言知识表达目的::招呼)
        ||!定义.目标.含义图||!定义.目标.角色组.empty()||!定义.目标.含义组.empty()
        ||!定义.目标.适用条件组.empty()||定义.结构.类别!=新语言知识结构类别::基础表达
        ||!有效(定义.结构.语言节点)||定义.结构.有序项组.empty())return 拒绝("图与旧目标载荷互斥");
    auto& 图=*定义.目标.含义图;
    std::map<std::int64_t,新语言图含义节点*> 节点组;
    std::map<std::pair<std::int64_t,std::int64_t>,新语言知识角色定义*> 角色组;
    using 参数=新语言知识参数角色;
    for(auto& 节点:图.节点组) {
        if(节点.局部编号<0||!节点组.emplace(节点.局部编号,&节点).second
            ||节点.作用域<新语言知识作用域::普通陈述||节点.作用域>新语言知识作用域::需求目标范围)return 拒绝("图节点重复或作用域非法");
        std::sort(节点.角色组.begin(),节点.角色组.end(),[](const auto& 左,const auto& 右){return 左.局部编号<右.局部编号;});
        for(auto& 角色:节点.角色组) {
            if(角色.局部编号<0||!角色组.emplace(std::pair{节点.局部编号,角色.局部编号},&角色).second
                ||角色.数量!=新语言知识角色数量::单项||角色.必要约束组.size()!=1)return 拒绝("图角色不完整");
            auto& 约束=角色.必要约束组.front();
            if(约束.被约束角色!=角色.局部编号||约束.允许类别组.empty())return 拒绝("图角色必须自约束");
            std::sort(约束.允许类别组.begin(),约束.允许类别组.end());
            if(std::adjacent_find(约束.允许类别组.begin(),约束.允许类别组.end())!=约束.允许类别组.end())return 拒绝("图类别重复");
            for(auto 类别:约束.允许类别组)if(类别<新语言知识角色类别::存在||类别>新语言知识角色类别::查询存在)return 拒绝("图角色类别非法");
            const auto& 类别=约束.允许类别组;
            const bool 相容=角色.种类==新语言知识角色种类::领域对象引用 ? (类别==std::vector{新语言知识角色类别::存在}||类别==std::vector{新语言知识角色类别::正式信息节点})
                :角色.种类==新语言知识角色种类::特征类型引用 ? 类别.size()==1&&(类别[0]==新语言知识角色类别::I64标量特征类型||类别[0]==新语言知识角色类别::正式特征类型)
                :角色.种类==新语言知识角色种类::准确值 ? 类别.size()==1&&(类别[0]==新语言知识角色类别::十进制整数||类别[0]==新语言知识角色类别::I64标量)
                :角色.种类==新语言知识角色种类::子含义引用 ? 类别==std::vector{新语言知识角色类别::子含义}
                :角色.种类==新语言知识角色种类::查询变量 ? (类别==std::vector{新语言知识角色类别::查询特征值}||类别==std::vector{新语言知识角色类别::查询存在})
                :角色.种类==新语言知识角色种类::概念引用 ? std::all_of(类别.begin(),类别.end(),[](auto 类){return 类==新语言知识角色类别::存在概念||类==新语言知识角色类别::特征概念;}) : false;
            if(!相容)return 拒绝("图角色种类与类别冲突");
        }
        std::map<参数,std::int64_t> 参数组;std::set<std::int64_t> 参数角色组;
        for(auto 参数项:节点.参数组)if(!角色组.contains({节点.局部编号,参数项.规则角色})
            ||!参数组.emplace(参数项.参数,参数项.规则角色).second||!参数角色组.insert(参数项.规则角色).second)return 拒绝("图参数引用非法");
        if(参数角色组.size()!=节点.角色组.size())return 拒绝("图含未使用的角色");
        std::set<参数> 必须;
        switch(节点.操作) {
        case 新语言知识含义操作::行动请求:必须={参数::受请求者,参数::目标内容};break;
        // 最小需求句式“Y要X”与目标栏问题：需求描述直接带目标存在，不带目标子含义（R120/R121用户裁决2026-11-12）。
        case 新语言知识含义操作::需求描述:必须=参数组.contains(参数::目标存在) ? std::set<参数>{参数::主体,参数::目标存在} : std::set<参数>{参数::主体,参数::目标内容};break;
        case 新语言知识含义操作::信息请求:必须={参数::被询内容};if(节点.确认范围!=新语言知识确认范围::主张成立与否&&节点.确认范围!=新语言知识确认范围::填项内容)return 拒绝("图询问范围未支持");break;
        case 新语言知识含义操作::概念归类:必须={参数::主体,参数::归类概念};break;
        case 新语言知识含义操作::组成描述:必须={参数::整体,参数::部分};break;
        case 新语言知识含义操作::任务用途描述:
            必须 = {参数::主体,参数::目标内容};
            break;
        case 新语言知识含义操作::身份自述:
            必须 = {参数::主体,参数::目标存在};
            break;
        case 新语言知识含义操作::任务当前等待描述:
            必须 = {参数::主体};
            break;
        case 新语言知识含义操作::近期完成上升描述:
            必须 = {参数::主体,参数::特征类型,参数::前值,参数::后值};
            break;
        case 新语言知识含义操作::未分解具名特征声明:
        case 新语言知识含义操作::特征新增请求:
            必须 = {参数::主体, 参数::特征类型};
            break;
        case 新语言知识含义操作::特征有序大于:
            必须 = {参数::主体, 参数::特征类型, 参数::参照对象};
            break;
        case 新语言知识含义操作::组织隶属:必须={参数::上级,参数::下级};break;
        case 新语言知识含义操作::特征子类型定义:
            必须 = {参数::主体, 参数::特征类型, 参数::适用对象};
            if (参数组.contains(参数::下界) || 参数组.contains(参数::上界))
                必须.insert({参数::下界, 参数::上界});
            break;
        case 新语言知识含义操作::特征描述:
            必须={参数::主体,参数::特征类型};
            if (节点.作用域 != 新语言知识作用域::需求目标范围 || 节点.特征值分支)
                必须.insert(参数::特征值);
            if (节点.特征值分支 && 节点.特征值分支 != 新语言知识特征值分支::准确值
                && 节点.特征值分支 != 新语言知识特征值分支::概念条件) return 拒绝("特征图值分支非法");
            break;
        case 新语言知识含义操作::特征区间描述:必须={参数::主体,参数::特征类型,参数::下界,参数::上界};break;
        case 新语言知识含义操作::特征方向描述:必须={参数::主体,参数::特征类型};if(!节点.方向||(*节点.方向!=新语言知识特征方向::增加&&*节点.方向!=新语言知识特征方向::减少))return 拒绝("方向图非法");break;
        case 新语言知识含义操作::招呼发起:case 新语言知识含义操作::招呼维持:case 新语言知识含义操作::招呼结束:break; // 零角色、零参数。
        default:return 拒绝("本图含义操作未支持");
        }
        if(必须.size()!=参数组.size())return 拒绝("图参数数量非法");
        for(auto 参数名:必须)if(!参数组.contains(参数名))return 拒绝("图参数签名不完整");
        const auto 参数种类=[&](参数 参数名,新语言知识角色种类 种类) {
            return 参数组.contains(参数名)&&角色组.at({节点.局部编号,参数组.at(参数名)})->种类==种类;
        };
        const bool 归类陈述 = 节点.操作 == 新语言知识含义操作::概念归类;
        const bool 特征概念陈述 = 节点.操作 == 新语言知识含义操作::特征描述
            && 节点.特征值分支 == 新语言知识特征值分支::概念条件;
        if (归类陈述 || 特征概念陈述) {
            const auto 参数是 = [&](参数 名, 新语言知识角色种类 种类, 新语言知识角色类别 类别) {
                return 参数种类(名, 种类)
                    && 角色组.at({节点.局部编号, 参数组.at(名)})->必要约束组.front().允许类别组 == std::vector{类别};
            };
            using 种类 = 新语言知识角色种类;
            using 类别 = 新语言知识角色类别;
            if (定义.目标.目的 != 新语言知识表达目的::陈述 || 图.节点组.size() != 1
                || 节点.作用域 != 新语言知识作用域::普通陈述 || !节点.子含义组.empty()
                || !参数是(参数::主体, 种类::领域对象引用, 类别::存在)
                || (归类陈述 && !参数是(参数::归类概念, 种类::概念引用, 类别::存在概念))
                || (特征概念陈述 && (!参数是(参数::特征类型, 种类::特征类型引用, 类别::正式特征类型)
                    || !参数是(参数::特征值, 种类::概念引用, 类别::特征概念))))
                return 拒绝("静态陈述图签名非法");
        } else if (节点.操作 == 新语言知识含义操作::特征子类型定义) {
            using K = 新语言知识角色种类;
            using C = 新语言知识角色类别;
            const auto 参数是 = [&](参数 名, K 种类, C 类别) {
                return 参数种类(名, 种类)
                    && 角色组.at({节点.局部编号, 参数组.at(名)})->必要约束组.front().允许类别组
                        == std::vector{类别};
            };
            if (定义.目标.目的 != 新语言知识表达目的::陈述 || 图.节点组.size() != 1
                || 节点.作用域 != 新语言知识作用域::普通陈述 || !节点.子含义组.empty()
                || !参数是(参数::主体, K::概念引用, C::特征概念)
                || !参数是(参数::特征类型, K::特征类型引用, C::I64标量特征类型)
                || !参数是(参数::适用对象, K::概念引用, C::存在概念)
                || (参数组.contains(参数::下界)
                    && (!参数是(参数::下界, K::准确值, C::十进制整数)
                        || !参数是(参数::上界, K::准确值, C::十进制整数))))
                return 拒绝("特征子类型定义图签名非法");
        } else if (节点.操作 == 新语言知识含义操作::近期完成上升描述) {
            using K = 新语言知识角色种类;
            using C = 新语言知识角色类别;
            const auto 参数是 = [&](参数 名, K 种类, C 类别) {
                return 参数种类(名,种类)
                    && 角色组.at({节点.局部编号,参数组.at(名)})->必要约束组.front().允许类别组 == std::vector{类别};
            };
            if (定义.目标.目的 != 新语言知识表达目的::陈述 || 图.节点组.size() != 1
                || 节点.作用域 != 新语言知识作用域::普通陈述 || !节点.子含义组.empty() || 节点.特征值分支
                || !参数是(参数::主体,K::领域对象引用,C::存在)
                || !参数是(参数::特征类型,K::特征类型引用,C::正式特征类型)
                || !参数是(参数::前值,K::准确值,C::十进制整数) || !参数是(参数::后值,K::准确值,C::十进制整数))
                return 拒绝("近期上升描述图签名非法");
        } else if (节点.操作 == 新语言知识含义操作::身份自述) {
            using K = 新语言知识角色种类;
            using C = 新语言知识角色类别;
            const auto 是存在参数 = [&](参数 名) {
                return 参数种类(名,K::领域对象引用)
                    && 角色组.at({节点.局部编号,参数组.at(名)})->必要约束组.front().允许类别组 == std::vector{C::存在};
            };
            if (定义.目标.目的 != 新语言知识表达目的::陈述 || 图.节点组.size() != 1
                || 节点.作用域 != 新语言知识作用域::普通陈述 || !节点.子含义组.empty()
                || 节点.特征值分支 || !是存在参数(参数::主体) || !是存在参数(参数::目标存在))
                return 拒绝("身份自述图签名非法");
        } else if (节点.操作 == 新语言知识含义操作::未分解具名特征声明) {
            if (定义.目标.目的 != 新语言知识表达目的::陈述
                || 节点.作用域 != 新语言知识作用域::普通陈述 || 图.节点组.size() != 1
                || !节点.子含义组.empty()
                || 角色组.at({节点.局部编号, 参数组.at(参数::主体)})->必要约束组.front().允许类别组
                    != std::vector{新语言知识角色类别::存在}
                || 角色组.at({节点.局部编号, 参数组.at(参数::特征类型)})->必要约束组.front().允许类别组
                    != std::vector{新语言知识角色类别::正式特征类型})
                return 拒绝("未分解具名特征声明图签名非法");
        } else if (节点.操作 == 新语言知识含义操作::特征新增请求) {
            using K = 新语言知识角色种类;
            using C = 新语言知识角色类别;
            if (定义.目标.目的 != 新语言知识表达目的::提出需求 || 图.节点组.size() != 1
                || 节点.作用域 != 新语言知识作用域::请求范围 || !节点.子含义组.empty()
                || !参数种类(参数::主体,K::领域对象引用) || !参数种类(参数::特征类型,K::特征类型引用)
                || 角色组.at({节点.局部编号,参数组.at(参数::主体)})->必要约束组.front().允许类别组
                    != std::vector{C::存在}
                || 角色组.at({节点.局部编号,参数组.at(参数::特征类型)})->必要约束组.front().允许类别组
                    != std::vector{C::正式特征类型} || 节点.特征值分支)
                return 拒绝("特征新增请求图签名非法");
        } else if (节点.操作 == 新语言知识含义操作::特征有序大于) {
            using K = 新语言知识角色种类;
            using C = 新语言知识角色类别;
            const auto 参数是 = [&](参数 名, K 种类, C 类别) {
                return 参数种类(名, 种类)
                    && 角色组.at({节点.局部编号, 参数组.at(名)})->必要约束组.front().允许类别组
                        == std::vector{类别};
            };
            if (定义.目标.目的 != 新语言知识表达目的::陈述 || 图.节点组.size() != 1
                || 节点.作用域 != 新语言知识作用域::普通陈述 || !节点.子含义组.empty()
                || !参数是(参数::主体, K::领域对象引用, C::存在)
                || !参数是(参数::参照对象, K::领域对象引用, C::存在)
                || !参数是(参数::特征类型, K::特征类型引用, C::I64标量特征类型))
                return 拒绝("有序比较图签名非法");
        } else if (节点.操作 == 新语言知识含义操作::组成描述
            || 节点.操作 == 新语言知识含义操作::组织隶属) {
            const auto 左 = 节点.操作 == 新语言知识含义操作::组成描述 ? 参数::整体 : 参数::上级;
            const auto 右 = 节点.操作 == 新语言知识含义操作::组成描述 ? 参数::部分 : 参数::下级;
            if (定义.目标.目的 != 新语言知识表达目的::陈述 || 图.节点组.size() != 1
                || 节点.作用域 != 新语言知识作用域::普通陈述 || !节点.子含义组.empty()
                || !参数种类(左, 新语言知识角色种类::领域对象引用)
                || !参数种类(右, 新语言知识角色种类::领域对象引用)
                || 角色组.at({节点.局部编号, 参数组.at(左)})->必要约束组.front().允许类别组
                    != std::vector{新语言知识角色类别::存在}
                || 角色组.at({节点.局部编号, 参数组.at(右)})->必要约束组.front().允许类别组
                    != std::vector{新语言知识角色类别::存在})
                return 拒绝("组成/组织隶属图签名非法");
        } else if (节点.操作 == 新语言知识含义操作::任务用途描述
            || 节点.操作 == 新语言知识含义操作::任务当前等待描述) {
            if (节点.局部编号 != 图.根含义编号 || 节点.作用域 != 新语言知识作用域::普通陈述
                || 定义.目标.目的 != 新语言知识表达目的::陈述
                || !参数种类(参数::主体,新语言知识角色种类::领域对象引用)
                || 角色组.at({节点.局部编号,参数组.at(参数::主体)})->必要约束组.front().允许类别组
                    != std::vector{新语言知识角色类别::正式信息节点})
                return 拒绝("任务描述主体非法");
            if (节点.操作 == 新语言知识含义操作::任务用途描述) {
                if (!参数种类(参数::目标内容,新语言知识角色种类::子含义引用) || 节点.子含义组.size()!=1
                    || 节点.子含义组.front().本节点角色编号 != 参数组.at(参数::目标内容)
                    || 节点.子含义组.front().用途 != 新语言子含义用途::服务需求)
                    return 拒绝("任务用途服务需求边非法");
            } else if (!节点.子含义组.empty()) return 拒绝("当前等待只描述其任务主体");
        } else if (节点.操作 == 新语言知识含义操作::行动请求) {
            if(节点.作用域!=新语言知识作用域::请求范围
                ||!参数种类(参数::受请求者,新语言知识角色种类::领域对象引用)
                ||角色组.at({节点.局部编号,参数组.at(参数::受请求者)})->必要约束组.front().允许类别组!=std::vector{新语言知识角色类别::存在}
                ||!参数种类(参数::目标内容,新语言知识角色种类::子含义引用)
                ||节点.子含义组.size()!=1||节点.子含义组[0].本节点角色编号!=参数组.at(参数::目标内容)
                ||节点.子含义组[0].用途!=新语言子含义用途::期望目标)return 拒绝("行动请求签名或期望目标边非法");
        }else if(节点.操作==新语言知识含义操作::需求描述&&参数组.contains(参数::目标存在)) {
            const auto& 目标=*角色组.at({节点.局部编号,参数组.at(参数::目标存在)});
            const bool 陈述目标=节点.作用域==新语言知识作用域::普通陈述&&目标.种类==新语言知识角色种类::领域对象引用
                &&目标.必要约束组.front().允许类别组==std::vector{新语言知识角色类别::存在};
            const bool 待求目标=节点.作用域==新语言知识作用域::提问范围&&目标.种类==新语言知识角色种类::查询变量
                &&目标.必要约束组.front().允许类别组==std::vector{新语言知识角色类别::查询存在};
            if(!参数种类(参数::主体,新语言知识角色种类::领域对象引用)
                ||角色组.at({节点.局部编号,参数组.at(参数::主体)})->必要约束组.front().允许类别组!=std::vector{新语言知识角色类别::存在}
                ||!(陈述目标||待求目标)||!节点.子含义组.empty())return 拒绝("目标存在需求图参数类型非法");
        }else if(节点.操作==新语言知识含义操作::需求描述) {
            if(!参数种类(参数::主体,新语言知识角色种类::领域对象引用)
                ||!参数种类(参数::目标内容,新语言知识角色种类::子含义引用)
                ||节点.子含义组.size()!=1||节点.子含义组[0].本节点角色编号!=参数组.at(参数::目标内容)
                ||节点.子含义组[0].用途!=新语言子含义用途::需求目标)return 拒绝("需求图参数类型或目标边非法");
        }else if(节点.操作==新语言知识含义操作::信息请求) {
            if(!参数种类(参数::被询内容,新语言知识角色种类::子含义引用)
                ||节点.子含义组.size()!=1||节点.子含义组[0].本节点角色编号!=参数组.at(参数::被询内容)
                ||节点.子含义组[0].用途!=新语言子含义用途::被询内容)return 拒绝("确认图参数类型或被询边非法");
        }else if(新语言含义操作是招呼(节点.操作)) {
            if(节点.作用域!=新语言知识作用域::普通陈述||!节点.角色组.empty()||!节点.子含义组.empty())return 拒绝("招呼图必须零角色且无子含义");
        }else {
            if(!参数种类(参数::主体,新语言知识角色种类::领域对象引用)
                ||!参数种类(参数::特征类型,新语言知识角色种类::特征类型引用)||!节点.子含义组.empty())return 拒绝("特征图主体或类型非法");
            const auto& 类型=*角色组.at({节点.局部编号,参数组.at(参数::特征类型)});
            const bool 待求=节点.操作==新语言知识含义操作::特征描述&&!节点.特征值分支
                &&参数种类(参数::特征值,新语言知识角色种类::查询变量);
            if(待求) {
                using C = 新语言知识角色类别;
                const auto& 主体类别 = 角色组.at({节点.局部编号,参数组.at(参数::主体)})
                    ->必要约束组.front().允许类别组;
                if(节点.作用域!=新语言知识作用域::提问范围
                    ||类型.必要约束组.front().允许类别组!=std::vector{C::正式特征类型}
                    ||(主体类别!=std::vector{C::正式信息节点} && 主体类别!=std::vector{C::存在}))
                    return 拒绝("待求必须位于正式特征填项问中");
            }else if(类型.必要约束组.front().允许类别组!=std::vector{新语言知识角色类别::I64标量特征类型})return 拒绝("H必须使用I64特征类型");
            for(auto 参数名:{参数::特征值,参数::下界,参数::上界})if(参数组.contains(参数名)
                &&!(待求&&参数名==参数::特征值)&&!参数种类(参数名,新语言知识角色种类::准确值))return 拒绝("H值参数必须是整数");
        }
        if((节点.方向.has_value())!=(节点.操作==新语言知识含义操作::特征方向描述)
            ||(节点.特征值分支.has_value())!=(节点.操作==新语言知识含义操作::特征描述 && 参数组.contains(参数::特征值)
                && !参数种类(参数::特征值,新语言知识角色种类::查询变量))
            ||(节点.确认范围.has_value())!=(节点.操作==新语言知识含义操作::信息请求))return 拒绝("图含义分支混用");
        std::sort(节点.参数组.begin(),节点.参数组.end(),[](auto 左,auto 右){return 左.参数<右.参数;});
    }
    if(!节点组.contains(图.根含义编号))return 拒绝("图根缺失");
    std::map<std::int64_t,int> 颜色;
    const auto 访问=[&](auto&& 自身,std::int64_t 编号)->bool {
        if(颜色[编号]==1)return false;if(颜色[编号]==2)return true;颜色[编号]=1;
        auto& 节点=*节点组.at(编号);std::set<std::int64_t> 边角色;
        for(const auto& 边:节点.子含义组) {
            if(!节点组.contains(边.子含义编号)||!边角色.insert(边.本节点角色编号).second
                ||!角色组.contains({编号,边.本节点角色编号})
                ||角色组.at({编号,边.本节点角色编号})->种类!=新语言知识角色种类::子含义引用)return false;
            const auto& 子=*节点组.at(边.子含义编号);
            if(边.用途==新语言子含义用途::需求目标) {
                if(节点.操作!=新语言知识含义操作::需求描述||子.作用域!=新语言知识作用域::需求目标范围)return false;
                if(子.操作!=新语言知识含义操作::特征描述&&子.操作!=新语言知识含义操作::特征区间描述&&子.操作!=新语言知识含义操作::特征方向描述)return false;
            }else if(边.用途==新语言子含义用途::期望目标) {
                if(节点.操作!=新语言知识含义操作::行动请求||子.操作!=新语言知识含义操作::需求描述
                    ||子.作用域!=新语言知识作用域::需求目标范围)return false;
            }else if(边.用途==新语言子含义用途::服务需求) {
                if (节点.操作!=新语言知识含义操作::任务用途描述 || 子.操作!=新语言知识含义操作::需求描述
                    || 子.作用域!=新语言知识作用域::普通陈述 || !边.显式映射组.empty()) return false;
            }else if(边.用途==新语言子含义用途::被询内容) {
                if(节点.操作!=新语言知识含义操作::信息请求||子.作用域!=新语言知识作用域::提问范围)return false;
                if(节点.确认范围==新语言知识确认范围::填项内容&&子.操作==新语言知识含义操作::需求描述) {
                    // 目标栏问题“Y需要什么？”：被询需求描述的目标存在为待求。
                    const auto 目标角色=std::find_if(子.参数组.begin(),子.参数组.end(),[](auto 项){return 项.参数==参数::目标存在;});
                    if(目标角色==子.参数组.end()||角色组.at({子.局部编号,目标角色->规则角色})->种类!=新语言知识角色种类::查询变量)return false;
                }else if(节点.确认范围==新语言知识确认范围::填项内容) {
                    if(子.操作!=新语言知识含义操作::特征描述||子.特征值分支)return false;
                    const auto 值角色=std::find_if(子.参数组.begin(),子.参数组.end(),[](auto 项){return 项.参数==参数::特征值;});
                    if(值角色==子.参数组.end()||角色组.at({子.局部编号,值角色->规则角色})->种类!=新语言知识角色种类::查询变量)return false;
                }
            }else return false;
            std::set<std::pair<std::int64_t,std::int64_t>> 目标组;
            for(const auto& 映射:边.显式映射组) {
                const auto 源键=std::pair{映射.来源.含义编号,映射.来源.角色编号},目标键=std::pair{映射.目标.含义编号,映射.目标.角色编号};
                if(!角色组.contains(源键)||!角色组.contains(目标键)||!目标组.insert(目标键).second
                    ||角色组.at(源键)->必要约束组.front().允许类别组!=角色组.at(目标键)->必要约束组.front().允许类别组)return false;
            }
            if(!自身(自身,边.子含义编号))return false;
        }
        for(const auto& 角色:节点.角色组)if((角色.种类==新语言知识角色种类::子含义引用)!=边角色.contains(角色.局部编号))return false;
        颜色[编号]=2;return true;
    };
    if(!访问(访问,图.根含义编号)||颜色.size()!=节点组.size())return 拒绝("图环、悬空或孤立节点");
    const auto& 根=*节点组.at(图.根含义编号);
    const auto 待求数=std::count_if(角色组.begin(),角色组.end(),[](const auto& 项){return 项.second->种类==新语言知识角色种类::查询变量;});
    if(待求数&&(待求数!=1||根.操作!=新语言知识含义操作::信息请求||根.确认范围!=新语言知识确认范围::填项内容
        ||根.子含义组.size()!=1))return 拒绝("查询变量只允许唯一填项被询内容");
    if((定义.目标.目的==新语言知识表达目的::提问)!=(根.操作==新语言知识含义操作::信息请求)
        ||(定义.目标.目的==新语言知识表达目的::提出需求)!=(根.操作==新语言知识含义操作::行动请求 || 根.操作==新语言知识含义操作::特征新增请求)
        ||(定义.目标.目的==新语言知识表达目的::招呼)!=新语言含义操作是招呼(根.操作)
        ||(定义.目标.目的==新语言知识表达目的::招呼&&(图.节点组.size()!=1||根.作用域!=新语言知识作用域::普通陈述)))return 拒绝("图目的与根操作冲突");
    for(std::size_t 位置=0;位置<定义.结构.有序项组.size();++位置) {
        auto& 项=定义.结构.有序项组[位置];项.局部编号=static_cast<std::int64_t>(位置);
        if(const auto* 词=std::get_if<新语言知识固定词项>(&项.载荷)){if(!有效(词->词条节点))return 拒绝("图固定词无身份");}
        else if(const auto* 表达=std::get_if<新语言知识图角色表达项>(&项.载荷)) {
            const auto 键=std::pair{表达->角色.含义编号,表达->角色.角色编号};
            if(!角色组.contains(键)||角色组.at(键)->种类==新语言知识角色种类::子含义引用
                ||表达->方式<新语言知识表达方式::名称表达||表达->方式>新语言知识表达方式::查询变量词面)return 拒绝("图表达项引用非法");
            const auto& 角色=*角色组.at(键);
            if(表达->方式==新语言知识表达方式::带概念指代) {
                if(角色.种类!=新语言知识角色种类::领域对象引用||角色.必要约束组.front().允许类别组!=std::vector{新语言知识角色类别::正式信息节点}
                    ||!表达->指代概念节点||!表达->指代名称关系节点||!表达->概念前词条节点||!表达->概念后词条节点||表达->查询词条节点)return 拒绝("带概念指代项不完整");
            }else if(表达->方式==新语言知识表达方式::已消解指代) {
                if(角色.种类!=新语言知识角色种类::领域对象引用
                    ||角色.必要约束组.front().允许类别组!=std::vector{新语言知识角色类别::存在}
                    ||!表达->指代概念节点||!表达->指代名称关系节点
                    ||表达->概念前词条节点||表达->概念后词条节点||表达->查询词条节点)return 拒绝("已消解指代图项不完整");
                const auto& 所在=*节点组.at(表达->角色.含义编号);
                const bool 受请求者=表达->角色.含义编号==图.根含义编号&&根.操作==新语言知识含义操作::行动请求
                    &&std::any_of(根.参数组.begin(),根.参数组.end(),[&](const auto& p){return p.参数==参数::受请求者&&p.规则角色==表达->角色.角色编号;});
                // 需求主体可用作用域中的说话者或受话者表达，包括通过子含义描述目标的陈述。
                const bool 需求主体 = 所在.操作 == 新语言知识含义操作::需求描述
                    && std::any_of(所在.参数组.begin(), 所在.参数组.end(), [&](const auto& p) {
                        return p.参数 == 参数::主体 && p.规则角色 == 表达->角色.角色编号;
                    })
                    && (所在.作用域 == 新语言知识作用域::普通陈述
                        || std::any_of(所在.参数组.begin(), 所在.参数组.end(), [](const auto& p) {
                            return p.参数 == 参数::目标存在;
                        }));
                const bool 自述主体 = 所在.操作 == 新语言知识含义操作::身份自述
                    && 所在.局部编号 == 图.根含义编号
                    && std::ranges::any_of(所在.参数组, [&](const auto& p) {
                        return p.参数 == 参数::主体 && p.规则角色 == 表达->角色.角色编号;
                    });
                if (!受请求者 && !需求主体 && !自述主体)
                    return 拒绝("已消解图指代未对应合法的请求、需求或自述角色");
            }else if(表达->方式==新语言知识表达方式::查询变量词面) {
                if(角色.种类!=新语言知识角色种类::查询变量||!表达->查询词条节点||表达->指代概念节点||表达->指代名称关系节点||表达->概念前词条节点||表达->概念后词条节点)return 拒绝("查询词面项不完整");
            }else if(表达->指代概念节点||表达->指代名称关系节点||表达->概念前词条节点||表达->概念后词条节点||表达->查询词条节点)return 拒绝("普通图项混入查询表达材料");
            for(auto 端点:{表达->指代概念节点,表达->指代名称关系节点,表达->概念前词条节点,表达->概念后词条节点,表达->查询词条节点})if(端点&&!有效(*端点))return 拒绝("图项端点无效");
        }else if(const auto* 子=std::get_if<新语言知识图子规则项>(&项.载荷)) {
            if(!节点组.contains(子->子角色.含义编号)||子->允许子知识组.empty())return 拒绝("图子项没有知识");
            const auto& 边组=节点组.at(子->子角色.含义编号)->子含义组;
            if(std::none_of(边组.begin(),边组.end(),[&](const auto& 边){return 边.本节点角色编号==子->子角色.角色编号;}))return 拒绝("图子项无对应边");
            std::set<稳定编码> 知识组;
            for(auto 知识:子->允许子知识组)if(!有效(知识)||!知识组.insert(知识).second)return 拒绝("图子知识引用非法");
        }else return 拒绝("图项与旧项互斥");
    }
    std::sort(图.节点组.begin(),图.节点组.end(),[](const auto& 左,const auto& 右){return 左.局部编号<右.局部编号;});
    return true;
}
bool 图子规则相容(const 新语言知识定义& 外层,const 新语言知识图子规则项& 项,const 新语言知识定义& 子定义) {
    const auto 外图=取知识含义图(外层),子图=取知识含义图(子定义);
    std::map<std::int64_t,const 新语言图含义节点*> 外节点,子节点;
    for(const auto& 节点:外图.节点组)外节点.emplace(节点.局部编号,&节点);
    for(const auto& 节点:子图.节点组)子节点.emplace(节点.局部编号,&节点);
    if(!外节点.contains(项.子角色.含义编号)||!子节点.contains(子图.根含义编号))return false;
    const auto& 边组=外节点.at(项.子角色.含义编号)->子含义组;
    const auto 边=std::find_if(边组.begin(),边组.end(),[&](const auto& 值){return 值.本节点角色编号==项.子角色.角色编号;});
    if(边==边组.end()||!外节点.contains(边->子含义编号))return false;
    const auto& 外根=*外节点.at(边->子含义编号);const auto& 子根=*子节点.at(子图.根含义编号);
    if(外根.操作!=子根.操作||外根.特征值分支!=子根.特征值分支||外根.方向!=子根.方向
        ||外层.结构.语言节点!=子定义.结构.语言节点)return false;
    using 键=std::pair<std::int64_t,std::int64_t>;
    std::map<键,const 新语言知识角色定义*> 源角色,目标角色;
    const auto 加角色=[&](auto&& 自身,std::int64_t 编号,const auto& 节点表,auto& 角色表)->void {
        const auto& 节点=*节点表.at(编号);
        for(const auto& 角色:节点.角色组)if(角色.种类!=新语言知识角色种类::子含义引用)角色表.emplace(键{编号,角色.局部编号},&角色);
        for(const auto& 子边:节点.子含义组)自身(自身,子边.子含义编号,节点表,角色表);
    };
    加角色(加角色,外根.局部编号,外节点,源角色);加角色(加角色,子根.局部编号,子节点,目标角色);
    const auto 类别归一=[](auto 类别组){for(auto& 类别:类别组)if(类别==新语言知识角色类别::十进制整数)类别=新语言知识角色类别::I64标量;return 类别组;};
    std::set<键> 已映射;std::map<键,键> 反向映射;
    for(const auto& 映射:项.映射组) {
        const 键 源{映射.来源.含义编号,映射.来源.角色编号},目标{映射.目标.含义编号,映射.目标.角色编号};
        if(!源角色.contains(源)||!目标角色.contains(目标)||!已映射.insert(目标).second
            ||源角色.at(源)->种类!=目标角色.at(目标)->种类
            ||类别归一(源角色.at(源)->必要约束组.front().允许类别组)!=类别归一(目标角色.at(目标)->必要约束组.front().允许类别组))return false;
        反向映射.emplace(目标,源);
    }
    if(已映射.size()!=目标角色.size())return false;
    std::set<std::pair<std::int64_t,std::int64_t>> 已比较;
    const auto 比较子图=[&](auto&& 自身,std::int64_t 源编号,std::int64_t 目标编号)->bool {
        if(!已比较.emplace(源编号,目标编号).second)return true;
        const auto& 源=*外节点.at(源编号);const auto& 目标=*子节点.at(目标编号);
        const bool 域相容=源.作用域==目标.作用域||(目标.作用域==新语言知识作用域::普通陈述
            &&(源.作用域==新语言知识作用域::需求目标范围||源.作用域==新语言知识作用域::提问范围));
        if(源.操作!=目标.操作||源.特征值分支!=目标.特征值分支||源.方向!=目标.方向
            ||源.确认范围!=目标.确认范围||!域相容||源.参数组.size()!=目标.参数组.size()
            ||源.角色组.size()!=目标.角色组.size()||源.子含义组.size()!=目标.子含义组.size())return false;
        for(const auto& 目标参数:目标.参数组) {
            const auto 源参数=std::find_if(源.参数组.begin(),源.参数组.end(),[&](auto 参数){return 参数.参数==目标参数.参数;});
            if(源参数==源.参数组.end())return false;
            const auto 目标边=std::find_if(目标.子含义组.begin(),目标.子含义组.end(),[&](const auto& 边){return 边.本节点角色编号==目标参数.规则角色;});
            if(目标边!=目标.子含义组.end()) {
                const auto 源边=std::find_if(源.子含义组.begin(),源.子含义组.end(),[&](const auto& 边){return 边.本节点角色编号==源参数->规则角色;});
                if(源边==源.子含义组.end()||源边->用途!=目标边->用途||!自身(自身,源边->子含义编号,目标边->子含义编号))return false;
            }else {
                const auto 映射=反向映射.find({目标编号,目标参数.规则角色});
                if(映射==反向映射.end()||映射->second!=键{源编号,源参数->规则角色})return false;
            }
        }
        return true;
    };
    return 比较子图(比较子图,外根.局部编号,子根.局部编号);
}
知识状态 规范化知识定义(const 新语言知识定义& 输入, 新语言知识定义& 定稿, std::string& 诊断) {
    if(输入.目标.含义图){定稿=输入;return 规范含义图(定稿,诊断)?知识状态::已完成:知识状态::输入拒绝;}
    const auto 拒绝 = [&](const char* 原因, 知识状态 状态 = 知识状态::输入拒绝) {
        诊断 = 原因; return 状态;
    };
    using 种类 = 新语言知识角色种类;
    using 类别 = 新语言知识角色类别;
    using 参数 = 新语言知识参数角色;
    if (输入.目标.目的 != 新语言知识表达目的::陈述
            && 输入.目标.目的 != 新语言知识表达目的::提问
            && 输入.目标.目的 != 新语言知识表达目的::提出需求)
        return 拒绝("首叶不支持该目的、结构或附加条件", 知识状态::未支持);
    if ((输入.结构.类别 != 新语言知识结构类别::基础表达
            && 输入.结构.类别 != 新语言知识结构类别::缺口声明)
        || !输入.目标.适用条件组.empty())
        return 拒绝("首叶不支持该目的、结构或附加条件", 知识状态::未支持);
    if (!有效(输入.结构.语言节点) || 输入.目标.含义组.size() != 1
        || 输入.结构.有序项组.empty()) return 拒绝("目标或结构形状不完整");
    if (输入.结构.类别 == 新语言知识结构类别::缺口声明) {
        if (输入.目标.目的 != 新语言知识表达目的::陈述
            || !输入.目标.角色组.empty()) return 拒绝("缺口声明不携带角色");
        定稿 = 输入;
        auto& 含义 = 定稿.目标.含义组.front();
        if (含义.局部编号 != 0 || 含义.操作 != 新语言知识含义操作::缺口登记
            || 含义.作用域 != 新语言知识作用域::普通陈述
            || !含义.参数组.empty() || 含义.特征值分支 || 含义.被询含义 || 含义.确认范围)
            return 拒绝("缺口登记含义不合法");
        for (std::size_t i = 0; i < 定稿.结构.有序项组.size(); ++i) {
            auto& 项 = 定稿.结构.有序项组[i];
            if (项.局部编号 < 0 || !std::holds_alternative<新语言知识固定词项>(项.载荷)
                || !有效(std::get<新语言知识固定词项>(项.载荷).词条节点))
                return 拒绝("缺口声明只接受正式固定词提示");
            项.局部编号 = static_cast<std::int64_t>(i);
        }
        return 知识状态::已完成;
    }
    if (输入.目标.角色组.empty()) return 拒绝("目标或结构形状不完整");
    定稿 = 输入;
    std::map<std::int64_t, std::size_t> 角色位置;
    for (std::size_t i = 0; i < 定稿.目标.角色组.size(); ++i) {
        auto& 角色 = 定稿.目标.角色组[i];
        if (角色.局部编号 < 0 || !角色位置.emplace(角色.局部编号, i).second
            || 角色.数量 != 新语言知识角色数量::单项 || 角色.必要约束组.size() != 1)
            return 拒绝("角色编号、数量或约束基数不合法");
        auto& 约束 = 角色.必要约束组.front();
        if (约束.被约束角色 != 角色.局部编号 || 约束.允许类别组.empty()) return 拒绝("角色必须受自己的非空类别约束");
        for (const auto 值 : 约束.允许类别组)
            if (值 < 类别::存在 || 值 > 类别::查询特征值) return 拒绝("角色类别枚举不合法");
        std::sort(约束.允许类别组.begin(), 约束.允许类别组.end());
        约束.允许类别组.erase(std::unique(约束.允许类别组.begin(), 约束.允许类别组.end()), 约束.允许类别组.end());
        const auto& 类别组 = 约束.允许类别组;
        bool 合法 = false;
        switch (角色.种类) {
        case 种类::领域对象引用: 合法 = 类别组 == std::vector{类别::存在}; break;
        case 种类::概念引用: 合法 = std::all_of(类别组.begin(), 类别组.end(), [](auto 值) {
            return 值 == 类别::存在概念 || 值 == 类别::特征概念; }); break;
        case 种类::特征类型引用: 合法 = 类别组.size() == 1
            && (类别组.front() == 类别::正式特征类型 || 类别组.front() == 类别::I64标量特征类型); break;
        case 种类::准确值: 合法 = 类别组 == std::vector{类别::I64标量}; break;
        case 种类::查询变量: 合法 = 类别组 == std::vector{类别::查询特征值}; break;
        default: return 拒绝("角色种类枚举不合法");
        }
        if (!合法) return 拒绝("角色种类与允许类别不相容");
    }
    if (定稿.目标.目的 == 新语言知识表达目的::提问) {
        auto& 外层 = 定稿.目标.含义组.front();
        if (外层.局部编号 != 0 || 外层.操作 != 新语言知识含义操作::信息请求
            || 外层.作用域 != 新语言知识作用域::提问范围
            || 外层.特征值分支 || !外层.被询含义 || !外层.确认范围)
            return 拒绝("提问外层含义不合法");
        auto& 子 = *外层.被询含义;
        if (子.局部编号 != 1 || 子.作用域 != 新语言知识作用域::提问范围)
            return 拒绝("提问子含义作用域不合法");
        std::sort(子.参数组.begin(), 子.参数组.end(),
            [](const auto& 左, const auto& 右) { return 左.参数 < 右.参数; });

        const bool 是S09 = *外层.确认范围 == 新语言知识确认范围::主张成立与否
            && 子.操作 == 新语言知识含义操作::概念归类 && !子.特征值分支
            && 外层.参数组.empty() && 定稿.目标.角色组.size() == 2
            && 定稿.结构.有序项组.size() == 2
            && 角色位置.contains(0) && 角色位置.contains(1);
        const bool 是需求确认 = *外层.确认范围 == 新语言知识确认范围::主张成立与否
            && 子.操作 == 新语言知识含义操作::需求描述 && !子.特征值分支
            && 外层.参数组.empty() && 定稿.结构.有序项组.size() == 2;
        const bool 是S10 = *外层.确认范围 == 新语言知识确认范围::填项内容
            && 子.操作 == 新语言知识含义操作::特征描述 && 子.特征值分支
            && 外层.参数组.empty() && 子.参数组.size() == 3
            && 定稿.结构.有序项组.size() == 5;
        // 待审：需求侧信息请求（SC-需求-信息请求）与 S13 一并实现；共用信息请求外层校验。
        const bool 是S13 = *外层.确认范围 == 新语言知识确认范围::填项内容
            && 外层.参数组.size() == 2 && 子.参数组.size() >= 2
            && 定稿.结构.有序项组.size() >= 5;

        if (是S09) {
            for (const auto& 角色 : 定稿.目标.角色组)
                if (角色.种类 != 种类::概念引用
                    || 角色.必要约束组.front().允许类别组 != std::vector{类别::存在概念, 类别::特征概念})
                    return 拒绝("确认询问角色类别集合不合法");
            if (子.参数组.size() != 2
                || 子.参数组[0] != 新语言知识角色参数{参数::主体, 0}
                || 子.参数组[1] != 新语言知识角色参数{参数::归类概念, 1})
                return 拒绝("确认询问子含义角色方向不合法");
            auto& 第一 = 定稿.结构.有序项组[0];
            auto& 第二 = 定稿.结构.有序项组[1];
            if (第一.局部编号 < 0 || 第二.局部编号 < 0 || 第一.局部编号 == 第二.局部编号
                || !std::holds_alternative<新语言知识子规则项>(第一.载荷)
                || !std::holds_alternative<新语言知识固定词项>(第二.载荷))
                return 拒绝("确认询问结构必须为子规则后接固定词");
            第一.局部编号 = 0;
            第二.局部编号 = 1;
            auto& 子规则 = std::get<新语言知识子规则项>(第一.载荷);
            if (!有效(子规则.子知识节点) || 子规则.映射组.size() != 2)
                return 拒绝("子规则身份或映射基数不合法");
            std::sort(子规则.映射组.begin(), 子规则.映射组.end(),
                [](const auto& 左, const auto& 右) { return 左.外层角色编号 < 右.外层角色编号; });
            if (子规则.映射组[0] != 新语言知识子规则映射{0, 0}
                || 子规则.映射组[1] != 新语言知识子规则映射{1, 1}
                || !有效(std::get<新语言知识固定词项>(第二.载荷).词条节点))
                return 拒绝("子规则角色映射或固定词不合法");
            std::sort(定稿.目标.角色组.begin(), 定稿.目标.角色组.end(),
                [](const auto& 左, const auto& 右) { return 左.局部编号 < 右.局部编号; });
            return 知识状态::已完成;
        }

        if (是需求确认) {
            auto& 第一 = 定稿.结构.有序项组[0];
            auto& 第二 = 定稿.结构.有序项组[1];
            if (!std::holds_alternative<新语言知识子规则项>(第一.载荷)
                || !std::holds_alternative<新语言知识固定词项>(第二.载荷)
                || !有效(std::get<新语言知识固定词项>(第二.载荷).词条节点))
                return 拒绝("需求确认结构必须为子规则后接吗");
            第一.局部编号 = 0;
            第二.局部编号 = 1;
            auto& 子规则 = std::get<新语言知识子规则项>(第一.载荷);
            if (!有效(子规则.子知识节点) || 子规则.映射组.empty())
                return 拒绝("需求确认子规则不合法");
            std::sort(定稿.目标.角色组.begin(), 定稿.目标.角色组.end(),
                [](const auto& 左, const auto& 右) { return 左.局部编号 < 右.局部编号; });
            return 知识状态::已完成;
        }

        if (是S10) {
            if (子.参数组[0].参数 != 参数::主体 || 子.参数组[1].参数 != 参数::特征类型
                || 子.参数组[2].参数 != 参数::特征值)
                return 拒绝("S10子参数签名不合法");
            const auto& 主 = 定稿.目标.角色组[角色位置.at(子.参数组[0].规则角色)];
            const auto& 类 = 定稿.目标.角色组[角色位置.at(子.参数组[1].规则角色)];
            const auto& 询 = 定稿.目标.角色组[角色位置.at(子.参数组[2].规则角色)];
            if (主.种类 != 种类::领域对象引用 || 类.种类 != 种类::特征类型引用
                || 询.种类 != 种类::查询变量
                || 询.必要约束组.front().允许类别组 != std::vector{类别::查询特征值})
                return 拒绝("S10角色种类不相容");
            if (*子.特征值分支 == 新语言知识特征值分支::准确值) {
                if (类.必要约束组.front().允许类别组 != std::vector{类别::I64标量特征类型})
                    return 拒绝("S10准确值填项须I64特征类型");
            } else if (*子.特征值分支 == 新语言知识特征值分支::概念条件) {
                if (类.必要约束组.front().允许类别组.size() != 1
                    || 类.必要约束组.front().允许类别组.front() != 类别::正式特征类型)
                    return 拒绝("S10概念填项须正式特征类型");
            } else return 拒绝("S10特征值分支不合法");
            // 结构：角色0 的 角色1 是 什么；查询变量由“什么”覆盖，不出现角色表达。
            const auto& 项组 = 定稿.结构.有序项组;
            if (!std::holds_alternative<新语言知识角色表达项>(项组[0].载荷)
                || !std::holds_alternative<新语言知识固定词项>(项组[1].载荷)
                || !std::holds_alternative<新语言知识角色表达项>(项组[2].载荷)
                || !std::holds_alternative<新语言知识固定词项>(项组[3].载荷)
                || !std::holds_alternative<新语言知识固定词项>(项组[4].载荷))
                return 拒绝("S10结构项类别不合法");
            if (std::get<新语言知识角色表达项>(项组[0].载荷).规则角色 != 子.参数组[0].规则角色
                || std::get<新语言知识角色表达项>(项组[0].载荷).方式 != 新语言知识表达方式::明确对象描述
                || std::get<新语言知识角色表达项>(项组[2].载荷).规则角色 != 子.参数组[1].规则角色
                || std::get<新语言知识角色表达项>(项组[2].载荷).方式 != 新语言知识表达方式::名称表达)
                return 拒绝("S10角色表达不合法");
            for (std::size_t i = 0; i < 项组.size(); ++i)
                定稿.结构.有序项组[i].局部编号 = static_cast<std::int64_t>(i);
            std::sort(定稿.目标.角色组.begin(), 定稿.目标.角色组.end(),
                [](const auto& 左, const auto& 右) { return 左.局部编号 < 右.局部编号; });
            return 知识状态::已完成;
        }

        if (是S13) {
            std::sort(外层.参数组.begin(), 外层.参数组.end(),
                [](const auto& 左, const auto& 右) { return 左.参数 < 右.参数; });
            if (外层.参数组[0].参数 != 参数::受询者 || 外层.参数组[1].参数 != 参数::询求者)
                return 拒绝("S13外层参数须为受询者与询求者");
            auto& 项组 = 定稿.结构.有序项组;
            if (项组.size() < 5
                || !std::holds_alternative<新语言知识固定词项>(项组[0].载荷)
                || !std::holds_alternative<新语言知识角色表达项>(项组[1].载荷)
                || !std::holds_alternative<新语言知识固定词项>(项组[2].载荷)
                || !std::holds_alternative<新语言知识角色表达项>(项组[3].载荷))
                return 拒绝("S13结构前缀不合法");
            if (std::get<新语言知识角色表达项>(项组[1].载荷).规则角色 != 外层.参数组[0].规则角色
                || std::get<新语言知识角色表达项>(项组[1].载荷).方式 != 新语言知识表达方式::明确对象描述
                || std::get<新语言知识角色表达项>(项组[3].载荷).规则角色 != 外层.参数组[1].规则角色
                || std::get<新语言知识角色表达项>(项组[3].载荷).方式 != 新语言知识表达方式::已消解指代)
                return 拒绝("S13受询者或询求者表达不合法");
            if (!std::holds_alternative<新语言知识子规则项>(项组.back().载荷)
                && !(项组.size() == 5 && std::holds_alternative<新语言知识固定词项>(项组[4].载荷)))
                return 拒绝("S13查询内容结构不合法");
            for (std::size_t i = 0; i < 项组.size(); ++i)
                项组[i].局部编号 = static_cast<std::int64_t>(i);
            std::sort(定稿.目标.角色组.begin(), 定稿.目标.角色组.end(),
                [](const auto& 左, const auto& 右) { return 左.局部编号 < 右.局部编号; });
            return 知识状态::已完成;
        }
        return 拒绝("尚未支持的提问构式形状", 知识状态::未支持);
    }

    if (定稿.目标.目的 == 新语言知识表达目的::提出需求) {
        auto& 含义 = 定稿.目标.含义组.front();
        if (含义.局部编号 != 0 || 含义.操作 != 新语言知识含义操作::需求描述
            || 含义.作用域 != 新语言知识作用域::请求范围
            || 含义.确认范围 || 含义.特征值分支 || !含义.被询含义)
            return 拒绝("提出需求含义不合法");
        auto& 子 = *含义.被询含义;
        if (子.局部编号 != 1 || 子.作用域 != 新语言知识作用域::请求范围)
            return 拒绝("需求子含义作用域不合法");
        std::sort(含义.参数组.begin(), 含义.参数组.end(),
            [](const auto& 左, const auto& 右) { return 左.参数 < 右.参数; });
        if (含义.参数组.size() != 1 || 含义.参数组[0].参数 != 参数::主体)
            return 拒绝("需求描述须声明主体");
        const auto& 主 = 定稿.目标.角色组[角色位置.at(含义.参数组[0].规则角色)];
        if (主.种类 != 种类::领域对象引用) return 拒绝("需求主体须为存在");
        auto& 项组 = 定稿.结构.有序项组;
        if (项组.size() < 3
            || !std::holds_alternative<新语言知识角色表达项>(项组[0].载荷)
            || !std::holds_alternative<新语言知识固定词项>(项组[1].载荷)
            || !std::holds_alternative<新语言知识子规则项>(项组[2].载荷))
            return 拒绝("S11结构须为主体、需要、子规则");
        if (std::get<新语言知识角色表达项>(项组[0].载荷).规则角色 != 含义.参数组[0].规则角色
            || std::get<新语言知识角色表达项>(项组[0].载荷).方式 != 新语言知识表达方式::明确对象描述
            || !有效(std::get<新语言知识固定词项>(项组[1].载荷).词条节点)
            || !有效(std::get<新语言知识子规则项>(项组[2].载荷).子知识节点))
            return 拒绝("S11结构端点不合法");
        for (std::size_t i = 0; i < 项组.size(); ++i)
            项组[i].局部编号 = static_cast<std::int64_t>(i);
        std::sort(定稿.目标.角色组.begin(), 定稿.目标.角色组.end(),
            [](const auto& 左, const auto& 右) { return 左.局部编号 < 右.局部编号; });
        return 知识状态::已完成;
    }

    auto& 含义 = 定稿.目标.含义组.front();
    if (含义.局部编号 < 0 || 含义.作用域 != 新语言知识作用域::普通陈述
        || 含义.被询含义 || 含义.确认范围)
        return 拒绝("含义编号或作用域不支持", 知识状态::未支持);
    std::map<参数, std::int64_t> 参数角色;
    std::set<std::int64_t> 目标所用角色;
    for (const auto& 项 : 含义.参数组) {
        const bool 首叶参数 =
            (项.参数 >= 参数::主体 && 项.参数 <= 参数::询求者)
            || 项.参数 == 参数::上级 || 项.参数 == 参数::下级;
        if (!首叶参数
            || !角色位置.contains(项.规则角色) || !参数角色.emplace(项.参数, 项.规则角色).second)
            return 拒绝("含义参数重复、枚举不合法或角色悬空");
        目标所用角色.insert(项.规则角色);
    }
    const auto 角色是 = [&](参数 名, 种类 类型, std::optional<类别> 唯一类别 = std::nullopt) {
        const auto 参数位置 = 参数角色.find(名);
        if (参数位置 == 参数角色.end()) return false;
        const auto& 角色 = 定稿.目标.角色组[角色位置.at(参数位置->second)];
        return 角色.种类 == 类型 && (!唯一类别 || 角色.必要约束组.front().允许类别组 == std::vector{*唯一类别});
    };
    switch (含义.操作) {
    case 新语言知识含义操作::概念归类: {
        if (参数角色.size() != 2 || 含义.特征值分支 || !参数角色.contains(参数::主体)
            || !参数角色.contains(参数::归类概念)) return 拒绝("归类参数签名不完整");
        if (角色是(参数::主体, 种类::领域对象引用, 类别::存在)) {
            if (!角色是(参数::归类概念, 种类::概念引用, 类别::存在概念)) return 拒绝("存在归类必须使用存在概念");
        } else {
            if (!角色是(参数::主体, 种类::概念引用) || !角色是(参数::归类概念, 种类::概念引用))
                return 拒绝("上下位必须是同类别概念角色");
            const auto& 左 = 定稿.目标.角色组[角色位置.at(参数角色.at(参数::主体))].必要约束组.front().允许类别组;
            const auto& 右 = 定稿.目标.角色组[角色位置.at(参数角色.at(参数::归类概念))].必要约束组.front().允许类别组;
            if (左 != 右) return 拒绝("上下位概念允许类别必须一致");
        }
        break;
    }
    case 新语言知识含义操作::特征描述:
        if (参数角色.size() != 3 || !角色是(参数::主体, 种类::领域对象引用, 类别::存在)
            || !角色是(参数::特征类型, 种类::特征类型引用) || !含义.特征值分支) return 拒绝("特征描述参数签名不完整");
        if (*含义.特征值分支 == 新语言知识特征值分支::准确值) {
            if (!角色是(参数::特征类型, 种类::特征类型引用, 类别::I64标量特征类型)
                || !角色是(参数::特征值, 种类::准确值, 类别::I64标量)) return 拒绝("准确值分支必须使用I64类型与值");
        } else if (*含义.特征值分支 == 新语言知识特征值分支::概念条件) {
            if (!角色是(参数::特征值, 种类::概念引用, 类别::特征概念)) return 拒绝("概念条件分支必须使用特征概念");
        } else return 拒绝("特征值分支枚举不合法");
        break;
    case 新语言知识含义操作::组成描述:
        if (参数角色.size() != 2 || 含义.特征值分支
            || !角色是(参数::整体, 种类::领域对象引用, 类别::存在)
            || !角色是(参数::部分, 种类::领域对象引用, 类别::存在)) return 拒绝("组成参数必须明确存在整体和部分");
        break;
    case 新语言知识含义操作::组织隶属:
        if (参数角色.size() != 2 || 含义.特征值分支
            || !角色是(参数::上级, 种类::领域对象引用, 类别::存在)
            || !角色是(参数::下级, 种类::领域对象引用, 类别::存在))
            return 拒绝("组织隶属参数必须明确存在上级和下级");
        break;
    default: return 拒绝("首叶未支持该含义操作", 知识状态::未支持);
    }
    std::set<std::int64_t> 项编号;
    std::map<std::int64_t, std::int64_t> 新编号;
    std::size_t 指代项数 = 0;
    for (std::size_t i = 0; i < 定稿.结构.有序项组.size(); ++i) {
        auto& 项 = 定稿.结构.有序项组[i];
        if (项.局部编号 < 0 || !项编号.insert(项.局部编号).second || 项.载荷.valueless_by_exception())
            return 拒绝("结构项编号或载荷不合法");
        项.局部编号 = static_cast<std::int64_t>(i);
        if (const auto* 词 = std::get_if<新语言知识固定词项>(&项.载荷)) {
            if (!有效(词->词条节点)) return 拒绝("固定词不是正式非零词条引用");
        } else if (auto* 角色表达 = std::get_if<新语言知识角色表达项>(&项.载荷)) {
            auto& 表达 = *角色表达;
            const auto 位置 = 角色位置.find(表达.规则角色);
            if (位置 == 角色位置.end()) return 拒绝("结构引用悬空角色");
            const auto 类型 = 定稿.目标.角色组[位置->second].种类;
            const bool 合法 = (表达.方式 == 新语言知识表达方式::名称表达 && (类型 == 种类::概念引用 || 类型 == 种类::特征类型引用))
                || (表达.方式 == 新语言知识表达方式::明确对象描述 && 类型 == 种类::领域对象引用)
                || (表达.方式 == 新语言知识表达方式::类型化字面值 && 类型 == 种类::准确值)
                || (表达.方式 == 新语言知识表达方式::已消解指代
                    && 类型 == 种类::领域对象引用 && 含义.操作 == 新语言知识含义操作::概念归类
                    && 表达.规则角色 == 参数角色.at(参数::主体));
            if (!合法) return 拒绝("表达方式与角色不相容");
            if ((表达.方式 == 新语言知识表达方式::已消解指代)
                != (表达.指代概念节点 && 有效(*表达.指代概念节点)))
                return 拒绝("指代方式须恰有正式定义引用，旧方式不得携带引用");
            if (表达.方式 == 新语言知识表达方式::已消解指代) ++指代项数;
            if (!新编号.contains(表达.规则角色)) 新编号.emplace(表达.规则角色, static_cast<std::int64_t>(新编号.size()));
            表达.规则角色 = 新编号.at(表达.规则角色);
        } else return 拒绝("陈述知识不接受子规则项");
    }
    if (新编号.size() != 角色位置.size() || 目标所用角色.size() != 角色位置.size()) return 拒绝("角色未在目标及结构完整引用");
    if (指代项数) {
        if (指代项数 != 1 || 定稿.目标.角色组.size() != 2
            || 定稿.结构.有序项组.size() != 3
            || !std::holds_alternative<新语言知识角色表达项>(定稿.结构.有序项组.front().载荷)
            || !std::holds_alternative<新语言知识固定词项>(定稿.结构.有序项组[1].载荷)
            || !std::holds_alternative<新语言知识角色表达项>(定稿.结构.有序项组.back().载荷)
            || std::get<新语言知识角色表达项>(定稿.结构.有序项组.front().载荷).方式
                != 新语言知识表达方式::已消解指代
            || std::get<新语言知识角色表达项>(定稿.结构.有序项组.back().载荷).方式
                != 新语言知识表达方式::名称表达)
            return 拒绝("本叶指代知识只接受S01主体、固定词、概念名称三项结构");
    }
    auto 原角色组 = std::move(定稿.目标.角色组);
    定稿.目标.角色组.resize(原角色组.size());
    for (auto& 角色 : 原角色组) {
        角色.局部编号 = 新编号.at(角色.局部编号);
        角色.必要约束组.front().被约束角色 = 角色.局部编号;
        定稿.目标.角色组[static_cast<std::size_t>(角色.局部编号)] = std::move(角色);
    }
    for (auto& 项 : 含义.参数组) 项.规则角色 = 新编号.at(项.规则角色);
    std::sort(含义.参数组.begin(), 含义.参数组.end(), [](const auto& 左, const auto& 右) { return 左.参数 < 右.参数; });
    含义.局部编号 = 0;
    return 知识状态::已完成;
}

bool 子知识符合归类陈述形状(const 新语言知识定义& 外层,
    const 新语言知识定义& 子定义) {
    if (外层.目标.目的 != 新语言知识表达目的::提问
        && 外层.目标.目的 != 新语言知识表达目的::提出需求) return true;
    if (子定义.结构.语言节点 != 外层.结构.语言节点
        || 子定义.目标.含义组.size() != 1
        || 子定义.结构.类别 != 新语言知识结构类别::基础表达) return false;
    // S09 概念归类确认：子知识角色与外层完全同构。
    const bool 是S09子 = 外层.目标.目的 == 新语言知识表达目的::提问
        && 外层.目标.含义组.front().被询含义
        && 外层.目标.含义组.front().被询含义->操作 == 新语言知识含义操作::概念归类
        && 外层.结构.有序项组.size() == 2
        && std::holds_alternative<新语言知识子规则项>(外层.结构.有序项组.front().载荷);
    if (!是S09子) {
        const auto& 子含义 = 子定义.目标.含义组.front();
        if (外层.目标.目的 == 新语言知识表达目的::提出需求)
            return 子定义.目标.目的 == 新语言知识表达目的::陈述
                && 子含义.作用域 == 新语言知识作用域::普通陈述;
        if (外层.目标.目的 == 新语言知识表达目的::提问
            && 外层.目标.含义组.front().被询含义
            && 外层.目标.含义组.front().被询含义->操作 == 新语言知识含义操作::需求描述)
            return 子定义.目标.目的 == 新语言知识表达目的::提出需求
                && 子含义.操作 == 新语言知识含义操作::需求描述
                && 子含义.作用域 == 新语言知识作用域::请求范围;
        if (外层.目标.目的 == 新语言知识表达目的::提问
            && 外层.目标.含义组.front().确认范围
            && *外层.目标.含义组.front().确认范围 == 新语言知识确认范围::填项内容)
            return (子定义.目标.目的 == 新语言知识表达目的::陈述
                    && 子含义.作用域 == 新语言知识作用域::普通陈述)
                || (子定义.目标.目的 == 新语言知识表达目的::提问
                    && 子含义.操作 == 新语言知识含义操作::信息请求
                    && 子含义.作用域 == 新语言知识作用域::提问范围);
        return 子含义.作用域 == 新语言知识作用域::普通陈述;
    }
    if (子定义.目标.目的 != 新语言知识表达目的::陈述
        || 子定义.目标.含义组.front().操作 != 新语言知识含义操作::概念归类
        || 子定义.目标.含义组.front().作用域 != 新语言知识作用域::普通陈述
        || 子定义.目标.角色组 != 外层.目标.角色组
        || 子定义.目标.含义组.front().参数组 != 外层.目标.含义组.front().被询含义->参数组
        || 子定义.结构.有序项组.size() < 3
        || !std::holds_alternative<新语言知识角色表达项>(子定义.结构.有序项组.front().载荷)
        || !std::holds_alternative<新语言知识角色表达项>(子定义.结构.有序项组.back().载荷)
        || std::get<新语言知识角色表达项>(子定义.结构.有序项组.front().载荷)
            != 新语言知识角色表达项{0, 新语言知识表达方式::名称表达}
        || std::get<新语言知识角色表达项>(子定义.结构.有序项组.back().载荷)
            != 新语言知识角色表达项{1, 新语言知识表达方式::名称表达}) return false;
    for (std::size_t i = 1; i + 1 < 子定义.结构.有序项组.size(); ++i)
        if (!std::holds_alternative<新语言知识固定词项>(子定义.结构.有序项组[i].载荷)) return false;
    return true;
}

bool 子规则角色映射完整(const 新语言知识定义& 外层,
    const 新语言知识子规则项& 子项, const 新语言知识定义& 子定义) {
    if (子项.映射组.size() != 子定义.目标.角色组.size()) return false;
    std::set<std::int64_t> 已映射子角色;
    for (const auto& 映射 : 子项.映射组) {
        const auto 外角色 = std::find_if(外层.目标.角色组.begin(), 外层.目标.角色组.end(),
            [&](const auto& 角色) { return 角色.局部编号 == 映射.外层角色编号; });
        const auto 子角色 = std::find_if(子定义.目标.角色组.begin(), 子定义.目标.角色组.end(),
            [&](const auto& 角色) { return 角色.局部编号 == 映射.子规则角色编号; });
        if (外角色 == 外层.目标.角色组.end() || 子角色 == 子定义.目标.角色组.end()
            || 外角色->种类 != 子角色->种类
            || !已映射子角色.insert(映射.子规则角色编号).second) return false;
    }
    return true;
}

} // namespace

namespace {

知识状态 知识模式状态已加锁() {
    HY_EGO_TIME_FUNCTION(L"知识模式状态已加锁");
    if (std::all_of(知识句柄.begin(), 知识句柄.end(), [](auto 值) { return !有效(值); })) return 知识状态::尚未初始化;
    if (!结构仍存在()) return 知识状态::内部不一致;
    for (const auto& 定义 : 语言知识结构键) {
        const auto 句柄 = *定义.节点;
        if (!有效(句柄)) return 知识状态::内部不一致;
        const auto 读取 = 全局基础数据集.查询完整节点结构(句柄);
        if (读取.状态 != 基础结构操作状态::已完成) return 基础知识状态(读取.状态);
        if (!读取.结构 || !核语言键快照(*读取.结构, 定义))
            return 知识状态::内部不一致;
    }
    return 知识状态::已完成;
}

// 仅在建立或取得语法规则的一次连续语言锁内使用。子句查适用规则时，
// 对本次待登记编号一并筛选来源。编号不明或同号多项交原路径完整判定。
struct 语法登记范围 final {
    稳定编码 语种;
    std::string_view 编号;
    std::vector<基础字段关系> 来源;
    bool 已查全 = false;
};
// 仅在同次持锁读取期间使用。模式全集枚举可以共用同语种的正式反查。
struct 适用语法范围 final {
    稳定编码 语种;
    std::vector<基础字段关系> 来源;
};
// 仅在同一语言锁内使用；完整字段与逆向归属校验，不取得锁、不回调上层。
struct 知识读取现场 final {
    适用语法范围* 上层语法 = nullptr;
    // 只在枚举时启用。登记查重、单次独读和出锁后的复核均重新取材。
    std::optional<稳定编码> 枚举语种;
    std::optional<std::map<std::string,std::optional<稳定编码>>> 枚举语法;
    std::map<稳定编码,新语言结构概念信息> 枚举结构;
    语法登记范围* 待查登记 = nullptr;
    知识状态 状态 = 知识状态::已完成;
    std::string 诊断;
    std::map<稳定编码, 基础节点结构> 结构组;
    std::set<稳定编码> 活动知识;
    std::set<稳定编码> 活动表达模式;
    std::map<稳定编码, 新语言表达模式信息> 已读表达模式;
    void 拒绝(const char* 原因, 知识状态 新状态 = 知识状态::内部不一致) {
        if (状态 == 知识状态::已完成) { 状态 = 新状态; 诊断 = 原因; }
    }
    const 基础节点结构* 节点(稳定编码 身份) {
        if (状态 != 知识状态::已完成) return nullptr;
        if (!有效(身份)) { 拒绝("结构含有零节点引用"); return nullptr; }
        // 保留独立读回。此现场按编码有序，未命中时复用同次查找的插入位置。
        const auto 位置 = 结构组.lower_bound(身份);
        if (位置 != 结构组.end() && 位置->first == 身份) return &位置->second;
        HY_EGO_TIME_FUNCTION(L"知识节点取材入组");
        auto 读取 = 全局基础数据集.查询完整节点结构(身份);
        if (读取.状态 != 基础结构操作状态::已完成) {
            拒绝("完整基础节点无法读回", 基础知识状态(读取.状态)); return nullptr;
        }
        if (!读取.结构 || 读取.结构->节点.编码 != 身份) { 拒绝("完整基础节点身份不一致"); return nullptr; }
        return &结构组.emplace_hint(位置, 身份, std::move(*读取.结构))->second;
    }
    std::vector<const 基础字段关系*> 字段(稳定编码 身份, 稳定编码 键) {
        std::vector<const 基础字段关系*> 组;
        if (const auto* 结构 = 节点(身份))
            for (const auto& 项 : 结构->字段组) if (项.字段节点 == 键) 组.push_back(&项);
        return 组;
    }
    // 知识句柄在初始化时已核唯一。随本节点白名单核验区分缺项、唯一和重复。
    struct 字段基数 final {
        std::array<std::uint8_t, 知识句柄数> 次数{};
        void 登记(知识标识 键) {
            auto& 数 = 次数[static_cast<std::size_t>(键)];
            if (数 < 2) ++数;
        }
        auto operator[](知识标识 键) const { return 次数[static_cast<std::size_t>(键)]; }
    };
    bool 类型(稳定编码 身份, 知识标识 预期, std::initializer_list<知识标识> 允许,
        字段基数* 基数 = nullptr) {
        const auto* 结构 = 节点(身份);
        if (!结构) return false;
        // 读回通常按字段编码有序，直接比较相邻编码。乱序材料仍按原顺序用集合判重。
        std::optional<std::set<稳定编码>> 乱序编码;
        if (!std::is_sorted(结构->字段组.begin(), 结构->字段组.end(),
                [](const auto& 左, const auto& 右) { return 左.编码 < 右.编码; }))
            乱序编码.emplace();
        稳定编码 前码{};
        const 基础字段关系* 类型项 = nullptr;
        bool 类型重复 = false;
        for (const auto& 项 : 结构->字段组) {
            if (!有效(项.编码) || 项.所属节点 != 身份
                || (乱序编码 ? !乱序编码->insert(项.编码).second : 项.编码 == 前码)) {
                拒绝("知识节点有陌生字段、重复字段身份或错误归属"); return false;
            }
            前码 = 项.编码;
            if (项.字段节点 == 节点类型字段) {
                类型重复 = 类型项 != nullptr;
                类型项 = &项;
            } else {
                const auto 位置 = std::find_if(允许.begin(), 允许.end(),
                    [&](auto 键) { return 项.字段节点 == 知识键(键); });
                if (位置 == 允许.end()) {
                    拒绝("知识节点有陌生字段、重复字段身份或错误归属"); return false;
                }
                if (基数) 基数->登记(*位置);
            }
            if (const auto* 引用 = std::get_if<稳定编码>(&项.内容)) {
                // 枚举时仅复用本现场完整读取、随后参与联合保护的同一节点。
                if (枚举语种) {
                    const auto 已读=结构组.find(*引用);
                    if (已读!=结构组.end() && 已读->second.节点.编码==*引用) continue;
                }
                const auto 存在 = 全局基础数据集.查询完整节点结构(*引用);
                if (存在.状态 != 基础结构操作状态::已完成) {
                    拒绝("知识强引用无法完整读取", 基础知识状态(存在.状态)); return false;
                }
                if (!存在.结构 || 存在.结构->节点.编码 != *引用) { 拒绝("知识强引用身份不一致"); return false; }
            }
        }
        const auto* 值 = 类型项 && !类型重复 ? std::get_if<稳定编码>(&类型项->内容) : nullptr;
        if (!值 || *值 != 知识键(预期)) { 拒绝("知识节点类型不相容"); return false; }
        return true;
    }
    std::vector<稳定编码> 引用组(稳定编码 身份, 知识标识 键, std::size_t 最少 = 0,
        std::size_t 最多 = (std::numeric_limits<std::size_t>::max)()) {
        const auto 字段组 = 字段(身份, 知识键(键));
        std::vector<稳定编码> 组;
        if (状态 != 知识状态::已完成) return 组;
        if (字段组.size() < 最少 || 字段组.size() > 最多) { 拒绝("知识引用字段基数不合法"); return 组; }
        std::set<稳定编码> 去重;
        for (const auto* 项 : 字段组) {
            const auto* 值 = std::get_if<稳定编码>(&项->内容);
            if (!值 || !有效(*值) || !去重.insert(*值).second) { 拒绝("知识引用字段载荷或重复组成不合法"); return {}; }
            组.push_back(*值);
        }
        return 组;
    }
    稳定编码 引用(稳定编码 身份, 知识标识 键) {
        const auto 组 = 引用组(身份, 键, 1, 1);
        return 组.empty() ? 稳定编码{} : 组.front();
    }
    template<class T> T 原始值(稳定编码 身份, 知识标识 键) {
        // 单值只保留唯一命中项。仍检查同一结构中的重复、缺失和物理类型。
        const auto* 结构 = 节点(身份);
        if (!结构) return {};
        const auto 目标键 = 知识键(键);
        const 基础字段关系* 唯一 = nullptr;
        for (const auto& 项 : 结构->字段组) {
            if (项.字段节点 != 目标键) continue;
            if (唯一) { 拒绝("知识原始字段基数或物理类型不合法"); return {}; }
            唯一 = &项;
        }
        const auto* 值 = 唯一 ? std::get_if<基础值>(&唯一->内容) : nullptr;
        const auto* 材料 = 值 ? std::get_if<T>(&值->材料) : nullptr;
        if (!材料) { 拒绝("知识原始字段基数或物理类型不合法"); return {}; }
        return *材料;
    }
    template<class T> T 枚举(稳定编码 身份, 知识标识 键, std::int64_t 最大) {
        const auto 值 = 原始值<std::int64_t>(身份, 键);
        if (值 < 1 || 值 > 最大) { 拒绝("保存的知识枚举不合法"); return static_cast<T>(0); }
        return static_cast<T>(值);
    }
    bool 归属(稳定编码 子, 知识标识 键, 稳定编码 父) {
        if (状态 != 知识状态::已完成) return false;
        const auto 反查 = 全局基础数据集.查询字段引用节点结构(子, 知识键(键));
        if (反查.状态 != 基础结构操作状态::已完成) { 拒绝("组成反向完整读取未完成", 基础知识状态(反查.状态)); return false; }
        if (反查.引用字段组.size() != 1 || 反查.来源节点组.size() != 1
            || 反查.引用字段组.front().所属节点 != 父 || 反查.来源节点组.front().节点.编码 != 父) {
            拒绝("知识私有组成没有唯一所属节点"); return false;
        }
        const auto* 已读 = 节点(父);
        if (!已读 || !基础结构相等(*已读, 反查.来源节点组.front())) { 拒绝("组成正反完整结构不一致"); return false; }
        return true;
    }
};

新语言知识来源结果 读取知识来源细节已加锁(稳定编码 来源节点, 知识读取现场& 现场) {
    新语言知识来源结果 结果;
    if (!现场.类型(来源节点, 知识标识::来源类型,
        {知识标识::来源种类, 知识标识::来源语言, 知识标识::来源原文})) {
        结果.状态 = 现场.状态; return 结果;
    }
    新语言知识来源信息 信息{};
    信息.节点 = 来源节点;
    信息.种类 = 现场.枚举<新语言知识来源种类>(来源节点, 知识标识::来源种类, 1);
    信息.语言节点 = 现场.引用(来源节点, 知识标识::来源语言);
    信息.固定原文 = 现场.原始值<std::string>(来源节点, 知识标识::来源原文);
    std::int64_t 标量数 = 0;
    if (现场.状态 != 知识状态::已完成) { 结果.状态 = 现场.状态; return 结果; }
    if (!读取语言信息(信息.语言节点)) {
        现场.拒绝("先天来源语言身份不可读", 知识状态::引用不可读);
        结果.状态 = 现场.状态; return 结果;
    }
    if (!知识来源UTF8有效(信息.固定原文, 标量数)) {
        现场.拒绝("先天来源原文不是完整合法材料");
        结果.状态 = 现场.状态; return 结果;
    }
    if (!现场.节点(信息.语言节点)) { 结果.状态 = 现场.状态; return 结果; }
    结果.状态 = 知识状态::已完成;
    结果.信息 = std::move(信息);
    return 结果;
}
新语言知识来源结果 读取知识来源已加锁(稳定编码 来源节点) {
    知识读取现场 现场;
    return 读取知识来源细节已加锁(来源节点, 现场);
}

新语言子含义映射 读图映射(知识读取现场& 现场,稳定编码 身份,稳定编码 宿主,知识标识 成员键) {
    if(!现场.类型(身份,知识标识::图映射类型,{知识标识::图映射宿主,知识标识::图映射源含义,
        知识标识::图映射源角色,知识标识::图映射目标含义,知识标识::图映射目标角色})
        ||现场.引用(身份,知识标识::图映射宿主)!=宿主||!现场.归属(身份,成员键,宿主))return {};
    return {{现场.原始值<std::int64_t>(身份,知识标识::图映射源含义),现场.原始值<std::int64_t>(身份,知识标识::图映射源角色)},
        {现场.原始值<std::int64_t>(身份,知识标识::图映射目标含义),现场.原始值<std::int64_t>(身份,知识标识::图映射目标角色)}};
}
新语言知识含义图 读含义图(知识读取现场& 现场,稳定编码 目标) {
    新语言知识含义图 图;
    if(现场.原始值<std::int64_t>(目标,知识标识::目标图格式)!=1)现场.拒绝("未知目标图格式");
    图.根含义编号=现场.原始值<std::int64_t>(目标,知识标识::目标图根编号);
    for(auto 身份:现场.引用组(目标,知识标识::目标图成员,1)) {
        新语言图含义节点 节点;
        if(!现场.类型(身份,知识标识::图含义类型,{知识标识::图含义宿主,知识标识::图含义编号,知识标识::图含义操作,
            知识标识::图含义作用域,知识标识::图含义角色,知识标识::图含义参数,知识标识::图含义分支,
            知识标识::图含义确认,知识标识::图含义方向,知识标识::图子边宿主})
            ||现场.引用(身份,知识标识::图含义宿主)!=目标||!现场.归属(身份,知识标识::目标图成员,目标))return 图;
        节点.局部编号=现场.原始值<std::int64_t>(身份,知识标识::图含义编号);
        节点.操作=现场.枚举<新语言知识含义操作>(身份,知识标识::图含义操作,
            static_cast<std::int64_t>(新语言知识含义操作::身份自述));
        节点.作用域=现场.枚举<新语言知识作用域>(身份,知识标识::图含义作用域,4);
        if(!现场.字段(身份,知识键(知识标识::图含义分支)).empty())节点.特征值分支=现场.枚举<新语言知识特征值分支>(身份,知识标识::图含义分支,2);
        if(!现场.字段(身份,知识键(知识标识::图含义确认)).empty())节点.确认范围=现场.枚举<新语言知识确认范围>(身份,知识标识::图含义确认,2);
        if(!现场.字段(身份,知识键(知识标识::图含义方向)).empty())节点.方向=现场.枚举<新语言知识特征方向>(身份,知识标识::图含义方向,2);
        for(auto 角色节点:现场.引用组(身份,知识标识::图含义角色)) {
            if(!现场.类型(角色节点,知识标识::角色类型,{知识标识::图角色宿主,知识标识::角色编号,
                知识标识::角色种类,知识标识::角色数量,知识标识::角色约束})
                ||现场.引用(角色节点,知识标识::图角色宿主)!=身份||!现场.归属(角色节点,知识标识::图含义角色,身份))return 图;
            新语言知识角色定义 角色{};
            角色.局部编号=现场.原始值<std::int64_t>(角色节点,知识标识::角色编号);
            角色.种类=现场.枚举<新语言知识角色种类>(角色节点,知识标识::角色种类,6);
            角色.数量=现场.枚举<新语言知识角色数量>(角色节点,知识标识::角色数量,1);
            const auto 约束=现场.引用(角色节点,知识标识::角色约束);
            if(!现场.类型(约束,知识标识::约束类型,{知识标识::约束角色,知识标识::约束类别})||!现场.归属(约束,知识标识::角色约束,角色节点))return 图;
            新语言知识角色类别约束 条件{现场.原始值<std::int64_t>(约束,知识标识::约束角色),{}};
            for(auto 类别:现场.原始值<std::vector<std::int64_t>>(约束,知识标识::约束类别))条件.允许类别组.push_back(static_cast<新语言知识角色类别>(类别));
            角色.必要约束组.push_back(std::move(条件));节点.角色组.push_back(std::move(角色));
        }
        for(auto 参数节点:现场.引用组(身份,知识标识::图含义参数)) {
            if(!现场.类型(参数节点,知识标识::参数类型,{知识标识::图参数宿主,知识标识::参数名,知识标识::参数角色})
                ||现场.引用(参数节点,知识标识::图参数宿主)!=身份||!现场.归属(参数节点,知识标识::图含义参数,身份))return 图;
            节点.参数组.push_back({现场.枚举<新语言知识参数角色>(参数节点,知识标识::参数名,
                static_cast<std::int64_t>(新语言知识参数角色::后值)),
                现场.原始值<std::int64_t>(参数节点,知识标识::参数角色)});
        }
        // 边以独立节点保存；宿主引用反查，避免把子目标编号当成生产节点编码。
        const auto 边读取=全局基础数据集.查询字段引用节点结构(身份,知识键(知识标识::图子边宿主));
        if(边读取.状态!=基础结构操作状态::已完成){现场.拒绝("图子边读取失败",基础知识状态(边读取.状态));return 图;}
        for(const auto& 边结构:边读取.来源节点组) {
            const auto 边节点=边结构.节点.编码;
            if(!现场.类型(边节点,知识标识::图子边类型,{知识标识::图子边宿主,知识标识::图子边角色,
                知识标识::图子边用途,知识标识::图子边目标编号,知识标识::图子边映射})||现场.引用(边节点,知识标识::图子边宿主)!=身份)return 图;
            新语言子含义边 边{现场.原始值<std::int64_t>(边节点,知识标识::图子边角色),现场.原始值<std::int64_t>(边节点,知识标识::图子边目标编号),
                现场.枚举<新语言子含义用途>(边节点,知识标识::图子边用途,4),{}};
            for(auto 映射:现场.引用组(边节点,知识标识::图子边映射))边.显式映射组.push_back(读图映射(现场,映射,边节点,知识标识::图子边映射));
            节点.子含义组.push_back(std::move(边));
        }
        std::sort(节点.子含义组.begin(),节点.子含义组.end(),[](const auto& 左,const auto& 右){return 左.本节点角色编号<右.本节点角色编号;});
        图.节点组.push_back(std::move(节点));
    }
    std::sort(图.节点组.begin(),图.节点组.end(),[](const auto& 左,const auto& 右){return 左.局部编号<右.局部编号;});
    return 图;
}
新语言知识结果 读取知识结构细节已加锁(稳定编码 知识节点, 知识读取现场& 现场,
    bool 允许子规则 = true) {
    新语言知识结果 结果;
    结果.阶段 = 新语言知识发布阶段::完整读回;
    const auto 返回未完成 = [&]() {
        结果.状态 = 现场.状态;
        结果.诊断说明 = 现场.诊断;
        return 结果;
    };
    if(!现场.活动知识.insert(知识节点).second){现场.拒绝("知识子规则形成环");return 返回未完成();}
    struct 活动知识离域 final {std::set<稳定编码>& 组;稳定编码 节点;~活动知识离域(){组.erase(节点);}} 离域{现场.活动知识,知识节点};
    if (!现场.类型(知识节点, 知识标识::知识类型, {知识标识::核心目标, 知识标识::核心结构})) return 返回未完成();
    新语言知识信息 信息{};
    信息.节点 = 知识节点;
    信息.目标节点 = 现场.引用(知识节点, 知识标识::核心目标);
    信息.结构节点 = 现场.引用(知识节点, 知识标识::核心结构);
    const auto 目标 = 信息.目标节点, 结构 = 信息.结构节点;
    if (!现场.类型(目标, 知识标识::目标类型,
        {知识标识::目标目的, 知识标识::目标角色, 知识标识::目标含义, 知识标识::目标条件,
            知识标识::目标图格式,知识标识::目标图根编号,知识标识::目标图成员})
        || !现场.归属(目标, 知识标识::核心目标, 知识节点)
        || !现场.类型(结构, 知识标识::结构类型,
            {知识标识::结构类别, 知识标识::结构语言, 知识标识::结构项})
        || !现场.归属(结构, 知识标识::核心结构, 知识节点)) return 返回未完成();
    信息.定义.目标.目的 = 现场.枚举<新语言知识表达目的>(目标, 知识标识::目标目的, 4);
    if(!现场.字段(目标,知识键(知识标识::目标图格式)).empty()) {
        for(auto 字段:{知识标识::目标角色,知识标识::目标含义,知识标识::目标条件})
            if(!现场.字段(目标,知识键(字段)).empty())现场.拒绝("图与旧目标布局混写");
        信息.定义.目标.含义图=读含义图(现场,目标);
    }else {
    if(!现场.字段(目标,知识键(知识标识::目标图根编号)).empty()||!现场.字段(目标,知识键(知识标识::目标图成员)).empty())现场.拒绝("图格式缺失");
    (void)现场.引用组(目标, 知识标识::目标条件, 0, 0);
    const auto 角色组 = 现场.引用组(目标, 知识标识::目标角色, 1);
    for (const auto 角色节点 : 角色组) {
        if (!现场.类型(角色节点, 知识标识::角色类型,
            {知识标识::角色编号, 知识标识::角色种类, 知识标识::角色数量, 知识标识::角色约束})
            || !现场.归属(角色节点, 知识标识::目标角色, 目标)) return 返回未完成();
        新语言知识角色定义 角色{};
        角色.局部编号 = 现场.原始值<std::int64_t>(角色节点, 知识标识::角色编号);
        角色.种类 = 现场.枚举<新语言知识角色种类>(角色节点, 知识标识::角色种类,
            static_cast<std::int64_t>(新语言知识角色种类::子含义引用));
        角色.数量 = 现场.枚举<新语言知识角色数量>(角色节点, 知识标识::角色数量, 1);
        const auto 约束节点 = 现场.引用(角色节点, 知识标识::角色约束);
        if (!现场.类型(约束节点, 知识标识::约束类型, {知识标识::约束角色, 知识标识::约束类别})
            || !现场.归属(约束节点, 知识标识::角色约束, 角色节点)) return 返回未完成();
        新语言知识角色类别约束 约束{};
        约束.被约束角色 = 现场.原始值<std::int64_t>(约束节点, 知识标识::约束角色);
        for (auto 值 : 现场.原始值<std::vector<std::int64_t>>(约束节点, 知识标识::约束类别)) {
            if (值 < 1 || 值 > static_cast<std::int64_t>(新语言知识角色类别::查询存在)) {
                现场.拒绝("保存的角色类别枚举不合法"); return 返回未完成();
            }
            约束.允许类别组.push_back(static_cast<新语言知识角色类别>(值));
        }
        角色.必要约束组.push_back(std::move(约束));
        信息.定义.目标.角色组.push_back(std::move(角色));
    }
    std::sort(信息.定义.目标.角色组.begin(), 信息.定义.目标.角色组.end(), [](const auto& 左, const auto& 右) { return 左.局部编号 < 右.局部编号; });
    for (std::size_t i = 0; i < 信息.定义.目标.角色组.size(); ++i)
        if (信息.定义.目标.角色组[i].局部编号 != static_cast<std::int64_t>(i)) { 现场.拒绝("保存的角色编号不连续"); return 返回未完成(); }
    const auto 含义节点 = 现场.引用(目标, 知识标识::目标含义);
    if (!现场.类型(含义节点, 知识标识::含义类型,
        {知识标识::含义编号, 知识标识::含义操作, 知识标识::含义作用域, 知识标识::含义参数,
            知识标识::含义分支, 知识标识::含义子项, 知识标识::含义确认范围})
        || !现场.归属(含义节点, 知识标识::目标含义, 目标)) return 返回未完成();
    新语言知识含义项 含义{};
    含义.局部编号 = 现场.原始值<std::int64_t>(含义节点, 知识标识::含义编号);
    if (含义.局部编号 != 0) { 现场.拒绝("保存的唯一含义编号必须为0"); return 返回未完成(); }
    // 旧目标布局读回上限取枚举末项（组织隶属/下级）；S组织隶属走此路径而非图布局。
    含义.操作 = 现场.枚举<新语言知识含义操作>(含义节点, 知识标识::含义操作,
        static_cast<std::int64_t>(新语言知识含义操作::组织隶属));
    含义.作用域 = 现场.枚举<新语言知识作用域>(含义节点, 知识标识::含义作用域,
        static_cast<std::int64_t>(新语言知识作用域::需求目标范围));
    const auto 分支字段 = 现场.字段(含义节点, 知识键(知识标识::含义分支));
    if (分支字段.size() > 1) { 现场.拒绝("特征分支字段重复"); return 返回未完成(); }
    if (!分支字段.empty()) 含义.特征值分支 = 现场.枚举<新语言知识特征值分支>(含义节点, 知识标识::含义分支, 2);
    const bool 允许空外层参数 = 含义.操作 == 新语言知识含义操作::信息请求
        || 含义.操作 == 新语言知识含义操作::缺口登记;
    for (const auto 参数节点 : 现场.引用组(含义节点, 知识标识::含义参数,
        允许空外层参数 ? 0 : 1, (std::numeric_limits<std::size_t>::max)())) {
        if (!现场.类型(参数节点, 知识标识::参数类型, {知识标识::参数名, 知识标识::参数角色})
            || !现场.归属(参数节点, 知识标识::含义参数, 含义节点)) return 返回未完成();
        含义.参数组.push_back({现场.枚举<新语言知识参数角色>(参数节点, 知识标识::参数名,
            static_cast<std::int64_t>(新语言知识参数角色::下级)),
            现场.原始值<std::int64_t>(参数节点, 知识标识::参数角色)});
    }
    const bool 需要子含义 = 含义.操作 == 新语言知识含义操作::信息请求
        || 含义.操作 == 新语言知识含义操作::需求描述;
    const auto 子项组 = 现场.引用组(含义节点, 知识标识::含义子项, 需要子含义 ? 1 : 0,
        需要子含义 ? 1 : 0);
    const auto 确认组 = 现场.字段(含义节点, 知识键(知识标识::含义确认范围));
    if (含义.操作 == 新语言知识含义操作::信息请求) {
        if (确认组.size() != 1 || 子项组.size() != 1) { 现场.拒绝("信息请求缺少唯一确认范围或子含义"); return 返回未完成(); }
        含义.确认范围 = 现场.枚举<新语言知识确认范围>(含义节点, 知识标识::含义确认范围, 2);
        const auto 子节点 = 子项组.front();
        if (!现场.类型(子节点, 知识标识::含义类型,
            {知识标识::含义编号, 知识标识::含义操作, 知识标识::含义作用域, 知识标识::含义参数,
                知识标识::含义分支})
            || !现场.归属(子节点, 知识标识::含义子项, 含义节点)) return 返回未完成();
        新语言知识被询含义 子{};
        子.局部编号 = 现场.原始值<std::int64_t>(子节点, 知识标识::含义编号);
        子.操作 = 现场.枚举<新语言知识含义操作>(子节点, 知识标识::含义操作,
            static_cast<std::int64_t>(新语言知识含义操作::组织隶属));
        子.作用域 = 现场.枚举<新语言知识作用域>(子节点, 知识标识::含义作用域,
            static_cast<std::int64_t>(新语言知识作用域::需求目标范围));
        const auto 子分支字段 = 现场.字段(子节点, 知识键(知识标识::含义分支));
        if (现场.状态 != 知识状态::已完成) return 返回未完成();
        if (!子分支字段.empty()) 子.特征值分支 = 现场.枚举<新语言知识特征值分支>(子节点, 知识标识::含义分支, 2);
        for (const auto 参数节点 : 现场.引用组(子节点, 知识标识::含义参数, 1, 8)) {
            if (!现场.类型(参数节点, 知识标识::参数类型,
                {知识标识::参数名, 知识标识::参数角色})
                || !现场.归属(参数节点, 知识标识::含义参数, 子节点)) return 返回未完成();
            子.参数组.push_back({现场.枚举<新语言知识参数角色>(参数节点, 知识标识::参数名,
                static_cast<std::int64_t>(新语言知识参数角色::下级)),
                现场.原始值<std::int64_t>(参数节点, 知识标识::参数角色)});
        }
        std::sort(子.参数组.begin(), 子.参数组.end(),
            [](const auto& 左, const auto& 右) { return 左.参数 < 右.参数; });
        含义.被询含义 = std::move(子);
    } else if (含义.操作 == 新语言知识含义操作::需求描述) {
        if (!确认组.empty() || 子项组.size() != 1) {
            现场.拒绝("需求描述须恰有子含义且无确认范围"); return 返回未完成();
        }
        const auto 子节点 = 子项组.front();
        if (!现场.类型(子节点, 知识标识::含义类型,
            {知识标识::含义编号, 知识标识::含义操作, 知识标识::含义作用域, 知识标识::含义参数,
                知识标识::含义分支})
            || !现场.归属(子节点, 知识标识::含义子项, 含义节点)) return 返回未完成();
        新语言知识被询含义 子{};
        子.局部编号 = 现场.原始值<std::int64_t>(子节点, 知识标识::含义编号);
        子.操作 = 现场.枚举<新语言知识含义操作>(子节点, 知识标识::含义操作,
            static_cast<std::int64_t>(新语言知识含义操作::组织隶属));
        子.作用域 = 现场.枚举<新语言知识作用域>(子节点, 知识标识::含义作用域,
            static_cast<std::int64_t>(新语言知识作用域::需求目标范围));
        const auto 子分支字段 = 现场.字段(子节点, 知识键(知识标识::含义分支));
        if (现场.状态 != 知识状态::已完成) return 返回未完成();
        if (!子分支字段.empty()) 子.特征值分支 = 现场.枚举<新语言知识特征值分支>(子节点, 知识标识::含义分支, 2);
        for (const auto 参数节点 : 现场.引用组(子节点, 知识标识::含义参数, 1, 8)) {
            if (!现场.类型(参数节点, 知识标识::参数类型,
                {知识标识::参数名, 知识标识::参数角色})
                || !现场.归属(参数节点, 知识标识::含义参数, 子节点)) return 返回未完成();
            子.参数组.push_back({现场.枚举<新语言知识参数角色>(参数节点, 知识标识::参数名,
                static_cast<std::int64_t>(新语言知识参数角色::下级)),
                现场.原始值<std::int64_t>(参数节点, 知识标识::参数角色)});
        }
        std::sort(子.参数组.begin(), 子.参数组.end(),
            [](const auto& 左, const auto& 右) { return 左.参数 < 右.参数; });
        含义.被询含义 = std::move(子);
    } else if (!确认组.empty() || !子项组.empty()) {
        现场.拒绝("普通含义混入确认范围或子含义"); return 返回未完成();
    }
    std::sort(含义.参数组.begin(), 含义.参数组.end(), [](const auto& 左, const auto& 右) { return 左.参数 < 右.参数; });
    信息.定义.目标.含义组.push_back(std::move(含义));
    }
    信息.定义.结构.类别 = 现场.枚举<新语言知识结构类别>(结构, 知识标识::结构类别, 2);
    信息.定义.结构.语言节点 = 现场.引用(结构, 知识标识::结构语言);
    if (现场.状态 != 知识状态::已完成) return 返回未完成();
    if (!读取语言信息(信息.定义.结构.语言节点) || !现场.节点(信息.定义.结构.语言节点)) { 现场.拒绝("知识语言引用不可读", 知识状态::引用不可读); return 返回未完成(); }
    for (const auto 项节点 : 现场.引用组(结构, 知识标识::结构项, 1)) {
        if (!现场.类型(项节点, 知识标识::项类型,
            {知识标识::项编号, 知识标识::项词, 知识标识::项角色, 知识标识::项方式,
                知识标识::项子知识, 知识标识::项子映射, 知识标识::项指代定义,
                知识标识::图项源含义,知识标识::图项角色,知识标识::图项子知识,知识标识::图项映射,
                知识标识::图项指代概念,知识标识::图项指代名称,知识标识::图项概念前词,知识标识::图项概念后词,知识标识::图项查询词})
            || !现场.归属(项节点, 知识标识::结构项, 结构)) return 返回未完成();
        新语言知识结构项 项{};
        项.局部编号 = 现场.原始值<std::int64_t>(项节点, 知识标识::项编号);
        const auto 固定词 = 现场.字段(项节点, 知识键(知识标识::项词));
        const auto 子规则 = 现场.字段(项节点, 知识键(知识标识::项子知识));
        if(!现场.字段(项节点,知识键(知识标识::图项源含义)).empty()) {
            if(!信息.定义.目标.含义图)现场.拒绝("旧目标含图项");
            for(auto 字段:{知识标识::项词,知识标识::项角色,知识标识::项子知识,知识标识::项子映射,知识标识::项指代定义})
                if(!现场.字段(项节点,知识键(字段)).empty())现场.拒绝("图项与旧项混写");
            新语言局部角色引用 角色{现场.原始值<std::int64_t>(项节点,知识标识::图项源含义),现场.原始值<std::int64_t>(项节点,知识标识::图项角色)};
            if(!现场.字段(项节点,知识键(知识标识::图项子知识)).empty()) {
                if(!现场.字段(项节点,知识键(知识标识::项方式)).empty())现场.拒绝("图子项混角色方式");
                新语言知识图子规则项 子{角色,现场.引用组(项节点,知识标识::图项子知识,1),{}};
                for(auto 映射:现场.引用组(项节点,知识标识::图项映射))子.映射组.push_back(读图映射(现场,映射,项节点,知识标识::图项映射));
                项.载荷=std::move(子);
            }else {
                if(!现场.字段(项节点,知识键(知识标识::图项映射)).empty())现场.拒绝("图角色项混映射");
                新语言知识图角色表达项 表达{角色,现场.枚举<新语言知识表达方式>(项节点,知识标识::项方式,6)};
                const auto 可选引用=[&](知识标识 键)->std::optional<稳定编码>{
                    if(现场.字段(项节点,知识键(键)).empty())return {};
                    return 现场.引用(项节点,键);
                };
                表达.指代概念节点=可选引用(知识标识::图项指代概念);表达.指代名称关系节点=可选引用(知识标识::图项指代名称);
                表达.概念前词条节点=可选引用(知识标识::图项概念前词);表达.概念后词条节点=可选引用(知识标识::图项概念后词);
                表达.查询词条节点=可选引用(知识标识::图项查询词);
                for(auto 端点:{表达.指代概念节点,表达.指代名称关系节点,表达.概念前词条节点,表达.概念后词条节点,表达.查询词条节点})
                    if(端点&&!现场.节点(*端点))return 返回未完成();
                项.载荷=std::move(表达);
            }
        } else if (!固定词.empty()) {
            if (!现场.字段(项节点, 知识键(知识标识::项角色)).empty()
                || !现场.字段(项节点, 知识键(知识标识::项方式)).empty()
                || !子规则.empty() || !现场.字段(项节点, 知识键(知识标识::项子映射)).empty()
                || !现场.字段(项节点, 知识键(知识标识::项指代定义)).empty()) { 现场.拒绝("知识项分支不能同时存在"); return 返回未完成(); }
            项.载荷 = 新语言知识固定词项{现场.引用(项节点, 知识标识::项词)};
        } else if (!子规则.empty()) {
            if (!允许子规则 || !现场.字段(项节点, 知识键(知识标识::项角色)).empty()
                || !现场.字段(项节点, 知识键(知识标识::项方式)).empty()
                || !现场.字段(项节点, 知识键(知识标识::项指代定义)).empty()
                || 子规则.size() != 1) { 现场.拒绝("子规则嵌套或项分支混用"); return 返回未完成(); }
            新语言知识子规则项 子{现场.引用(项节点, 知识标识::项子知识), {}};
            const auto 映射 = 现场.原始值<std::vector<std::int64_t>>(项节点, 知识标识::项子映射);
            if (映射.size() % 2 != 0) { 现场.拒绝("子规则角色映射物理长度不合法"); return 返回未完成(); }
            for (std::size_t i = 0; i < 映射.size(); i += 2) 子.映射组.push_back({映射[i], 映射[i + 1]});
            项.载荷 = std::move(子);
        } else {
            if (!现场.字段(项节点, 知识键(知识标识::项子映射)).empty()) { 现场.拒绝("角色项混入子规则映射"); return 返回未完成(); }
            新语言知识角色表达项 表达{现场.原始值<std::int64_t>(项节点, 知识标识::项角色),
                现场.枚举<新语言知识表达方式>(项节点, 知识标识::项方式, 4)};
            const auto 指代字段 = 现场.字段(项节点, 知识键(知识标识::项指代定义));
            if (表达.方式 == 新语言知识表达方式::已消解指代) {
                if (指代字段.size() != 1) { 现场.拒绝("指代项须有唯一正式定义引用"); return 返回未完成(); }
                表达.指代概念节点 = 现场.引用(项节点, 知识标识::项指代定义);
            } else if (!指代字段.empty()) {
                现场.拒绝("非指代项不能携带指代定义引用"); return 返回未完成();
            }
            项.载荷 = std::move(表达);
        }
        if(!std::holds_alternative<新语言知识图角色表达项>(项.载荷))
            for(auto 键:{知识标识::图项指代概念,知识标识::图项指代名称,知识标识::图项概念前词,知识标识::图项概念后词,知识标识::图项查询词})
                if(!现场.字段(项节点,知识键(键)).empty()){现场.拒绝("非图角色项混入查询材料");return 返回未完成();}
        信息.定义.结构.有序项组.push_back(std::move(项));
    }
    std::sort(信息.定义.结构.有序项组.begin(), 信息.定义.结构.有序项组.end(), [](const auto& 左, const auto& 右) { return 左.局部编号 < 右.局部编号; });
    for (std::size_t i = 0; i < 信息.定义.结构.有序项组.size(); ++i)
        if (信息.定义.结构.有序项组[i].局部编号 != static_cast<std::int64_t>(i)) { 现场.拒绝("保存的结构项编号不连续"); return 返回未完成(); }
    const auto 来源关联 = 全局基础数据集.查询字段引用节点结构(知识节点, 知识键(知识标识::关联知识));
    if (来源关联.状态 != 基础结构操作状态::已完成) { 现场.拒绝("来源关联全组读取未完成", 基础知识状态(来源关联.状态)); return 返回未完成(); }
    for (const auto& 关联 : 来源关联.来源节点组) {
        const auto 身份 = 关联.节点.编码;
        if (!现场.类型(身份, 知识标识::关联类型,
            {知识标识::关联知识, 知识标识::关联来源, 知识标识::关联起始, 知识标识::关联结束})
            || 现场.引用(身份, 知识标识::关联知识) != 知识节点) { 现场.拒绝("来源关联知识端点不一致"); return 返回未完成(); }
        新语言知识来源绑定 绑定{现场.引用(身份, 知识标识::关联来源),
            现场.原始值<std::int64_t>(身份, 知识标识::关联起始), 现场.原始值<std::int64_t>(身份, 知识标识::关联结束)};
        const auto 来源 = 读取知识来源细节已加锁(绑定.来源节点, 现场);
        if (来源.状态 != 知识状态::已完成 || !来源.信息) { 现场.拒绝("知识来源不可读", 来源.状态); return 返回未完成(); }
        std::int64_t 数量 = 0;
        if (!知识来源UTF8有效(来源.信息->固定原文, 数量)
            || 来源.信息->语言节点 != 信息.定义.结构.语言节点 || 绑定.起始标量 < 0
            || 绑定.结束标量 <= 绑定.起始标量 || 绑定.结束标量 > 数量) { 现场.拒绝("来源语言或标量范围不一致"); return 返回未完成(); }
        信息.来源组.push_back(绑定);
    }
    const auto 来源序 = [](const auto& 左, const auto& 右) { return std::tie(左.来源节点, 左.起始标量, 左.结束标量) < std::tie(右.来源节点, 右.起始标量, 右.结束标量); };
    std::sort(信息.来源组.begin(), 信息.来源组.end(), 来源序);
    if (std::adjacent_find(信息.来源组.begin(), 信息.来源组.end()) != 信息.来源组.end()) { 现场.拒绝("保存的来源关联重复"); return 返回未完成(); }
    if (现场.状态 != 知识状态::已完成) return 返回未完成();
    新语言知识定义 定稿;
    std::string 规范化诊断;
    if (规范化知识定义(信息.定义, 定稿, 规范化诊断) != 知识状态::已完成 || 定稿 != 信息.定义) {
        现场.拒绝("保存知识不是合法完整规范化定义"); return 返回未完成();
    }
    for (const auto& 项 : 信息.定义.结构.有序项组) {
        if(const auto* 图子=std::get_if<新语言知识图子规则项>(&项.载荷)) {
            for(auto 子身份:图子->允许子知识组) {
                if(子身份==知识节点){现场.拒绝("图知识不能自引用");return 返回未完成();}
                const auto 子读取=读取知识结构细节已加锁(子身份,现场,true);
                if(子读取.状态!=知识状态::已完成||!子读取.信息||!图子规则相容(信息.定义,*图子,子读取.信息->定义)) {
                    现场.拒绝("图子知识或全限定角色映射不相容");return 返回未完成();
                }
            }
            continue;
        }
        const auto* 子项 = std::get_if<新语言知识子规则项>(&项.载荷);
        if (!子项) continue;
        if (子项->子知识节点 == 知识节点) { 现场.拒绝("子规则不准自引用"); return 返回未完成(); }
        const auto 子读取 = 读取知识结构细节已加锁(子项->子知识节点, 现场, false);
        if (子读取.状态 != 知识状态::已完成 || !子读取.信息) {
            现场.拒绝("子规则完整定义不可读", 子读取.状态); return 返回未完成();
        }
        const auto& 子定义 = 子读取.信息->定义;
        if (!子知识符合归类陈述形状(信息.定义, 子定义)
            || !子规则角色映射完整(信息.定义, *子项, 子定义)) {
            现场.拒绝("子知识定义不相容或角色映射不完整"); return 返回未完成();
        }
    }
    结果.状态 = 知识状态::已完成;
    结果.信息 = std::move(信息);
    结果.阶段 = 新语言知识发布阶段::完成;
    return 结果;
}
新语言知识结果 读取知识结构已加锁(稳定编码 知识节点) {
    知识读取现场 现场;
    return 读取知识结构细节已加锁(知识节点, 现场);
}

} // namespace

namespace {

知识状态 读取语言知识候选已加锁(稳定编码 语言节点, 语言知识候选快照& 快照,
    std::string& 诊断, std::optional<std::size_t> 最大条目数 = std::nullopt) {
    const auto 模式 = 知识模式状态已加锁();
    if (模式 != 知识状态::已完成) { 诊断 = "语言知识schema未完整可用"; return 模式; }
    if (!读取语言信息(语言节点)) { 诊断 = "知识所属语言不可完整读取"; return 知识状态::引用不可读; }
    const auto 结构反查 = 全局基础数据集.查询字段引用节点结构(语言节点, 知识键(知识标识::结构语言));
    if (结构反查.状态 != 基础结构操作状态::已完成) { 诊断 = "知识语言全候选反查未完成"; return 基础知识状态(结构反查.状态); }
    知识读取现场 现场;
    std::set<稳定编码> 核心组;
    for (const auto& 结构 : 结构反查.来源节点组) {
        const auto 核心反查 = 全局基础数据集.查询字段引用节点结构(结构.节点.编码, 知识键(知识标识::核心结构));
        if (核心反查.状态 != 基础结构操作状态::已完成) { 诊断 = "结构所属知识反查未完成"; return 基础知识状态(核心反查.状态); }
        if (核心反查.引用字段组.size() != 1 || 核心反查.来源节点组.size() != 1
            || !核心组.insert(核心反查.来源节点组.front().节点.编码).second) {
            诊断 = "结构未唯一归属一个知识"; return 知识状态::内部不一致;
        }
    }
    // 反查本身返回完整身份组；在读取任一完整定义前拒绝超额请求，
    // 不把前缀候选伪装为该语言的全部知识。
    if (最大条目数 && 核心组.size() > *最大条目数) {
        诊断 = "语言知识候选数量超过请求额度";
        return 知识状态::额度不足;
    }
    语言知识候选快照 候选;
    for (const auto 核心 : 核心组) {
        const auto 读取 = 读取知识结构细节已加锁(核心, 现场);
        if (读取.状态 != 知识状态::已完成 || !读取.信息) { 诊断 = 读取.诊断说明; return 读取.状态; }
        if (读取.信息->定义.结构.语言节点 != 语言节点) { 诊断 = "候选结构语言端点不一致"; return 知识状态::内部不一致; }
        for (const auto& 已有 : 候选.信息组)
            if (已有.定义 == 读取.信息->定义) { 诊断 = "同规范化定义存在多个知识身份"; return 知识状态::内部不一致; }
        候选.信息组.push_back(*读取.信息);
    }
    if (!现场.节点(语言节点)) { 诊断 = 现场.诊断; return 现场.状态; }
    候选.结构组 = std::move(现场.结构组);
    快照 = std::move(候选);
    return 知识状态::已完成;
}

std::vector<稳定编码> 收集知识固定词(const 语言知识候选快照& 快照, const 新语言知识定义* 请求定义 = nullptr) {
    std::set<稳定编码> 词组;
    const auto 收集 = [&](const 新语言知识定义& 定义) {
        for (const auto& 项 : 定义.结构.有序项组) {
            if (const auto* 词 = std::get_if<新语言知识固定词项>(&项.载荷)) 词组.insert(词->词条节点);
            if(const auto* 表达=std::get_if<新语言知识图角色表达项>(&项.载荷))
                for(auto 词:{表达->概念前词条节点,表达->概念后词条节点,表达->查询词条节点})if(词)词组.insert(*词);
        }
    };
    for (const auto& 项 : 快照.信息组) 收集(项.定义);
    if (请求定义) 收集(*请求定义);
    return {词组.begin(), 词组.end()};
}

std::vector<稳定编码> 收集知识指代定义(const 语言知识候选快照& 快照,
    const 新语言知识定义* 请求定义 = nullptr) {
    std::set<稳定编码> 身份组;
    const auto 收集 = [&](const 新语言知识定义& 定义) {
        for (const auto& 项 : 定义.结构.有序项组) {
            if (const auto* 表达 = std::get_if<新语言知识角色表达项>(&项.载荷);
                表达 && 表达->指代概念节点) 身份组.insert(*表达->指代概念节点);
            if(const auto* 表达=std::get_if<新语言知识图角色表达项>(&项.载荷);表达&&表达->指代概念节点)身份组.insert(*表达->指代概念节点);
        }
    };
    for (const auto& 项 : 快照.信息组) 收集(项.定义);
    if (请求定义) 收集(*请求定义);
    return {身份组.begin(), 身份组.end()};
}

知识状态 读取知识指代端点快照(const std::vector<稳定编码>& 身份组,
    const 概念_存在类& 存在概念服务, 语言知识指代端点快照& 快照,
    std::string& 诊断) {
    语言知识指代端点快照 本次;
    for (const auto 身份 : 身份组) {
        const auto 读取 = 存在概念服务.获取指代概念(身份);
        if (读取.状态 != 指代概念查询状态::已找到 || !读取.信息) {
            诊断 = "指代定义正式端点不可完整读取";
            return 读取.状态 == 指代概念查询状态::资源失败 ? 知识状态::工程未完成
                : 读取.状态 == 指代概念查询状态::结构不一致 ? 知识状态::内部不一致
                : 知识状态::引用不可读;
        }
        if (!是作用域说话者定义(读取.信息->定义)&&!是作用域受话者定义(读取.信息->定义)
            && !(读取.信息->定义.规则==指代声明规则::作用域第三方
                &&读取.信息->定义.目标范围==指代目标范围::单个已登记强类型信息节点)) {
            诊断 = "指代定义不符合已支持的作用域规则";
            return 知识状态::引用不可读;
        }
        本次.emplace(身份, *读取.信息);
    }
    快照 = std::move(本次);
    return 知识状态::已完成;
}

知识状态 核图指代端点定义(const 语言知识候选快照& 知识,
    const 新语言知识定义* 请求定义,const 语言知识指代端点快照& 指代,
    std::string& 诊断) {
    const auto 核=[&](const 新语言知识定义& 定义) {
        for(const auto& 项:定义.结构.有序项组) {
            const auto* 表达=std::get_if<新语言知识图角色表达项>(&项.载荷);
            if(!表达||表达->方式!=新语言知识表达方式::已消解指代)continue;
            const auto p=表达->指代概念节点 ? 指代.find(*表达->指代概念节点) : 指代.end();
            // 图知识的已消解指代：作用域受话者（你）或作用域说话者（我，“Y要X”最小需求句式的主体）。
            if (p == 指代.end()) return false;
            const auto& 图 = *定义.目标.含义图;
            const auto 节点 = std::ranges::find(图.节点组, 表达->角色.含义编号, &新语言图含义节点::局部编号);
            if (节点 == 图.节点组.end()) return false;
            if (节点->操作 == 新语言知识含义操作::身份自述) {
                if (!是作用域说话者定义(p->second.定义)) return false;
            } else if (!是作用域受话者定义(p->second.定义) && !是作用域说话者定义(p->second.定义)) {
                return false;
            }
        }
        return true;
    };
    for(const auto& 项:知识.信息组)if(!核(项.定义)) {
        诊断="行动请求图指代必须引用正式作用域受话者定义";return 知识状态::引用不可读;
    }
    if(请求定义&&!核(*请求定义)) {
        诊断="请求图指代不是正式作用域受话者定义";return 知识状态::输入拒绝;
    }
    return 知识状态::已完成;
}

知识状态 复核知识指代端点快照(const 语言知识指代端点快照& 原快照,
    const 概念_存在类& 存在概念服务, std::string& 诊断) {
    for (const auto& [身份, 原信息] : 原快照) {
        const auto 当前 = 存在概念服务.获取指代概念(身份);
        if (当前.状态 == 指代概念查询状态::资源失败) {
            诊断 = "指代定义复读资源失败"; return 知识状态::工程未完成;
        }
        if (当前.状态 != 指代概念查询状态::已找到 || !当前.信息
            || *当前.信息 != 原信息) {
            诊断 = "指代定义正式端点读取漂移"; return 知识状态::读取漂移;
        }
    }
    return 知识状态::已完成;
}

知识状态 读取知识词端点快照(const std::vector<稳定编码>& 词条组, 稳定编码 语言节点,
    const 新_词类& 词服务, std::vector<语言知识词端点快照>& 快照组, std::string& 诊断) {
    std::vector<语言知识词端点快照> 候选;
    for (const auto 词条 : 词条组) {
        const auto 前 = 词服务.获取词条(词条);
        if (前.状态 != 新词条查询状态::已找到 || !前.信息) {
            诊断 = "固定词正式端点未完整读取";
            return 前.状态 == 新词条查询状态::资源失败 ? 知识状态::工程未完成
                : (前.状态 == 新词条查询状态::结构不一致 ? 知识状态::内部不一致 : 知识状态::引用不可读);
        }
        if (前.信息->语言节点 != 语言节点) {
            诊断 = "固定词语言或规范化合同不相容"; return 知识状态::输入拒绝;
        }
        const auto 基础 = 全局基础数据集.查询完整节点结构(词条);
        if (基础.状态 != 基础结构操作状态::已完成) { 诊断 = "固定词基础结构未完整读取"; return 基础知识状态(基础.状态); }
        if (!基础.结构 || 基础.结构->节点.编码 != 词条) { 诊断 = "固定词基础身份不一致"; return 知识状态::内部不一致; }
        const auto 后 = 词服务.获取词条(词条);
        if (后.状态 != 新词条查询状态::已找到 || !后.信息) {
            诊断 = "固定词正式端点复读未完成";
            return 后.状态 == 新词条查询状态::资源失败 ? 知识状态::工程未完成
                : (后.状态 == 新词条查询状态::结构不一致 ? 知识状态::内部不一致 : 知识状态::引用不可读);
        }
        if (*前.信息 != *后.信息) { 诊断 = "固定词正式信息读取漂移"; return 知识状态::读取漂移; }
        候选.push_back({*后.信息, *基础.结构});
    }
    快照组 = std::move(候选);
    return 知识状态::已完成;
}
知识状态 复核知识准备已加锁(稳定编码 语言节点, const 语言知识候选快照& 原快照,
    const std::vector<语言知识词端点快照>& 词快照组, 语言知识候选快照& 当前快照,
    std::string& 诊断, std::optional<std::size_t> 最大条目数 = std::nullopt) {
    auto 状态 = 读取语言知识候选已加锁(语言节点, 当前快照, 诊断, 最大条目数);
    if (状态 != 知识状态::已完成) return 状态;
    bool 相等 = 原快照.信息组.size() == 当前快照.信息组.size()
        && 原快照.结构组.size() == 当前快照.结构组.size();
    if (相等) {
        相等 = std::equal(原快照.信息组.begin(), 原快照.信息组.end(), 当前快照.信息组.begin(), 知识信息相等)
            && std::equal(原快照.结构组.begin(), 原快照.结构组.end(), 当前快照.结构组.begin(),
                [](const auto& 左, const auto& 右) { return 左.first == 右.first && 基础结构相等(左.second, 右.second); });
    }
    if (!相等) { 诊断 = "知识全候选范围、定义或来源读取漂移"; return 知识状态::读取漂移; }
    for (const auto& 词 : 词快照组) {
        const auto 当前 = 全局基础数据集.查询完整节点结构(词.信息.节点);
        if (当前.状态 != 基础结构操作状态::已完成) { 诊断 = "固定词最终结构复核未完成"; return 基础知识状态(当前.状态); }
        if (!当前.结构 || !基础结构相等(*当前.结构, 词.结构)) { 诊断 = "固定词完整基础结构读取漂移"; return 知识状态::读取漂移; }
    }
    return 知识状态::已完成;
}

} // namespace

新语言知识状态 新_语言类::初始化语言知识结构() {
    std::lock_guard 锁(新语言互斥);
    const auto 当前 = 知识模式状态已加锁();
    if (当前 != 知识状态::尚未初始化) return 当前;
    if (!结构仍存在()) return 知识状态::尚未初始化;
    try {
        return 结构键内部::绑定字段键(全局基础数据集, 语言知识结构键)
            ? 知识状态::已完成 : 知识状态::内部不一致;
    } catch (const std::bad_alloc&) { return 知识状态::工程未完成; }
      catch (const std::length_error&) { return 知识状态::工程未完成; }
}

新语言知识来源结果 新_语言类::获取知识先天来源(稳定编码 来源节点) const {
    新语言知识来源结果 结果;
    if (!有效(来源节点)) return 结果;
    std::lock_guard 锁(新语言互斥);
    结果.状态 = 知识模式状态已加锁();
    if (结果.状态 != 知识状态::已完成) return 结果;
    const auto 存在 = 全局基础数据集.查询完整节点结构(来源节点);
    if (存在.状态 != 基础结构操作状态::已完成) {
        结果.状态 = 存在.状态 == 基础结构操作状态::节点不存在 ? 知识状态::未找到 : 基础知识状态(存在.状态);
        return 结果;
    }
    return 读取知识来源已加锁(来源节点);
}

新语言知识来源保护结果 新_语言类::读取知识先天来源保护(稳定编码 来源节点) const {
    using S = 新语言知识来源保护状态;
    try {
        if (!有效(来源节点)) return {};
        std::lock_guard 锁(新语言互斥);
        if (std::all_of(知识句柄.begin(), 知识句柄.end(), [](auto 值) { return !有效(值); }))
            return {S::尚未初始化, {}, {}, {}};
        const auto 源读 = 全局基础数据集.查询完整节点结构(来源节点);
        if (源读.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}, {}, {}};
        if (源读.状态 == 基础结构操作状态::节点不存在) return {S::来源不存在, {}, {}, {}};
        if (源读.状态 != 基础结构操作状态::已完成 || !源读.结构)
            throw std::logic_error("language source identity read failed");
        知识读取现场 现场;
        现场.结构组.emplace(来源节点, *源读.结构);
        // 模式核验依赖也必须保留；不能只保护来源这一单节点。
        for (const auto 键 : 知识句柄) {
            if (!有效(键)) throw std::logic_error("language source schema incomplete");
            if (!现场.节点(键)) break;
        }
        if (现场.状态 == 知识状态::工程未完成) return {S::资源失败, {}, {}, {}};
        if (现场.状态 != 知识状态::已完成)
            throw std::logic_error("language source schema unreadable");
        const auto 模式 = 知识模式状态已加锁();
        if (模式 == 知识状态::工程未完成) return {S::资源失败, {}, {}, {}};
        if (模式 != 知识状态::已完成) throw std::logic_error("language source schema corrupt");
        const auto 来源 = 读取知识来源细节已加锁(来源节点, 现场);
        if (来源.状态 == 知识状态::工程未完成) return {S::资源失败, {}, {}, {}};
        if (来源.状态 != 知识状态::已完成 || !来源.信息)
            throw std::logic_error("language source content corrupt");
        const auto 语言 = 读取语言信息(来源.信息->语言节点);
        if (!语言) throw std::logic_error("language source language identity corrupt");
        for (const auto 节点 : {自然语言组织根节点, 语言组织根节点, 节点类型字段,
                 自然语言组织根类型, 语言组织根类型, 语言节点类型, 语言登记键字段, 创建来源字段})
            if (!现场.节点(节点)) break;
        if (语言->创建来源节点) (void)现场.节点(*语言->创建来源节点);
        if (现场.状态 == 知识状态::工程未完成) return {S::资源失败, {}, {}, {}};
        if (现场.状态 != 知识状态::已完成)
            throw std::logic_error("language source endpoint closure corrupt");
        std::vector<稳定编码> 节点组;
        for (const auto& [节点, _] : 现场.结构组) 节点组.push_back(节点);
        const auto 联合 = 全局基础数据集.查询节点组完整结构(节点组);
        if (联合.状态 == 基础结构操作状态::资源失败) return {S::资源失败, {}, {}, {}};
        if (联合.状态 != 基础结构操作状态::已完成 || 联合.节点组.size() != 节点组.size())
            throw std::logic_error("language source complete protection read failed");
        新语言知识来源保护结果 结果{S::已读取, 来源.信息, 语言, {}};
        for (const auto& 项 : 联合.节点组) {
            if (!项.快照 || !基础结构相等(现场.结构组.at(项.查询节点), 项.快照->结构))
                return {S::前提已变化, {}, {}, {}};
            结果.完整保护.push_back(*项.快照);
        }
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败, {}, {}, {}}; }
    catch (const std::length_error&) { return {S::资源失败, {}, {}, {}}; }
}

新语言知识来源结果 新_语言类::查询知识先天来源(const 新语言知识来源请求& 请求) const {
    新语言知识来源结果 结果;
    std::int64_t 标量数 = 0;
    if (请求.种类 != 新语言知识来源种类::经确认先天定义 || !有效(请求.语言节点)
        || !知识来源UTF8有效(请求.固定原文, 标量数)) return 结果;
    std::lock_guard 锁(新语言互斥);
    结果.状态 = 知识模式状态已加锁();
    if (结果.状态 != 知识状态::已完成) return 结果;
    if (!读取语言信息(请求.语言节点)) { 结果.状态 = 知识状态::引用不可读; return 结果; }
    const auto 全组 = 全局基础数据集.查询字段引用节点结构(请求.语言节点, 知识键(知识标识::来源语言));
    if (全组.状态 != 基础结构操作状态::已完成) { 结果.状态 = 基础知识状态(全组.状态); return 结果; }
    std::optional<新语言知识来源信息> 匹配;
    for (const auto& 来源 : 全组.来源节点组) {
        const auto 读取 = 读取知识来源已加锁(来源.节点.编码);
        if (读取.状态 != 知识状态::已完成 || !读取.信息) { 结果.状态 = 读取.状态; return 结果; }
        if (读取.信息->种类 == 请求.种类 && 读取.信息->语言节点 == 请求.语言节点 && 读取.信息->固定原文 == 请求.固定原文) {
            if (匹配) { 结果.状态 = 知识状态::内部不一致; return 结果; }
            匹配 = *读取.信息;
        }
    }
    结果.状态 = 匹配 ? 知识状态::已完成 : 知识状态::未找到;
    结果.信息 = std::move(匹配);
    return 结果;
}

新语言知识来源结果 新_语言类::建立或取得知识先天来源(const 新语言知识来源请求& 请求) {
    新语言知识来源结果 结果;
    std::int64_t 标量数 = 0;
    if (请求.种类 != 新语言知识来源种类::经确认先天定义 || !有效(请求.语言节点)
        || !知识来源UTF8有效(请求.固定原文, 标量数)) return 结果;
    std::lock_guard 锁(新语言互斥);
    结果.状态 = 知识模式状态已加锁();
    if (结果.状态 != 知识状态::已完成) return 结果;
    if (!读取语言信息(请求.语言节点)) { 结果.状态 = 知识状态::引用不可读; return 结果; }
    const auto 全组 = 全局基础数据集.查询字段引用节点结构(请求.语言节点, 知识键(知识标识::来源语言));
    if (全组.状态 != 基础结构操作状态::已完成) { 结果.状态 = 基础知识状态(全组.状态); return 结果; }
    std::optional<新语言知识来源信息> 匹配;
    for (const auto& 来源 : 全组.来源节点组) {
        const auto 读取 = 读取知识来源已加锁(来源.节点.编码);
        if (读取.状态 != 知识状态::已完成 || !读取.信息) { 结果.状态 = 读取.状态; return 结果; }
        if (读取.信息->种类 == 请求.种类 && 读取.信息->语言节点 == 请求.语言节点 && 读取.信息->固定原文 == 请求.固定原文) {
            if (匹配) { 结果.状态 = 知识状态::内部不一致; return 结果; }
            匹配 = *读取.信息;
        }
    }
    if (匹配) { 结果.信息 = std::move(匹配); 结果.发布种类 = 新语言知识发布种类::已复用; 结果.状态 = 知识状态::已完成; return 结果; }
    const auto 发布 = 全局基础数据集.原子建立节点组({{{
        {节点类型字段, 知识键(知识标识::来源类型)},
        {知识键(知识标识::来源种类), 基础值{static_cast<std::int64_t>(请求.种类)}},
        {知识键(知识标识::来源语言), 请求.语言节点}, {知识键(知识标识::来源原文), 基础值{请求.固定原文}}}}});
    if (发布.状态 != 基础结构操作状态::已完成) { 结果.状态 = 基础知识状态(发布.状态); return 结果; }
    if (发布.节点组.size() != 1) { 结果.状态 = 知识状态::内部不一致; return 结果; }
    结果 = 读取知识来源已加锁(发布.节点组.front());
    if (结果.状态 == 知识状态::已完成) 结果.发布种类 = 新语言知识发布种类::已建立;
    return 结果;
}

namespace {

新语言知识结果 读取知识请求(const 新语言知识定义* 定义, std::optional<稳定编码> 指定,
    const 新_词类& 词服务, const 概念_存在类& 存在概念服务) {
    新语言知识结果 结果;
    结果.阶段 = 新语言知识发布阶段::完整读回;
    稳定编码 语言节点{};
    语言知识候选快照 原快照;
    {
        std::lock_guard 锁(新语言互斥);
        结果.状态 = 知识模式状态已加锁();
        if (结果.状态 != 知识状态::已完成) return 结果;
        if (指定) {
            const auto 存在 = 全局基础数据集.查询完整节点结构(*指定);
            if (存在.状态 != 基础结构操作状态::已完成) {
                结果.状态 = 存在.状态 == 基础结构操作状态::节点不存在 ? 知识状态::未找到 : 基础知识状态(存在.状态);
                return 结果;
            }
            const auto 读取 = 读取知识结构已加锁(*指定);
            if (读取.状态 != 知识状态::已完成 || !读取.信息) return 读取;
            语言节点 = 读取.信息->定义.结构.语言节点;
        } else {
            if (!定义) throw std::logic_error("知识读取请求缺少固定身份或定义");
            语言节点 = 定义->结构.语言节点;
        }
        结果.状态 = 读取语言知识候选已加锁(语言节点, 原快照, 结果.诊断说明);
        if (结果.状态 != 知识状态::已完成) return 结果;
    }
    std::vector<语言知识词端点快照> 词快照;
    结果.状态 = 读取知识词端点快照(收集知识固定词(原快照, 定义), 语言节点, 词服务, 词快照, 结果.诊断说明);
    if (结果.状态 != 知识状态::已完成) return 结果;
    语言知识指代端点快照 指代快照;
    结果.状态 = 读取知识指代端点快照(收集知识指代定义(原快照, 定义),
        存在概念服务, 指代快照, 结果.诊断说明);
    if (结果.状态 != 知识状态::已完成) return 结果;
    结果.状态=核图指代端点定义(原快照,定义,指代快照,结果.诊断说明);
    if(结果.状态!=知识状态::已完成)return 结果;
    结果.状态 = 复核知识指代端点快照(指代快照, 存在概念服务, 结果.诊断说明);
    if (结果.状态 != 知识状态::已完成) return 结果;
    std::unique_lock 锁(新语言互斥);
    语言知识候选快照 当前快照;
    结果.状态 = 复核知识准备已加锁(语言节点, 原快照, 词快照, 当前快照, 结果.诊断说明);
    if (结果.状态 != 知识状态::已完成) return 结果;
    for (const auto& 信息 : 当前快照.信息组) {
        if ((指定 && 信息.节点 == *指定) || (!指定 && 信息.定义 == *定义)) {
            if (结果.信息) { 结果.信息.reset(); 结果.状态 = 知识状态::内部不一致; 结果.诊断说明 = "知识读取具有重复完整匹配"; return 结果; }
            结果.信息 = 信息;
        }
    }
    结果.状态 = 结果.信息 ? 知识状态::已完成 : 知识状态::未找到;
    if (结果.信息) 结果.阶段 = 新语言知识发布阶段::完成;
    锁.unlock();
    const auto 端点状态 = 复核知识指代端点快照(指代快照, 存在概念服务, 结果.诊断说明);
    if (端点状态 != 知识状态::已完成) {
        结果.状态 = 端点状态;
        结果.信息.reset();
        结果.阶段 = 新语言知识发布阶段::完整读回;
    }
    return 结果;
}

} // namespace

新语言知识结果 新_语言类::查询语言知识(const 新语言知识定义& 定义,
    const 新_词类& 词服务, const 概念_存在类& 存在概念服务) const {
    新语言知识结果 结果;
    新语言知识定义 定稿;
    结果.状态 = 规范化知识定义(定义, 定稿, 结果.诊断说明);
    if (结果.状态 != 知识状态::已完成) return 结果;
    return 读取知识请求(&定稿, std::nullopt, 词服务, 存在概念服务);
}

新语言知识结果 新_语言类::获取语言知识(稳定编码 知识节点,
    const 新_词类& 词服务, const 概念_存在类& 存在概念服务) const {
    if (!有效(知识节点)) return {};
    return 读取知识请求(nullptr, 知识节点, 词服务, 存在概念服务);
}

新语言知识候选列表结果 新_语言类::枚举语言知识候选(
    稳定编码 语言节点, std::size_t 最大条目数,
    const 新_词类& 词服务, const 概念_存在类& 存在概念服务) const {
    新语言知识候选列表结果 结果;
    if (!有效(语言节点) || 最大条目数 == 0) return 结果;
    语言知识候选快照 原快照;
    std::string 诊断;
    {
        std::lock_guard 锁(新语言互斥);
        结果.状态 = 读取语言知识候选已加锁(
            语言节点, 原快照, 诊断, 最大条目数);
        if (结果.状态 != 知识状态::已完成) return 结果;
    }
    std::vector<语言知识词端点快照> 词快照;
    结果.状态 = 读取知识词端点快照(
        收集知识固定词(原快照), 语言节点, 词服务, 词快照, 诊断);
    if (结果.状态 != 知识状态::已完成) return 结果;
    语言知识指代端点快照 指代快照;
    结果.状态 = 读取知识指代端点快照(收集知识指代定义(原快照),
        存在概念服务, 指代快照, 诊断);
    if (结果.状态 != 知识状态::已完成) return 结果;
    结果.状态=核图指代端点定义(原快照,nullptr,指代快照,诊断);
    if(结果.状态!=知识状态::已完成)return 结果;
    结果.状态 = 复核知识指代端点快照(指代快照, 存在概念服务, 诊断);
    if (结果.状态 != 知识状态::已完成) return 结果;
    std::unique_lock 锁(新语言互斥);
    语言知识候选快照 当前快照;
    结果.状态 = 复核知识准备已加锁(
        语言节点, 原快照, 词快照, 当前快照, 诊断, 最大条目数);
    if (结果.状态 != 知识状态::已完成) return 结果;
    std::sort(当前快照.信息组.begin(), 当前快照.信息组.end(),
        [](const auto& 左, const auto& 右) { return 左.节点 < 右.节点; });
    结果.信息组 = std::move(当前快照.信息组);
    锁.unlock();
    结果.状态 = 复核知识指代端点快照(指代快照, 存在概念服务, 诊断);
    if (结果.状态 != 知识状态::已完成) 结果.信息组.clear();
    return 结果;
}

新语言知识缺口结果 新_语言类::建立或取得语言知识缺口(
    稳定编码 语言节点, const 新语言知识缺口定义& 定义,
    const std::string& 种子版本, const 新_词类& 词服务) {
    新语言知识缺口结果 结果;
    (void)词服务;
    if (!有效(语言节点) || !严格UTF8字节串有效(种子版本)
        || !严格UTF8字节串有效(定义.标签)
        || static_cast<std::uint8_t>(定义.编号) < 1
        || static_cast<std::uint8_t>(定义.编号) > 14)
        return 结果;
    for (const auto& 词面 : 定义.提示词面组)
        if (!严格UTF8字节串有效(词面)) return 结果;
    std::lock_guard 锁(新语言互斥);
    结果.状态 = 知识模式状态已加锁();
    if (结果.状态 != 知识状态::已完成) return 结果;
    if (!读取语言信息(语言节点)) { 结果.状态 = 知识状态::引用不可读; return 结果; }
    const auto 全组 = 全局基础数据集.查询字段引用节点结构(
        语言节点, 知识键(知识标识::缺口语言));
    if (全组.状态 != 基础结构操作状态::已完成) {
        结果.状态 = 基础知识状态(全组.状态); return 结果;
    }
    std::optional<新语言知识缺口信息> 匹配;
    for (const auto& 来源 : 全组.来源节点组) {
        知识读取现场 现场;
        if (!现场.类型(来源.节点.编码, 知识标识::缺口类型,
            {知识标识::缺口语言, 知识标识::缺口编号, 知识标识::缺口标签,
                知识标识::缺口词面, 知识标识::缺口版本})) {
            结果.状态 = 现场.状态; return 结果;
        }
        新语言知识缺口信息 信息{};
        信息.节点 = 来源.节点.编码;
        信息.语言节点 = 现场.引用(信息.节点, 知识标识::缺口语言);
        if (信息.语言节点 != 语言节点) {
            结果.状态 = 知识状态::内部不一致; return 结果;
        }
        信息.定义.编号 = 现场.枚举<新语言知识缺口编号>(
            信息.节点, 知识标识::缺口编号, 14);
        信息.定义.标签 = 现场.原始值<std::string>(信息.节点, 知识标识::缺口标签);
        信息.种子版本 = 现场.原始值<std::string>(信息.节点, 知识标识::缺口版本);
        for (const auto* 项 : 现场.字段(信息.节点, 知识键(知识标识::缺口词面))) {
            const auto* 值 = std::get_if<基础值>(&项->内容);
            const auto* 文本 = 值 ? std::get_if<std::string>(&值->材料) : nullptr;
            if (!文本) { 结果.状态 = 知识状态::内部不一致; return 结果; }
            信息.定义.提示词面组.push_back(*文本);
        }
        if (现场.状态 != 知识状态::已完成) { 结果.状态 = 现场.状态; return 结果; }
        if (信息.定义.编号 == 定义.编号 && 信息.种子版本 == 种子版本) {
            if (匹配) { 结果.状态 = 知识状态::内部不一致; return 结果; }
            匹配 = std::move(信息);
        }
    }
    if (匹配) {
        if (匹配->定义.标签 != 定义.标签
            || 匹配->定义.提示词面组 != 定义.提示词面组) {
            结果.状态 = 知识状态::内部不一致;
            return 结果;
        }
        结果.信息 = std::move(匹配);
        结果.发布种类 = 新语言知识发布种类::已复用;
        结果.状态 = 知识状态::已完成;
        return 结果;
    }
    基础组内新节点 节点{{{节点类型字段, 知识键(知识标识::缺口类型)},
        {知识键(知识标识::缺口语言), 语言节点},
        {知识键(知识标识::缺口编号), 基础值{static_cast<std::int64_t>(定义.编号)}},
        {知识键(知识标识::缺口标签), 基础值{定义.标签}},
        {知识键(知识标识::缺口版本), 基础值{种子版本}}}};
    for (const auto& 词面 : 定义.提示词面组)
        节点.字段组.push_back({知识键(知识标识::缺口词面), 基础值{词面}});
    const auto 发布 = 全局基础数据集.原子建立节点组({节点});
    if (发布.状态 != 基础结构操作状态::已完成) {
        结果.状态 = 基础知识状态(发布.状态); return 结果;
    }
    if (发布.节点组.size() != 1 || !有效(发布.节点组.front())) {
        结果.状态 = 知识状态::内部不一致; return 结果;
    }
    新语言知识缺口信息 信息{};
    信息.节点 = 发布.节点组.front();
    信息.语言节点 = 语言节点;
    信息.定义 = 定义;
    信息.种子版本 = 种子版本;
    结果.信息 = std::move(信息);
    结果.发布种类 = 新语言知识发布种类::已建立;
    结果.状态 = 知识状态::已完成;
    return 结果;
}

新语言知识缺口结果 新_语言类::获取语言知识缺口(稳定编码 缺口节点) const {
    新语言知识缺口结果 结果;
    if (!有效(缺口节点)) return 结果;
    std::lock_guard 锁(新语言互斥);
    结果.状态 = 知识模式状态已加锁();
    if (结果.状态 != 知识状态::已完成) return 结果;
    知识读取现场 现场;
    if (!现场.类型(缺口节点, 知识标识::缺口类型,
        {知识标识::缺口语言, 知识标识::缺口编号, 知识标识::缺口标签,
            知识标识::缺口词面, 知识标识::缺口版本})) {
        结果.状态 = 现场.状态 == 知识状态::已完成
            ? 知识状态::未找到 : 现场.状态;
        return 结果;
    }
    新语言知识缺口信息 信息{};
    信息.节点 = 缺口节点;
    信息.语言节点 = 现场.引用(缺口节点, 知识标识::缺口语言);
    if (!有效(信息.语言节点)) {
        结果.状态 = 知识状态::内部不一致; return 结果;
    }
    信息.定义.编号 = 现场.枚举<新语言知识缺口编号>(缺口节点, 知识标识::缺口编号, 14);
    信息.定义.标签 = 现场.原始值<std::string>(缺口节点, 知识标识::缺口标签);
    信息.种子版本 = 现场.原始值<std::string>(缺口节点, 知识标识::缺口版本);
    for (const auto* 项 : 现场.字段(缺口节点, 知识键(知识标识::缺口词面))) {
        const auto* 值 = std::get_if<基础值>(&项->内容);
        const auto* 文本 = 值 ? std::get_if<std::string>(&值->材料) : nullptr;
        if (!文本) { 结果.状态 = 知识状态::内部不一致; return 结果; }
        信息.定义.提示词面组.push_back(*文本);
    }
    if (现场.状态 != 知识状态::已完成) { 结果.状态 = 现场.状态; return 结果; }
    结果.信息 = std::move(信息);
    结果.状态 = 知识状态::已完成;
    return 结果;
}

新语言知识缺口列表结果 新_语言类::枚举语言知识缺口(
    稳定编码 语言节点, std::size_t 最大条目数) const {
    新语言知识缺口列表结果 结果;
    if (!有效(语言节点) || 最大条目数 == 0) return 结果;
    std::lock_guard 锁(新语言互斥);
    结果.状态 = 知识模式状态已加锁();
    if (结果.状态 != 知识状态::已完成) return 结果;
    if (!读取语言信息(语言节点)) { 结果.状态 = 知识状态::引用不可读; return 结果; }
    const auto 全组 = 全局基础数据集.查询字段引用节点结构(
        语言节点, 知识键(知识标识::缺口语言));
    if (全组.状态 != 基础结构操作状态::已完成) {
        结果.状态 = 基础知识状态(全组.状态); return 结果;
    }
    for (const auto& 来源 : 全组.来源节点组) {
        if (结果.信息组.size() >= 最大条目数) {
            结果.状态 = 知识状态::工程未完成;
            结果.信息组.clear(); return 结果;
        }
        知识读取现场 现场;
        if (!现场.类型(来源.节点.编码, 知识标识::缺口类型,
            {知识标识::缺口语言, 知识标识::缺口编号, 知识标识::缺口标签,
                知识标识::缺口词面, 知识标识::缺口版本})) {
            结果.状态 = 现场.状态; 结果.信息组.clear(); return 结果;
        }
        新语言知识缺口信息 信息{};
        信息.节点 = 来源.节点.编码;
        信息.语言节点 = 现场.引用(信息.节点, 知识标识::缺口语言);
        if (信息.语言节点 != 语言节点) {
            结果.状态 = 知识状态::内部不一致; 结果.信息组.clear(); return 结果;
        }
        信息.定义.编号 = 现场.枚举<新语言知识缺口编号>(
            信息.节点, 知识标识::缺口编号, 14);
        信息.定义.标签 = 现场.原始值<std::string>(信息.节点, 知识标识::缺口标签);
        信息.种子版本 = 现场.原始值<std::string>(信息.节点, 知识标识::缺口版本);
        for (const auto* 项 : 现场.字段(信息.节点, 知识键(知识标识::缺口词面))) {
            const auto* 值 = std::get_if<基础值>(&项->内容);
            const auto* 文本 = 值 ? std::get_if<std::string>(&值->材料) : nullptr;
            if (!文本) {
                结果.状态 = 知识状态::内部不一致; 结果.信息组.clear(); return 结果;
            }
            信息.定义.提示词面组.push_back(*文本);
        }
        if (现场.状态 != 知识状态::已完成) {
            结果.状态 = 现场.状态; 结果.信息组.clear(); return 结果;
        }
        结果.信息组.push_back(std::move(信息));
    }
    结果.状态 = 知识状态::已完成;
    return 结果;
}


// LANGUAGE-STRUCTURE-PROVIDER：本owner的不可变定义与可重建采用视图。
namespace {
using 结构键 = 知识标识;
using 结构快照 = std::map<稳定编码, 基础节点结构>;
bool 结构非空UTF8(const std::string& s) noexcept {
    return 新_语言类::严格UTF8字节串有效(s);
}
template<class T> bool 结构枚举合法(T v, std::int64_t max) {
    return static_cast<std::int64_t>(v) >= 1 && static_cast<std::int64_t>(v) <= max;
}
void 整理受阻(std::vector<稳定编码>& v) {
    std::sort(v.begin(), v.end()); v.erase(std::unique(v.begin(), v.end()), v.end());
}
void 加结构字段(基础组内新节点& n, 结构键 k, 基础组内字段内容 v) {
    n.字段组.push_back({知识键(k), std::move(v)});
}
template<class T> void 加结构整数(基础组内新节点& n, 结构键 k, T v) {
    加结构字段(n, k, 基础值{static_cast<std::int64_t>(v)});
}
基础组内新节点 新结构节点(结构键 t) {
    return {{{节点类型字段, 知识键(t)}}};
}
template<class T> std::vector<T> 读结构值组(知识读取现场& s, 稳定编码 id, 结构键 k) {
    std::vector<T> r;
    for (const auto* f : s.字段(id, 知识键(k))) {
        const auto* v = std::get_if<基础值>(&f->内容);
        const auto* p = v ? std::get_if<T>(&v->材料) : nullptr;
        if (!p) { s.拒绝("结构字段组物理类型不合法"); return {}; }
        r.push_back(*p);
    }
    return r;
}
bool 读结构布尔(知识读取现场& s, 稳定编码 id, 结构键 k) {
    const auto v = s.原始值<std::int64_t>(id, k);
    if (v != 0 && v != 1) s.拒绝("结构布尔值不是0/1");
    return v == 1;
}
知识状态 结构追加状态(基础节点组追加状态 s) {
    switch (s) {
    case 基础节点组追加状态::已完成: return 知识状态::已完成;
    case 基础节点组追加状态::预期不符: return 知识状态::读取漂移;
    case 基础节点组追加状态::资源失败: return 知识状态::工程未完成;
    case 基础节点组追加状态::节点不存在:
    case 基础节点组追加状态::引用不存在: return 知识状态::引用不可读;
    case 基础节点组追加状态::内部不一致: return 知识状态::内部不一致;
    default: return 知识状态::输入拒绝;
    }
}
// discovery只确定范围；同一底座共享锁重读该范围并逐节点对比，才形成完整材料。
知识状态 核结构闭包(const 结构快照& 原, std::vector<基础联合节点快照>* 联合 = nullptr) {
    HY_EGO_TIME_FUNCTION(L"核结构闭包");
    std::vector<稳定编码> ids;
    ids.reserve(原.size());
    for (const auto& [id, n] : 原) { (void)n; ids.push_back(id); }
    if (ids.empty()) return 知识状态::已完成;
    auto r = 全局基础数据集.查询节点组完整结构(ids);
    if (r.状态 != 基础结构操作状态::已完成) return 基础知识状态(r.状态);
    if (r.节点组.size() != ids.size()) return 知识状态::内部不一致;
    // 原映射与查询节点组完整结构均按编码升序排列，等长逐项核同也检查缺项和重复。
    auto it = 原.begin();
    if (联合) {
        联合->clear();
        联合->reserve(r.节点组.size());
    }
    for (auto& p : r.节点组) {
        if (!p.快照 || p.查询节点 != it->first)
            return 知识状态::内部不一致;
        if (!基础结构相等(p.快照->结构, it->second)) return 知识状态::读取漂移;
        ++it;
        // 联合查询返回本次独占的副本。核同后直接交给调用方，原发现材料保持不变。
        if (联合) 联合->push_back(std::move(*p.快照));
    }
    return 知识状态::已完成;
}
// 只供模式登记前不交付联合保护的核同。按原闭包顺序逐项区分缺项和读取漂移。
知识状态 核登记自有闭包(const 结构快照& 原) {
    if (原.empty()) return 知识状态::已完成;
    std::vector<稳定编码> 编码组;
    编码组.reserve(原.size());
    for (const auto& 项 : 原) 编码组.push_back(项.first);
    std::vector<std::pair<稳定编码, std::optional<基础节点结构>>> 本批;
    const auto 状态 = 全局基础数据集.查询节点组自有结构(编码组, 本批);
    if (状态 != 基础结构操作状态::已完成) return 基础知识状态(状态);
    if (本批.size() != 原.size()) return 知识状态::内部不一致;
    auto 预期 = 原.begin();
    for (const auto& [身份, 结构] : 本批) {
        if (!结构 || 身份 != 预期->first) return 知识状态::内部不一致;
        if (!基础结构相等(*结构, 预期->second)) return 知识状态::读取漂移;
        ++预期;
    }
    return 知识状态::已完成;
}
知识状态 复核结构词准备已加锁(结构快照 all,
    const std::vector<语言知识词端点快照>& 词, std::vector<稳定编码>& 受阻, std::string& 诊断,
    std::vector<基础联合节点快照>* 联合 = nullptr, bool 登记前 = false) {
    HY_EGO_TIME_FUNCTION(L"复核结构词准备已加锁");
    (void)受阻;

    for (const auto& p : 词) {
        const auto it = all.find(p.信息.节点);
        if (it != all.end() && !基础结构相等(it->second, p.结构)) {
            诊断 = "词端点与结构原始范围不一致"; return 知识状态::读取漂移;
        }
        all[p.信息.节点] = p.结构;
    }
    const auto s = 登记前 && !联合 ? 核登记自有闭包(all) : 核结构闭包(all, 联合);
    if (s != 知识状态::已完成) 诊断 = "完整结构或正式词端点已漂移";
    return s;
}
bool 结构字段与声明相同(知识读取现场& s, 稳定编码 id, const 基础组内新节点& n,
    结构键 批次字段) {
    const auto* old = s.节点(id);
    if (!old) return false;
    std::map<稳定编码, std::vector<基础字段内容>> a, b;
    for (const auto& f : n.字段组) {
        if (const auto* v = std::get_if<基础值>(&f.内容)) a[f.字段节点].push_back(*v);
        else if (const auto* v = std::get_if<稳定编码>(&f.内容)) a[f.字段节点].push_back(*v);
        else return false;
    }
    for (const auto& f : old->字段组) b[f.字段节点].push_back(f.内容);
    // 来源只随实际节点读回，不参与声明的语义相等判断。
    a.erase(知识键(批次字段));
    b.erase(知识键(批次字段));
    return a == b;
}
知识状态 查结构目录(知识读取现场& s, 稳定编码& id) {
    if (!s.节点(自然语言组织根节点)) return s.状态;
    const auto refs = s.引用组(自然语言组织根节点, 结构键::结构概念宿主, 0, 1);
    if (s.状态 != 知识状态::已完成) return s.状态;
    id = refs.empty() ? 稳定编码{} : refs.front();
    if (有效(id)) {
        if (!s.类型(id, 结构键::结构概念类型, {结构键::结构概念标识, 结构键::结构概念版本}))
            return s.状态;
        if (s.原始值<std::string>(id, 结构键::结构概念标识) != "#结构概念目录"
            || s.原始值<std::string>(id, 结构键::结构概念版本) != "catalog")
            s.拒绝("结构目录声明不一致");
    }
    return s.状态;
}
基础组内字段内容 形成结构目录(基础节点组追加请求& req, 知识读取现场& s) {
    稳定编码 id;
    if (查结构目录(s, id) != 知识状态::已完成) return 稳定编码{};
    if (有效(id)) return id;
    const auto i = req.新节点组.size();
    auto n = 新结构节点(结构键::结构概念类型);
    加结构字段(n, 结构键::结构概念标识, 基础值{std::string("#结构概念目录")});
    加结构字段(n, 结构键::结构概念版本, 基础值{std::string("catalog")});
    req.新节点组.push_back(std::move(n));
    req.追加字段组.push_back({自然语言组织根节点, 知识键(结构键::结构概念宿主), 基础组内节点引用{i}});
    return 基础组内节点引用{i};
}
constexpr auto 结构目的末值=static_cast<int>(新语言结构目的细目::选择问);
bool 核模板局部角色(const 新关系实例树&, std::span<const 新语言结构含义角色>);

const 新关系出现* 读取单项否定所引(const 新关系实例树& 网, const 新关系出现& 根) {
    const auto* 否定 = std::get_if<新内容算子>(&根.内容);
    if (!否定 || 否定->种类 != 新内容算子种类::否定 || 否定->内容引用组.size() != 1
        || !否定->角色组.empty() || !否定->共享角色映射.empty() || !根.角色映射.empty()
        || 否定->态度种类 || 否定->确认范围 || 否定->量化方式 || 否定->数量值域) return nullptr;
    const auto 叶 = std::ranges::find(网.内容项组,否定->内容引用组.front(),&新关系出现::编号);
    return 叶 == 网.内容项组.end() ? nullptr : &*叶;
}

const 新关系出现* 读取完成动作否定子项(const 新关系实例树& 网, const 新关系出现& 根) {
    const auto* 叶 = 读取单项否定所引(网,根);
    const auto* 事件 = 叶 ? std::get_if<新事件含义单元>(&叶->内容) : nullptr;
    if (!事件 || !事件->动作发生 || 事件->状态变化 || 事件->关联主张
        || 事件->动作发生->方式 != 新动作表达方式::完成) return nullptr;
    return 叶;
}

bool 核动作陈述模板(const 新关系实例树& 网, std::span<const 新语言结构含义角色> 声明) {
    using K = 新语言知识角色种类;
    using R = 新语言知识参数角色;
    using C = 新语言知识角色类别;
    if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::陈述
        || 声明.size() != 3) return false;
    const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    if (根 == 网.内容项组.end()) return false;
    const auto* 否定所引 = 读取完成动作否定子项(网,*根);
    if (网.内容项组.size() != (否定所引 ? 2u : 1u)) return false;
    const auto& 动作项 = 否定所引 ? *否定所引 : *根;
    const auto* 事件 = std::get_if<新事件含义单元>(&动作项.内容);
    if (!事件 || !事件->动作发生 || 事件->状态变化 || 事件->关联主张
        || 动作项.角色映射.size() != 1 || 动作项.角色映射.front().名称 != 动作概念模板槽) return false;
    const auto& 动作 = *事件->动作发生;
    if (!动作.主体 || 动作.对象角色组.size() != 1
        || 动作.对象角色组.front().名称 != "作用目标") return false;
    const auto 符合 = [&](const 新表达指称& 指称, K 种类, R 参数, C 类别) {
        const auto* 局部 = std::get_if<新模板局部指称>(&指称);
        if (!局部) return false;
        const auto 角色 = std::ranges::find(声明,局部->局部角色,&新语言结构含义角色::局部编号);
        return 角色 != 声明.end() && !角色->可选 && 角色->种类 == 种类
            && 角色->参数角色 == 参数 && 角色->允许类别组 == std::vector{类别};
    };
    return 符合(动作项.角色映射.front().指称,K::概念引用,R::动作概念,C::动作概念)
        && 符合(*动作.主体,K::领域对象引用,R::主体,C::存在)
        && 符合(动作.对象角色组.front().指称,K::领域对象引用,R::目标存在,C::存在);
}

struct 共享主体动作形状 final {
    新篇章组合种类 篇章;
    std::array<新动作表达方式,2> 方式;
    friend bool operator==(const 共享主体动作形状&, const 共享主体动作形状&) = default;
};

std::optional<std::array<std::string_view,5>> 读取共享主体动作模板角色(
    const 新语言结构概念定义& 定义, std::optional<共享主体动作形状> 期望 = std::nullopt) {
    using R = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    if (定义.种类 != 新语言结构信息种类::复合含义 || 定义.细目 != 新语言结构目的细目::陈述
        || !定义.句型展开 || 定义.含义角色组.size() != 5) return {};
    const auto& 网 = *定义.句型展开;
    if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::陈述
        || 网.内容项组.size() != 3) return {};
    const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    if (根 == 网.内容项组.end()) return {};
    const auto 两叶 = 读取内联共享主体动作(网,*根);
    if (!两叶) return {};
    const auto& [左,右] = *两叶;
    const auto& 第一动作 = *std::get<新事件含义单元>(左->内容).动作发生;
    const auto& 第二动作 = *std::get<新事件含义单元>(右->内容).动作发生;
    if (!std::holds_alternative<新模板局部指称>(*第一动作.主体)) return {};
    const 共享主体动作形状 形状{std::get<新篇章组合>(根->内容).种类,{第一动作.方式,第二动作.方式}};
    if (期望 && *期望 != 形状) return {};
    const std::array 指称{&*第一动作.主体,&第一动作.对象角色组.front().指称,&左->角色映射.front().指称,
        &第二动作.对象角色组.front().指称,&右->角色映射.front().指称};
    const std::array 参数{R::主体,R::目标存在,R::动作概念,R::目标存在,R::动作概念};
    const std::array 种类{K::领域对象引用,K::领域对象引用,K::概念引用,K::领域对象引用,K::概念引用};
    const std::array 类别{C::存在,C::存在,C::动作概念,C::存在,C::动作概念};
    std::array<std::string_view,5> 局部角色{};
    std::set<std::string_view> 已见;
    for (std::size_t i = 0; i < 指称.size(); ++i) {
        const auto* 局部 = std::get_if<新模板局部指称>(指称[i]);
        if (!局部 || !已见.insert(局部->局部角色).second) return {};
        const auto 角色 = std::ranges::find(定义.含义角色组,局部->局部角色,&新语言结构含义角色::局部编号);
        if (角色 == 定义.含义角色组.end() || 角色->可选 || 角色->参数角色 != 参数[i]
            || 角色->种类 != 种类[i] || 角色->允许类别组 != std::vector{类别[i]}) return {};
        局部角色[i] = 局部->局部角色;
    }
    return 局部角色;
}

std::optional<std::array<std::string_view,4>> 读取条件内联动作模板角色(
    const 新语言结构概念定义& 定义, std::optional<bool> 动作为前件 = std::nullopt) {
    using R = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    if (定义.种类 != 新语言结构信息种类::复合含义 || 定义.细目 != 新语言结构目的细目::陈述
        || !定义.句型展开 || 定义.含义角色组.size() != 4) return {};
    const auto& 网 = *定义.句型展开;
    if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::陈述
        || 网.内容项组.size() != 3) return {};
    const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    if (根 == 网.内容项组.end()) return {};
    const auto 子项 = 读取条件内联动作(网,*根);
    if (!子项 || (动作为前件 && *动作为前件 != 子项->内联为前件)) return {};
    const auto* 闭合槽 = std::get_if<新模板子含义槽>(&子项->闭合->内容);
    if (!闭合槽) return {};
    const auto& 动作 = *std::get<新事件含义单元>(子项->内联->内容).动作发生;
    const auto& 主体槽 = std::get<新模板局部指称>(*动作.主体);
    const auto& 目标槽 = std::get<新模板局部指称>(动作.对象角色组.front().指称);
    const auto& 动作槽 = std::get<新模板局部指称>(子项->内联->角色映射.front().指称);
    const std::array<std::string_view,4> 局部角色{闭合槽->局部角色,主体槽.局部角色,目标槽.局部角色,动作槽.局部角色};
    const std::array 参数{R::目标内容,R::主体,R::目标存在,R::动作概念};
    const std::array 种类{K::子含义引用,K::领域对象引用,K::领域对象引用,K::概念引用};
    const std::array 类别{C::子含义,C::存在,C::存在,C::动作概念};
    std::set<std::string_view> 已见;
    for (std::size_t i = 0; i < 局部角色.size(); ++i) {
        if (局部角色[i].empty() || !已见.insert(局部角色[i]).second) return {};
        const auto 角色 = std::ranges::find(定义.含义角色组,局部角色[i],&新语言结构含义角色::局部编号);
        if (角色 == 定义.含义角色组.end() || 角色->可选 || 角色->参数角色 != 参数[i]
            || 角色->种类 != 种类[i] || 角色->允许类别组 != std::vector{类别[i]}) return {};
    }
    return 局部角色;
}

constexpr std::int64_t 局部短语布局 = 4;
constexpr std::int64_t 单关系布局 = 5;
constexpr std::int64_t 组合布局 = 6;

// 一元组合按从外到内的语义位置引用一个基础句型。只有调用期使用内容编号。
const 新定义关系实例* 单关系内容(const 新语言结构概念定义& d) {
    if (!d.句型展开 || !语言结构内部::单关系用途(d.细目)) return nullptr;
    const auto& 网=*d.句型展开;
    if (网.根.has_value()==false || 网.内容项组.empty()) return nullptr;
    for (std::size_t i=0;i+1<网.内容项组.size();++i) {
        const auto* a=std::get_if<新内容算子>(&网.内容项组[i].内容);
        if (!a || (a->种类!=新内容算子种类::否定 && a->种类!=新内容算子种类::态度)
            || a->内容引用组.size()!=1) return nullptr;
    }
    return std::get_if<新定义关系实例>(&网.内容项组.back().内容);
}

bool 单关系位置合法(const 新语言结构概念定义& d) {
    using A=新态度种类;
    using D=新语言结构目的细目;
    const auto& 网=*d.句型展开;
    const auto& 根=网.根.value();
    const bool 发问=d.细目!=D::陈述;
    if (根.语言出现编号 || 根.内容引用!=0 || 根.表达用途!=语言结构内部::单关系用途(d.细目)) return false;
    bool 有问题=false;
    for (std::size_t i=0;i<网.内容项组.size();++i) {
        const auto& c=网.内容项组[i];
        if (c.编号!=static_cast<std::int64_t>(i) || !c.角色映射.empty()) return false;
        const auto* a=std::get_if<新内容算子>(&c.内容);
        if (!a) break;
        if (a->内容引用组.front()!=c.编号+1 || !a->共享角色映射.empty() || a->量化方式 || a->数量值域) return false;
        if (a->种类==新内容算子种类::否定) {
            if (a->态度种类 || a->确认范围 || !a->角色组.empty()) return false;
            continue;
        }
        for (const auto& r:a->角色组) {
            const auto* 槽=std::get_if<新模板局部指称>(&r.指称);
            if (!槽) return false;
            const auto 规格=std::ranges::find(d.含义角色组,槽->局部角色,&新语言结构含义角色::局部编号);
            if (规格==d.含义角色组.end() || 规格->种类!=新语言知识角色种类::领域对象引用
                || 规格->允许类别组!=std::vector{新语言知识角色类别::存在}) return false;
        }
        if (a->态度种类==A::询问) {
            if (i!=0 || !发问 || a->角色组.size()!=2 || a->角色组[0].名称!="询问者"
                || a->角色组[1].名称!="受询者"
                || (d.细目==D::指令 ? a->确认范围!=新确认范围::填项内容 && a->确认范围!=新确认范围::真值
                    : a->确认范围!=(d.细目==D::填项问 ? 新确认范围::填项内容 : 新确认范围::真值))) return false;
            有问题=true;
        } else if ((a->态度种类!=A::需要 && a->态度种类!=A::期望 && a->态度种类!=A::知道 && a->态度种类!=A::理解)
            || a->确认范围 || a->角色组.size()!=1 || a->角色组.front().名称!="持有者") return false;
    }
    return 发问==有问题;
}

bool 外参角色相容(const 新语言结构含义角色& r, const 统一关系角色规格& p) {
    using T=统一关系信息类型;
    using K=新语言知识角色种类;
    using C=新语言知识角色类别;
    // 一个陈述只绑定一个成员，不据此把关系候选基数收窄为唯一。
    if (r.说明外参 || p.可见性!=统一关系可见性::对外 || p.最小>1 || p.最大==0
        || r.允许类别组.size()!=1) return false;
    const auto c=r.允许类别组.front();
    if (r.种类==K::查询变量)
        return !r.可选 && ((p.类型==T::带单位I64 && c==C::查询特征值)
            || (p.类型==T::声明材料 && c==C::正式信息节点 && !p.声明类型.empty())
            || (p.类型==T::存在 && c==C::查询存在));
    switch (p.类型) {
    case T::存在: return r.种类==K::领域对象引用 && c==C::存在;
    case T::存在概念: return r.种类==K::概念引用 && c==C::存在概念;
    case T::特征实例: return r.种类==K::领域对象引用 && c==C::特征实例;
    case T::正式特征类型: return r.种类==K::特征类型引用 && (c==C::I64标量特征类型 || c==C::正式特征类型);
    case T::带单位I64: return r.种类==K::准确值 && c==C::I64标量;
    case T::声明材料: return r.种类==K::领域对象引用 && c==C::正式信息节点 && !p.声明类型.empty();
    default: return false;
    }
}

稳定编码 核基础句型(知识读取现场& s, const 新语言结构概念定义& d,
    const 新定义关系实例& 关系, 知识状态 拒绝状态,bool 子句=false) {
    using S=统一关系状态;
    const auto 读=关系概念类{}.读取先天句型组(关系.定义);
    if (读.状态!=S::已读取 || 读.读据.empty()) {
        s.拒绝("单关系的正式句型未完整读取",读.状态==S::资源失败 ? 知识状态::工程未完成
            : 读.状态==S::前提已变化 ? 知识状态::读取漂移 : 知识状态::引用不可读);
        return {};
    }
    const auto& 网=*d.句型展开;
    std::set<std::string> 已用;
    bool 认知域=false;
    for (const auto& c:网.内容项组) if (const auto* a=std::get_if<新内容算子>(&c.内容)) {
        认知域 |= a->态度种类==新态度种类::知道 || a->态度种类==新态度种类::理解;
        if (!子句) for (const auto& r:a->角色组) 已用.insert(std::get<新模板局部指称>(r.指称).局部角色);
    }
    std::vector<std::int64_t> 输入,待求;
    for (const auto& p:关系.参数组) {
        const auto* 槽=std::get_if<新模板局部指称>(&p.取值);
        if (!槽 && !std::holds_alternative<新明确未知>(p.取值) && !(子句 && std::holds_alternative<新限域变量>(p.取值))) { s.拒绝("非结构参数",拒绝状态); return {}; }
        const auto r=槽 ? std::ranges::find(d.含义角色组,槽->局部角色,&新语言结构含义角色::局部编号) : d.含义角色组.end();
        if (槽 && r==d.含义角色组.end()) { s.拒绝("未声明的关系角色",拒绝状态); return {}; }
        (槽 && r->种类==新语言知识角色种类::查询变量 ? 待求 : 输入).push_back(p.逻辑位置);
    }
    using D=新语言结构目的细目;
    const auto* 问=std::get_if<新内容算子>(&网.内容项组.front().内容);
    const bool 填项=d.细目==D::填项问 || (d.细目==D::指令 && 问 && 问->确认范围==新确认范围::填项内容);
    if ((填项 && 待求.empty()) || (!待求.empty() && !填项 && !认知域)) {
        s.拒绝("待求与确认范围不一致",拒绝状态); return {};
    }
    // 只有认知陈述内部的待求借用疑问句型。只读祈使即使有待求位也保留请求用途。
    const bool 内嵌待求 = 认知域 && d.细目 == D::陈述 && !待求.empty();
    const auto 用途 = 子句 ? 新表达用途::陈述
        : 内嵌待求 ? 新表达用途::疑问 : 网.根.value().表达用途;
    const 先天关系句型项* 句型=nullptr;
    for (const auto& q:读.句型组) {
        if (q.关系!=关系.定义 || q.用途!=用途 || q.待求角色位!=待求) continue;
        if (句型) { s.拒绝("基础句型不唯一"); return {}; }
        句型=&q;
    }
    if (!句型 || !有效(句型->身份)) { s.拒绝("未登记基础句型",知识状态::未支持); return {}; }
    if (关系.参数组.size()!=句型->对外角色组.size() || 句型->输入角色位!=输入) {
        s.拒绝("外参未闭合",拒绝状态); return {};
    }
    // 对齐绑定正式关系含义的实例归类双外参。仅完整的一对可以按存在、存在概念核对。
    const auto& 角色组 = 句型->对外角色组;
    const bool 实例归类 = !子句 && d.种类 == 新语言结构信息种类::归类 && d.细目 == D::陈述
        && std::ranges::any_of(d.含义角色组,[](const auto& r){ return r.种类 == 新语言知识角色种类::概念引用; })
        && 网.内容项组.size() == 1 && 角色组.size() == 2
        && 角色组[0].逻辑位置 == 0 && 角色组[0].声明类型 == "E"
        && 角色组[1].逻辑位置 == 1 && 角色组[1].声明类型 == "EC"
        && std::ranges::all_of(角色组,[](const auto& p) {
            return p.类型 == 统一关系信息类型::声明材料 && p.最小 == 1 && p.最大 == 1;
        });
    for (std::size_t i=0;i<关系.参数组.size();++i) {
        const auto& p=关系.参数组[i];
        const auto& 规格=句型->对外角色组[i];
        if (有效(p.待求单位) || p.逻辑位置!=规格.逻辑位置) { s.拒绝("外参位置或单位不符",拒绝状态); return {}; }
        const auto* 槽=std::get_if<新模板局部指称>(&p.取值);
        if (!槽) {
            if (子句 && std::holds_alternative<新限域变量>(p.取值)) {
                if (规格.类型!=统一关系信息类型::存在) { s.拒绝("量化位置须为存在",拒绝状态); return {}; }
                continue;
            }
            if (网.内容项组.size()==1 || 规格.类型!=统一关系信息类型::带单位I64) {
                s.拒绝("不支持该明确未知位",拒绝状态); return {};
            }
            continue;
        }
        const auto r=std::ranges::find(d.含义角色组,槽->局部角色,&新语言结构含义角色::局部编号);
        const auto 角色相容 = [&] {
            if (!实例归类) return 外参角色相容(*r,规格);
            using P = 新语言知识参数角色;
            auto 类型化 = 规格;
            类型化.类型 = i == 0 ? 统一关系信息类型::存在 : 统一关系信息类型::存在概念;
            return r->参数角色 == (i == 0 ? P::主体 : P::归类概念) && 外参角色相容(*r,类型化);
        };
        if (!角色相容() || (r->可选 && 网.内容项组.size()==1)) {
            s.拒绝("角色与外参不相容",拒绝状态); return {};
        }
        已用.insert(槽->局部角色);
    }
    if (!子句 && 已用.size()!=d.含义角色组.size()) { s.拒绝("单关系含未映射角色",拒绝状态); return {}; }
    for (const auto& p:读.读据) {
        const auto [it,新增]=s.结构组.try_emplace(p.结构.节点.编码,p.结构);
        if (!新增 && !基础结构相等(it->second,p.结构)) {
            s.拒绝("单关系句型依赖变化",知识状态::读取漂移); return {};
        }
    }
    return 句型->身份;
}

// 只存有序作用域与角色所在层，不保存内容编号、子网或句型副本。
constexpr std::array 作用角色键{结构键::结构持有层,结构键::结构询问层,结构键::结构受询层};
constexpr std::array 作用角色名{"持有者","询问者","受询者"};
using 位序=std::vector<std::int64_t>;
位序 读位置(知识读取现场& s,稳定编码 id,结构键 k,bool 允许) {
    if (s.字段(id,知识键(k)).empty()) return {};
    const auto v=s.原始值<位序>(id,k);
    if (!允许 || v.empty() || v.front()<0 || !std::ranges::is_sorted(v)
        || std::adjacent_find(v.begin(),v.end())!=v.end()) s.拒绝("位置不适用、越界或重复");
    return v;
}


// 根和有序子项共用本结构的角色表。0 表示明确未知，-1 表示本层量化变量。
// 正数是从 1 开始的声明序，读回逐项核对。引用为正式关系身份，不能用局部序号代替。
constexpr std::array 基元键{结构键::前项基元,结构键::后项基元};
constexpr std::array 关系键{结构键::前项关系,结构键::后项关系};
constexpr std::array 外层键{结构键::前项作用域,结构键::后项作用域};
constexpr std::array 方向键{结构键::前项方向,结构键::后项方向};
constexpr std::array 角色位键{结构键::前项角色位,结构键::后项角色位};
bool 组合取证(知识读取现场& s,const 新语言结构概念定义& d,std::vector<稳定编码>& 句型,知识状态 失败) {
    for (auto id:{d.固定特征类型,d.常量类型})
        if (有效(id)) (void)s.节点(id);
    if (s.状态!=知识状态::已完成) return false;
    if (d.一元() || d.选项展开()) return true;
    auto it=d.句型展开->内容项组.begin()+1+d.作用域.size();
    for (const auto& child:d.子项组) {
        if (child.外层) ++it;
        const auto* r=std::get_if<新定义关系实例>(&it++->内容);
        句型.push_back(r ? 核基础句型(s,d,*r,失败,true) : 稳定编码{});
        if (s.状态!=知识状态::已完成) return false;
    }
    return true;
}
void 写组合依据(auto& n,const 新语言结构概念定义& d) {
    const auto& g=d;
    if (有效(g.固定特征类型)) 加结构字段(n,结构键::组合固定类型,g.固定特征类型);
    if (有效(g.常量类型)) {
        加结构字段(n,结构键::组合常量类型,g.常量类型);
        加结构字段(n,结构键::组合常量组,基础值{g.常量组});
        if (!g.常量角色.empty()) 加结构字段(n,结构键::组合常量角色,基础值{g.常量角色});
    }
    const auto 写位=[&](结构键 k,const auto& ids) {
        位序 v;
        for (const auto& id:ids) {
            const auto i=std::ranges::find(d.含义角色组,id,&新语言结构含义角色::局部编号);
            v.push_back(id=="-" ? 0 : id=="$" ? -1 : i-d.含义角色组.begin()+1);
        }
        if (!v.empty()) 加结构字段(n,k,基础值{std::move(v)});
    };
    if (g.篇章) 加结构整数(n,结构键::组合篇章种类,*g.篇章);
    else if (!g.一元()) 加结构整数(n,结构键::组合算子,g.算子);
    if (g.量化) 加结构整数(n,结构键::组合量化方式,*g.量化);
    if (全子句篇章(g)) {
        std::vector<std::string> 子句;
        for (const auto& a:g.子项组) 子句.push_back(a.局部组.front());
        写位(结构键::组合根角色位,子句);
        return;
    }
    const bool 重复项=同构并列序列(g);
    if (重复项) {
        std::vector<std::string> 后项;
        for (std::size_t i=1;i<g.子项组.size();++i) {
            const auto& v=g.子项组[i].局部组;
            后项.insert(后项.end(),v.begin(),v.end());
        }
        写位(结构键::组合根角色位,后项);
    } else 写位(结构键::组合根角色位,g.根角色);
    for (std::size_t i=0;i<(重复项 ? 1u:g.子项组.size());++i) {
        const auto& a=g.子项组[i];
        加结构字段(n,基元键[i],基础值{a.基元});
        if (有效(a.关系)) 加结构字段(n,关系键[i],a.关系);
        if (a.外层) 加结构整数(n,外层键[i],*a.外层);
        if (a.方向) 加结构整数(n,方向键[i],*a.方向);
        写位(角色位键[i],a.局部组);
    }
}
void 读组合依据(知识读取现场& s,稳定编码 id,新语言结构概念信息& out,std::vector<新内容算子> 层组) {
    auto& d=out.定义;
    auto& g=d;
    g.作用域=std::move(层组);
    const auto 有=[&](结构键 k){return !s.字段(id,知识键(k)).empty();};
    if (有(结构键::组合固定类型)) g.固定特征类型=s.引用(id,结构键::组合固定类型);
    if (有(结构键::组合常量类型)) g.常量类型=s.引用(id,结构键::组合常量类型);
    if (有(结构键::组合常量组)) {
        g.常量组=s.原始值<位序>(id,结构键::组合常量组);
        if (g.常量组.empty()) s.拒绝("组合常量组为空");
    }
    if (有(结构键::组合常量角色)) {
        g.常量角色=s.原始值<std::string>(id,结构键::组合常量角色);
        if (g.常量角色.empty()) s.拒绝("组合常量角色为空");
    }
    const auto 读位=[&](结构键 k,auto& ids) {
        if (!有(k)) return;
        const auto v=s.原始值<位序>(id,k);
        if (v.empty()) s.拒绝("空组合映射");
        for (auto j:v) {
            if (j==-1) ids.push_back("$");
            else if (!j) ids.push_back("-");
            else if (j<1 || static_cast<std::size_t>(j)>d.含义角色组.size()) {s.拒绝("组合角色越界");return;}
            else ids.push_back(d.含义角色组[j-1].局部编号);
        }
    };
    if (有(结构键::组合篇章种类) && 有(结构键::组合算子)) {s.拒绝("组合根不唯一");return;}
    if (有(结构键::组合篇章种类)) g.篇章=s.枚举<新篇章组合种类>(id,结构键::组合篇章种类,static_cast<int>(新篇章组合种类::说明));
    else if (有(结构键::组合算子)) g.算子=s.枚举<新内容算子种类>(id,结构键::组合算子,static_cast<int>(新内容算子种类::量化));
    if (有(结构键::组合量化方式)) g.量化=s.枚举<新量化方式>(id,结构键::组合量化方式,static_cast<int>(新量化方式::任指));
    读位(结构键::组合根角色位,g.根角色);
    const bool 序列=g.篇章 && !g.根角色.empty();
    const bool 重复项=序列 && 有(基元键[0]);
    const bool 子句序列=序列 && !重复项;
    if (子句序列) {
        for (const auto& role:g.根角色) g.子项组.push_back({"子句",{role}});
        g.根角色.clear();
    }
    for (std::size_t i=0;i<2;++i) {
        if (子句序列 || (i && (重复项 || g.量化 || g.一元() || g.选项展开()))) {
            for(auto k:{基元键[i],关系键[i],外层键[i],方向键[i],角色位键[i]})
                if (有(k)) {s.拒绝("组合多出分支字段");return;}
            continue;
        }
        auto& a=g.子项组.emplace_back();
        a.基元=s.原始值<std::string>(id,基元键[i]);
        if (有(关系键[i])) a.关系=s.引用(id,关系键[i]);
        if (有(外层键[i])) a.外层=s.枚举<新内容算子种类>(id,外层键[i],static_cast<int>(新内容算子种类::量化));
        if (有(方向键[i])) a.方向=s.枚举<新表达方向>(id,方向键[i],static_cast<int>(新表达方向::减少));
        读位(角色位键[i],a.局部组);
    }
    if (s.状态!=知识状态::已完成) return;
    if (重复项) {
        const auto n=g.子项组.front().局部组.size();
        const auto& v=g.根角色;
        if (!n || v.size()%n || v.size()/n<2) {s.拒绝("同构并列项角色未成组");return;}
        for (std::size_t i=0;i<v.size();i+=n) {
            auto a=g.子项组.front();
            a.局部组.assign(v.begin()+i,v.begin()+i+n);
            g.子项组.push_back(std::move(a));
        }
        g.根角色.clear();
    }
    if (重复项!=同构并列序列(g) || 子句序列!=全子句篇章(g) || !d.展开句型()) {s.拒绝("组合参数不闭合");return;}
    组合取证(s,d,out.子句型组,知识状态::内部不一致);
}

bool 核局部特征短语结构(const 新语言结构概念定义& 定义) {
    using P = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    const auto& 角色组 = 定义.含义角色组;
    if (定义.细目 != 新语言结构目的细目::无语句目的 || 定义.操作 || 定义.句型展开
        || 角色组.size() != 2 || 角色组.front().局部编号 == 角色组.back().局部编号) return false;
    const auto 角色符合 = [&](P 参数, K 种类, C 类别) {
        const auto 项 = std::ranges::find(角色组, 参数, &新语言结构含义角色::参数角色);
        return 项 != 角色组.end() && 结构非空UTF8(项->局部编号)
            && !项->可选 && 项->种类 == 种类 && 项->允许类别组 == std::vector{类别};
    };
    return 角色符合(P::适用对象, K::概念引用, C::存在概念)
        && 角色符合(P::特征类型, K::特征类型引用, C::正式特征类型);
}

// 局部短语只补充已有宿主的实参关系，不能充当句子或独立事实。
bool 核参数短语(const 新语言结构概念定义& d) {
    using R=新语言知识参数角色;
    using C=新语言知识角色类别;
    using K=新语言知识角色种类;
    using P=参数投影;
    using L=参数限定方式;
    if(!d.参数限定 || d.细目!=新语言结构目的细目::无语句目的 || d.操作 || d.有句型子项() || d.句型展开
        || !结构非空UTF8(d.种子标识) || !结构枚举合法(d.来源,3)) return false;
    std::set<R> roles;
    if(d.含义角色组.empty() || !d.含义角色组.front().说明外参) return false;
    const auto& anchor=*d.含义角色组.front().说明外参;
    if(!有效(anchor.first) || anchor.second<0) return false;
    std::set<std::string> ids;
    for(const auto& r:d.含义角色组) {
        if(!结构非空UTF8(r.局部编号) || !ids.insert(r.局部编号).second || !roles.insert(r.参数角色).second
            || r.可选 || r.说明外参!=anchor) return false;
        const bool pos=r.参数角色==R::适用对象 || r.参数角色==R::参照对象;
        if(r.种类!=(pos ? K::准确值 : K::领域对象引用)
            || r.允许类别组!=std::vector{pos ? C::十进制整数 : C::正式信息节点}) return false;
    }
    const auto [p,l]=*d.参数限定;
    if(l==L::交付) return p==P::数量 && roles==std::set{R::主体,R::目标内容};
    if(l==L::声明) return p==P::成员 && roles==std::set{R::适用对象};
    if(l==L::限域 && p==P::数量) return roles==std::set{R::适用对象,R::参照对象};
    if(l==L::限域 && !roles.erase(R::主体)) return false;
    if(roles!=std::set{R::适用对象,R::参照对象}) return false;
    return (l==L::一致 && (p==P::类别 || p==P::计量单位))
        || (p==P::成员 && (l==L::完整 || l==L::不相交 || l==L::限域 || l==L::唯一));
}

bool 规范结构概念(新语言结构概念定义& d) {
    if (!d.有句型子项() && (d.量化 || !d.作用域.empty() || !d.根角色.empty()
        || 有效(d.固定特征类型) || 有效(d.常量类型) || !d.常量组.empty()
        || !d.常量角色.empty() || !d.角色映射名.empty())) return false;
    if(d.种类==新语言结构信息种类::局部参数短语) return 核参数短语(d);
    if(d.参数限定) return false;
    if (d.有句型子项()) {
        auto copy=d;
        if (!copy.展开句型() || copy.句型展开!=d.句型展开) return false;
    }
    if (d.种类 == 新语言结构信息种类::局部特征短语)
        return 结构非空UTF8(d.种子标识) && 结构枚举合法(d.来源, 3) && 核局部特征短语结构(d);
    using 操作 = 新语言知识含义操作;
    using 种类 = 新语言结构信息种类;
    const bool 身份自述 = d.操作 == 操作::身份自述;
    const bool 模板 = d.句型展开.has_value();
    const bool 动作陈述 = d.种类 == 种类::动作陈述;
    if (!结构非空UTF8(d.种子标识)
        || !结构枚举合法(d.种类, static_cast<int>(模板 ? 种类::动作陈述 : 种类::复合含义))
        || !结构枚举合法(d.细目, 结构目的末值) || !结构枚举合法(d.来源, 3)
        || 模板 == d.操作.has_value()) return false;
    if (!模板 && (d.细目==新语言结构目的细目::选择问 || (!结构枚举合法(*d.操作, 9) && !身份自述)
        || (d.种类 == 种类::同一指认) != 身份自述
        || d.种类 == 种类::认知态度 || d.种类 == 种类::复合含义)) return false;
    const bool 允许动作角色 = 动作陈述 || 读取共享主体动作模板角色(d).has_value()
        || 读取条件内联动作模板角色(d).has_value();
    std::set<std::string> ids;
    for (auto& r : d.含义角色组) {
        if (r.说明外参 && (!模板 || r.可选 || r.种类!=新语言知识角色种类::子含义引用
            || !有效(r.说明外参->first) || r.说明外参->second<0)) return false;
        if (!结构非空UTF8(r.局部编号) || !ids.insert(r.局部编号).second
            || !结构枚举合法(r.种类, 6)
            || (!结构枚举合法(r.参数角色, 14)
                && !(d.种类==种类::方法 && 模板 && d.细目==新语言结构目的细目::陈述
                    && !d.有句型子项() && 单关系内容(d) && d.句型展开->内容项组.size()==1
                    && !r.可选 && r.种类==新语言知识角色种类::领域对象引用
                    && r.允许类别组==std::vector{新语言知识角色类别::正式信息节点}
                    && r.参数角色==新语言知识参数角色::授课定义
                    && std::ranges::count(d.含义角色组,r.参数角色,&新语言结构含义角色::参数角色)==1)
                && !(d.种类==种类::方法 && r.说明外参
                    && (r.参数角色==新语言知识参数角色::授课定义 || r.参数角色==新语言知识参数角色::对应示范))
                && !(允许动作角色 && r.参数角色 == 新语言知识参数角色::动作概念))) return false;
        const auto 类别末值 = 允许动作角色 ? 新语言知识角色类别::动作概念
            : 模板 ? 新语言知识角色类别::特征实例 : 新语言知识角色类别::查询存在;
        for (auto c : r.允许类别组)
            if (!结构枚举合法(c, static_cast<int>(类别末值))) return false;
        std::sort(r.允许类别组.begin(), r.允许类别组.end());
        r.允许类别组.erase(std::unique(r.允许类别组.begin(), r.允许类别组.end()), r.允许类别组.end());
    }
    if (模板) {
        if (!d.有句型子项() && !单关系内容(d)) return false;
        const auto& 网 = *d.句型展开;
        if (网.身份 || 网.所属语言场景) return false;
        if (单关系内容(d) && !单关系位置合法(d)) return false;
        try {
            核验关系实例树结构(网, true);
        } catch (const std::logic_error&) {
            return false;
        }
        for (const auto& 项 : 网.内容项组) {
            if (!项.原文范围组.empty() || !项.所用知识组.empty()) return false;
            if (!允许动作角色 && 查找动作概念模板槽(项.角色映射) != 项.角色映射.end()) return false;
        }
        if (const auto 只读=读取直接只读祈使取值形状(网,true); 只读 && d.种类!=种类::方法) {
            if (d.种类!=种类::特征值 || d.细目!=新语言结构目的细目::指令 || d.含义角色组.size()!=5)
                return false;
            using R=新语言知识参数角色;
            using K=新语言知识角色种类;
            using C=新语言知识角色类别;
            const auto 核声明=[&](const 新表达指称& 指称,R 参数,K 类别,C 唯一类别,bool 可省) {
                const auto& 局部=std::get<新模板局部指称>(指称);
                const auto 声明=std::ranges::find(d.含义角色组,局部.局部角色,&新语言结构含义角色::局部编号);
                return 声明!=d.含义角色组.end() && 声明->参数角色==参数 && 声明->种类==类别
                    && 声明->允许类别组==std::vector{唯一类别} && 声明->可选==可省;
            };
            const auto& 双方=只读->询问->角色组;
            const auto H=std::ranges::find(双方,std::string_view{"询问者"},&新含义具名角色::名称);
            const auto L=std::ranges::find(双方,std::string_view{"受询者"},&新含义具名角色::名称);
            const auto& p=只读->关系->参数组;
            if (!核声明(H->指称,R::询求者,K::领域对象引用,C::存在,true)
                || !核声明(L->指称,R::受询者,K::领域对象引用,C::存在,true)
                || !核声明(p[0].取值,R::主体,K::领域对象引用,C::存在,false)
                || !核声明(p[1].取值,R::特征类型,K::特征类型引用,C::I64标量特征类型,false)
                || !核声明(p[2].取值,R::特征值,K::查询变量,C::查询特征值,false))
                return false;
            return 核模板局部角色(网,d.含义角色组);
        }
        if (动作陈述)
            return d.细目 == 新语言结构目的细目::陈述 && 核动作陈述模板(网,d.含义角色组);
        const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
        const auto* 算子 = 根 == 网.内容项组.end() ? nullptr : std::get_if<新内容算子>(&根->内容);
        if (d.种类 == 种类::方法) {
            if (根 == 网.内容项组.end() || 网.根.has_value()==false) return false;
            if (std::holds_alternative<新篇章组合>(根->内容)) {
                if (d.细目!=新语言结构目的细目::陈述 || !是普通双子句篇章(网,*根)
                    || std::get<新篇章组合>(根->内容).种类!=新篇章组合种类::目的
                    || d.含义角色组.size()!=2 || !std::ranges::all_of(d.含义角色组,
                        [](const auto& role){return role.说明外参.has_value();})) return false;
            } else {
                using D=新语言结构目的细目;
                const bool 问 = d.细目==D::填项问 || d.细目==D::是非问 || d.细目==D::指令;
                if (问) {
                    if (!算子 || 网.内容项组.size()!=2 || 算子->种类!=新内容算子种类::态度
                        || 算子->态度种类!=新态度种类::询问 || 算子->内容引用组.size()!=1
                        || (d.细目==D::指令 && !是只读关系描述请求(网,true))) return false;
                    using R=新语言知识参数角色;
                    using K=新语言知识角色种类;
                    using C=新语言知识角色类别;
                    const auto& 双方=算子->角色组;
                    if (双方.size()!=2 || 双方[0].指称==双方[1].指称) return false;
                    std::size_t 待求=0;
                    for (const auto& r:d.含义角色组) {
                        if (r.参数角色==R::询求者 || r.参数角色==R::受询者) {
                            const auto& v=双方[r.参数角色==R::询求者 ? 0 : 1].指称;
                            if (r.种类!=K::领域对象引用 || !r.可选 || r.允许类别组!=std::vector{C::存在}
                                || std::get<新模板局部指称>(v).局部角色!=r.局部编号) return false;
                        } else {
                            if (r.参数角色!=R::目标内容 || r.可选 || r.允许类别组!=std::vector{C::正式信息节点}
                                || (r.种类!=K::领域对象引用 && r.种类!=K::查询变量)) return false;
                            if (r.种类==K::查询变量) ++待求;
                        }
                    }
                    if (待求!=(算子->确认范围==新确认范围::填项内容 ? 1u : 0u)) return false;
                }
                const auto 叶=问 ? std::ranges::find(网.内容项组,算子->内容引用组.front(),&新关系出现::编号) : 根;
                if ((!问 && d.细目!=新语言结构目的细目::陈述) || 叶==网.内容项组.end()
                    || !std::holds_alternative<新定义关系实例>(叶->内容)) return false;
            }
        }
        if (d.种类 == 种类::复合含义 && !(d.有句型子项() && d.量化 && 算子 && (算子->种类==新内容算子种类::否定 || 算子->态度种类==新态度种类::假设))
            && (根 == 网.内容项组.end()
            || (!std::holds_alternative<新篇章组合>(根->内容)
                && (!算子 || (算子->种类 != 新内容算子种类::条件 && 算子->种类!=新内容算子种类::量化))))) return false;
        const bool 选择 = 算子 && 算子->态度种类 == 新态度种类::询问
            && 算子->确认范围 == 新确认范围::单项选择;
        return 选择 == (d.细目 == 新语言结构目的细目::选择问) && 核模板局部角色(网, d.含义角色组);
    }
    if (身份自述) {
        using 参数 = 新语言知识参数角色;
        if (d.细目 != 新语言结构目的细目::陈述 || d.含义角色组.size() != 2) return false;
        std::set<参数> 参数组;
        for (const auto& r : d.含义角色组) {
            if (r.可选 || r.种类 != 新语言知识角色种类::领域对象引用
                || r.允许类别组 != std::vector{新语言知识角色类别::存在}
                || !参数组.insert(r.参数角色).second) return false;
        }
        return 参数组 == std::set{参数::主体, 参数::目标存在};
    }
    if((d.种类==新语言结构信息种类::行动请求)!=(d.操作==新语言知识含义操作::行动请求))return false;
    if(d.操作==新语言知识含义操作::行动请求) {
        if(d.细目!=新语言结构目的细目::指令||d.含义角色组.size()!=2)return false;
        std::set<新语言知识参数角色> 参数;
        for(const auto& r:d.含义角色组) {
            if(r.可选||!参数.insert(r.参数角色).second)return false;
            if(r.参数角色==新语言知识参数角色::受请求者) {
                if(r.种类!=新语言知识角色种类::领域对象引用||r.允许类别组!=std::vector{新语言知识角色类别::存在})return false;
            }else if(r.参数角色==新语言知识参数角色::目标内容) {
                if(r.种类!=新语言知识角色种类::子含义引用||r.允许类别组!=std::vector{新语言知识角色类别::子含义})return false;
            }else return false;
        }
    }
    return true;
}
bool 组成项有正式词面(新语言表达组成种类 种类) noexcept {
    using W=新语言表达组成种类;
    return 种类==W::固定词面 || 种类==W::词条约束槽位;
}
bool 核局部特征短语文面(const 新语言表达模式定义& 模式, const 新语言结构概念定义& 结构) {
    using W = 新语言表达组成种类;
    using P = 新语言知识参数角色;
    const auto& 组成 = 模式.组成项组;
    if (组成.size() != 3 || 组成[0].种类 != W::模式槽位 || 组成[1].种类 != W::固定词面
        || 组成[2].种类 != W::模式槽位 || !模式.适用语法编号组.empty() || !模式.修饰槽标识组.empty()
        || 模式.实现知识节点 || !模式.知识角色映射组.empty() || !模式.短语约束组.empty()) return false;
    const auto 槽位对应 = [&](const 新语言表达组成项& 项, P 参数) {
        const auto 映射 = std::ranges::find(模式.映射组, 项.槽位字母, &新语言槽位含义映射::槽位字母);
        const auto 角色 = std::ranges::find(结构.含义角色组, 参数, &新语言结构含义角色::参数角色);
        return 映射 != 模式.映射组.end() && 角色 != 结构.含义角色组.end()
            && 映射->含义角色局部编号 == 角色->局部编号;
    };
    return 槽位对应(组成[0], P::适用对象) && 槽位对应(组成[2], P::特征类型);
}

bool 核宿主特征短语槽(const 新语言表达模式定义& 模式, const 新语言结构概念定义& 结构,
    const 新特征短语槽约束& 约束) {
    using C = 新语言知识角色类别;
    using K = 新语言知识角色种类;
    const auto 角色 = std::ranges::find(结构.含义角色组, 约束.局部角色, &新语言结构含义角色::局部编号);
    if (!有效(约束.描述模式) || 角色 == 结构.含义角色组.end() || 角色->可选
        || 角色->参数角色 != 新语言知识参数角色::特征类型) return false;
    const bool 特征概念 = 角色->种类 == K::概念引用 && 角色->允许类别组 == std::vector{C::特征概念};
    const bool 特征类型 = 角色->种类 == K::特征类型引用 && !角色->允许类别组.empty()
        && std::ranges::all_of(角色->允许类别组, [](C 类别) {
            return 类别 == C::正式特征类型 || 类别 == C::I64标量特征类型;
        });
    if (!特征概念 && !特征类型) return false;
    const auto 对应角色 = [&](const auto& 项) { return 项.含义角色局部编号 == 约束.局部角色; };
    const auto 映射 = std::ranges::find_if(模式.映射组, 对应角色);
    if (映射 == 模式.映射组.end() || std::ranges::count_if(模式.映射组, 对应角色) != 1) return false;
    const auto 槽 = std::ranges::find(模式.槽位表, 映射->槽位字母, &新语言表达模式槽位::字母);
    if (槽 == 模式.槽位表.end() || 槽->可选) return false;
    const auto 同槽 = [&](const auto& 项) { return 项.槽位字母 == 槽->字母; };
    const auto 出现 = std::ranges::find_if(模式.组成项组, 同槽);
    return 出现 != 模式.组成项组.end() && 出现->种类 == 新语言表达组成种类::模式槽位
        && std::ranges::count_if(模式.组成项组, 同槽) == 1;
}

bool 核结构模式(const 新语言表达模式定义& d, const 新语言结构概念定义& c) {
    using W=新语言表达组成种类;
    if (!结构非空UTF8(d.模式标识) || d.组成项组.empty()) return false;
    std::map<std::string, bool> slots, roles;
    for (const auto& r : c.含义角色组) roles.emplace(r.局部编号, r.可选);
    for (const auto& x : d.槽位表) {
        if (!结构非空UTF8(x.字母) || !slots.emplace(x.字母, x.可选).second) return false;
        if (const auto& 边界 = x.配对边界) {
            if (!结构非空UTF8(边界->左) || !结构非空UTF8(边界->右)
                || 边界->左.starts_with(边界->右) || 边界->右.starts_with(边界->左)) return false;
            for (std::size_t i = 0; i < d.组成项组.size(); ++i) {
                const auto& 项 = d.组成项组[i];
                if (项.槽位字母 != x.字母) continue;
                if (项.种类 == W::词条约束槽位) return false;
                if (i == 0 || i+1 == d.组成项组.size()) return false;
                const auto& 左 = d.组成项组[i-1];
                const auto& 右 = d.组成项组[i+1];
                if (左.种类 != 新语言表达组成种类::固定词面 || 左.词面 != 边界->左
                    || 右.种类 != 新语言表达组成种类::固定词面 || 右.词面 != 边界->右) return false;
            }
        }
    }
    std::set<std::string> used, mapped, bound;
    std::map<std::string_view,std::string_view> 查询词槽;
    for (const auto& x : d.组成项组) {
        if (x.种类 == W::固定词面) {
            if (!结构非空UTF8(x.词面) || !x.槽位字母.empty()) return false;
        } else if (x.种类 == W::模式槽位) {
            if (!x.词面.empty() || !slots.contains(x.槽位字母)) return false;
            used.insert(x.槽位字母);
        } else if (x.种类 == W::词条约束槽位) {
            if (!c.句型展开 || !结构非空UTF8(x.词面) || !slots.contains(x.槽位字母)
                || slots.at(x.槽位字母)) return false;
            used.insert(x.槽位字母);
            const auto [词面,新增]=查询词槽.try_emplace(x.槽位字母,x.词面);
            if (!新增 && 词面->second!=x.词面) return false;
        } else return false;
    }
    for (const auto& x : d.映射组) {
        if (!slots.contains(x.槽位字母) || !roles.contains(x.含义角色局部编号)
            || !mapped.insert(x.槽位字母).second) return false;
        if (查询词槽.contains(x.槽位字母)) {
            const auto 角色=std::ranges::find(c.含义角色组,x.含义角色局部编号,&新语言结构含义角色::局部编号);
            if (角色->可选 || 角色->种类!=新语言知识角色种类::查询变量) return false;
        }
        if (!slots.at(x.槽位字母)) bound.insert(x.含义角色局部编号);
    }
    if (used.size() != slots.size() || mapped.size() != slots.size()) return false;
    for (const auto& [id, optional] : roles) if (!optional && !bound.contains(id)) return false;
    for (const auto* group : {&d.适用语法编号组, &d.修饰槽标识组}) {
        std::set<std::string> unique;
        for (const auto& x : *group) if (!结构非空UTF8(x) || !unique.insert(x).second) return false;
    }
    if (c.种类==新语言结构信息种类::局部参数短语)
        return d.适用语法编号组.empty() && d.修饰槽标识组.empty() && !d.实现知识节点
            && d.知识角色映射组.empty() && d.短语约束组.empty() && roles.size()==slots.size()
            && std::ranges::count(d.组成项组,W::模式槽位,&新语言表达组成项::种类)==slots.size()
            && d.组成项组.size()>slots.size();
    if (c.种类 == 新语言结构信息种类::局部特征短语) return 核局部特征短语文面(d,c);
    std::set<std::string_view> 短语角色;
    for (const auto& 约束 : d.短语约束组)
        if (!短语角色.insert(约束.局部角色).second || !核宿主特征短语槽(d,c,约束)) return false;
    if (c.句型展开 && d.实现知识节点) return false;
    if(!d.实现知识节点)return d.知识角色映射组.empty();
    if(!有效(*d.实现知识节点)||d.知识角色映射组.size()!=c.含义角色组.size())return false;
    std::set<std::string> 含义角色;std::set<std::pair<std::optional<std::int64_t>,std::int64_t>> 图角色;
    for(const auto& 映射:d.知识角色映射组)
        if(!roles.contains(映射.含义角色局部编号)||映射.知识图根角色编号<0
            ||(映射.知识图含义编号&&*映射.知识图含义编号<0)
            ||!含义角色.insert(映射.含义角色局部编号).second||!图角色.emplace(映射.知识图含义编号,映射.知识图根角色编号).second)return false;
    return true;
}
bool 规范模式含义映射(新语言表达模式定义& d) {
    if(!d.实现知识节点)return d.知识角色映射组.empty();
    知识读取现场 s;const auto k=读取知识结构细节已加锁(*d.实现知识节点,s);
    if(k.状态!=知识状态::已完成||!k.信息)return false;
    const auto 图=取知识含义图(k.信息->定义);
    for(auto& 项:d.知识角色映射组)if(项.知识图含义编号==图.根含义编号)项.知识图含义编号.reset();
    return true;
}
std::string 读种子批次(知识读取现场& s, 稳定编码 id, 结构键 key) {
    const auto* 节点 = s.节点(id);
    if (!节点 || std::ranges::find(节点->字段组, 知识键(key), &基础字段关系::字段节点) == 节点->字段组.end())
        return {};
    auto 值 = s.原始值<std::string>(id, key);
    if (!值.empty() && !结构非空UTF8(值)) s.拒绝("种子批次编码无效");
    return 值;
}

知识状态 核验结构定义集声明(新语言结构定义集声明& d, std::string& diag) {
    const auto fail = [&] { diag = "结构声明含非法值、重复键或不闭合的局部引用"; return 知识状态::输入拒绝; };
    std::map<std::string, 新语言结构概念定义> concepts;
    std::set<std::string> grammars, quantifiers;
    std::set<std::pair<std::string, std::string>> modes;
    std::set<std::pair<新语言结构信息种类, 新语言结构目的细目>> gaps;
    for (auto& c : d.概念组)
        if (c.为局部短语()
            || !规范结构概念(c) || !concepts.emplace(c.种子标识, c).second) return fail();
    for (const auto& g : d.语法组)
        if (!结构非空UTF8(g.编号) || !结构枚举合法(g.种类, 3)
            || !新_语言类::严格UTF8字节串有效(g.条件) || !结构非空UTF8(g.结果文本)
            || !grammars.insert(g.编号).second) return fail();
    for (auto& m : d.模式组) {
        if(!规范模式含义映射(m.定义))return fail();
        const auto c = concepts.find(m.结构概念种子标识);
        if (m.实现知识来源标签 || !m.定义.短语约束组.empty() || c == concepts.end() || !核结构模式(m.定义, c->second)
            || !modes.emplace(m.结构概念种子标识, m.定义.模式标识).second) return fail();
        for (const auto& g : m.定义.适用语法编号组) if (!grammars.contains(g)) return fail();
    }
    bool defaultSeen = false;
    for (const auto& q : d.量词组) {
        if (!结构非空UTF8(q.词面) || !quantifiers.insert(q.词面).second
            || (q.是回退默认 && defaultSeen)) return fail();
        defaultSeen = defaultSeen || q.是回退默认;
    }
    for (const auto& g : d.缺口组)
        if (!结构枚举合法(g.种类, 14) || !结构枚举合法(g.细目, 结构目的末值)
            || !gaps.emplace(g.种类, g.细目).second) return fail();
    return 知识状态::已完成;
}
新语言结构概念信息 读结构概念(知识读取现场& s, 稳定编码 id, std::vector<稳定编码>& blocked) {
    新语言结构概念信息 r{}; r.节点 = id;
    if (s.枚举语种 && s.状态==知识状态::已完成) {
        const auto i=s.枚举结构.find(id);
        if (i!=s.枚举结构.end()) return i->second;
    }
    const auto types = s.字段(id, 节点类型字段);
    if (s.状态 != 知识状态::已完成) return r;
    const auto* type = types.size() == 1 ? std::get_if<稳定编码>(&types.front()->内容) : nullptr;
    if (!type || *type != 知识键(结构键::结构概念类型)) {
        s.拒绝("结构概念正式类型不相容"); return r;
    }
    const auto formats = s.字段(id, 知识键(结构键::结构概念布局格式));
    if (s.状态 != 知识状态::已完成) return r;
    if (formats.empty()) { blocked.push_back(id); 整理受阻(blocked); s.拒绝("旧结构概念布局不能恢复角色类别分组", 知识状态::未支持); return r; }
    if (formats.size() != 1) { s.拒绝("结构布局格式重复"); return r; }
    for (const auto k : {结构键::结构概念角色编号, 结构键::结构概念角色种类,
        结构键::结构概念角色参数, 结构键::结构概念角色类别, 结构键::结构概念角色可选})
        if (!s.字段(id, 知识键(k)).empty()) { s.拒绝("结构布局新旧字段混写"); return r; }
    const auto format = s.原始值<std::int64_t>(id, 结构键::结构概念布局格式);
    if (s.状态 != 知识状态::已完成) return r;
    const bool 局部短语 = format == 局部短语布局;
    const bool 直接 = format == 单关系布局;
    const bool 组合 = format == 组合布局;
    if (!组合) for (const auto k:{结构键::组合算子,结构键::组合量化方式,结构键::组合篇章种类,结构键::组合根角色位,
        结构键::前项基元,结构键::前项关系,结构键::前项作用域,结构键::前项方向,结构键::前项角色位,
        结构键::后项基元,结构键::后项关系,结构键::后项作用域,结构键::后项方向,结构键::后项角色位,
        结构键::组合固定类型,结构键::组合常量类型,结构键::组合常量组,结构键::组合常量角色})
        if (!s.字段(id,知识键(k)).empty()) {s.拒绝("非组合结构混写组合字段");return r;}
    if (format != 2 && !直接 && !组合 && !局部短语) { blocked.push_back(id); 整理受阻(blocked); s.拒绝("未支持的结构布局", 知识状态::未支持); return r; }
    if (!s.类型(id, 结构键::结构概念类型, {结构键::结构概念宿主, 结构键::结构概念标识,
        结构键::结构概念种类, 结构键::结构概念细目, 结构键::结构概念操作,
        结构键::结构概念来源, 结构键::结构概念版本, 结构键::结构概念布局格式,
        结构键::结构概念角色节点, 结构键::结构基础关系,
        结构键::结构作用域种类组,结构键::结构作用域态度组,结构键::结构作用域确认组,结构键::结构明确未知位,
        结构键::组合算子,结构键::组合量化方式,结构键::组合篇章种类,结构键::组合根角色位,
        结构键::前项基元,结构键::前项关系,结构键::前项作用域,结构键::前项方向,结构键::前项角色位,
        结构键::后项基元,结构键::后项关系,结构键::后项作用域,结构键::后项方向,结构键::后项角色位,
        结构键::组合固定类型,结构键::组合常量类型,结构键::组合常量组,结构键::组合常量角色,结构键::局部投影,结构键::局部限定})) return r;
    稳定编码 catalog;
    if (查结构目录(s, catalog) != 知识状态::已完成) return r;
    if (!有效(catalog) || s.引用(id, 结构键::结构概念宿主) != catalog) s.拒绝("结构概念目录归属不一致");
    r.定义.种子标识 = s.原始值<std::string>(id, 结构键::结构概念标识);
    using 种类 = 新语言结构信息种类;
    r.定义.种类 = s.枚举<种类>(id, 结构键::结构概念种类,
        static_cast<int>(局部短语 ? 种类::局部参数短语 : (直接 || 组合) ? 种类::动作陈述 : 种类::复合含义));
    if(局部短语 && r.定义.种类==种类::局部参数短语) {
        r.定义.参数限定=参数限定定义{
            s.枚举<参数投影>(id,结构键::局部投影,static_cast<int>(参数投影::数量)),
            s.枚举<参数限定方式>(id,结构键::局部限定,static_cast<int>(参数限定方式::交付))};
    } else if(!s.字段(id,知识键(结构键::局部投影)).empty() || !s.字段(id,知识键(结构键::局部限定)).empty()) {
        s.拒绝("非参数短语带有局部限定");return r;
    }
    if (局部短语) {
        if (!r.定义.为局部短语() || !s.字段(id,知识键(结构键::结构概念细目)).empty()) {
            s.拒绝("局部特征短语含非局部种类或语句细目"); return r;
        }
        r.定义.细目 = 新语言结构目的细目::无语句目的;
    } else r.定义.细目 = s.枚举<新语言结构目的细目>(id, 结构键::结构概念细目, 结构目的末值);
    const bool 可读取动作角色 = 组合 && (r.定义.种类 == 种类::动作陈述
        || (r.定义.种类 == 种类::复合含义 && r.定义.细目 == 新语言结构目的细目::陈述));
    const auto 操作组 = s.字段(id, 知识键(结构键::结构概念操作));
    const auto 关系组=s.引用组(id,结构键::结构基础关系,直接 ? 1 : 0,直接 ? 1 : 0);
    if (s.状态!=知识状态::已完成) return r;
    新定义关系实例 关系项{};
    std::vector<std::array<std::string,3>> 逐层角色;
    const auto 未知=读位置(s,id,结构键::结构明确未知位,直接);
    const auto 读各层=[&](结构键 键) {
        if (s.字段(id,知识键(键)).empty()) return 位序{};
        auto v=s.原始值<位序>(id,键);
        if ((!直接 && !组合) || v.empty()) s.拒绝("无作用域宿主或空作用域列");
        return v;
    };
    const auto 层=读各层(结构键::结构作用域种类组);
    const auto 态度=读各层(结构键::结构作用域态度组);
    const auto 确认=读各层(结构键::结构作用域确认组);
    if (层.size()!=态度.size() || 层.size()!=确认.size()) { s.拒绝("作用域未闭合"); return r; }
    if (s.状态!=知识状态::已完成) return r;
    if (直接) {
        if (!操作组.empty()) { s.拒绝("单关系含并行载荷"); return r; }
        关系项.定义=关系组.front();
        for (const auto i:未知) 关系项.参数组.push_back({i,新明确未知{}});
        逐层角色.resize(层.size());
    } else if (组合) {
        逐层角色.resize(层.size());
        if (!操作组.empty()) {s.拒绝("组合含多余操作");return r;}
    } else if (局部短语) {
        if (!操作组.empty()) {
            s.拒绝("局部特征短语含语句载荷"); return r;
        }
    } else {
        if (r.定义.种类 == 新语言结构信息种类::认知态度
            || r.定义.种类 == 新语言结构信息种类::复合含义) {
            s.拒绝("结构种类需要正式含义模板", 知识状态::未支持); return r;
        }
        r.定义.操作 = s.枚举<新语言知识含义操作>(id, 结构键::结构概念操作,
            static_cast<int>(新语言知识含义操作::身份自述));
    }
    r.定义.来源 = s.枚举<新语言结构来源种类>(id, 结构键::结构概念来源, 3);
    r.种子版本 = 读种子批次(s, id, 结构键::结构概念版本);
    for (const auto rid : s.引用组(id, 结构键::结构概念角色节点)) {
        if (!s.类型(rid, 结构键::结构含义角色类型, {结构键::结构含义角色宿主,
            结构键::结构含义角色编号, 结构键::结构含义角色种类, 结构键::结构含义角色参数,
            结构键::结构含义角色可选, 结构键::结构含义角色类别组,
            结构键::结构含义角色说明关系, 结构键::结构含义角色说明位置, 结构键::结构角色外参位置组,
            结构键::结构持有层,结构键::结构询问层,结构键::结构受询层,结构键::组合角色序,结构键::组合角色映射名})) break;
        if (组合 ? s.原始值<std::int64_t>(rid,结构键::组合角色序)!=static_cast<std::int64_t>(r.定义.含义角色组.size()+1)
            : !s.字段(rid,知识键(结构键::组合角色序)).empty()) { s.拒绝("组合角色声明顺序不符");return r; }
        if (s.引用(rid, 结构键::结构含义角色宿主) != id
            || !s.归属(rid, 结构键::结构概念角色节点, id)) { s.拒绝("结构角色宿主不一致"); break; }
        新语言结构含义角色 role{};
        role.局部编号 = s.原始值<std::string>(rid, 结构键::结构含义角色编号);
        role.种类 = s.枚举<新语言知识角色种类>(rid, 结构键::结构含义角色种类, 6);
        if (!s.字段(rid,知识键(结构键::组合角色映射名)).empty()) {
            if (!组合) {s.拒绝("非组合角色含映射");return r;}
            r.定义.角色映射名.emplace(role.局部编号,s.原始值<std::string>(rid,结构键::组合角色映射名));
        }
        role.参数角色 = s.枚举<新语言知识参数角色>(rid, 结构键::结构含义角色参数,
            r.定义.种类==新语言结构信息种类::方法 ? static_cast<int>(新语言知识参数角色::对应示范)
            : 可读取动作角色 ? static_cast<int>(新语言知识参数角色::动作概念)
            : 局部短语 ? static_cast<int>(新语言知识参数角色::参照对象) : 14);
        role.可选 = 读结构布尔(s, rid, 结构键::结构含义角色可选);
        const auto 位组=读位置(s,rid,结构键::结构角色外参位置组,直接);
        for (const auto 位:位组) 关系项.参数组.push_back({位,新模板局部指称{role.局部编号}});
        for (std::size_t j=0;j<作用角色键.size();++j) {
            for (const auto i:读位置(s,rid,作用角色键[j],直接 || 组合)) {
                if (i<0 || static_cast<std::size_t>(i)>=层.size() || !逐层角色[i][j].empty()) {
                    s.拒绝("作用域角色越界或冲突"); return r;
                }
                逐层角色[i][j]=role.局部编号;
            }
        }
        const auto 关联 = s.引用组(rid,结构键::结构含义角色说明关系,0,1);
        if (!关联.empty())
            role.说明外参.emplace(关联.front(),s.原始值<std::int64_t>(rid,结构键::结构含义角色说明位置));
        else if (!s.字段(rid,知识键(结构键::结构含义角色说明位置)).empty())
            s.拒绝("说明位置缺少对应关系");
        const auto 类别末值 = 可读取动作角色 ? 新语言知识角色类别::动作概念 : 新语言知识角色类别::特征实例;
        for (auto v : s.原始值<std::vector<std::int64_t>>(rid, 结构键::结构含义角色类别组)) {
            if (v < 1 || v > static_cast<std::int64_t>(类别末值))
                s.拒绝("结构角色类别越界");
            role.允许类别组.push_back(static_cast<新语言知识角色类别>(v));
        }
        r.定义.含义角色组.push_back(std::move(role));
    }
    std::vector<新内容算子> 层组;
    if ((直接 || 组合) && s.状态==知识状态::已完成) {
        for (std::size_t i=0;i<层.size();++i) {
            if ((层[i]!=static_cast<int>(新内容算子种类::否定) && 层[i]!=static_cast<int>(新内容算子种类::态度)
                 && 层[i]!=static_cast<int>(新内容算子种类::引述))
                || 态度[i]<0 || 态度[i]>static_cast<int>(新态度种类::假设)
                || 确认[i]<0 || 确认[i]>static_cast<int>(新确认范围::填项内容)) {
                s.拒绝("作用域类型不合法"); return r;
            }
            新内容算子 a{static_cast<新内容算子种类>(层[i])};
            if (态度[i]) a.态度种类=static_cast<新态度种类>(态度[i]);
            if (确认[i]) a.确认范围=static_cast<新确认范围>(确认[i]);
            for (std::size_t j=0;j<作用角色键.size();++j)
                if (!逐层角色[i][j].empty()) a.角色组.push_back({!j && a.种类==新内容算子种类::引述 ? "原说话者" : !j && a.态度种类==新态度种类::假设 ? "提出者" : 作用角色名[j],新模板局部指称{逐层角色[i][j]}});
            层组.push_back(std::move(a));
        }
    }
    if (组合 && s.状态==知识状态::已完成) 读组合依据(s,id,r,std::move(层组));
    if (直接 && s.状态==知识状态::已完成) {
        std::ranges::sort(关系项.参数组,{},&新关系实例参数::逻辑位置);
        auto& 展开=r.定义.句型展开.emplace();
        const auto 用途=r.定义.细目==新语言结构目的细目::指令 ? 新表达用途::祈使 : r.定义.细目==新语言结构目的细目::陈述 ? 新表达用途::陈述 : 新表达用途::疑问;
        展开.根=新关系根定位{{},用途,0};
        for (auto& a:层组) {
            const auto 序号=static_cast<std::int64_t>(展开.内容项组.size());
            a.内容引用组.push_back(序号+1);
            展开.内容项组.push_back({序号,std::move(a)});
        }
        展开.内容项组.push_back({static_cast<std::int64_t>(层.size()),std::move(关系项)});
        const auto* 叶=单关系内容(r.定义);
        if (!叶 || !单关系位置合法(r.定义)) { s.拒绝("单关系作用域不一致"); return r; }
        r.基础句型=核基础句型(s,r.定义,*叶,知识状态::内部不一致);
        if (s.状态!=知识状态::已完成) return r;
    }
    auto normalized = r.定义;
    if (!规范结构概念(normalized) || normalized != r.定义)
        s.拒绝("保存的结构概念不是完整规范化声明");
    if (s.枚举语种 && s.状态==知识状态::已完成) s.枚举结构.emplace(id,r);
    return r;
}
基础组内字段内容 加结构概念(基础节点组追加请求& req, 知识读取现场& 知识, 基础组内字段内容 catalog,
    const 新语言结构概念定义& d, const std::string& version) {
    const auto ci = req.新节点组.size();
    req.新节点组.push_back(新结构节点(结构键::结构概念类型));
    auto& n = req.新节点组[ci];
    加结构字段(n, 结构键::结构概念宿主, catalog);
    加结构字段(n, 结构键::结构概念标识, 基础值{d.种子标识});
    const bool 局部短语 = d.为局部短语();
    if(d.参数限定) {
        加结构整数(n,结构键::局部投影,d.参数限定->投影);
        加结构整数(n,结构键::局部限定,d.参数限定->限定);
    }
    加结构整数(n, 结构键::结构概念种类, d.种类);
    if (!局部短语) 加结构整数(n, 结构键::结构概念细目, d.细目);
    if (d.操作) 加结构整数(n, 结构键::结构概念操作, *d.操作);
    加结构整数(n, 结构键::结构概念来源, d.来源);
    const auto* 叶=单关系内容(d);
    加结构整数(n, 结构键::结构概念布局格式, 局部短语 ? 局部短语布局 : 叶 ? 单关系布局 : d.有句型子项() ? 组合布局 : 2);
    加结构字段(n, 结构键::结构概念版本, 基础值{version});
    std::map<std::string,std::array<位序,3>> 层映射;
    if (叶) {
        if (!有效(核基础句型(知识,d,*叶,知识状态::输入拒绝))) return 基础组内节点引用{ci};
        加结构字段(n,结构键::结构基础关系,叶->定义);
    }
    if (叶 || (d.有句型子项() && !d.作用域.empty())) {
        位序 层,态度,确认;
        for (const auto& c:d.句型展开->内容项组) {
            if (&c==&d.句型展开->内容项组.back()
                || (d.有句型子项() && c.编号>=static_cast<std::int64_t>(d.作用域.size()))) break;
            const auto* a=std::get_if<新内容算子>(&c.内容);
            if (!a) throw std::logic_error("作用域缺少算子");
            层.push_back(static_cast<int>(a->种类));
            态度.push_back(a->态度种类 ? static_cast<int>(*a->态度种类) : 0);
            确认.push_back(a->确认范围 ? static_cast<int>(*a->确认范围) : 0);
            for (const auto& r:a->角色组) {
                const auto& id=std::get<新模板局部指称>(r.指称).局部角色;
                for (std::size_t j=0;j<作用角色键.size();++j)
                    if (r.名称==作用角色名[j] || (!j && a->态度种类==新态度种类::假设 && r.名称=="提出者") || (!j && a->种类==新内容算子种类::引述 && r.名称=="原说话者")) 层映射[id][j].push_back(c.编号);
            }
        }
        if (!层.empty()) {
            加结构字段(n,结构键::结构作用域种类组,基础值{std::move(层)});
            加结构字段(n,结构键::结构作用域态度组,基础值{std::move(态度)});
            加结构字段(n,结构键::结构作用域确认组,基础值{std::move(确认)});
        }
    }
    if (叶) {
        位序 未知;
        for (const auto& p:叶->参数组) if (std::holds_alternative<新明确未知>(p.取值)) 未知.push_back(p.逻辑位置);
        if (!未知.empty()) 加结构字段(n,结构键::结构明确未知位,基础值{std::move(未知)});
    } else if (d.有句型子项()) {
        std::vector<稳定编码> 句型;
        if (!组合取证(知识,d,句型,知识状态::输入拒绝)) return 基础组内节点引用{ci};
        写组合依据(n,d);
    }
    for (const auto& r : d.含义角色组) {
        const auto ri = req.新节点组.size();
        auto role = 新结构节点(结构键::结构含义角色类型);
        加结构字段(role, 结构键::结构含义角色宿主, 基础组内节点引用{ci});
        加结构字段(role, 结构键::结构含义角色编号, 基础值{r.局部编号});
        加结构整数(role, 结构键::结构含义角色种类, r.种类);
        加结构整数(role, 结构键::结构含义角色参数, r.参数角色);
        加结构整数(role, 结构键::结构含义角色可选, r.可选);
        if (d.有句型子项()) {
            加结构整数(role,结构键::组合角色序,static_cast<std::int64_t>(&r-d.含义角色组.data()+1));
            const auto i=d.角色映射名.find(r.局部编号);
            if (i!=d.角色映射名.end()) 加结构字段(role,结构键::组合角色映射名,基础值{i->second});
        }
        if (叶) {
            位序 位置;
            for (const auto& p:叶->参数组)
                if (const auto* v=std::get_if<新模板局部指称>(&p.取值); v && v->局部角色==r.局部编号)
                    位置.push_back(p.逻辑位置);
            if (!位置.empty()) 加结构字段(role,结构键::结构角色外参位置组,基础值{std::move(位置)});
        }
        if (auto it=层映射.find(r.局部编号); it!=层映射.end())
            for (std::size_t j=0;j<作用角色键.size();++j)
                if (!it->second[j].empty()) 加结构字段(role,作用角色键[j],基础值{std::move(it->second[j])});
        if (r.说明外参) {
            加结构字段(role,结构键::结构含义角色说明关系,r.说明外参->first);
            加结构整数(role,结构键::结构含义角色说明位置,r.说明外参->second);
        }
        std::vector<std::int64_t> classes;
        for (auto c : r.允许类别组) classes.push_back(static_cast<std::int64_t>(c));
        加结构字段(role, 结构键::结构含义角色类别组, 基础值{std::move(classes)});
        req.新节点组.push_back(std::move(role));
        加结构字段(req.新节点组[ci], 结构键::结构概念角色节点, 基础组内节点引用{ri});
    }
    return 基础组内节点引用{ci};
}
void 核模式语法已加锁(知识读取现场& s, 稳定编码 language,
    const 新语言表达模式定义& 模式, const 新语言结构概念定义& 结构,
    std::vector<新语言可执行语法约束>* 可执行 = nullptr);
void 核模式知识已加锁(知识读取现场& 现场,const 新语言表达模式信息& 模式,const 新语言结构概念定义& 结构) {
    if(!模式.定义.实现知识节点)return;
    const auto 知识=读取知识结构细节已加锁(*模式.定义.实现知识节点,现场);
    if(知识.状态!=知识状态::已完成||!知识.信息){现场.拒绝("模式实现知识不可读",知识.状态);return;}
    const auto 图=取知识含义图(知识.信息->定义);
    const auto 根=std::find_if(图.节点组.begin(),图.节点组.end(),[&](const auto& 节点){return 节点.局部编号==图.根含义编号;});
    const 新语言图含义节点* 目标=根==图.节点组.end()?nullptr:&*根;
    const bool 填项=结构.细目==新语言结构目的细目::填项问;
    if(填项&&目标&&目标->操作==新语言知识含义操作::信息请求&&目标->确认范围==新语言知识确认范围::填项内容
        &&目标->子含义组.size()==1&&目标->子含义组.front().用途==新语言子含义用途::被询内容) {
        const auto 子=std::find_if(图.节点组.begin(),图.节点组.end(),[&](const auto& 节点){return 节点.局部编号==目标->子含义组.front().子含义编号;});
        目标=子==图.节点组.end()?nullptr:&*子;
        if(目标&&(目标->操作!=新语言知识含义操作::特征描述||目标->作用域!=新语言知识作用域::提问范围
            ||目标->特征值分支||std::count_if(目标->角色组.begin(),目标->角色组.end(),[](const auto& r){return r.种类==新语言知识角色种类::查询变量;})!=1))目标=nullptr;
    }else if(填项)目标=nullptr;
    if(!目标||目标->操作!=结构.操作||目标->角色组.size()!=结构.含义角色组.size()
        ||知识.信息->定义.结构.语言节点!=模式.语言节点
        ||(((结构.细目==新语言结构目的细目::是非问)||填项)!=(知识.信息->定义.目标.目的==新语言知识表达目的::提问))
        ||((结构.种类==新语言结构信息种类::行动请求)!=(目标->操作==新语言知识含义操作::行动请求))
        ||(目标->操作==新语言知识含义操作::行动请求
            &&(结构.细目!=新语言结构目的细目::指令||目标->作用域!=新语言知识作用域::请求范围
                ||知识.信息->定义.目标.目的!=新语言知识表达目的::提出需求))) {
        现场.拒绝("模式实现知识根签名不相容");return;
    }
    std::map<std::string,新语言局部角色引用> 映射;
    for(const auto& 项:模式.定义.知识角色映射组) {
        const auto 含义=项.知识图含义编号.value_or(图.根含义编号);
        if(含义!=目标->局部编号||项.知识图含义编号==图.根含义编号){现场.拒绝("模式含义映射非规范或指向非目标含义");return;}
        映射.emplace(项.含义角色局部编号,新语言局部角色引用{含义,项.知识图根角色编号});
    }
    for(const auto& 角色:结构.含义角色组) {
        if(!映射.contains(角色.局部编号)){现场.拒绝("模式知识缺角色映射");return;}
        const auto 图角色=std::find_if(目标->角色组.begin(),目标->角色组.end(),[&](const auto& 项){return 项.局部编号==映射.at(角色.局部编号).角色编号;});
        const auto 参数=std::find_if(目标->参数组.begin(),目标->参数组.end(),[&](auto 项){return 项.参数==角色.参数角色&&项.规则角色==映射.at(角色.局部编号).角色编号;});
        if(图角色==目标->角色组.end()||参数==目标->参数组.end()||角色.种类!=图角色->种类
            ||角色.允许类别组!=图角色->必要约束组.front().允许类别组){现场.拒绝("模式SC与图角色类型或参数不相容");return;}
    }
    const auto& 项组=知识.信息->定义.结构.有序项组;
    if(项组.size()!=模式.定义.组成项组.size()){现场.拒绝("模式与知识结构长度不一致");return;}
    std::size_t 固定位置=0;
    for(std::size_t 位置=0;位置<项组.size();++位置) {
        const auto& 组成=模式.定义.组成项组[位置];
        if(const auto* 词=std::get_if<新语言知识固定词项>(&项组[位置].载荷)) {
            if(组成.种类!=新语言表达组成种类::固定词面||固定位置>=模式.固定词条节点组.size()
                ||词->词条节点!=模式.固定词条节点组[固定位置++]){现场.拒绝("模式固定词与知识不一致");return;}
        }else {
            const auto 槽=std::find_if(模式.定义.映射组.begin(),模式.定义.映射组.end(),[&](const auto& 项){return 项.槽位字母==组成.槽位字母;});
            if(组成.种类!=新语言表达组成种类::模式槽位||槽==模式.定义.映射组.end()||!映射.contains(槽->含义角色局部编号)){现场.拒绝("模式槽没有知识映射");return;}
            const auto 预期=映射.at(槽->含义角色局部编号);
            const auto* 角色=std::get_if<新语言知识图角色表达项>(&项组[位置].载荷);
            const auto* 子=std::get_if<新语言知识图子规则项>(&项组[位置].载荷);
            if((!角色||角色->角色!=预期)&&(!子||子->子角色!=预期)){现场.拒绝("模式槽未指向本知识根角色");return;}
        }
    }
}
void 核模式短语约束已加锁(知识读取现场&, 稳定编码 语言,
    const 新语言表达模式定义&, std::vector<稳定编码>& 受阻);

新语言表达模式信息 读结构模式(知识读取现场& s, 稳定编码 id, std::vector<稳定编码>& blocked,
    新语言结构概念信息* 随读结构 = nullptr) {
    HY_EGO_TIME_FUNCTION(L"读结构模式");
    新语言表达模式信息 r{}; r.节点 = id;
    if (s.状态 != 知识状态::已完成) return r;
    if (const auto 已读 = s.已读表达模式.find(id); 已读 != s.已读表达模式.end()) {
        // 已读闭包只保存模式。调用方需要结构时仍从当前现场取材。
        if (随读结构) *随读结构 = 读结构概念(s, 已读->second.结构概念节点, blocked);
        return 已读->second;
    }
    if (!s.活动表达模式.insert(id).second) {
        s.拒绝("表达模式的子项依赖形成环");
        return r;
    }
    struct 模式读取离域 final {
        std::set<稳定编码>& 活动;
        稳定编码 节点;
        ~模式读取离域() { 活动.erase(节点); }
    } 离域{s.活动表达模式,id};
    if (!s.类型(id, 结构键::表达模式类型, {结构键::表达模式语言, 结构键::表达模式结构概念,
        结构键::表达模式标识, 结构键::表达模式版本, 结构键::表达模式槽字母, 结构键::表达模式槽可选,
        结构键::表达模式组成种类, 结构键::表达模式组成词面, 结构键::表达模式组成槽,
        结构键::表达模式映射槽, 结构键::表达模式映射角色, 结构键::表达模式语法编号,
        结构键::表达模式修饰槽, 结构键::表达模式固定词条,结构键::模式实现知识,
        结构键::模式知识角色映射,结构键::表达模式槽配对边界,结构键::模式短语约束})) return r;
    r.语言节点 = s.引用(id, 结构键::表达模式语言);
    if (!读取语言信息(r.语言节点)) s.拒绝("模式语言不可读", 知识状态::引用不可读);
    (void)s.节点(r.语言节点);
    r.结构概念节点 = s.引用(id, 结构键::表达模式结构概念);
    auto c = 读结构概念(s, r.结构概念节点, blocked);
    r.定义.模式标识 = s.原始值<std::string>(id, 结构键::表达模式标识);
    r.种子版本 = 读种子批次(s, id, 结构键::表达模式版本);
    const auto names = 读结构值组<std::string>(s, id, 结构键::表达模式槽字母);
    const auto optional = 读结构值组<std::int64_t>(s, id, 结构键::表达模式槽可选);
    if (names.size() != optional.size()) s.拒绝("模式槽位组长度不一致");
    else for (std::size_t i = 0; i < names.size(); ++i) {
        if (optional[i] != 0 && optional[i] != 1) s.拒绝("模式可选标记不合法");
        r.定义.槽位表.push_back({names[i], optional[i] == 1});
    }
    const auto 边界组 = 读结构值组<std::string>(s, id, 结构键::表达模式槽配对边界);
    if (边界组.size()%3 != 0) s.拒绝("模式槽配对边界载荷不完整");
    else for (std::size_t i=0; i<边界组.size(); i+=3) {
        const auto 槽 = std::ranges::find(r.定义.槽位表, 边界组[i], &新语言表达模式槽位::字母);
        if (槽 == r.定义.槽位表.end() || 槽->配对边界) { s.拒绝("模式槽配对边界归属异常"); break; }
        槽->配对边界 = 新表达槽配对边界{边界组[i+1],边界组[i+2]};
    }
    const auto kinds = 读结构值组<std::int64_t>(s, id, 结构键::表达模式组成种类);
    const auto words = 读结构值组<std::string>(s, id, 结构键::表达模式组成词面);
    const auto slots = 读结构值组<std::string>(s, id, 结构键::表达模式组成槽);
    std::size_t wi = 0, si = 0;
    for (auto k : kinds) {
        if (k == 1 && wi < words.size()) r.定义.组成项组.push_back({新语言表达组成种类::固定词面, words[wi++], {}});
        else if (k == 2 && si < slots.size()) r.定义.组成项组.push_back({新语言表达组成种类::模式槽位, {}, slots[si++]});
        else if (k == 3 && wi < words.size() && si < slots.size())
            r.定义.组成项组.push_back({新语言表达组成种类::词条约束槽位, words[wi++], slots[si++]});
        else s.拒绝("模式组成载荷不合法");
    }
    if (wi != words.size() || si != slots.size()) s.拒绝("模式组成字段多余");
    const auto ms = 读结构值组<std::string>(s, id, 结构键::表达模式映射槽);
    const auto mr = 读结构值组<std::string>(s, id, 结构键::表达模式映射角色);
    if (ms.size() != mr.size()) s.拒绝("模式映射组长度不一致");
    else for (std::size_t i = 0; i < ms.size(); ++i) r.定义.映射组.push_back({ms[i], mr[i]});
    r.定义.适用语法编号组 = 读结构值组<std::string>(s, id, 结构键::表达模式语法编号);
    r.定义.修饰槽标识组 = 读结构值组<std::string>(s, id, 结构键::表达模式修饰槽);
    const auto 实现=s.引用组(id,结构键::模式实现知识,0,1);
    if(!实现.empty())r.定义.实现知识节点=实现.front();
    for(auto 映射:s.引用组(id,结构键::模式知识角色映射)) {
        if(!s.类型(映射,结构键::模式知识映射类型,{结构键::模式知识映射宿主,结构键::模式知识映射含义角色,结构键::模式知识映射图角色,结构键::模式知识映射含义编号})
            ||s.引用(映射,结构键::模式知识映射宿主)!=id||!s.归属(映射,结构键::模式知识角色映射,id))return r;
        r.定义.知识角色映射组.push_back({s.原始值<std::string>(映射,结构键::模式知识映射含义角色),s.原始值<std::int64_t>(映射,结构键::模式知识映射图角色)});
        if(!s.字段(映射,知识键(结构键::模式知识映射含义编号)).empty())r.定义.知识角色映射组.back().知识图含义编号=s.原始值<std::int64_t>(映射,结构键::模式知识映射含义编号);
    }
    for (auto 约束 : s.引用组(id,结构键::模式短语约束)) {
        if (!s.类型(约束,结构键::模式短语约束类型,{结构键::模式短语约束宿主,
            结构键::模式短语约束角色,结构键::模式短语约束描述})
            || s.引用(约束,结构键::模式短语约束宿主) != id
            || !s.归属(约束,结构键::模式短语约束,id)) {
            s.拒绝("特征短语约束的模式宿主不一致"); return r;
        }
        r.定义.短语约束组.push_back({s.原始值<std::string>(约束,结构键::模式短语约束角色),
            s.引用(约束,结构键::模式短语约束描述)});
    }
    // 同一固定词可出现多次，故不能用去重引用组读取。
    for (const auto* f : s.字段(id, 知识键(结构键::表达模式固定词条))) {
        const auto* ref = std::get_if<稳定编码>(&f->内容);
        if (!ref || !有效(*ref)) s.拒绝("固定词引用不合法");
        else { r.固定词条节点组.push_back(*ref); (void)s.节点(*ref); }
    }
    if (r.固定词条节点组.size() != words.size()) {
        blocked.push_back(id); 整理受阻(blocked); s.拒绝("旧模式缺少正式固定词绑定", 知识状态::未支持);
    }
    if (!核结构模式(r.定义, c.定义))
        s.拒绝("模式与所属结构概念定义不一致");
    if (s.状态 == 知识状态::已完成)
        核模式语法已加锁(s, r.语言节点, r.定义, c.定义, &r.可执行语法);
    if (s.状态 == 知识状态::已完成)
        核模式短语约束已加锁(s,r.语言节点,r.定义,blocked);
    if(s.状态==知识状态::已完成)核模式知识已加锁(s,r,c.定义);
    if (s.状态 == 知识状态::已完成) {
        s.已读表达模式.emplace(id,r);
        // 同一次解码的结构交给上层约束核验，原始节点仍留在结构组参与闭包复核。
        if (随读结构) *随读结构 = std::move(c);
    }
    return r;
}
void 核模式短语约束已加锁(知识读取现场& 现场, 稳定编码 语言,
    const 新语言表达模式定义& 定义, std::vector<稳定编码>& 受阻) {
    for (const auto& 约束 : 定义.短语约束组) {
        新语言结构概念信息 结构{};
        const auto 短语 = 读结构模式(现场,约束.描述模式,受阻,&结构);
        if (现场.状态 != 知识状态::已完成) return;
        if (短语.语言节点 != 语言 || 结构.定义.种类 != 新语言结构信息种类::局部特征短语) {
            现场.拒绝("特征短语约束须引用同语种局部描述"); return;
        }
    }
}

基础组内新节点 形成表达模式节点(稳定编码 language, 基础组内字段内容 conceptRef,
    const 新语言表达模式定义& d, const std::string& version, const std::vector<稳定编码>& words) {
    auto n = 新结构节点(结构键::表达模式类型);
    加结构字段(n, 结构键::表达模式语言, language); 加结构字段(n, 结构键::表达模式结构概念, conceptRef);
    加结构字段(n, 结构键::表达模式标识, 基础值{d.模式标识}); 加结构字段(n, 结构键::表达模式版本, 基础值{version});
    for (const auto& x : d.槽位表) {
        加结构字段(n, 结构键::表达模式槽字母, 基础值{x.字母});
        加结构整数(n, 结构键::表达模式槽可选, x.可选);
        if (x.配对边界) {
            加结构字段(n,结构键::表达模式槽配对边界,基础值{x.字母});
            加结构字段(n,结构键::表达模式槽配对边界,基础值{x.配对边界->左});
            加结构字段(n,结构键::表达模式槽配对边界,基础值{x.配对边界->右});
        }
    }
    for (const auto& x : d.组成项组) {
        加结构整数(n, 结构键::表达模式组成种类, x.种类);
        if (组成项有正式词面(x.种类)) 加结构字段(n, 结构键::表达模式组成词面, 基础值{x.词面});
        if (x.种类 != 新语言表达组成种类::固定词面) 加结构字段(n, 结构键::表达模式组成槽, 基础值{x.槽位字母});
    }
    for (auto id : words) 加结构字段(n, 结构键::表达模式固定词条, id);
    for (const auto& x : d.映射组) {
        加结构字段(n, 结构键::表达模式映射槽, 基础值{x.槽位字母});
        加结构字段(n, 结构键::表达模式映射角色, 基础值{x.含义角色局部编号});
    }
    for (const auto& x : d.适用语法编号组) 加结构字段(n, 结构键::表达模式语法编号, 基础值{x});
    for (const auto& x : d.修饰槽标识组) 加结构字段(n, 结构键::表达模式修饰槽, 基础值{x});
    if(d.实现知识节点)加结构字段(n,结构键::模式实现知识,*d.实现知识节点);
    return n;
}
void 追加模式知识映射(基础节点组追加请求& 请求,std::size_t 模式索引,const 新语言表达模式定义& 定义) {
    for(const auto& 映射:定义.知识角色映射组) {
        const auto 索引=请求.新节点组.size();auto 节点=新结构节点(结构键::模式知识映射类型);
        加结构字段(节点,结构键::模式知识映射宿主,基础组内节点引用{模式索引});
        加结构字段(节点,结构键::模式知识映射含义角色,基础值{映射.含义角色局部编号});加结构整数(节点,结构键::模式知识映射图角色,映射.知识图根角色编号);
        if(映射.知识图含义编号)加结构整数(节点,结构键::模式知识映射含义编号,*映射.知识图含义编号);
        请求.新节点组.push_back(std::move(节点));加结构字段(请求.新节点组[模式索引],结构键::模式知识角色映射,基础组内节点引用{索引});
    }
}
void 追加模式短语约束(基础节点组追加请求& 请求, std::size_t 模式索引, const 新语言表达模式定义& 定义) {
    for (const auto& 约束 : 定义.短语约束组) {
        const auto 索引 = 请求.新节点组.size();
        auto 节点 = 新结构节点(结构键::模式短语约束类型);
        加结构字段(节点,结构键::模式短语约束宿主,基础组内节点引用{模式索引});
        加结构字段(节点,结构键::模式短语约束角色,基础值{约束.局部角色});
        加结构字段(节点,结构键::模式短语约束描述,约束.描述模式);
        请求.新节点组.push_back(std::move(节点));
        加结构字段(请求.新节点组[模式索引],结构键::模式短语约束,基础组内节点引用{索引});
    }
}
bool 模式字段与声明相同(知识读取现场& 现场,稳定编码 身份,基础组内新节点 声明) {
    for(auto 映射:现场.引用组(身份,结构键::模式知识角色映射))加结构字段(声明,结构键::模式知识角色映射,映射);
    for (auto 约束 : 现场.引用组(身份,结构键::模式短语约束))
        加结构字段(声明,结构键::模式短语约束,约束);
    return 结构字段与声明相同(现场,身份,声明,结构键::表达模式版本);
}
bool 合法语法分支(新语法条件分支 分支) {
    return 分支 == 新语法条件分支::前件 || 分支 == 新语法条件分支::后件;
}

bool 合法语法角色端点(const 新语法子项角色端点& 端点) {
    return 结构非空UTF8(端点.子项角色) && 合法语法分支(端点.分支)
        && 端点.角色 == 新语法端点角色::静态主体;
}

bool 核结构语法载荷(const 新语言语法规则定义& 定义) {
    const auto 数量 = 定义.角色出现数.has_value() + 定义.子项根算子.has_value()
        + 定义.子项角色引用相同.has_value() + 定义.子项模式.has_value() + 定义.角色先后.has_value();
    if (数量 == 0) return !定义.依据语法规则;
    if (数量 != 1 || (定义.依据语法规则 && !有效(*定义.依据语法规则))) return false;
    if (const auto& 序 = 定义.角色先后)
        return 定义.种类 == 新语言语法种类::语序 && 定义.依据语法规则
            && 结构非空UTF8(序->前角色) && 结构非空UTF8(序->后角色) && 序->前角色 != 序->后角色;
    if (const auto& 约束 = 定义.子项模式)
        return 定义.种类 == 新语言语法种类::语序 && 定义.依据语法规则
            && 结构非空UTF8(约束->子项角色) && 有效(约束->子句模式);
    if (定义.种类 != 新语言语法种类::一致) return false;
    if (const auto& 约束 = 定义.角色出现数)
        return 结构非空UTF8(约束->局部角色) && 约束->最少 >= 0 && 约束->最多 >= 约束->最少;
    if (const auto& 约束 = 定义.子项根算子)
        return 结构非空UTF8(约束->子项角色)
            && 约束->根算子 >= 新内容算子种类::否定 && 约束->根算子 <= 新内容算子种类::量化;
    const auto& 约束 = *定义.子项角色引用相同;
    return 合法语法角色端点(约束.左) && 合法语法角色端点(约束.右)
        && 约束.左.子项角色 != 约束.右.子项角色;
}

新语言语法规则信息 读结构语法(知识读取现场&, 稳定编码, bool 允许依据 = true);

void 核结构语法依据(知识读取现场& s, 稳定编码 依据, 稳定编码 语言, 新语言语法种类 种类) {
    const auto 原规则 = 读结构语法(s,依据,false);
    if (s.状态 != 知识状态::已完成) return;
    const auto& 原定义 = 原规则.定义;
    if (原规则.语言节点 != 语言 || 原定义.种类 != 种类
        || 原定义.角色出现数 || 原定义.子项根算子 || 原定义.子项角色引用相同 || 原定义.子项模式 || 原定义.角色先后)
        s.拒绝("语法依据须为同语种同类别原规则");
}

const 新关系出现* 读取否定归类子项(const 新关系实例树&, const 新关系出现&);

void 核语法子句模式(知识读取现场& s, 稳定编码 语言, const 新语法子项模式约束& 约束) {
    std::vector<稳定编码> 受阻;
    新语言结构概念信息 结构{};
    const auto 模式 = 读结构模式(s,约束.子句模式,受阻,&结构);
    if (s.状态 != 知识状态::已完成) return;
    const auto& 槽组 = 模式.定义.槽位表;
    const auto& 组成 = 模式.定义.组成项组;
    if (模式.语言节点 != 语言 || !结构.定义.句型展开 || 组成.empty()
        || 组成.back().种类 != 新语言表达组成种类::模式槽位) {
        s.拒绝("语法约束引用的必须是同语种的嵌入表达模式");
        return;
    }
    const auto 槽 = std::ranges::find(槽组,组成.back().槽位字母,&新语言表达模式槽位::字母);
    const auto& 网 = *结构.定义.句型展开;
    if (槽 == 槽组.end() || 槽->可选 || 网.根.has_value()==false
        || 网.根.value().表达用途 != 新表达用途::陈述) {
        s.拒绝("语法约束引用的必须是含必需末槽的正式陈述子句");
        return;
    }
    const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    if (根 == 网.内容项组.end()) {
        s.拒绝("语法约束引用的子句模板缺少根");
        return;
    }
    const auto* 静态 = std::get_if<新静态含义单元>(&根->内容);
    const auto* 事件 = std::get_if<新事件含义单元>(&根->内容);
    const auto* 篇章 = std::get_if<新篇章组合>(&根->内容);
    using K = 新语言结构信息种类;
    const auto 种类 = 结构.定义.种类;
    if ((种类 == K::归类 && 静态 && std::holds_alternative<新概念归属谓项>(静态->谓项))
        || (种类 == K::动作陈述 && ((事件 && 事件->动作发生 && !事件->状态变化 && !事件->关联主张)
            || 读取完成动作否定子项(网,*根)))
        || (种类 == K::复合含义 && 篇章 && (篇章->种类 != 新篇章组合种类::文本顺序
            || 识别正式句号闭合句组(模式,结构.定义) == 新句号闭合句组文面::子项))
        || (种类 == K::否定归类 && 读取否定归类子项(网,*根))
        || 是双分支条件算子(*根)) return;
    s.拒绝("语法约束引用的陈述子句不受正式模式视图支持");
}

新语言语法规则信息 读结构语法(知识读取现场& s, 稳定编码 id, bool 允许依据) {
    新语言语法规则信息 r{}; r.节点 = id;
    知识读取现场::字段基数 基数;
    if (!s.类型(id, 结构键::语法规则类型, {结构键::语法规则语言, 结构键::语法规则编号,
        结构键::语法规则种类, 结构键::语法规则条件, 结构键::语法规则结果,
        结构键::语法规则版本, 结构键::语法规则来源,
        结构键::语法角色出现约束角色, 结构键::语法角色出现约束范围,
        结构键::语法子项根约束角色, 结构键::语法子项根约束算子,
        结构键::语法子项引用相同左角色, 结构键::语法子项引用相同右角色,
        结构键::语法子项引用相同端点, 结构键::语法依据规则,
        结构键::语法子项模式约束角色, 结构键::语法子项模式约束模式,
        结构键::语法前角色, 结构键::语法后角色}, &基数)) return r;
    const auto 依据 = s.引用组(id,结构键::语法依据规则,0,1);
    if (!依据.empty()) {
        if (!允许依据 || 依据.front() == id) {
            s.拒绝("语法依据不能引用自身或继续引用");
            return r;
        }
        r.定义.依据语法规则 = 依据.front();
    }
    r.语言节点 = s.引用(id, 结构键::语法规则语言);
    (void)s.节点(r.语言节点);
    if (!读取语言信息(r.语言节点)) s.拒绝("语法语言不可读", 知识状态::引用不可读);
    r.定义.编号 = s.原始值<std::string>(id, 结构键::语法规则编号);
    r.定义.种类 = s.枚举<新语言语法种类>(id, 结构键::语法规则种类, 3);
    r.定义.条件 = s.原始值<std::string>(id, 结构键::语法规则条件);
    r.定义.结果文本 = s.原始值<std::string>(id, 结构键::语法规则结果);
    const auto 角色数 = 基数[结构键::语法角色出现约束角色];
    const auto 范围数 = 基数[结构键::语法角色出现约束范围];
    if (角色数 || 范围数) {
        if (角色数 != 1 || 范围数 != 1) s.拒绝("语法出现范围载荷不完整");
        else {
            auto 角色 = s.原始值<std::string>(id,结构键::语法角色出现约束角色);
            const auto 范围 = s.原始值<std::vector<std::int64_t>>(id,结构键::语法角色出现约束范围);
            if (范围.size() != 2) s.拒绝("语法出现范围不合法");
            else r.定义.角色出现数 = 新语法角色出现数约束{std::move(角色),范围[0],范围[1]};
        }
    }
    const auto 根角色 = 基数[结构键::语法子项根约束角色];
    const auto 根算子 = 基数[结构键::语法子项根约束算子];
    if (根角色 || 根算子) {
        if (根角色 != 1 || 根算子 != 1) s.拒绝("语法子项根载荷不完整");
        else r.定义.子项根算子 = 新语法子项根算子约束{
            s.原始值<std::string>(id,结构键::语法子项根约束角色),
            s.枚举<新内容算子种类>(id,结构键::语法子项根约束算子,static_cast<int>(新内容算子种类::量化))};
    }
    const auto 左角色 = 基数[结构键::语法子项引用相同左角色];
    const auto 右角色 = 基数[结构键::语法子项引用相同右角色];
    const auto 端点字段 = 基数[结构键::语法子项引用相同端点];
    if (左角色 || 右角色 || 端点字段) {
        if (左角色 != 1 || 右角色 != 1 || 端点字段 != 1) s.拒绝("语法子项引用约束载荷不完整");
        else {
            const auto 端点 = s.原始值<std::vector<std::int64_t>>(id,结构键::语法子项引用相同端点);
            const auto 合法分支值 = [](auto 值) {
                return 值 == static_cast<std::int64_t>(新语法条件分支::前件)
                    || 值 == static_cast<std::int64_t>(新语法条件分支::后件);
            };
            const auto 主体值 = static_cast<std::int64_t>(新语法端点角色::静态主体);
            if (端点.size() != 4 || !合法分支值(端点[0]) || !合法分支值(端点[2])
                || 端点[1] != 主体值 || 端点[3] != 主体值) s.拒绝("语法子项引用端点不合法");
            else r.定义.子项角色引用相同 = 新语法子项角色引用相同约束{
                {s.原始值<std::string>(id,结构键::语法子项引用相同左角色),
                    static_cast<新语法条件分支>(端点[0]),新语法端点角色::静态主体},
                {s.原始值<std::string>(id,结构键::语法子项引用相同右角色),
                    static_cast<新语法条件分支>(端点[2]),新语法端点角色::静态主体}};
        }
    }
    const auto 子模式角色 = 基数[结构键::语法子项模式约束角色];
    const auto 子模式引用 = 基数[结构键::语法子项模式约束模式];
    if (子模式角色 || 子模式引用) {
        if (子模式角色 != 1 || 子模式引用 != 1) s.拒绝("语法子句模式载荷不完整");
        else r.定义.子项模式 = 新语法子项模式约束{
            s.原始值<std::string>(id,结构键::语法子项模式约束角色),
            s.引用(id,结构键::语法子项模式约束模式)};
    }
    if (基数[结构键::语法前角色] || 基数[结构键::语法后角色]) {
        if (基数[结构键::语法前角色] != 1 || 基数[结构键::语法后角色] != 1)
            s.拒绝("语法先后约束缺少唯一前后角色");
        else r.定义.角色先后 = 新语法角色先后约束{
            s.原始值<std::string>(id,结构键::语法前角色),
            s.原始值<std::string>(id,结构键::语法后角色)};
    }
    if (!核结构语法载荷(r.定义)) s.拒绝("语法约束载荷冲突或不合法");
    r.种子版本 = 读种子批次(s, id, 结构键::语法规则版本);
    r.来源 = s.枚举<新语言结构来源种类>(id, 结构键::语法规则来源, 3);
    if (!结构非空UTF8(r.定义.编号) || !结构非空UTF8(r.定义.结果文本)
        || !新_语言类::严格UTF8字节串有效(r.定义.条件))
        s.拒绝("语法文本不合法");
    if (s.状态 == 知识状态::已完成 && r.定义.依据语法规则)
        核结构语法依据(s,*r.定义.依据语法规则,r.语言节点,r.定义.种类);
    if (s.状态 == 知识状态::已完成 && r.定义.子项模式)
        核语法子句模式(s,r.语言节点,*r.定义.子项模式);
    return r;
}
基础组内新节点 形成结构语法(稳定编码 lang, const 新语言语法规则定义& d, const std::string& v,
    新语言结构来源种类 来源=新语言结构来源种类::种子) {
    auto n = 新结构节点(结构键::语法规则类型);
    加结构字段(n, 结构键::语法规则语言, lang); 加结构字段(n, 结构键::语法规则编号, 基础值{d.编号});
    加结构整数(n, 结构键::语法规则种类, d.种类); 加结构字段(n, 结构键::语法规则条件, 基础值{d.条件});
    加结构字段(n, 结构键::语法规则结果, 基础值{d.结果文本}); 加结构字段(n, 结构键::语法规则版本, 基础值{v});
    if (const auto& 约束 = d.角色出现数) {
        加结构字段(n,结构键::语法角色出现约束角色,基础值{约束->局部角色});
        加结构字段(n,结构键::语法角色出现约束范围,基础值{std::vector<std::int64_t>{约束->最少,约束->最多}});
    }
    if (const auto& 约束 = d.子项根算子) {
        加结构字段(n,结构键::语法子项根约束角色,基础值{约束->子项角色});
        加结构整数(n,结构键::语法子项根约束算子,约束->根算子);
    }
    if (const auto& 约束 = d.子项角色引用相同) {
        加结构字段(n,结构键::语法子项引用相同左角色,基础值{约束->左.子项角色});
        加结构字段(n,结构键::语法子项引用相同右角色,基础值{约束->右.子项角色});
        加结构字段(n,结构键::语法子项引用相同端点,基础值{std::vector<std::int64_t>{
            static_cast<std::int64_t>(约束->左.分支),static_cast<std::int64_t>(约束->左.角色),
            static_cast<std::int64_t>(约束->右.分支),static_cast<std::int64_t>(约束->右.角色)}});
    }
    if (const auto& 序 = d.角色先后) {
        加结构字段(n,结构键::语法前角色,基础值{序->前角色});
        加结构字段(n,结构键::语法后角色,基础值{序->后角色});
    }
    if (d.依据语法规则) 加结构字段(n,结构键::语法依据规则,*d.依据语法规则);
    if (const auto& 约束 = d.子项模式) {
        加结构字段(n,结构键::语法子项模式约束角色,基础值{约束->子项角色});
        加结构字段(n,结构键::语法子项模式约束模式,约束->子句模式);
    }
    加结构整数(n, 结构键::语法规则来源, 来源); return n;
}
新语言量词搭配信息 读结构量词(知识读取现场& s, 稳定编码 id) {
    新语言量词搭配信息 r{}; r.节点 = id;
    if (!s.类型(id, 结构键::量词搭配类型, {结构键::量词搭配语言, 结构键::量词搭配词面,
        结构键::量词搭配回退, 结构键::量词搭配版本})) return r;
    r.语言节点 = s.引用(id, 结构键::量词搭配语言); (void)s.节点(r.语言节点);
    r.量词词面 = s.原始值<std::string>(id, 结构键::量词搭配词面);
    r.种子版本 = s.原始值<std::string>(id, 结构键::量词搭配版本);
    r.是回退默认 = 读结构布尔(s, id, 结构键::量词搭配回退);
    if (!结构非空UTF8(r.量词词面) || !结构非空UTF8(r.种子版本)) s.拒绝("量词文本不合法");
    return r;
}
// 反向索引只发现身份。完整来源节点留在本次现场，供最终联合复核或原子预期。
std::vector<稳定编码> 查结构反向(知识读取现场& s, 稳定编码 target, 结构键 key) {
    HY_EGO_TIME_FUNCTION(L"查结构反向");
    std::vector<稳定编码> ids;
    auto r = 全局基础数据集.查询字段引用节点结构(target, 知识键(key));
    if (r.状态 != 基础结构操作状态::已完成) { s.拒绝("结构反查失败", 基础知识状态(r.状态)); return ids; }
    std::set<稳定编码> seen;
    for (auto& n : r.来源节点组) {
        const auto id = n.节点.编码;
        if (!seen.insert(id).second) { s.拒绝("结构反查重复身份"); break; }
        if (s.枚举语种==target && key==结构键::表达模式语言 && 有效(id)
            && s.结构组.try_emplace(id,std::move(n)).second) {
            // 反查已给出完整结构，出锁后仍独立复查所有结构、入向来源和词端点。
            ids.push_back(id);
            continue;
        }
        const auto* prev = s.节点(id);
        if (!prev || !基础结构相等(*prev, n)) { s.拒绝("结构反查读取漂移", 知识状态::读取漂移); break; }
        ids.push_back(id);
    }
    return ids;
}
知识状态 核表达模式全集(稳定编码 语言, std::vector<稳定编码>& 发现源,
    const std::vector<基础联合节点快照>& 联合) {
    HY_EGO_TIME_FUNCTION(L"核表达模式全集");
    std::map<稳定编码, const 基础节点结构*> 结构组;
    const 基础联合节点快照* 语言快照 = nullptr;
    for (const auto& 节点 : 联合) {
        const auto 编码 = 节点.结构.节点.编码;
        if (!结构组.emplace(编码, &节点.结构).second) return 知识状态::内部不一致;
        if (编码 == 语言) 语言快照 = &节点;
    }
    if (!语言快照) return 知识状态::内部不一致;

    const auto 语言键 = 知识键(结构键::表达模式语言);
    std::map<稳定编码, const 基础字段关系*> 成员;
    for (const auto& 入向 : 语言快照->入向字段组) {
        if (入向.字段节点 != 语言键) continue;
        const auto* 目标 = std::get_if<稳定编码>(&入向.内容);
        if (!有效(入向.编码) || !有效(入向.所属节点) || !目标 || *目标 != 语言
            || !成员.emplace(入向.所属节点, &入向).second) return 知识状态::内部不一致;
    }
    // 用过滤前的成员比较入向全集，空集也依赖语种节点自己的联合读回。
    std::sort(发现源.begin(), 发现源.end());
    if (发现源.size() != 成员.size() || !std::equal(发现源.begin(), 发现源.end(), 成员.begin(),
        [](稳定编码 源, const auto& 成员项) { return 源 == 成员项.first; })) return 知识状态::读取漂移;

    for (const auto& [源, 入向] : 成员) {
        const auto 节点 = 结构组.find(源);
        if (节点 == 结构组.end()) return 知识状态::内部不一致;
        const 基础字段关系* 引用 = nullptr;
        for (const auto& 字段 : 节点->second->字段组) {
            if (字段.字段节点 != 语言键) continue;
            if (引用 || 字段 != *入向) return 知识状态::内部不一致;
            引用 = &字段;
        }
        if (!引用) return 知识状态::内部不一致;
    }
    return 知识状态::已完成;
}
// 两个登记入口从查重至原子追加连续持有新语言互斥。正式登记键只由语言所有者写入。
// 多条语法编号共用一次反查。任一确定不同的键分量即可排除，无法排除时缺项不等于未命中。
std::vector<std::optional<稳定编码>> 查登记同键已加锁(知识读取现场& s, 稳定编码 语种,
    std::span<const std::string> 标识组, std::optional<稳定编码> 结构 = {},
    const 语法登记范围* 登记 = nullptr) {
    HY_EGO_TIME_FUNCTION(L"查登记同键已加锁");
    const auto 语言键 = 知识键(结构 ? 结构键::表达模式语言 : 结构键::语法规则语言);
    const auto 标识键 = 知识键(结构 ? 结构键::表达模式标识 : 结构键::语法规则编号);
    try {
        std::vector<std::optional<稳定编码>> 命中组(标识组.size());
        if (s.枚举语种==语种 && !结构 && !登记 && !s.待查登记) {
            if (!s.枚举语法) {
                auto& 索引=s.枚举语法.emplace();
                for (const auto& 来源:全局基础数据集.查询目标字段(语种,语言键)) {
                    const auto 字段=全局基础数据集.查询字段(来源.所属节点,标识键);
                    const auto* 名=唯一字符串值(字段);
                    if (!名) {s.拒绝("登记标识不明确",知识状态::引用不可读);return {};}
                    const auto [i,新增]=索引.try_emplace(*名,来源.所属节点);
                    if (!新增) i->second.reset();
                }
            }
            for (std::size_t i=0;i<标识组.size();++i) {
                const auto it=s.枚举语法->find(标识组[i]);
                if (it==s.枚举语法->end()) continue;
                if (!it->second) {s.拒绝("语法同键重复");return {};}
                命中组[i]=it->second;
            }
            return 命中组;
        }
        const bool 使用同次范围 = 登记 && 登记->已查全 && !结构 && 登记->语种 == 语种
            && 标识组.size() == 1 && 登记->编号 == 标识组.front();
        auto* 伴查 = !结构 && !登记 && s.待查登记 && s.待查登记->语种 == 语种
            ? std::exchange(s.待查登记, nullptr) : nullptr;
        // 只缩小第二次的来源范围，登记编号及命中定义仍在原时点正式核验。
        // 子句可沿用外层同语种的来源范围。每次仍逐来源取标识、判重，再读命中定义。
        std::vector<基础字段关系> 本次;
        auto& 反查 = !结构 && !登记 && s.上层语法 && s.上层语法->语种 == 语种
            ? s.上层语法->来源 : 本次;
        if (!使用同次范围 && 反查.empty()) 反查 = 全局基础数据集.查询目标字段(语种, 语言键);
        const auto& 来源组 = 使用同次范围 ? 登记->来源 : 反查;
        for (const auto& 来源 : 来源组) {
            const auto id = 来源.所属节点;
            // 字符串只借用本次查询返回的副本，不保存到下一次迭代。
            const auto 标识字段 = 全局基础数据集.查询字段(id, 标识键);
            const auto* 名 = 唯一字符串值(标识字段);
            if (伴查 && (!名 || *名 == 伴查->编号)) {
                if (!名 || !伴查->来源.empty()) 伴查 = nullptr;
                else 伴查->来源.push_back(来源);
            }
            std::size_t 位置 = 0;
            if (名) {
                while (位置 < 标识组.size() && 标识组[位置] != *名) ++位置;
                if (位置 == 标识组.size()) continue;
            }
            if (结构) {
                const auto 概念 = 读取唯一节点字段(id, 知识键(结构键::表达模式结构概念));
                if (概念 && *概念 != *结构) continue;
                if (!概念) { s.拒绝("模式登记结构键不明确", 知识状态::引用不可读); return {}; }
            }
            if (!名) { s.拒绝("登记标识不明确", 知识状态::引用不可读); return {}; }
            auto& 命中 = 命中组[位置];
            if (命中) { s.拒绝(结构 ? "模式同键重复" : "语法同键重复"); return {}; }
            命中 = id;
        }
        if (伴查) 伴查->已查全 = true;
        return 命中组;
    } catch (const std::bad_alloc&) {
        s.拒绝("登记查重资源不足", 知识状态::工程未完成); return {};
    } catch (const std::length_error&) {
        s.拒绝("登记查重超出容量", 知识状态::工程未完成); return {};
    }
}

void 核模式语法已加锁(知识读取现场& s, 稳定编码 language,
    const 新语言表达模式定义& 模式, const 新语言结构概念定义& 结构,
    std::vector<新语言可执行语法约束>* 可执行) {
    const auto& names = 模式.适用语法编号组;
    if (s.状态 != 知识状态::已完成 || names.empty()) return;
    适用语法范围 本层{language, {}};
    struct 还原范围 final {
        知识读取现场& 现场;
        适用语法范围* 原;
        ~还原范围() { 现场.上层语法 = 原; }
    } 还原{s,s.上层语法};
    if (!s.上层语法 || s.上层语法->语种 != language) s.上层语法 = &本层;
    const auto 候选组 = 查登记同键已加锁(s, language, names);
    if (s.状态 != 知识状态::已完成) return;
    std::vector<新语言可执行语法约束> 约束组;
    std::map<std::string,新内容算子种类,std::less<>> 子项根组;
    std::set<std::string,std::less<>> 子项模式角色;
    for (std::size_t 序号 = 0; 序号 < names.size(); ++序号) {
        const auto& name = names[序号];
        const auto found = 候选组[序号];
        if (!found) { s.拒绝("模式所用同语言正式语法不可读", 知识状态::引用不可读); return; }
        const auto grammar = 读结构语法(s, *found);
        if (s.状态 != 知识状态::已完成) return;
        if (grammar.语言节点 != language || grammar.定义.编号 != name) {
            s.拒绝("模式所用正式语法与声明不一致"); return;
        }
        if (const auto& 序 = grammar.定义.角色先后) {
            const auto 唯一位置 = [&](const std::string& 名) -> std::optional<std::size_t> {
                const auto 角色 = std::ranges::find(结构.含义角色组,名,&新语言结构含义角色::局部编号);
                if (角色 == 结构.含义角色组.end() || 角色->可选
                    || std::ranges::count(模式.映射组,名,&新语言槽位含义映射::含义角色局部编号) != 1) return {};
                const auto& 字母 = std::ranges::find(模式.映射组,名,&新语言槽位含义映射::含义角色局部编号)->槽位字母;
                const auto 槽 = std::ranges::find(模式.槽位表,字母,&新语言表达模式槽位::字母);
                if (槽 == 模式.槽位表.end() || 槽->可选) return {};
                std::optional<std::size_t> 位;
                for (std::size_t i = 0; i < 模式.组成项组.size(); ++i) {
                    const auto& 项 = 模式.组成项组[i];
                    if (项.种类 == 新语言表达组成种类::固定词面 || 项.槽位字母 != 字母) continue;
                    if (位) return {};
                    位 = i;
                }
                return 位;
            };
            const auto 前 = 唯一位置(序->前角色), 后 = 唯一位置(序->后角色);
            if (!前 || !后 || *前 >= *后) {
                s.拒绝("语法先后约束要求两个唯一必需槽按声明次序出现"); return;
            }
            约束组.emplace_back(*序);
        } else if (const auto& 约束 = grammar.定义.角色出现数) {
            if (std::ranges::find(模式.映射组,约束->局部角色,&新语言槽位含义映射::含义角色局部编号)
                == 模式.映射组.end()) {
                s.拒绝("正式语法约束的局部角色未映射到表达槽"); return;
            }
            约束组.emplace_back(*约束);
        } else if (const auto& 约束 = grammar.定义.子项根算子) {
            if (!子项根组.emplace(约束->子项角色,约束->根算子).second) {
                s.拒绝("模式子项根约束重复"); return;
            }
            约束组.emplace_back(*约束);
        } else if (const auto& 约束 = grammar.定义.子项角色引用相同) {
            约束组.emplace_back(*约束);
        } else if (const auto& 约束 = grammar.定义.子项模式) {
            if (!子项模式角色.insert(约束->子项角色).second) {
                s.拒绝("模式子项表达模式约束重复"); return;
            }
            约束组.emplace_back(*约束);
        }
    }
    const bool 有子项条件 = std::ranges::any_of(约束组,[](const auto& 约束) {
        return !std::holds_alternative<新语法角色出现数约束>(约束) && !std::holds_alternative<新语法角色先后约束>(约束);
    });
    if (有子项条件) {
        if (结构.种类 != 新语言结构信息种类::复合含义
            || 结构.细目 != 新语言结构目的细目::陈述 || !结构.句型展开) {
            s.拒绝("子项适用条件要求正式复合陈述模板"); return;
        }
        const auto& 网 = *结构.句型展开;
        const auto& 顶 = 网.根.value();
        const auto 根 = std::ranges::find(网.内容项组,顶.内容引用,&新关系出现::编号);
        const auto* 篇章 = 根 == 网.内容项组.end() ? nullptr : std::get_if<新篇章组合>(&根->内容);
        const auto* 条件 = 根 != 网.内容项组.end() && 是双分支条件算子(*根)
            ? std::get_if<新内容算子>(&根->内容) : nullptr;
        const bool 仅子模式约束 = std::ranges::all_of(约束组,[](const auto& 约束) {
            return std::holds_alternative<新语法角色出现数约束>(约束)
                || std::holds_alternative<新语法角色先后约束>(约束)
                || std::holds_alternative<新语法子项模式约束>(约束);
        });
        if ((!篇章 && (!条件 || !仅子模式约束)) || 顶.表达用途 != 新表达用途::陈述) {
            s.拒绝("子项适用条件要求正式篇章根或带直接子句模式约束的双分支条件根"); return;
        }
        const auto& 直接子项组 = 篇章 ? 篇章->有序子项组 : 条件->内容引用组;
        const auto 核验子项角色 = [&](const std::string& 角色名, bool 核子模式) {
            const auto 角色 = std::ranges::find(结构.含义角色组,角色名,&新语言结构含义角色::局部编号);
            if (角色 == 结构.含义角色组.end() || 角色->可选 || 角色->种类 != 新语言知识角色种类::子含义引用
                || 角色->允许类别组 != std::vector{新语言知识角色类别::子含义}) return false;
            const auto 子槽数 = std::ranges::count_if(直接子项组,[&](auto 编号) {
                auto 子项 = std::ranges::find(网.内容项组,编号,&新关系出现::编号);
                // 子模式约束针对表层子句槽。条件分支的局部否定由组合结构承担，不改变槽的映射。
                // 根算子约束仍按直接子项判断，不穿透作用域。
                if (核子模式 && 条件 && 子项 != 网.内容项组.end()) {
                    const auto* 算子 = std::get_if<新内容算子>(&子项->内容);
                    if (算子 && 算子->种类 == 新内容算子种类::否定 && 算子->内容引用组.size() == 1)
                        子项 = std::ranges::find(网.内容项组,算子->内容引用组.front(),&新关系出现::编号);
                }
                const auto* 槽 = 子项 == 网.内容项组.end() ? nullptr : std::get_if<新模板子含义槽>(&子项->内容);
                return 槽 && 槽->局部角色 == 角色名;
            });
            const auto 映射 = std::ranges::find(模式.映射组,角色名,&新语言槽位含义映射::含义角色局部编号);
            if (子槽数 != 1 || 映射 == 模式.映射组.end()
                || std::ranges::count(模式.映射组,角色名,&新语言槽位含义映射::含义角色局部编号) != 1) return false;
            const auto 槽 = std::ranges::find(模式.槽位表,映射->槽位字母,&新语言表达模式槽位::字母);
            return 槽 != 模式.槽位表.end() && !槽->可选 && std::ranges::count_if(模式.组成项组,[&](const auto& 项) {
                return 项.种类 == 新语言表达组成种类::模式槽位 && 项.槽位字母 == 槽->字母;
            }) == 1;
        };
        for (const auto& [角色,种类] : 子项根组) {
            if (!核验子项角色(角色,false)) { s.拒绝("模式子项根约束缺少唯一必需子槽"); return; }
        }
        for (const auto& 角色 : 子项模式角色) {
            if (!核验子项角色(角色,true)) { s.拒绝("模式子项表达模式约束缺少唯一必需子槽"); return; }
        }
        const auto 是条件根 = [&](const 新语法子项角色端点& 端点) {
            const auto 根约束 = 子项根组.find(端点.子项角色);
            return 根约束 != 子项根组.end() && 根约束->second == 新内容算子种类::条件;
        };
        for (const auto& 约束 : 约束组) {
            const auto* 引用 = std::get_if<新语法子项角色引用相同约束>(&约束);
            if (引用 && (!是条件根(引用->左) || !是条件根(引用->右))) {
                s.拒绝("模式子项引用相同约束缺少条件根声明"); return;
            }
        }
    }
    if (可执行) *可执行 = std::move(约束组);
}
知识状态 核模式词(const std::vector<新语言表达模式信息>& modes, const 新_词类& service,
    std::vector<语言知识词端点快照>& snapshots, std::string& diag) {
    HY_EGO_TIME_FUNCTION(L"核模式词");
    std::map<std::pair<稳定编码, 稳定编码>, std::string> expected;
    for (const auto& m : modes) {
        std::size_t i = 0;
        for (const auto& x : m.定义.组成项组) if (组成项有正式词面(x.种类)) {
            if (i >= m.固定词条节点组.size()) return 知识状态::内部不一致;
            const auto key = std::make_pair(m.语言节点, m.固定词条节点组[i++]);
            const auto old = expected.find(key);
            if (old != expected.end() && old->second != x.词面) return 知识状态::内部不一致;
            expected[key] = x.词面;
        }
        if (i != m.固定词条节点组.size()) return 知识状态::内部不一致;
    }
    snapshots.clear();
    for (const auto& [key, word] : expected) {
        std::vector<语言知识词端点快照> one;
        auto state = 读取知识词端点快照({key.second}, key.first, service, one, diag);
        if (state != 知识状态::已完成) return state;
        if (one.size() != 1 || one.front().信息.规范化词面 != word) {
            diag = "正式固定词词面与组成不一致"; return 知识状态::内部不一致;
        }
        snapshots.push_back(one.front());
    }
    return 知识状态::已完成;
}
std::vector<新语言表达模式信息> 取已读模式闭包(知识读取现场& 现场) {
    std::vector<新语言表达模式信息> 模式组;
    模式组.reserve(现场.已读表达模式.size());
    for (auto& [身份,模式] : 现场.已读表达模式) 模式组.push_back(std::move(模式));
    return 模式组;
}
知识状态 准备声明词(稳定编码 lang, const std::vector<新语言结构模式声明>& modes,
    const 新_词类& service, std::vector<语言知识词端点快照>& snapshots, std::string& diag) {
    HY_EGO_TIME_FUNCTION(L"准备声明词");
    std::vector<新语言表达模式信息> inputs;
    for (const auto& m : modes) {
        新语言表达模式信息 info{}; info.语言节点 = lang; info.定义 = m.定义;
        for (const auto& x : m.定义.组成项组) if (组成项有正式词面(x.种类)) {
            const auto r = service.按规范化词面查询(lang, 严格UTF8字节精确规范化合同节点, x.词面);
            if (r.状态 != 新词条查询状态::已找到 || !r.信息) {
                diag = "声明固定词不是可读正式词条";
                return r.状态 == 新词条查询状态::资源失败 ? 知识状态::工程未完成
                    : r.状态 == 新词条查询状态::结构不一致 ? 知识状态::内部不一致 : 知识状态::引用不可读;
            }
            info.固定词条节点组.push_back(r.信息->节点);
        }
        inputs.push_back(std::move(info));
    }
    return 核模式词(inputs, service, snapshots, diag);
}
std::vector<稳定编码> 声明词引用(const 新语言表达模式定义& d, const std::vector<语言知识词端点快照>& snapshots) {
    std::vector<稳定编码> ids;
    for (const auto& x : d.组成项组) if (组成项有正式词面(x.种类)) {
        const auto it = std::find_if(snapshots.begin(), snapshots.end(),
            [&](const auto& w) { return w.信息.规范化词面 == x.词面; });
        if (it == snapshots.end()) throw std::logic_error("声明词准备缺少已核固定词");
        ids.push_back(it->信息.节点);
    }
    return ids;
}


知识状态 读取结构定义集原始已加锁(稳定编码 id, 新语言结构定义集信息& out,
    结构快照& raw, std::vector<稳定编码>& blocked, std::string& diag) {
    out = {}; raw.clear();
    知识读取现场 s;
    const auto fail = [&] {
        diag = s.诊断; raw = std::move(s.结构组); out = {}; 整理受阻(blocked); return s.状态;
    };
    if (!s.类型(id, 结构键::结构定义集类型, {结构键::结构定义集语言, 结构键::结构定义集版本,
        结构键::结构定义集来源, 结构键::结构定义集概念, 结构键::结构定义集模式,
        结构键::结构定义集语法, 结构键::结构定义集量词, 结构键::结构定义集缺口})) return fail();
    新语言结构定义集信息 r{}; r.节点 = id;
    r.语言节点 = s.引用(id, 结构键::结构定义集语言);
    if (!读取语言信息(r.语言节点)) s.拒绝("定义集语言不可读", 知识状态::引用不可读);
    (void)s.节点(r.语言节点);
    r.声明.种子版本 = 读种子批次(s, id, 结构键::结构定义集版本);
    r.原种子来源节点 = s.引用(id, 结构键::结构定义集来源);
    const auto source = 读取知识来源细节已加锁(r.原种子来源节点, s);
    if (source.状态 != 知识状态::已完成) {
        s.拒绝("结构定义集正式原始来源读取失败", source.状态); return fail();
    }
    if (!source.信息) { s.拒绝("结构定义集来源成功却无完整材料"); return fail(); }
    if (source.信息->语言节点 != r.语言节点
        || source.信息->种类 != 新语言知识来源种类::经确认先天定义)
        s.拒绝("定义集来源不是本语言正式先天来源");
    std::map<稳定编码, std::string> concepts;
    for (auto node : s.引用组(id, 结构键::结构定义集概念)) {
        auto c = 读结构概念(s, node, blocked);
        if (s.状态 != 知识状态::已完成) return fail();
        concepts.emplace(node, c.定义.种子标识);
        r.声明.概念组.push_back(c.定义); r.概念组.push_back(std::move(c));
    }
    for (auto node : s.引用组(id, 结构键::结构定义集语法)) {
        auto g = 读结构语法(s, node);
        if (g.语言节点 != r.语言节点) s.拒绝("集内语法语言不一致");
        r.声明.语法组.push_back(g.定义); r.语法组.push_back(std::move(g));
    }
    for (auto node : s.引用组(id, 结构键::结构定义集模式)) {
        auto m = 读结构模式(s, node, blocked);
        if (s.状态 != 知识状态::已完成) return fail();
        const auto ci = concepts.find(m.结构概念节点);
        if (ci == concepts.end() || m.语言节点 != r.语言节点) {
            s.拒绝("集内模式的概念或语言不一致"); return fail();
        }
        r.声明.模式组.push_back({ci->second, m.定义}); r.模式组.push_back(std::move(m));
    }
    for (auto node : s.引用组(id, 结构键::结构定义集量词)) {
        auto q = 读结构量词(s, node);
        if (q.语言节点 != r.语言节点) s.拒绝("集内量词语言不一致");
        r.声明.量词组.push_back({q.量词词面, q.是回退默认}); r.量词组.push_back(std::move(q));
    }
    for (auto node : s.引用组(id, 结构键::结构定义集缺口)) {
        if (!s.类型(node, 结构键::结构缺口声明类型, {结构键::结构缺口声明语言,
            结构键::结构缺口声明种类, 结构键::结构缺口声明细目, 结构键::结构缺口声明版本})) return fail();
        (void)读种子批次(s, node, 结构键::结构缺口声明版本);
        if (s.引用(node, 结构键::结构缺口声明语言) != r.语言节点)
            s.拒绝("缺口声明语言不一致");
        r.声明.缺口组.push_back({s.枚举<新语言结构信息种类>(node, 结构键::结构缺口声明种类, 14),
            s.枚举<新语言结构目的细目>(node, 结构键::结构缺口声明细目, 结构目的末值)});
    }
    auto normalized = r.声明;
    std::string why;
    if (核验结构定义集声明(normalized, why) != 知识状态::已完成 || normalized != r.声明)
        s.拒绝("定义集不是完整规范化闭合声明");
    if (s.状态 != 知识状态::已完成) return fail();
    const auto state = 核结构闭包(s.结构组);
    if (state != 知识状态::已完成) { s.拒绝("定义集完整范围读取漂移", state); return fail(); }
    out = std::move(r); raw = std::move(s.结构组); return 知识状态::已完成;
}
std::vector<新语言结构对应行> 派生集对应行(const 新语言结构定义集信息& set) {
    std::vector<新语言结构对应行> rows;
    std::map<稳定编码, const 新语言结构概念信息*> concepts;
    std::map<std::string, 稳定编码> grammar;
    for (const auto& c : set.概念组) concepts.emplace(c.节点, &c);
    for (const auto& g : set.语法组) grammar.emplace(g.定义.编号, g.节点);
    for (const auto& m : set.模式组) {
        const auto& c = *concepts.at(m.结构概念节点);
        新语言结构对应行 r{};
        r.语言节点 = set.语言节点; r.结构概念节点 = c.节点; r.表达模式节点 = m.节点;
        r.种类 = c.定义.种类; r.细目 = c.定义.细目; r.来源 = c.定义.来源;
        r.种子版本 = m.种子版本; r.结构概念种子标识 = c.定义.种子标识; r.模式标识 = m.定义.模式标识;
        r.实现知识节点=m.定义.实现知识节点;
        for (const auto& name : m.定义.适用语法编号组) r.语法规则节点组.push_back(grammar.at(name));
        rows.push_back(std::move(r));
    }
    for (const auto& g : set.声明.缺口组) {
        新语言结构对应行 r{}; r.语言节点 = set.语言节点; r.种类 = g.种类; r.细目 = g.细目;
        r.状态 = 新语言结构对应状态::缺口; r.种子版本 = set.声明.种子版本;
        rows.push_back(std::move(r));
    }
    return rows;
}
基础组内新节点 形成结构行(const 新语言结构对应行& r) {
    auto n = 新结构节点(结构键::对应表类型);
    加结构字段(n, 结构键::对应表语言, r.语言节点);
    if (r.结构概念节点) 加结构字段(n, 结构键::对应表结构概念, *r.结构概念节点);
    if (r.表达模式节点) 加结构字段(n, 结构键::对应表模式, *r.表达模式节点);
    加结构整数(n, 结构键::对应表种类, r.种类); 加结构整数(n, 结构键::对应表细目, r.细目);
    加结构整数(n, 结构键::对应表状态, r.状态); 加结构整数(n, 结构键::对应表来源, r.来源);
    加结构字段(n, 结构键::对应表版本, 基础值{r.种子版本});
    加结构字段(n, 结构键::对应表概念标识, 基础值{r.结构概念种子标识});
    加结构字段(n, 结构键::对应表模式标识, 基础值{r.模式标识});
    for (auto id : r.语法规则节点组) 加结构字段(n, 结构键::对应表语法, id);
    if(r.实现知识节点)加结构字段(n,结构键::对应表实现知识,*r.实现知识节点);
    return n;
}
知识状态 读采用引用已加锁(稳定编码 lang, 知识读取现场& s, std::optional<新语言结构采用引用>& ref) {
    ref.reset();
    if (!读取语言信息(lang)) return 知识状态::引用不可读;
    const auto a = s.引用组(lang, 结构键::当前结构定义集, 0, 1);
    const auto b = s.引用组(lang, 结构键::当前结构对应视图, 0, 1);
    if (s.状态 != 知识状态::已完成) return s.状态;
    if (a.empty() != b.empty()) { s.拒绝("当前采用缺少定义集或视图"); return s.状态; }
    if (a.empty()) return 知识状态::未找到;
    ref = 新语言结构采用引用{a.front(), b.front()}; return 知识状态::已完成;
}
知识状态 读采用原始已加锁(稳定编码 lang, std::optional<新语言结构采用引用>& ref,
    新语言结构定义集信息& set, std::vector<新语言结构对应行>& rows,
    结构快照& raw, std::vector<稳定编码>& blocked, std::string& diag) {
    rows.clear(); raw.clear(); set = {};
    知识读取现场 s;
    auto state = 读采用引用已加锁(lang, s, ref);
    if (state != 知识状态::已完成) { raw = std::move(s.结构组); diag = s.诊断; return state; }
    结构快照 source;
    state = 读取结构定义集原始已加锁(ref->定义集节点, set, source, blocked, diag);
    if (state != 知识状态::已完成) return state;
    s.结构组.insert(source.begin(), source.end());
    if (set.语言节点 != lang) { diag = "采用集语言不一致"; return 知识状态::内部不一致; }
    const auto view = ref->对应视图节点;
    if (!s.类型(view, 结构键::结构对应视图类型, {结构键::结构对应视图语言,
        结构键::结构对应视图来源集, 结构键::结构对应视图行})) { diag = s.诊断; return s.状态; }
    if (s.引用(view, 结构键::结构对应视图语言) != lang
        || s.引用(view, 结构键::结构对应视图来源集) != ref->定义集节点)
        s.拒绝("采用视图语言或来源集不一致");
    const auto ids = s.引用组(view, 结构键::结构对应视图行);
    auto expected = 派生集对应行(set);
    if (ids.size() != expected.size()) s.拒绝("采用视图不是完整源集对应行");
    else for (std::size_t i = 0; i < ids.size(); ++i) {
        expected[i].种子版本 = 读种子批次(s, ids[i], 结构键::对应表版本);
        if (!结构字段与声明相同(s, ids[i], 形成结构行(expected[i]), 结构键::对应表版本)) {
            s.拒绝("采用行与源集声明不一致"); break;
        }
        expected[i].节点 = ids[i];
    }
    if (s.状态 != 知识状态::已完成) { diag = s.诊断; return s.状态; }
    state = 核结构闭包(s.结构组);
    if (state != 知识状态::已完成) { diag = "采用完整范围读取漂移"; return state; }
    rows = std::move(expected); raw = std::move(s.结构组); return 知识状态::已完成;
}
知识状态 完整读取采用(稳定编码 lang, const 新_词类& service,
    std::optional<新语言结构采用引用>& ref, 新语言结构定义集信息& set,
    std::vector<新语言结构对应行>& rows, 结构快照& raw,
    std::vector<稳定编码>& blocked, std::string& diag) {
    {
        std::lock_guard lock(新语言互斥);
        auto state = 知识模式状态已加锁();
        if (state != 知识状态::已完成) return state;
        state = 读采用原始已加锁(lang, ref, set, rows, raw, blocked, diag);
        if (state != 知识状态::已完成) { ref.reset(); rows.clear(); return state; }
    }
    std::vector<语言知识词端点快照> words;
    auto state = 核模式词(set.模式组, service, words, diag);
    if (state != 知识状态::已完成) { ref.reset(); rows.clear(); return state; }
    std::lock_guard lock(新语言互斥);
    state = 复核结构词准备已加锁(raw, words, blocked, diag);
    if (state != 知识状态::已完成) { ref.reset(); rows.clear(); return state; }
    for (const auto& w : words) raw[w.信息.节点] = w.结构;
    return 知识状态::已完成;
}
} // namespace

新语法子项条件判定 判定正式语法子项条件(
    std::span<const 新语言可执行语法约束> 约束组, std::span<const 新语法子项绑定> 绑定组) {
    using 判定 = 新语法子项条件判定;
    const auto 合取 = [](判定 左, 判定 右) {
        if (左 == 判定::技术失败 || 右 == 判定::技术失败) return 判定::技术失败;
        if (左 == 判定::不成立 || 右 == 判定::不成立) return 判定::不成立;
        if (左 == 判定::未知 || 右 == 判定::未知) return 判定::未知;
        return 判定::成立;
    };
    std::map<std::string_view,const 新语法子项绑定*,std::less<>> 按角色;
    for (const auto& 绑定 : 绑定组) {
        if (绑定.子项角色.empty() || !按角色.emplace(绑定.子项角色,&绑定).second) return 判定::技术失败;
    }
    const auto 找项 = [](const 新关系实例树& 网, std::int64_t 编号) -> const 新关系出现* {
        const auto 项 = std::ranges::find(网.内容项组,编号,&新关系出现::编号);
        return 项 == 网.内容项组.end() ? nullptr : &*项;
    };
    const auto 核根 = [&](const 新语法子项根算子约束& 约束) {
        if (约束.子项角色.empty() || 约束.根算子 < 新内容算子种类::否定
            || 约束.根算子 > 新内容算子种类::量化) return 判定::技术失败;
        const auto 绑定 = 按角色.find(约束.子项角色);
        if (绑定 == 按角色.end()) return 判定::未知;
        const auto* 根 = 找项(绑定->second->关系实例树,绑定->second->根编号);
        if (!根) return 判定::技术失败;
        const auto* 算子 = std::get_if<新内容算子>(&根->内容);
        return 算子 && 算子->种类 == 约束.根算子 ? 判定::成立 : 判定::不成立;
    };
    using 主体材料 = std::pair<判定,稳定编码>;
    const auto 读端点主体 = [&](const 新语法子项角色端点& 端点) -> 主体材料 {
        if (!合法语法角色端点(端点)) return {判定::技术失败,{}};
        const auto 绑定 = 按角色.find(端点.子项角色);
        if (绑定 == 按角色.end()) return {判定::未知,{}};
        const auto& 网 = 绑定->second->关系实例树;
        const auto* 根 = 找项(网,绑定->second->根编号);
        if (!根) return {判定::技术失败,{}};
        const auto* 算子 = std::get_if<新内容算子>(&根->内容);
        if (!算子 || 算子->种类 != 新内容算子种类::条件) return {判定::不成立,{}};
        if (算子->内容引用组.size() != 2) return {判定::技术失败,{}};
        const auto* 项 = 找项(网,算子->内容引用组[端点.分支 == 新语法条件分支::前件 ? 0 : 1]);
        if (!项) return {判定::技术失败,{}};
        const auto* 静态 = std::get_if<新静态含义单元>(&项->内容);
        if (!静态) return {判定::不成立,{}};
        const auto* 主体 = std::get_if<新绑定指称>(&静态->主体);
        if (!主体) return {判定::未知,{}};
        if (!有效(主体->节点)) return {判定::技术失败,{}};
        if (主体->类别 != 新指称类别::存在 || 有效(主体->范围概念)) return {判定::不成立,{}};
        return {判定::成立,主体->节点};
    };
    auto 结果 = 判定::成立;
    for (const auto& 约束 : 约束组) {
        if (const auto* 根 = std::get_if<新语法子项根算子约束>(&约束)) {
            结果 = 合取(结果,核根(*根));
        } else if (const auto* 引用 = std::get_if<新语法子项角色引用相同约束>(&约束)) {
            const auto [左状态,左] = 读端点主体(引用->左);
            const auto [右状态,右] = 读端点主体(引用->右);
            auto 本次 = 合取(左状态,右状态);
            if (引用->左.子项角色 == 引用->右.子项角色) 本次 = 判定::技术失败;
            if (本次 == 判定::成立 && 左 != 右) 本次 = 判定::不成立;
            结果 = 合取(结果,本次);
        } else if (const auto* 模式 = std::get_if<新语法子项模式约束>(&约束)) {
            if (模式->子项角色.empty() || !有效(模式->子句模式)) return 判定::技术失败;
            const auto 绑定 = 按角色.find(模式->子项角色);
            if (绑定 == 按角色.end()) {
                结果 = 合取(结果,判定::未知);
                continue;
            }
            const auto& 子项 = *绑定->second;
            if (!找项(子项.关系实例树,子项.根编号)
                || (子项.实际子模式 && !有效(*子项.实际子模式))) return 判定::技术失败;
            结果 = 合取(结果,!子项.实际子模式 ? 判定::未知
                : *子项.实际子模式 == 模式->子句模式 ? 判定::成立 : 判定::不成立);
        }
    }
    return 结果;
}

static 新语言结构概念结果 读结构概念已加锁(稳定编码 id, bool 登记前, 知识状态 模式) {
    HY_EGO_TIME_FUNCTION(L"获取结构概念");
    新语言结构概念结果 r; if (!有效(id)) return r;
    r.状态 = 模式;
    if (r.状态 != 知识状态::已完成) return r;
    知识读取现场 s; auto info = 读结构概念(s, id, r.受阻节点组);
    r.状态 = s.状态;
    if (r.状态 == 知识状态::已完成)
        r.状态 = 登记前 ? 核登记自有闭包(s.结构组) : 核结构闭包(s.结构组, &r.完整保护);
    if (r.状态 == 知识状态::已完成) r.信息 = std::move(info);
    return r;
}
static 新语言结构概念结果 读取单项结构概念(稳定编码 id, bool 登记前) {
    if (!有效(id)) return {};
    std::lock_guard lock(新语言互斥);
    return 读结构概念已加锁(id,登记前,知识模式状态已加锁());
}
std::vector<新语言结构概念结果> 新_语言类::读取结构概念段(
    std::span<const 稳定编码> 组,std::stop_token 停) const {
    std::vector<新语言结构概念结果> 段;
    if (组.empty() || 停.stop_requested()) return 段;
    段.reserve(组.size());
    std::lock_guard lock(新语言互斥);
    const auto 模式=知识模式状态已加锁();
    for (const auto id:组) {
        if (停.stop_requested()) return {};
        段.push_back(读结构概念已加锁(id,false,模式));
    }
    return 段;
}
新语言结构概念结果 新_语言类::获取结构概念(稳定编码 id) const {
    return 读取单项结构概念(id, false);
}
新语言结构概念列表结果 新_语言类::枚举全部结构概念(std::optional<新态度种类> 所含态度) const {
    新语言结构概念列表结果 r;
    std::lock_guard lock(新语言互斥); r.状态 = 知识模式状态已加锁();
    if (r.状态 != 知识状态::已完成) return r;
    知识读取现场 s; 稳定编码 catalog;
    r.状态 = 查结构目录(s, catalog); if (r.状态 != 知识状态::已完成) return r;
    std::set<std::string> keys;
    if (有效(catalog)) for (auto id : 查结构反向(s, catalog, 结构键::结构概念宿主)) {
        if (id == 自然语言组织根节点) continue;
        if (所含态度) {
            // 只排除作用域列中没有目标态度的结构；具体层级、角色和作用仍由完整定义判定。
            if (s.字段(id,知识键(结构键::结构作用域态度组)).empty()) {
                if (s.状态!=知识状态::已完成) break;
                continue;
            }
            const auto 层=s.原始值<位序>(id,结构键::结构作用域态度组);
            if (s.状态!=知识状态::已完成) break;
            if (std::ranges::find(层,static_cast<int>(*所含态度))==层.end()) continue;
        }
        auto c = 读结构概念(s, id, r.受阻节点组);
        if (!keys.emplace(c.定义.种子标识).second) s.拒绝("概念枚举发现重复语义键");
        if (s.状态 != 知识状态::已完成) break;
        if (!c.定义.为局部短语()) r.信息组.push_back(std::move(c));
    }
    r.状态 = s.状态;
    if (r.状态 == 知识状态::已完成) r.状态 = 核结构闭包(s.结构组);
    if (r.状态 != 知识状态::已完成) r.信息组.clear();
    return r;
}
新语言结构概念列表结果 新_语言类::枚举结构概念(std::size_t max) const {
    if (max == 0) return {};
    auto r = 枚举全部结构概念();
    if (r.状态 == 知识状态::已完成 && r.信息组.size() > max) { r.状态 = 知识状态::工程未完成; r.信息组.clear(); }
    return r;
}
新语言结构概念结果 新_语言类::建立或取得结构概念(const 新语言结构概念定义& input, const std::string& version) {
    HY_EGO_TIME_FUNCTION(L"建立或取得结构概念");
    新语言结构概念结果 r; auto d = input;
    if (!规范结构概念(d) || (!version.empty() && !结构非空UTF8(version))) return r;
    std::lock_guard lock(新语言互斥); r.状态 = 知识模式状态已加锁();
    if (r.状态 != 知识状态::已完成) return r;
    知识读取现场 s; 稳定编码 catalog;
    r.状态 = 查结构目录(s, catalog); if (r.状态 != 知识状态::已完成) return r;
    std::optional<稳定编码> match;
    if (有效(catalog)) {
        // 语言锁内查清目录中的全部标识。复用只需完整读取命中概念，不能取首项即返回。
        try {
            const auto 来源组 = 全局基础数据集.查询目标字段(catalog, 知识键(结构键::结构概念宿主));
            const auto 标识键 = 知识键(结构键::结构概念标识);
            for (const auto& 来源 : 来源组) {
                const auto id = 来源.所属节点;
                if (id == 自然语言组织根节点) continue;
                const auto 字段 = 全局基础数据集.查询字段(id, 标识键);
                const auto* 名 = 唯一字符串值(字段);
                if (!名) { s.拒绝("结构概念标识缺失、重复或类型不合法"); break; }
                if (*名 != d.种子标识) continue;
                if (match && *match != id) { s.拒绝("结构概念同键重复"); break; }
                match = id;
            }
        } catch (const std::bad_alloc&) {
            s.拒绝("结构概念查重资源不足", 知识状态::工程未完成);
        } catch (const std::length_error&) {
            s.拒绝("结构概念查重超出容量", 知识状态::工程未完成);
        }
        // 新建仍须取得原联合写入预期。定位未命中不能单独证明可追加。
        if (!match && s.状态 == 知识状态::已完成) {
            for (auto id : 查结构反向(s, catalog, 结构键::结构概念宿主)) {
                if (id == 自然语言组织根节点) continue;
                if (s.原始值<std::string>(id, 结构键::结构概念标识) == d.种子标识) {
                    s.拒绝("结构概念查重范围变化", 知识状态::读取漂移);
                    break;
                }
            }
        }
    }
    if (s.状态 != 知识状态::已完成) { r.状态 = s.状态; return r; }
    稳定编码 id;
    if (match) {
        const auto old = 读结构概念(s, *match, r.受阻节点组);
        if (s.状态 != 知识状态::已完成) { r.状态 = s.状态; return r; }
        if (old.定义 != d) { r.状态 = 知识状态::输入拒绝; return r; }
        id = *match; r.发布种类 = 新语言知识发布种类::已复用;
    } else {
        基础节点组追加请求 req;
        const auto cref = 形成结构目录(req, s);
        const auto ref = 加结构概念(req, s, cref, d, version);
        if (s.状态 != 知识状态::已完成) { r.状态 = s.状态; return r; }
        r.状态 = 核结构闭包(s.结构组, &req.预期联合节点组);
        if (r.状态 != 知识状态::已完成) return r;
        const auto published = 全局基础数据集.原子追加节点组(req);
        r.状态 = 结构追加状态(published.状态); if (r.状态 != 知识状态::已完成) return r;
        const auto index = std::get<基础组内节点引用>(ref).索引;
        if (index >= published.新节点组.size()) throw std::logic_error("结构概念发布回执缺少节点");
        id = published.新节点组[index]; r.发布种类 = 新语言知识发布种类::已建立;
    }
    知识读取现场 read; auto info = 读结构概念(read, id, r.受阻节点组);
    r.状态 = read.状态;
    if (r.状态 == 知识状态::已完成) r.状态 = 核结构闭包(read.结构组);
    if (r.状态 == 知识状态::已完成) r.信息 = std::move(info);
    return r;
}
新语言表达模式结果 新_语言类::获取表达模式(稳定编码 id, const 新_词类& service) const {
    HY_EGO_TIME_FUNCTION(L"获取表达模式");
    新语言表达模式结果 r; if (!有效(id)) return r;
    新语言表达模式信息 info; 结构快照 raw;
    std::vector<新语言表达模式信息> 闭包;
    {
        std::lock_guard lock(新语言互斥); r.状态 = 知识模式状态已加锁();
        if (r.状态 != 知识状态::已完成) return r;
        知识读取现场 s;
        info = 读结构模式(s, id, r.受阻节点组);
        r.状态 = s.状态; raw = std::move(s.结构组);
        if (r.状态 != 知识状态::已完成) return r;
        闭包 = 取已读模式闭包(s);
    }
    std::string diag; std::vector<语言知识词端点快照> words;
    r.状态 = 核模式词(闭包, service, words, diag); if (r.状态 != 知识状态::已完成) return r;
    std::lock_guard lock(新语言互斥);
    r.状态 = 复核结构词准备已加锁(raw, words, r.受阻节点组, diag, &r.完整保护);
    if (r.状态 == 知识状态::已完成) r.信息 = std::move(info);
    return r;
}
新语言表达模式列表结果 新_语言类::枚举全部表达模式(稳定编码 lang, const 新_词类& service,
    bool 仅句型展开, std::vector<基础联合节点快照>* 完整保护,
    std::optional<新语言结构目的细目> 目的, std::optional<新语言结构信息种类> 类别) const try {
    if (完整保护) 完整保护->clear();
    新语言表达模式列表结果 r; if (!有效(lang)) return r;
    结构快照 raw;
    std::vector<稳定编码> 发现源;
    std::vector<新语言表达模式信息> 闭包;
    {
        std::lock_guard lock(新语言互斥); r.状态 = 知识模式状态已加锁();
        if (r.状态 != 知识状态::已完成) return r;
        if (!读取语言信息(lang)) { r.状态 = 知识状态::引用不可读; return r; }
        知识读取现场 s; (void)s.节点(lang);
        std::set<std::pair<std::string, 稳定编码>> keys;
        s.枚举语种=lang;
        发现源 = 查结构反向(s, lang, 结构键::表达模式语言);
        for (auto id : 发现源) {
            if (仅句型展开 || 目的 || 类别) {
                const auto 结构 = s.引用(id, 结构键::表达模式结构概念);
                const auto 布局 = s.原始值<std::int64_t>(结构, 结构键::结构概念布局格式);
                if (s.状态 != 知识状态::已完成) break;
                if (布局 == 2 && 仅句型展开) continue;
                if (布局 != 2 && 布局 != 单关系布局 && 布局 != 组合布局 && 布局 != 局部短语布局) {
                    s.拒绝("表达模式的结构布局未支持", 知识状态::未支持);
                    break;
                }
                // 先按正式句型字段限定。跳过项的语种成员、模式及结构节点仍在同次联合保护中。
                if (目的 || 类别) {
                    const auto 种=s.枚举<新语言结构信息种类>(结构,结构键::结构概念种类,
                        static_cast<int>(新语言结构信息种类::局部参数短语));
                    const auto 用途=布局==局部短语布局 ? 新语言结构目的细目::无语句目的 :
                        s.枚举<新语言结构目的细目>(结构,结构键::结构概念细目,结构目的末值);
                    if (s.状态!=知识状态::已完成) break;
                    if ((目的 && 用途!=*目的) || (类别 && 种!=*类别)) continue;
                }
            }
            auto m = 读结构模式(s, id, r.受阻节点组);
            if (!keys.emplace(m.定义.模式标识, m.结构概念节点).second) s.拒绝("模式枚举发现重复语义键");
            if (s.状态 != 知识状态::已完成) break;
            const auto 布局 = s.原始值<std::int64_t>(m.结构概念节点, 结构键::结构概念布局格式);
            if (s.状态 != 知识状态::已完成) break;
            if (布局 == 局部短语布局) r.局部短语组.push_back(std::move(m));
            else r.信息组.push_back(std::move(m));
        }
        r.状态 = s.状态; raw = std::move(s.结构组);
        if (r.状态 != 知识状态::已完成) {
            r.信息组.clear();
            r.局部短语组.clear();
            return r;
        }
        闭包 = 取已读模式闭包(s);
    }
    std::vector<语言知识词端点快照> words; std::string diag;
    r.状态 = 核模式词(闭包, service, words, diag);
    if (r.状态 == 知识状态::已完成) {
        std::vector<基础联合节点快照> 联合;
        std::lock_guard lock(新语言互斥);
        r.状态 = 复核结构词准备已加锁(std::move(raw), words, r.受阻节点组, diag, 完整保护 ? &联合 : nullptr);
        if (完整保护 && r.状态 == 知识状态::已完成) {
            r.状态 = 核表达模式全集(lang, 发现源, 联合);
            if (r.状态 == 知识状态::已完成) 完整保护->swap(联合);
        }
    }
    if (r.状态 != 知识状态::已完成) {
        r.信息组.clear();
        r.局部短语组.clear();
    }
    return r;
} catch (const std::bad_alloc&) {
    if (!完整保护) throw;
    return {知识状态::工程未完成, {}, {}};
} catch (const std::length_error&) {
    if (!完整保护) throw;
    return {知识状态::工程未完成, {}, {}};
}
新语言表达模式列表结果 新_语言类::枚举表达模式(稳定编码 lang, std::size_t max, const 新_词类& words) const {
    if (max == 0) return {};
    auto r = 枚举全部表达模式(lang, words);
    r.局部短语组.clear();
    if (r.状态 == 知识状态::已完成 && r.信息组.size() > max) { r.状态 = 知识状态::工程未完成; r.信息组.clear(); }
    return r;
}

std::string_view 去横向间隔(std::string_view 文面) {
    const auto 首 = 文面.find_first_not_of(" \t");
    return 首 == std::string_view::npos ? std::string_view{} :
        文面.substr(首, 文面.find_last_not_of(" \t") - 首 + 1);
}

namespace {
using 表达组成 = 新语言表达组成种类;
using 表达槽定义表 = std::map<std::string,const 新语言表达模式槽位*,std::less<>>;

bool 核配对边界(std::string_view 文面, const std::optional<新表达槽配对边界>& 边界) {
    if (!边界) return true;
    const auto& [左,右] = *边界;
    if (左.empty() || 右.empty() || 左.starts_with(右) || 右.starts_with(左))
        throw std::logic_error("formal expression slot delimiter is invalid");
    std::size_t 深度 = 0, 位置 = 0;
    while (位置 < 文面.size()) {
        const auto 开始 = 文面.find(左,位置), 结束 = 文面.find(右,位置);
        if (开始 == std::string_view::npos && 结束 == std::string_view::npos) break;
        if (开始 < 结束) { ++深度; 位置 = 开始 + 左.size(); }
        else {
            if (深度 == 0) return false;
            --深度;
            位置 = 结束 + 右.size();
        }
    }
    return 深度 == 0;
}

表达槽定义表 读模式槽定义(const 新语言表达模式定义& 模式) {
    if (模式.组成项组.empty()) throw std::logic_error("formal expression pattern is empty");
    表达槽定义表 槽;
    for (const auto& 项 : 模式.槽位表) {
        if (!槽.emplace(项.字母,&项).second || 项.字母.empty())
            throw std::logic_error("formal expression slot definition is not unique");
    }
    for (const auto& 项 : 模式.组成项组) {
        const bool 正式词面=!项.词面.empty() && 新_语言类::严格UTF8字节串有效(项.词面);
        if (项.种类 == 表达组成::固定词面 && 正式词面) continue;
        if (槽.contains(项.槽位字母) && (项.种类==表达组成::模式槽位
            || (项.种类==表达组成::词条约束槽位 && 正式词面))) continue;
        throw std::logic_error("formal expression component is invalid");
    }
    return 槽;
}

bool 语法角色出现符合(const 新语言表达模式信息& 正式, std::span<const 表达槽出现> 出现组,
    const std::set<std::string_view>& 缺失角色 = {}) {
    const auto& 模式=正式.定义;
    std::map<std::string,std::size_t> 次数;
    for (const auto& 出现 : 出现组) {
        const auto& 项=模式.组成项组.at(出现.模式项);
        const auto 映射=std::ranges::find(模式.映射组,项.槽位字母,&新语言槽位含义映射::槽位字母);
        if (映射==模式.映射组.end()) throw std::logic_error("formal grammar role mapping missing");
        if (出现.字节长度 || 缺失角色.contains(映射->含义角色局部编号))
            ++次数[映射->含义角色局部编号];
    }
    return std::ranges::all_of(正式.可执行语法,[&](const auto& 规则) {
        if (const auto* 序 = std::get_if<新语法角色先后约束>(&规则)) {
            const 表达槽出现* 前 = nullptr;
            const 表达槽出现* 后 = nullptr;
            for (const auto& 出现 : 出现组) {
                const auto& 槽 = 模式.组成项组.at(出现.模式项).槽位字母;
                const auto& 名 = std::ranges::find(模式.映射组,槽,&新语言槽位含义映射::槽位字母)->含义角色局部编号;
                if (名 == 序->前角色) {
                    if (前) return false;
                    前 = &出现;
                }
                if (名 == 序->后角色) {
                    if (后) return false;
                    后 = &出现;
                }
            }
            // 缺项观察保留零长度位置，完整匹配仍由必需槽及出现数核完备性。
            return 前 && 后 && 前->模式项 < 后->模式项 && 前->字节起点 <= 后->字节起点
                && 前->字节长度 <= 后->字节起点 - 前->字节起点;
        }
        const auto* 约束 = std::get_if<新语法角色出现数约束>(&规则);
        if (!约束) return true;
        const auto n=次数[约束->局部角色];
        return std::cmp_greater_equal(n,约束->最少) && std::cmp_less_equal(n,约束->最多);
    });
}

}

bool 有子项语法条件(const 新语言表达模式信息& 正式) {
    return std::ranges::any_of(正式.可执行语法, [](const auto& 规则) {
        return !std::holds_alternative<新语法角色出现数约束>(规则) && !std::holds_alternative<新语法角色先后约束>(规则);
    });
}

表达模式匹配结果 匹配正式表达模式(std::string_view 正文, const 新语言表达模式信息& 正式,
    bool 忽略横向间隔, std::stop_token 停止) {
    const auto& 模式=正式.定义;
    using S = 表达模式匹配状态;
    try {
        if (!新_语言类::严格UTF8字节串有效(std::string(正文))) return {S::输入不合法};
        const auto 槽定义 = 读模式槽定义(模式);
        表达槽取材 已绑定;
        std::vector<表达槽出现> 出现组;
        const auto 按原文区间 = [](const 表达模式候选& 左, const 表达模式候选& 右) {
            return std::lexicographical_compare(左.出现组.begin(), 左.出现组.end(),
                右.出现组.begin(), 右.出现组.end(), [](const auto& a,const auto& b) {
                    return std::tie(a.模式项,a.字节起点,a.字节长度) < std::tie(b.模式项,b.字节起点,b.字节长度);
                });
        };
        std::set<表达模式候选,decltype(按原文区间)> 候选组(按原文区间);
        struct 匹配帧 final {
            std::string_view 余文;
            std::size_t 下一边界 = 0;
            bool 已尝试 = false;
            const std::string* 进入时绑定 = nullptr;
            bool 进入时记录出现 = false;
        };
        std::vector<匹配帧> 栈{{正文}};
        const auto 回退 = [&] {
            if (const auto* 槽 = 栈.back().进入时绑定) 已绑定.erase(*槽);
            if (栈.back().进入时记录出现) 出现组.pop_back();
            栈.pop_back();
        };
        while (!栈.empty()) {
            if (停止.stop_requested()) return {S::停止};
            auto& 帧 = 栈.back();
            const auto i = 栈.size()-1;
            auto 余文 = 帧.余文;
            if (i == 模式.组成项组.size()) {
                if ((忽略横向间隔 ? 去横向间隔(余文) : 余文).empty()) {
                    if (正式.可执行语法.size()!=模式.适用语法编号组.size()) return {S::语法未支持};
                    if (语法角色出现符合(正式,出现组)) 候选组.insert({已绑定,出现组});
                }
                回退();
                continue;
            }
            const auto& 项 = 模式.组成项组[i];
            if (项.种类 == 表达组成::固定词面 || 项.种类 == 表达组成::词条约束槽位) {
                if (帧.已尝试) { 回退(); continue; }
                帧.已尝试 = true;
                if (忽略横向间隔) {
                    const auto 起点 = 余文.find_first_not_of(" \t");
                    if (起点 == std::string_view::npos) continue;
                    余文.remove_prefix(起点);
                }
                if (!余文.starts_with(项.词面)) continue;
                auto 后文=余文.substr(项.词面.size());
                if (项.种类==表达组成::固定词面) {
                    栈.push_back({后文});
                } else {
                    const auto 材料=余文.substr(0,项.词面.size());
                    if (!核配对边界(材料,槽定义.at(项.槽位字母)->配对边界)) continue;
                    const auto [已知,新增]=已绑定.try_emplace(项.槽位字母,材料);
                    if (新增 || 已知->second==材料) {
                        const auto 字节起点=static_cast<std::size_t>(材料.data()-正文.data());
                        出现组.push_back({i,字节起点,材料.size()});
                        栈.push_back({后文,0,false,新增 ? &项.槽位字母 : nullptr,true});
                    }
                }
                continue;
            }

            std::size_t 边界 = std::string_view::npos;
            if (i+1 == 模式.组成项组.size()) {
                if (!帧.已尝试) 边界 = 余文.size();
                帧.已尝试 = true;
            } else if (const auto& 后项 = 模式.组成项组[i+1]; 后项.种类 == 表达组成::固定词面
                || 后项.种类 == 表达组成::词条约束槽位) {
                边界 = 余文.find(后项.词面, 帧.下一边界);
                if (边界 != std::string_view::npos) 帧.下一边界 = 边界+1;
            } else if (帧.下一边界 <= 余文.size()) {
                边界 = 帧.下一边界++;
                if (边界 != 余文.size() && (static_cast<unsigned char>(余文[边界]) & 0xc0u) == 0x80u)
                    continue;
            }
            if (边界 == std::string_view::npos) { 回退(); continue; }

            auto 材料 = 余文.substr(0,边界);
            if (忽略横向间隔) {
                const auto 修剪 = 去横向间隔(材料);
                材料 = 修剪.empty() ? 材料.substr(材料.size()) : 修剪;
            }
            const auto& 定义 = *槽定义.at(项.槽位字母);
            if ((材料.empty() && !定义.可选) || !核配对边界(材料, 定义.配对边界)) continue;
            const auto [已知,新增] = 已绑定.try_emplace(项.槽位字母,材料);
            if (新增 || 已知->second == 材料) {
                const auto 字节起点 = 正文.empty() ? 0 : static_cast<std::size_t>(材料.data() - 正文.data());
                出现组.push_back({i,字节起点,材料.size()});
                栈.push_back({余文.substr(边界),0,false,新增 ? &项.槽位字母 : nullptr,true});
            }
        }
        表达模式匹配结果 结果;
        结果.候选组.reserve(候选组.size());
        while (!候选组.empty())
            结果.候选组.push_back(std::move(候选组.extract(候选组.begin()).value()));
        return 结果;
    } catch (const std::bad_alloc&) {
        return {S::额度不足};
    } catch (const std::length_error&) {
        return {S::额度不足};
    }
}

表达模式匹配结果 匹配正式表达缺项(std::string_view 正文, const 新语言表达模式信息& 正式,
    std::span<const 新语言结构含义角色> 角色组, bool 忽略横向间隔, std::stop_token 停止) {
    using S = 表达模式匹配状态;
    try {
        if (正式.可执行语法.size() != 正式.定义.适用语法编号组.size()
            || 有子项语法条件(正式)) return {S::语法未支持};
        auto 观察模式 = 正式;
        auto& 定义 = 观察模式.定义;
        std::set<std::string_view> 必需文面角色;
        for (auto& 槽 : 定义.槽位表) {
            const auto 映射 = std::ranges::find(定义.映射组, 槽.字母, &新语言槽位含义映射::槽位字母);
            if (映射 == 定义.映射组.end()) throw std::logic_error("formal observation slot lacks mapping");
            const auto 角色 = std::ranges::find(角色组, 映射->含义角色局部编号, &新语言结构含义角色::局部编号);
            if (角色 == 角色组.end()) throw std::logic_error("formal observation role missing");
            if (!槽.可选 && !角色->可选) 必需文面角色.insert(角色->局部编号);
        }
        for (auto& 槽 : 定义.槽位表) {
            const auto 映射 = std::ranges::find(定义.映射组, 槽.字母, &新语言槽位含义映射::槽位字母);
            if (必需文面角色.contains(映射->含义角色局部编号)) 槽.可选 = true;
        }
        for (auto& 规则 : 观察模式.可执行语法) {
            if (std::holds_alternative<新语法角色先后约束>(规则)) continue;
            auto& 约束 = std::get<新语法角色出现数约束>(规则);
            if (必需文面角色.contains(约束.局部角色)) 约束.最少 = 0;
        }
        auto 结果 = 匹配正式表达模式(正文, 观察模式, 忽略横向间隔, 停止);
        if (结果.状态 != S::已完成) return 结果;
        std::erase_if(结果.候选组, [&](const auto& 候选) {
            const auto 材料 = 绑定正式模式局部角色(正式.定义, 候选.材料);
            if (!材料) return true;
            std::set<std::string_view> 缺项;
            bool 有必需材料 = false;
            for (const auto& 角色 : 必需文面角色) {
                const auto 项 = 材料->find(角色);
                if (项 != 材料->end() && !项->second.empty()) 有必需材料 = true;
                else 缺项.insert(角色);
            }
            // 复核模式允许的角色次数，缺项的原文区间仍保持零长度。
            return !有必需材料 || 缺项.empty() || !语法角色出现符合(正式, 候选.出现组, 缺项);
        });
        return 结果;
    } catch (const std::bad_alloc&) {
        return {S::额度不足};
    } catch (const std::length_error&) {
        return {S::额度不足};
    }
}

std::optional<std::string> 成文正式模式文面(const 新语言表达模式信息& 正式, const 表达槽取材& 材料,
    std::vector<表达槽出现>* 实际出现) {
    const auto& 模式=正式.定义;
    if (正式.可执行语法.size()!=模式.适用语法编号组.size()) return {};
    const auto 槽定义 = 读模式槽定义(模式);
    for (const auto& [槽, 值] : 材料)
        if (!槽定义.contains(槽) || !新_语言类::严格UTF8字节串有效(std::string(值))
            || !核配对边界(值, 槽定义.at(槽)->配对边界)) return {};
    std::string 正文;
    std::vector<表达槽出现> 出现组;
    for (std::size_t i=0; i<模式.组成项组.size(); ++i) {
        const auto& 项=模式.组成项组[i];
        if (项.种类 == 表达组成::固定词面) 正文.append(项.词面);
        else {
            const auto 槽 = 材料.find(项.槽位字母);
            if (项.种类==表达组成::词条约束槽位 && (槽==材料.end() || 槽->second!=项.词面)) return {};
            if ((槽 == 材料.end() || 槽->second.empty()) && !槽定义.at(项.槽位字母)->可选) return {};
            if (槽 != 材料.end()) {
                出现组.push_back({i,正文.size(),槽->second.size()});
                正文.append(槽->second);
            }
        }
    }
    if (!语法角色出现符合(正式,出现组)) return {};
    if (实际出现) *实际出现 = std::move(出现组);
    return 正文;
}

std::optional<std::string> 按正式表达模式成文(const 新语言表达模式信息& 正式, const 表达槽取材& 材料) {
    if (有子项语法条件(正式)) return {};
    return 成文正式模式文面(正式,材料);
}

std::optional<表达槽取材> 绑定正式模式局部角色(const 新语言表达模式定义& 模式, const 表达槽取材& 材料) {
    表达槽取材 角色材料;
    for (const auto& [槽, 字面] : 材料) {
        const auto 映射 = std::ranges::find(模式.映射组, 槽, &新语言槽位含义映射::槽位字母);
        if (映射 == 模式.映射组.end()) throw std::logic_error("formal expression slot mapping missing");
        const auto [位置, 新增] = 角色材料.try_emplace(映射->含义角色局部编号, 字面);
        if (!新增 && 位置->second != 字面) return {};
    }
    return 角色材料;
}

新句号闭合句组文面 识别正式句号闭合句组(const 新语言表达模式信息& 模式,
    const 新语言结构概念定义& 结构) {
    using 文面 = 新句号闭合句组文面;
    using 组成 = 新语言表达组成种类;
    const auto& 定义 = 模式.定义;
    if (!结构.有句型子项() || 结构.篇章!=新篇章组合种类::文本顺序
        || !全子句篇章(结构) || 结构.子项组.size()!=2
        || 定义.组成项组.size()<2 || 定义.组成项组[1].种类!=组成::固定词面
        || 定义.组成项组[1].词面!="。") return 文面::非本类;
    const bool 全文 = 定义.组成项组.size()==4;

    if (结构.种类 != 新语言结构信息种类::复合含义
        || 结构.细目 != 新语言结构目的细目::陈述 || !结构.句型展开 || 定义.实现知识节点
        || 结构.含义角色组.size() != 2 || 定义.槽位表.size() != 2 || 定义.映射组.size() != 2
        || 模式.可执行语法.size() != 2 || 定义.组成项组.size() != (全文 ? 4u : 3u)
        || 模式.固定词条节点组.size() != (全文 ? 2u : 1u))
        throw std::logic_error("formal neutral sentence group has an invalid definition");

    const auto& 网 = *结构.句型展开;
    if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::陈述
        || 网.内容项组.size() != 3) throw std::logic_error("formal neutral sentence group has an invalid template");
    const auto 找项 = [&](std::int64_t 编号) {
        return std::ranges::find(网.内容项组, 编号, &新关系出现::编号);
    };
    const auto 根 = 找项(网.根.value().内容引用);
    const auto* 篇章 = 根 == 网.内容项组.end() ? nullptr : std::get_if<新篇章组合>(&根->内容);
    if (!篇章 || 篇章->种类 != 新篇章组合种类::文本顺序 || 篇章->有序子项组.size() != 2
        || 篇章->有序子项组[0] == 篇章->有序子项组[1])
        throw std::logic_error("formal neutral sentence group is not ordered by its text");

    const auto 核子项 = [&](std::size_t 顺序, std::string_view 局部角色) {
        const auto 子 = 找项(篇章->有序子项组[顺序]);
        const auto* 模板槽 = 子 == 网.内容项组.end() ? nullptr : std::get_if<新模板子含义槽>(&子->内容);
        const auto 角色 = std::ranges::find(结构.含义角色组, 局部角色, &新语言结构含义角色::局部编号);
        const auto& 槽项 = 定义.组成项组[顺序 * 2];
        const auto 槽 = std::ranges::find(定义.槽位表, 槽项.槽位字母, &新语言表达模式槽位::字母);
        const auto 映射 = std::ranges::find(定义.映射组, 槽项.槽位字母, &新语言槽位含义映射::槽位字母);
        const auto 出现一次 = std::ranges::any_of(模式.可执行语法, [&](const auto& 约束) {
            const auto* 次数 = std::get_if<新语法角色出现数约束>(&约束);
            return 次数 && 次数->局部角色 == 局部角色 && 次数->最少 == 1 && 次数->最多 == 1;
        });
        return 模板槽 && 模板槽->局部角色 == 局部角色 && 角色 != 结构.含义角色组.end()
            && !角色->可选 && 角色->种类 == 新语言知识角色种类::子含义引用
            && 角色->参数角色 == 新语言知识参数角色::目标内容
            && 角色->允许类别组.size() == 1 && 角色->允许类别组.front() == 新语言知识角色类别::子含义
            && 槽项.种类 == 组成::模式槽位 && 槽 != 定义.槽位表.end() && !槽->可选 && !槽->配对边界
            && 映射 != 定义.映射组.end() && 映射->含义角色局部编号 == 局部角色 && 出现一次;
    };
    const auto 是句号 = [&](std::size_t 顺序) {
        const auto& 项 = 定义.组成项组[顺序 * 2 + 1];
        return 项.种类 == 组成::固定词面 && 项.词面 == "。" && 有效(模式.固定词条节点组[顺序]);
    };
    const auto& 子句=结构.子项组;
    if (!核子项(0,子句.front().局部组.front()) || !核子项(1,子句.back().局部组.front()) || !是句号(0)
        || (全文 && (!是句号(1) || 模式.固定词条节点组[0] != 模式.固定词条节点组[1])))
        throw std::logic_error("formal neutral sentence group has invalid slots or punctuation");
    return 全文 ? 文面::全文 : 文面::子项;
}

bool 是纯名称关系陈述(const 新关系出现& 项) {
    const auto* 关系 = std::get_if<新定义关系实例>(&项.内容);
    if (!关系 || !有效(关系->定义) || 关系->参数组.empty()) return false;
    for (std::size_t i = 0; i < 关系->参数组.size(); ++i) {
        const auto& 参数 = 关系->参数组[i];
        const auto* 描述 = std::get_if<新名称描述指称>(&参数.取值);
        if (参数.逻辑位置 != static_cast<std::int64_t>(i) || 有效(参数.待求单位)
            || !描述 || 描述->名称.empty() || 描述->描述内容) return false;
    }
    return true;
}

const 新关系出现* 读取单叶关系陈述(const 新关系实例树& 网, const 新关系出现& 根) {
    if (std::holds_alternative<新定义关系实例>(根.内容)) return &根;
    const auto* 叶 = 读取单项否定所引(网,根);
    return 叶 && std::holds_alternative<新定义关系实例>(叶->内容) ? 叶 : nullptr;
}

std::optional<bool> 读取双槽陈述是否嵌入(const 新语言表达模式定义& 定义) {
    using W = 新语言表达组成种类;
    const auto& 组成 = 定义.组成项组;
    if (组成.empty()) return {};
    const auto& 末项 = 组成.back();
    const bool 全文 = 末项.种类 == W::固定词面 && 末项.词面 == "。";
    const auto 正文 = std::span{组成}.first(组成.size() - (全文 ? 1u : 0u));
    if (正文.size() <= 2 || std::ranges::count(正文,W::模式槽位,&新语言表达组成项::种类) != 2)
        return {};
    if (!std::ranges::all_of(正文,[](const auto& 项) {
            if (项.种类 == W::模式槽位) return true;
            if (项.种类 != W::固定词面 || 项.词面.empty()) return false;
            return 项.词面 != "。" && 项.词面 != "？" && 项.词面 != "！"
                && 项.词面 != "." && 项.词面 != "?" && 项.词面 != "!";
        })) return {};
    return !全文;
}

std::optional<bool> 读取受约束文本顺序是否嵌入(const 新语言表达模式信息& 模式,
    const 新语言结构概念定义& 结构) {
    using W = 新语言表达组成种类;
    const auto& 定义 = 模式.定义;
    if (结构.种类 != 新语言结构信息种类::复合含义 || 结构.细目 != 新语言结构目的细目::陈述
        || !结构.句型展开 || 定义.实现知识节点 || 结构.含义角色组.size() != 2
        || 定义.槽位表.size() != 2 || 定义.映射组.size() != 2) return {};
    const auto& 网 = *结构.句型展开;
    if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::陈述
        || 网.内容项组.size() != 3) return {};
    const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    const auto* 篇章 = 根 == 网.内容项组.end() ? nullptr : std::get_if<新篇章组合>(&根->内容);
    if (!篇章 || 篇章->种类 != 新篇章组合种类::文本顺序 || 篇章->有序子项组.size() != 2
        || 篇章->有序子项组.front() == 篇章->有序子项组.back()) return {};

    const auto& 组成 = 定义.组成项组;
    const bool 全文 = 组成.size() == 4;
    if ((!全文 && 组成.size() != 3) || 组成[0].种类 != W::模式槽位 || 组成[2].种类 != W::模式槽位
        || 组成[0].槽位字母 == 组成[2].槽位字母 || 组成[1].种类 != W::固定词面 || 组成[1].词面 != "，"
        || (全文 && (组成.back().种类 != W::固定词面 || 组成.back().词面 != "。"))
        || 模式.固定词条节点组.size() != (全文 ? 2u : 1u)
        || !std::ranges::all_of(模式.固定词条节点组,[](稳定编码 节点) { return 有效(节点); })) return {};

    std::array<std::string_view,2> 局部角色;
    for (std::size_t i = 0; i < 局部角色.size(); ++i) {
        const auto 子 = std::ranges::find(网.内容项组,篇章->有序子项组[i],&新关系出现::编号);
        const auto* 子槽 = 子 == 网.内容项组.end() ? nullptr : std::get_if<新模板子含义槽>(&子->内容);
        if (!子槽) return {};
        局部角色[i] = 子槽->局部角色;
        const auto 角色 = std::ranges::find(结构.含义角色组,局部角色[i],&新语言结构含义角色::局部编号);
        const auto& 字母 = 组成[i * 2].槽位字母;
        const auto 槽 = std::ranges::find(定义.槽位表,字母,&新语言表达模式槽位::字母);
        const auto 映射 = std::ranges::find(定义.映射组,字母,&新语言槽位含义映射::槽位字母);
        if (角色 == 结构.含义角色组.end() || 角色->可选 || 角色->种类 != 新语言知识角色种类::子含义引用
            || 角色->参数角色 != 新语言知识参数角色::目标内容
            || 角色->允许类别组 != std::vector{新语言知识角色类别::子含义}
            || 槽 == 定义.槽位表.end() || 槽->可选 || 槽->配对边界
            || 映射 == 定义.映射组.end() || 映射->含义角色局部编号 != 局部角色[i]) return {};
        const auto 有恰一 = std::ranges::any_of(模式.可执行语法,[&](const auto& 规则) {
            const auto* 次数 = std::get_if<新语法角色出现数约束>(&规则);
            return 次数 && 次数->局部角色 == 局部角色[i] && 次数->最少 == 1 && 次数->最多 == 1;
        });
        const auto 子模式数 = std::ranges::count_if(模式.可执行语法,[&](const auto& 规则) {
            const auto* 子模式 = std::get_if<新语法子项模式约束>(&规则);
            return 子模式 && 子模式->子项角色 == 局部角色[i] && 有效(子模式->子句模式);
        });
        if (!有恰一 || 子模式数 != 1) return {};
    }
    if (局部角色.front() == 局部角色.back()) return {};
    return !全文;
}

namespace {
// 登记只新增节点。保留实际读取的定义原值，直接交底座在提交锁内核验，
// 不把同语种目录和其它节点对这些定义的入向引用变成写入前提。
知识状态 准备登记依赖已加锁(结构快照& 定义组, 稳定编码 语种, 基础只读预期& 预期,
    const std::vector<语言知识词端点快照>& 词组 = {}) {
    const auto 保护父节点 = [&](稳定编码 id, 稳定编码 父) {
        auto 关系 = 全局基础数据集.查询目标关系(id, 基础外部关系类型::父子);
        if (关系.size() != 1 || 关系.front().角色或顺序 != 0
            || 关系.front().源节点 != 父) return false;
        预期.外部关系集合组.push_back({id, false, 基础外部关系类型::父子, {}, {}, std::move(关系)});
        return true;
    };
    if (!定义组.contains(语种)) return 知识状态::内部不一致;
    if (!保护父节点(语种, 语言组织根节点)) return 知识状态::读取漂移;
    for (const auto& 词 : 词组) {
        const auto id = 词.信息.节点;
        const auto [位置, 新增] = 定义组.try_emplace(id, 词.结构);
        if (!新增 && !基础结构相等(位置->second, 词.结构)) return 知识状态::读取漂移;
        if (!保护父节点(id, 词组织根节点)) return 知识状态::读取漂移;
    }
    for (auto& [id, 结构] : 定义组) {
        预期.节点组.push_back(结构.节点);
        if (id != 语种) {
            预期.字段集合组.push_back({id, std::nullopt, {}, std::move(结构.字段组)});
            continue;
        }
        for (const auto 键 : {节点类型字段, 语言登记键字段, 创建来源字段}) {
            预期.节点组.push_back({键});
            基础只读字段集合预期 项{id, 键, {}, {}};
            for (const auto& 字段 : 结构.字段组)
                if (字段.字段节点 == 键) 项.字段组.push_back(字段);
            预期.字段集合组.push_back(std::move(项));
        }
    }
    return 知识状态::已完成;
}
} // namespace

新语言表达模式结果 新_语言类::建立或取得表达模式(稳定编码 lang, 稳定编码 conceptId,
    const 新语言表达模式定义& 输入定义, const std::string& version, const 新_词类& service) {
    return 登记表达模式(lang,conceptId,输入定义,version,service,{});
}

新语言表达模式结果 新_语言类::登记表达模式(稳定编码 lang,稳定编码 conceptId,
    const 新语言表达模式定义& 输入定义,const std::string& version,const 新_词类& service,
    const std::function<bool(基础节点组追加请求&,稳定编码)>& 附据) const {
    HY_EGO_TIME_FUNCTION(L"建立或取得表达模式");
    auto d=输入定义;
    新语言表达模式结果 r;
    if (!有效(lang) || !有效(conceptId) || (!version.empty() && !结构非空UTF8(version))) return r;
    if(!规范模式含义映射(d))return r;
    const auto conceptRead = 读取单项结构概念(conceptId, true);
    if (conceptRead.状态 != 知识状态::已完成 || !conceptRead.信息) {
        r.状态 = conceptRead.状态; r.受阻节点组 = conceptRead.受阻节点组; return r;
    }
    if (!核结构模式(d, conceptRead.信息->定义)) return r;
    std::vector<语言知识词端点快照> words; std::string diag;
    r.状态 = 准备声明词(lang, {{"", d}}, service, words, diag);
    if (r.状态 != 知识状态::已完成) return r;
    const auto refs = 声明词引用(d, words);
    稳定编码 id;
    {
        std::unique_lock lock(新语言互斥); r.状态 = 知识模式状态已加锁();
        if (r.状态 != 知识状态::已完成) return r;
        if (!读取语言信息(lang)) { r.状态 = 知识状态::引用不可读; return r; }
        知识读取现场 s; (void)s.节点(lang);
        const auto c = 读结构概念(s, conceptId, r.受阻节点组);
        if (s.状态 != 知识状态::已完成) { r.状态 = s.状态; return r; }
        if (c.定义 != conceptRead.信息->定义) { r.状态 = 知识状态::读取漂移; return r; }
        核模式语法已加锁(s, lang, d, c.定义);
        if (s.状态 == 知识状态::已完成) 核模式短语约束已加锁(s,lang,d,r.受阻节点组);
        if (s.状态 != 知识状态::已完成) { r.状态 = s.状态; return r; }
        if (!s.已读表达模式.empty()) {
            auto 闭包 = 取已读模式闭包(s);
            s.已读表达模式.clear();
            std::vector<语言知识词端点快照> 子模式词;
            lock.unlock();
            r.状态 = 核模式词(闭包,service,子模式词,diag);
            if (r.状态 != 知识状态::已完成) return r;
            words.insert(words.end(),子模式词.begin(),子模式词.end());
            lock.lock();
            r.状态 = 知识模式状态已加锁();
            if (r.状态 != 知识状态::已完成) return r;
            r.状态 = 复核结构词准备已加锁(s.结构组,words,r.受阻节点组,diag,nullptr,true);
            if (r.状态 != 知识状态::已完成) return r;
        }
        const auto n = 形成表达模式节点(lang, conceptId, d, version, refs);
        const auto 候选 = 查登记同键已加锁(s, lang, {&d.模式标识, 1}, conceptId);
        if (s.状态 != 知识状态::已完成) { r.状态 = s.状态; return r; }
        const auto match = 候选.front();
        if (match) {
            const auto old = 读结构模式(s, *match, r.受阻节点组);
            if (s.状态 != 知识状态::已完成) { r.状态 = s.状态; return r; }
            if (old.定义 != d || old.固定词条节点组 != refs || !模式字段与声明相同(s, *match, n)) {
                r.状态 = 知识状态::输入拒绝; return r;
            }
            r.状态 = 复核结构词准备已加锁(s.结构组, words, r.受阻节点组, diag, nullptr, true);
            if (r.状态 != 知识状态::已完成) return r;
            if (附据) {
                基础节点组追加请求 req;
                r.状态=准备登记依赖已加锁(s.结构组,lang,req.只读预期,words);
                if (r.状态!=知识状态::已完成) return r;
                if (!附据(req,*match)) {r.状态=知识状态::读取漂移;return r;}
                r.状态=结构追加状态(全局基础数据集.原子追加节点组(req).状态);
                if (r.状态!=知识状态::已完成) return r;
            }
            id = *match; r.发布种类 = 新语言知识发布种类::已复用;
        } else {
            基础节点组追加请求 req;
            req.新节点组.push_back(n);
            追加模式知识映射(req,0,d);
            追加模式短语约束(req,0,d);
            核模式知识已加锁(s,新语言表达模式信息{{},lang,conceptId,d,version,refs},c.定义);
            if(s.状态!=知识状态::已完成){r.状态=s.状态;return r;}
            r.状态 = 准备登记依赖已加锁(s.结构组, lang, req.只读预期, words);
            if (r.状态 != 知识状态::已完成) return r;
            if (附据 && !附据(req,{})) {r.状态=知识状态::读取漂移;return r;}
            const auto published = 全局基础数据集.原子追加节点组(req);
            r.状态 = 结构追加状态(published.状态); if (r.状态 != 知识状态::已完成) return r;
            if (published.新节点组.size() != req.新节点组.size()) throw std::logic_error("模式发布回执不完整");
            id = published.新节点组.front(); r.发布种类 = 新语言知识发布种类::已建立;
            模式新增_.fetch_add(1,std::memory_order_relaxed);
        }
    }
    auto read = 获取表达模式(id, service);
    r.状态 = read.状态;
    r.信息 = std::move(read.信息);
    r.受阻节点组 = std::move(read.受阻节点组);
    r.完整保护 = std::move(read.完整保护);
    return r;
}
新语言语法规则结果 新_语言类::获取语法规则(稳定编码 id) const {
    HY_EGO_TIME_FUNCTION(L"获取语法规则");
    新语言语法规则结果 r; if (!有效(id)) return r;
    std::lock_guard lock(新语言互斥); r.状态 = 知识模式状态已加锁();
    if (r.状态 != 知识状态::已完成) return r;
    知识读取现场 s;
    auto g = 读结构语法(s, id); r.状态 = s.状态;
    if (r.状态 == 知识状态::已完成) r.状态 = 核结构闭包(s.结构组);
    if (r.状态 == 知识状态::已完成) r.信息 = std::move(g);
    return r;
}
新语言语法规则列表结果 新_语言类::枚举全部语法规则(稳定编码 lang) const {
    新语言语法规则列表结果 r; if (!有效(lang)) return r;
    std::lock_guard lock(新语言互斥); r.状态 = 知识模式状态已加锁();
    if (r.状态 != 知识状态::已完成) return r;
    if (!读取语言信息(lang)) { r.状态 = 知识状态::引用不可读; return r; }
    知识读取现场 s; (void)s.节点(lang); std::set<std::string> keys;
    for (auto id : 查结构反向(s, lang, 结构键::语法规则语言)) {
        auto g = 读结构语法(s, id);
        if (!keys.emplace(g.定义.编号).second) s.拒绝("语法枚举发现重复语义键");
        if (s.状态 != 知识状态::已完成) break;
        r.信息组.push_back(std::move(g));
    }
    r.状态 = s.状态;
    if (r.状态 == 知识状态::已完成) r.状态 = 核结构闭包(s.结构组, &r.完整保护);
    if (r.状态 != 知识状态::已完成) { r.信息组.clear(); r.完整保护.clear(); }
    return r;
}
新语言语法规则列表结果 新_语言类::枚举语法规则(稳定编码 lang, std::size_t max) const {
    if (max == 0) return {};
    auto r = 枚举全部语法规则(lang);
    if (r.状态 == 知识状态::已完成 && r.信息组.size() > max) { r.状态 = 知识状态::工程未完成; r.信息组.clear(); } return r;
}
新语言语法规则结果 新_语言类::建立或取得语法规则(稳定编码 lang,
    const 新语言语法规则定义& d, const std::string& version) {
    return 登记规则(lang,d,version,新语言结构来源种类::种子);
}
新语言语法规则结果 新_语言类::登记规则(稳定编码 lang,const 新语言语法规则定义& d,
    const std::string& version,新语言结构来源种类 来源) const {
    HY_EGO_TIME_FUNCTION(L"建立或取得语法规则");
    新语言语法规则结果 r;
    if (!有效(lang) || !结构非空UTF8(d.编号) || (!version.empty() && !结构非空UTF8(version)) || !结构枚举合法(d.种类, 3)
        || !新_语言类::严格UTF8字节串有效(d.条件) || !结构非空UTF8(d.结果文本)) return r;
    if (!核结构语法载荷(d)) return r;
    std::lock_guard lock(新语言互斥); r.状态 = 知识模式状态已加锁();
    if (r.状态 != 知识状态::已完成) return r;
    if (!读取语言信息(lang)) { r.状态 = 知识状态::引用不可读; return r; }
    知识读取现场 s; (void)s.节点(lang);
    if (s.状态 == 知识状态::已完成 && d.依据语法规则)
        核结构语法依据(s,*d.依据语法规则,lang,d.种类);
    语法登记范围 登记{lang,d.编号};
    if (s.状态 == 知识状态::已完成 && d.子项模式) {
        s.待查登记 = &登记;
        核语法子句模式(s,lang,*d.子项模式);
        s.待查登记 = nullptr;
    }
    if (s.状态 != 知识状态::已完成) { r.状态 = s.状态; return r; }
    const auto n = 形成结构语法(lang, d, version, 来源);
    const auto 候选 = 查登记同键已加锁(s, lang, {&d.编号, 1}, {}, &登记);
    if (s.状态 != 知识状态::已完成) { r.状态 = s.状态; return r; }
    const auto match = 候选.front();
    稳定编码 id;
    if (match) {
        (void)读结构语法(s, *match);
        if (s.状态 != 知识状态::已完成) { r.状态 = s.状态; return r; }
        if (!结构字段与声明相同(s, *match, n, 结构键::语法规则版本)) { r.状态 = 知识状态::输入拒绝; return r; }
        id = *match; r.发布种类 = 新语言知识发布种类::已复用;
    } else {
        基础节点组追加请求 req; req.新节点组.push_back(n);
        r.状态 = 准备登记依赖已加锁(s.结构组, lang, req.只读预期);
        if (r.状态 != 知识状态::已完成) return r;
        const auto published = 全局基础数据集.原子追加节点组(req); r.状态 = 结构追加状态(published.状态);
        if (r.状态 != 知识状态::已完成) return r;
        if (published.新节点组.size() != 1) throw std::logic_error("语法发布回执不完整");
        id = published.新节点组.front(); r.发布种类 = 新语言知识发布种类::已建立;
    }
    知识读取现场 read;
    auto g = 读结构语法(read, id); r.状态 = read.状态;
    if (r.状态 == 知识状态::已完成) r.状态 = 核结构闭包(read.结构组);
    if (r.状态 == 知识状态::已完成) r.信息 = std::move(g);
    return r;
}

新语言量词搭配结果 新_语言类::建立或取得量词搭配(
    稳定编码 语言节点, const std::string& 量词词面,
    const std::string& 种子版本, bool 是回退默认) {
    新语言量词搭配结果 结果;
    if (!有效(语言节点) || !结构非空UTF8(量词词面) || !结构非空UTF8(种子版本))
        return 结果;
    std::lock_guard 锁(新语言互斥);
    结果.状态 = 知识模式状态已加锁();
    if (结果.状态 != 知识状态::已完成) return 结果;
    if (!读取语言信息(语言节点)) { 结果.状态 = 知识状态::引用不可读; return 结果; }
    const auto 全组 = 全局基础数据集.查询字段引用节点结构(
        语言节点, 知识键(知识标识::量词搭配语言));
    if (全组.状态 != 基础结构操作状态::已完成) {
        结果.状态 = 基础知识状态(全组.状态); return 结果;
    }
    for (const auto& 来源 : 全组.来源节点组) {
        知识读取现场 现场;
        if (!现场.类型(来源.节点.编码, 知识标识::量词搭配类型, {
                知识标识::量词搭配语言, 知识标识::量词搭配词面,
                知识标识::量词搭配回退, 知识标识::量词搭配版本})) { 结果.状态 = 现场.状态; return 结果; }
        const auto 词面 = 现场.原始值<std::string>(来源.节点.编码, 知识标识::量词搭配词面);
        const auto 版本 = 现场.原始值<std::string>(来源.节点.编码, 知识标识::量词搭配版本);
        if (现场.状态 != 知识状态::已完成) { 结果.状态 = 现场.状态; return 结果; }
        if (词面 != 量词词面 || 版本 != 种子版本) continue;
        新语言量词搭配信息 信息{};
        信息.节点 = 来源.节点.编码;
        信息.语言节点 = 语言节点;
        信息.量词词面 = 词面;
        信息.是回退默认 = 现场.原始值<std::int64_t>(信息.节点, 知识标识::量词搭配回退) != 0;
        信息.种子版本 = 版本;
        if (信息.是回退默认 != 是回退默认) {
            结果.状态 = 知识状态::内部不一致; return 结果;
        }
        结果.信息 = std::move(信息);
        结果.发布种类 = 新语言知识发布种类::已复用;
        结果.状态 = 知识状态::已完成;
        return 结果;
    }
    基础组内新节点 节点{{{节点类型字段, 知识键(知识标识::量词搭配类型)},
        {知识键(知识标识::量词搭配语言), 语言节点},
        {知识键(知识标识::量词搭配词面), 基础值{量词词面}},
        {知识键(知识标识::量词搭配回退),
            基础值{static_cast<std::int64_t>(是回退默认 ? 1 : 0)}},
        {知识键(知识标识::量词搭配版本), 基础值{种子版本}}}};
    const auto 发布 = 全局基础数据集.原子建立节点组({节点});
    if (发布.状态 != 基础结构操作状态::已完成) {
        结果.状态 = 基础知识状态(发布.状态); return 结果;
    }
    if (发布.节点组.size() != 1 || !有效(发布.节点组.front())) {
        结果.状态 = 知识状态::内部不一致; return 结果;
    }
    新语言量词搭配信息 信息{};
    信息.节点 = 发布.节点组.front();
    信息.语言节点 = 语言节点;
    信息.量词词面 = 量词词面;
    信息.是回退默认 = 是回退默认;
    信息.种子版本 = 种子版本;
    结果.信息 = std::move(信息);
    结果.发布种类 = 新语言知识发布种类::已建立;
    结果.状态 = 知识状态::已完成;
    return 结果;
}

新语言量词搭配列表结果 新_语言类::枚举全部量词搭配(稳定编码 lang) const {
    新语言量词搭配列表结果 r; if (!有效(lang)) return r;
    std::lock_guard lock(新语言互斥); r.状态 = 知识模式状态已加锁();
    if (r.状态 != 知识状态::已完成) return r;
    if (!读取语言信息(lang)) { r.状态 = 知识状态::引用不可读; return r; }
    知识读取现场 s; (void)s.节点(lang);
    for (auto id : 查结构反向(s, lang, 结构键::量词搭配语言)) {
        auto q = 读结构量词(s, id);
        if (q.语言节点 != lang) s.拒绝("量词搭配归属不一致");
        if (s.状态 != 知识状态::已完成) break;
        r.信息组.push_back(std::move(q));
    }
    r.状态 = s.状态;
    if (r.状态 == 知识状态::已完成) r.状态 = 核结构闭包(s.结构组);
    if (r.状态 != 知识状态::已完成) r.信息组.clear();
    else std::sort(r.信息组.begin(), r.信息组.end(), [](const auto& a, const auto& b) { return a.节点 < b.节点; });
    return r;
}
新语言量词搭配列表结果 新_语言类::枚举量词搭配(稳定编码 lang, std::size_t max) const {
    if (max == 0) return {};
    auto r = 枚举全部量词搭配(lang);
    if (r.状态 == 知识状态::已完成 && r.信息组.size() > max) { r.状态 = 知识状态::工程未完成; r.信息组.clear(); }
    return r;
}

新语言量词缺口结果 新_语言类::建立或取得量词缺口(
    稳定编码 语言节点, const std::string& 量词词面,
    const std::string& 样例原文, const std::string& 种子版本) {
    新语言量词缺口结果 结果;
    if (!有效(语言节点) || !结构非空UTF8(量词词面)
        || !结构非空UTF8(样例原文) || !结构非空UTF8(种子版本))
        return 结果;
    std::lock_guard 锁(新语言互斥);
    结果.状态 = 知识模式状态已加锁();
    if (结果.状态 != 知识状态::已完成) return 结果;
    if (!读取语言信息(语言节点)) { 结果.状态 = 知识状态::引用不可读; return 结果; }
    const auto 全组 = 全局基础数据集.查询字段引用节点结构(
        语言节点, 知识键(知识标识::量词缺口语言));
    if (全组.状态 != 基础结构操作状态::已完成) {
        结果.状态 = 基础知识状态(全组.状态); return 结果;
    }
    for (const auto& 来源 : 全组.来源节点组) {
        知识读取现场 现场;
        if (!现场.类型(来源.节点.编码, 知识标识::量词缺口类型, {
                知识标识::量词缺口语言, 知识标识::量词缺口词面,
                知识标识::量词缺口样例, 知识标识::量词缺口版本})) { 结果.状态 = 现场.状态; return 结果; }
        const auto 词面 = 现场.原始值<std::string>(来源.节点.编码, 知识标识::量词缺口词面);
        const auto 版本 = 现场.原始值<std::string>(来源.节点.编码, 知识标识::量词缺口版本);
        if (现场.状态 != 知识状态::已完成) { 结果.状态 = 现场.状态; return 结果; }
        if (词面 != 量词词面 || 版本 != 种子版本) continue;
        新语言量词缺口信息 信息{};
        信息.节点 = 来源.节点.编码;
        信息.语言节点 = 语言节点;
        信息.量词词面 = 词面;
        信息.样例原文 = 现场.原始值<std::string>(信息.节点, 知识标识::量词缺口样例);
        信息.种子版本 = 版本;
        结果.信息 = std::move(信息);
        结果.发布种类 = 新语言知识发布种类::已复用;
        结果.状态 = 知识状态::已完成;
        return 结果;
    }
    基础组内新节点 节点{{{节点类型字段, 知识键(知识标识::量词缺口类型)},
        {知识键(知识标识::量词缺口语言), 语言节点},
        {知识键(知识标识::量词缺口词面), 基础值{量词词面}},
        {知识键(知识标识::量词缺口样例), 基础值{样例原文}},
        {知识键(知识标识::量词缺口版本), 基础值{种子版本}}}};
    const auto 发布 = 全局基础数据集.原子建立节点组({节点});
    if (发布.状态 != 基础结构操作状态::已完成) {
        结果.状态 = 基础知识状态(发布.状态); return 结果;
    }
    if (发布.节点组.size() != 1 || !有效(发布.节点组.front())) {
        结果.状态 = 知识状态::内部不一致; return 结果;
    }
    新语言量词缺口信息 信息{};
    信息.节点 = 发布.节点组.front();
    信息.语言节点 = 语言节点;
    信息.量词词面 = 量词词面;
    信息.样例原文 = 样例原文;
    信息.种子版本 = 种子版本;
    结果.信息 = std::move(信息);
    结果.发布种类 = 新语言知识发布种类::已建立;
    结果.状态 = 知识状态::已完成;
    return 结果;
}

新语言量词缺口列表结果 新_语言类::枚举全部量词缺口(稳定编码 lang) const {
    新语言量词缺口列表结果 r; if (!有效(lang)) return r;
    std::lock_guard lock(新语言互斥); r.状态 = 知识模式状态已加锁();
    if (r.状态 != 知识状态::已完成) return r;
    if (!读取语言信息(lang)) { r.状态 = 知识状态::引用不可读; return r; }
    知识读取现场 s; (void)s.节点(lang);
    for (auto id : 查结构反向(s, lang, 结构键::量词缺口语言)) {
        if (!s.类型(id, 结构键::量词缺口类型, {结构键::量词缺口语言, 结构键::量词缺口词面,
            结构键::量词缺口样例, 结构键::量词缺口版本})) break;
        新语言量词缺口信息 q{}; q.节点 = id; q.语言节点 = s.引用(id, 结构键::量词缺口语言);
        q.量词词面 = s.原始值<std::string>(id, 结构键::量词缺口词面);
        q.样例原文 = s.原始值<std::string>(id, 结构键::量词缺口样例);
        q.种子版本 = s.原始值<std::string>(id, 结构键::量词缺口版本);
        if (q.语言节点 != lang || !结构非空UTF8(q.量词词面)
            || !结构非空UTF8(q.样例原文) || !结构非空UTF8(q.种子版本)) s.拒绝("量词缺口字段或归属不合法");
        if (s.状态 != 知识状态::已完成) break;
        r.信息组.push_back(std::move(q));
    }
    r.状态 = s.状态;
    if (r.状态 == 知识状态::已完成) r.状态 = 核结构闭包(s.结构组);
    if (r.状态 != 知识状态::已完成) r.信息组.clear();
    else std::sort(r.信息组.begin(), r.信息组.end(), [](const auto& a, const auto& b) { return a.节点 < b.节点; });
    return r;
}
新语言量词缺口列表结果 新_语言类::枚举量词缺口(稳定编码 lang, std::size_t max) const {
    if (max == 0) return {};
    auto r = 枚举全部量词缺口(lang);
    if (r.状态 == 知识状态::已完成 && r.信息组.size() > max) { r.状态 = 知识状态::工程未完成; r.信息组.clear(); }
    return r;
}

新语言结构对应列表结果 新_语言类::枚举结构对应行(稳定编码 lang, std::size_t max, const 新_词类& words) const {
    新语言结构对应列表结果 r; if (!有效(lang) || max == 0) return r;
    std::optional<新语言结构采用引用> ref; 新语言结构定义集信息 set; 结构快照 raw; std::string diag;
    r.状态 = 完整读取采用(lang, words, ref, set, r.信息组, raw, r.受阻节点组, diag);
    if (r.状态 == 知识状态::已完成 && r.信息组.size() > max) { r.状态 = 知识状态::工程未完成; r.信息组.clear(); }
    return r;
}
新语言结构对应列表结果 新_语言类::查询结构对应_覆盖缺口(const 新语言结构覆盖查询& q, const 新_词类& words) const {
    新语言结构对应列表结果 r;
    if (!有效(q.语言节点) || (q.种类过滤 && !结构枚举合法(*q.种类过滤, 11))
        || (q.细目过滤 && !结构枚举合法(*q.细目过滤, 结构目的末值))) return r;
    std::optional<新语言结构采用引用> ref; 新语言结构定义集信息 set; 结构快照 raw;
    std::vector<新语言结构对应行> rows; std::string diag;
    r.状态 = 完整读取采用(q.语言节点, words, ref, set, rows, raw, r.受阻节点组, diag);
    if (r.状态 != 知识状态::已完成) return r;
    for (const auto& row : rows) if (row.状态 == 新语言结构对应状态::缺口
        && (!q.种类过滤 || row.种类 == *q.种类过滤) && (!q.细目过滤 || row.细目 == *q.细目过滤))
        r.信息组.push_back(row);
    return r;
}
新语言结构对应列表结果 新_语言类::查询结构对应_跨语言(稳定编码 conceptId, const 新_词类& words) const {
    新语言结构对应列表结果 r; if (!有效(conceptId)) return r;
    const auto c = 获取结构概念(conceptId);
    if (c.状态 != 知识状态::已完成) { r.状态 = c.状态; r.受阻节点组 = c.受阻节点组; return r; }
    std::vector<稳定编码> langs; 结构快照 all;
    {
        std::lock_guard lock(新语言互斥); r.状态 = 知识模式状态已加锁();
        if (r.状态 != 知识状态::已完成) return r;
        知识读取现场 s; (void)s.节点(语言组织根节点);
        for (const auto& edge : 全局基础数据集.查询源关系(语言组织根节点, 基础外部关系类型::父子)) {
            if (!读取语言信息(edge.目标节点)) { r.状态 = 知识状态::内部不一致; return r; }
            langs.push_back(edge.目标节点); (void)s.节点(edge.目标节点);
        }
        all = std::move(s.结构组);
    }
    for (auto lang : langs) {
        std::optional<新语言结构采用引用> ref; 新语言结构定义集信息 set;
        std::vector<新语言结构对应行> rows; 结构快照 raw; std::string diag;
        r.状态 = 完整读取采用(lang, words, ref, set, rows, raw, r.受阻节点组, diag);
        if (r.状态 == 知识状态::未找到) continue;
        if (r.状态 != 知识状态::已完成) { r.信息组.clear(); return r; }
        for (const auto& [id, n] : raw) {
            const auto old = all.find(id);
            if (old != all.end() && !基础结构相等(old->second, n)) { r.状态 = 知识状态::读取漂移; r.信息组.clear(); return r; }
            all[id] = n;
        }
        for (const auto& row : rows) if (row.结构概念节点 == conceptId && row.状态 == 新语言结构对应状态::已登记)
            r.信息组.push_back(row);
    }
    std::lock_guard lock(新语言互斥);
    // 已登记语言清单也在语言锁内重核，不能遗漏读取期间新登记的语言。
    std::vector<稳定编码> finalLangs;
    for (const auto& e : 全局基础数据集.查询源关系(语言组织根节点, 基础外部关系类型::父子)) finalLangs.push_back(e.目标节点);
    if (finalLangs != langs) r.状态 = 知识状态::读取漂移;
    else r.状态 = 核结构闭包(all);
    if (r.状态 != 知识状态::已完成) r.信息组.clear(); return r;
}
namespace {
using 采用状态 = 新语言含义采用状态;
using U键 = 接收含义键;
struct 采用角色特征定位 final { std::int64_t 出现, 角色; 稳定编码 特征; };
struct 采用原始信息 final {
    新语言含义采用信息 信息;
    知识读取现场 现场;
    std::vector<采用角色特征定位> 角色特征组;
    std::vector<std::pair<std::int64_t,std::int64_t>> 受请求者定位组;
};

void 核采用技术状态(知识状态 状态) {
    if (状态 == 知识状态::工程未完成) throw 采用状态::资源失败;
    if (状态 == 知识状态::读取漂移 || 状态 == 知识状态::引用不可读)
        throw 采用状态::前提已变化;
    if (状态 != 知识状态::已完成) throw std::logic_error("adopted meaning private structure corrupt");
}
std::vector<const 基础字段关系*> 采用字段(知识读取现场& 现场, 稳定编码 节点, U键 键) {
    auto 结果 = 现场.字段(节点, 采用键(键));
    核采用技术状态(现场.状态);
    return 结果;
}
const 基础字段内容& 采用唯一内容(知识读取现场& 现场, 稳定编码 节点, U键 键) {
    const auto 组 = 采用字段(现场, 节点, 键);
    if (组.size() != 1) throw std::logic_error("adopted meaning field cardinality corrupt");
    return 组[0]->内容;
}
稳定编码 采用引用(知识读取现场& 现场, 稳定编码 节点, U键 键) {
    const auto* 值 = std::get_if<稳定编码>(&采用唯一内容(现场, 节点, 键));
    if (!值 || !有效(*值)) throw std::logic_error("adopted meaning reference invalid");
    (void)现场.节点(*值); 核采用技术状态(现场.状态);
    return *值;
}
template<class T> T 采用材料(知识读取现场& 现场, 稳定编码 节点, U键 键) {
    const auto* 值 = std::get_if<基础值>(&采用唯一内容(现场, 节点, 键));
    const auto* 材料 = 值 ? std::get_if<T>(&值->材料) : nullptr;
    if (!材料) throw std::logic_error("adopted meaning material type invalid");
    return *材料;
}
void 核采用字段白名单(知识读取现场& 现场, 稳定编码 节点, U键 类型,
    std::initializer_list<U键> 允许) {
    const auto* 原 = 现场.节点(节点); 核采用技术状态(现场.状态);
    std::size_t 类型数 = 0;
    std::set<稳定编码> 字段身份;
    for (const auto& 项 : 原->字段组) {
        if (!有效(项.编码) || 项.所属节点 != 节点 || !字段身份.insert(项.编码).second)
            throw std::logic_error("adopted meaning field ownership invalid");
        if (项.字段节点 == 节点类型字段) {
            ++类型数;
            if (项.内容 != 基础字段内容{采用键(类型)})
                throw std::logic_error("adopted meaning node type invalid");
        } else if (std::none_of(允许.begin(), 允许.end(), [&](auto 键) { return 项.字段节点 == 采用键(键); }))
            throw std::logic_error("adopted meaning contains foreign field");
    }
    if (类型数 != 1) throw std::logic_error("adopted meaning node type missing");
}
std::vector<稳定编码> 采用成员(知识读取现场& 现场, 稳定编码 宿主, U键 键) {
    std::vector<稳定编码> 组;
    for (const auto* 项 : 采用字段(现场, 宿主, 键)) {
        const auto* 节点 = std::get_if<稳定编码>(&项->内容);
        if (!节点 || !有效(*节点) || std::find(组.begin(), 组.end(), *节点) != 组.end())
            throw std::logic_error("adopted meaning member invalid or duplicated");
        const auto 反查 = 全局基础数据集.查询字段引用节点结构(*节点, 采用键(键));
        if (反查.状态 == 基础结构操作状态::资源失败) throw 采用状态::资源失败;
        if (反查.状态 != 基础结构操作状态::已完成 || 反查.引用字段组.size() != 1
            || 反查.来源节点组.size() != 1 || 反查.引用字段组[0].所属节点 != 宿主)
            throw std::logic_error("adopted meaning private member has no unique owner");
        const auto* 父 = 现场.节点(宿主); 核采用技术状态(现场.状态);
        if (!基础结构相等(*父, 反查.来源节点组[0])) throw 采用状态::前提已变化;
        组.push_back(*节点);
    }
    return 组;
}
std::pair<std::uint64_t,std::uint64_t> 采用范围(知识读取现场& 现场, 稳定编码 节点, U键 键) {
    const auto 组 = 采用材料<std::vector<std::uint64_t>>(现场, 节点, 键);
    if (组.size() != 2 || 组[0] >= 组[1]) throw std::logic_error("adopted meaning source range invalid");
    return {组[0], 组[1]};
}
bool 规范采用整数(const std::string& 值) {
    const std::size_t 起点 = !值.empty() && 值[0] == '-' ? 1 : 0;
    if (起点 == 值.size() || (值[起点] == '0' && 值.size() - 起点 != 1)
        || (起点 && 值 == "-0")) return false;
    return std::all_of(值.begin()+起点, 值.end(), [](char 字) { return 字 >= '0' && 字 <= '9'; });
}
const 语言图含义出现& 找采用出现(const 语言图含义材料& 图, std::int64_t 编号) {
    const auto 位置 = std::find_if(图.出现组.begin(), 图.出现组.end(), [&](const auto& 项) { return 项.出现编号 == 编号; });
    if (位置 == 图.出现组.end()) throw std::logic_error("adopted meaning occurrence missing");
    return *位置;
}
const 新语言图含义节点& 找采用定义(const 语言图含义材料& 图, std::int64_t 编号) {
    const auto 位置 = std::find_if(图.定义图.节点组.begin(), 图.定义图.节点组.end(), [&](const auto& 项) { return 项.局部编号 == 编号; });
    if (位置 == 图.定义图.节点组.end()) throw std::logic_error("adopted meaning definition missing");
    return *位置;
}
const 语言图绑定值& 采用参数(const 语言图含义材料& 图, const 语言图含义出现& 出现,
    新语言知识参数角色 参数) {
    const auto& 定义 = 找采用定义(图, 出现.定义含义编号);
    const auto p = std::find_if(定义.参数组.begin(), 定义.参数组.end(), [&](const auto& 项) { return 项.参数 == 参数; });
    if (p == 定义.参数组.end()) throw std::logic_error("adopted meaning parameter missing");
    const auto r = std::find_if(出现.角色组.begin(), 出现.角色组.end(), [&](const auto& 项) { return 项.角色编号 == p->规则角色; });
    if (r == 出现.角色组.end()) throw std::logic_error("adopted meaning role binding missing");
    return r->值;
}
bool 是采用行动请求(const 语言图含义材料& 图) {
    const auto& 根=找采用出现(图,图.根出现编号);
    return 找采用定义(图,根.定义含义编号).操作==新语言知识含义操作::行动请求;
}
const 语言图含义出现& 取采用需求出现(const 语言图含义材料& 图) {
    const auto& 根=找采用出现(图,图.根出现编号);
    const auto& 定义=找采用定义(图,根.定义含义编号);
    if(定义.操作==新语言知识含义操作::需求描述) {
        if(根.有效作用域!=新语言知识作用域::普通陈述||图.正式指称作用域)
            throw std::logic_error("plain adopted demand scope invalid");
        return 根;
    }
    if(定义.操作!=新语言知识含义操作::行动请求||定义.作用域!=新语言知识作用域::请求范围
        ||根.有效作用域!=新语言知识作用域::请求范围||定义.参数组.size()!=2
        ||定义.角色组.size()!=2||定义.子含义组.size()!=1
        ||图.定义图.节点组.size()!=3||图.出现组.size()!=3)
        throw std::logic_error("adopted request root profile invalid");
    const auto 参数=std::find_if(定义.参数组.begin(),定义.参数组.end(),[](const auto& p){return p.参数==新语言知识参数角色::目标内容;});
    const auto* 子引用=std::get_if<语言图子出现引用>(&采用参数(图,根,新语言知识参数角色::目标内容));
    if(参数==定义.参数组.end()||!子引用)throw std::logic_error("adopted request expected demand reference missing");
    const auto& 子=找采用出现(图,子引用->出现编号);
    const auto& 子定义=找采用定义(图,子.定义含义编号);
    const auto& 边=定义.子含义组.front();
    if(边.用途!=新语言子含义用途::期望目标||边.本节点角色编号!=参数->规则角色
        ||边.子含义编号!=子.定义含义编号||子定义.操作!=新语言知识含义操作::需求描述
        ||子定义.作用域!=新语言知识作用域::需求目标范围||子.有效作用域!=新语言知识作用域::需求目标范围
        ||!子.原文范围||子.结构项路径.empty()
        ||std::any_of(子.结构项路径.begin(),子.结构项路径.end(),[](auto n){return n<0;}))
        throw std::logic_error("adopted request expected demand edge or occurrence invalid");
    return 子;
}
新语言需求目标投影 投影采用需求(稳定编码 U, const 语言图含义材料& 图,
    const 新接收认知来源键& 来源) {
    using P = 新语言知识参数角色;
    const auto& 根 = 取采用需求出现(图);
    const auto& 定义 = 找采用定义(图, 根.定义含义编号);
    const auto* 主体 = std::get_if<语言图引用值>(&采用参数(图, 根, P::主体));
    const auto* 子引用 = std::get_if<语言图子出现引用>(&采用参数(图, 根, P::目标内容));
    if (!主体 || 主体->类别 != 新语言知识角色类别::存在 || !有效(主体->节点) || !子引用)
        throw std::logic_error("adopted demand subject or target reference invalid");
    const auto& 子 = 找采用出现(图, 子引用->出现编号);
    const auto& 子定义 = 找采用定义(图, 子.定义含义编号);
    const auto 目标参数 = std::find_if(定义.参数组.begin(), 定义.参数组.end(), [](const auto& 项) { return 项.参数 == P::目标内容; });
    if (子.有效作用域 != 新语言知识作用域::需求目标范围
        || std::count_if(定义.子含义组.begin(), 定义.子含义组.end(), [&](const auto& 边) {
            return 边.本节点角色编号 == 目标参数->规则角色 && 边.用途 == 新语言子含义用途::需求目标
                && 边.子含义编号 == 子.定义含义编号;
        }) != 1) throw std::logic_error("adopted demand target edge or scope invalid");
    const auto* E = std::get_if<语言图引用值>(&采用参数(图, 子, P::主体));
    const auto* FT = std::get_if<语言图引用值>(&采用参数(图, 子, P::特征类型));
    if (!E || E->类别 != 新语言知识角色类别::存在 || !有效(E->节点)
        || !FT || !有效(FT->节点) || (FT->类别 != 新语言知识角色类别::I64标量特征类型
            && FT->类别 != 新语言知识角色类别::正式特征类型))
        throw std::logic_error("adopted demand target identity invalid");
    新语言需求目标投影 结果{U, 主体->节点, E->节点, FT->节点};
    结果.需求来源=来源;
    if(是采用行动请求(图)) {
        结果.需求来源.原文起点=根.原文范围->first;
        结果.需求来源.原文终点=根.原文范围->second;
        结果.需求来源.根出现路径=根.结构项路径;
    }
    const auto 数 = [&](P 参数) -> const 语言图整数值& {
        const auto* 值 = std::get_if<语言图整数值>(&采用参数(图, 子, 参数));
        if (!值 || !规范采用整数(值->规范十进制)) throw std::logic_error("adopted demand integer invalid");
        return *值;
    };
    switch (子定义.操作) {
    case 新语言知识含义操作::特征描述: {
        if (!子定义.特征值分支) break;
        const auto& 值 = 数(P::特征值); 结果.准确整数 = 值.规范十进制; 结果.单位 = 值.单位; break;
    }
    case 新语言知识含义操作::特征区间描述: {
        const auto& 下 = 数(P::下界); const auto& 上 = 数(P::上界);
        if (下.单位 != 上.单位) throw std::logic_error("adopted demand interval units differ");
        const auto 比数=[](const std::string& a,const std::string& b) {
            const bool an=a[0]=='-',bn=b[0]=='-';
            if(an!=bn)return an;
            const auto av=std::string_view(a).substr(an?1:0),bv=std::string_view(b).substr(bn?1:0);
            const int c=av.size()!=bv.size()?(av.size()<bv.size()?-1:1):av.compare(bv);
            return an?c>0:c<0;
        };
        if(比数(上.规范十进制,下.规范十进制))throw std::logic_error("adopted demand interval reversed");
        结果.区间下界 = 下.规范十进制; 结果.区间上界 = 上.规范十进制; 结果.单位 = 下.单位; break;
    }
    case 新语言知识含义操作::特征方向描述:
        if (!子定义.方向) throw std::logic_error("adopted demand direction missing");
        结果.方向 = 子定义.方向; break;
    default: throw std::logic_error("adopted demand target operation unsupported");
    }
    return 结果;
}

void 核采用图结构(const 新语言含义采用请求& q) {
    const auto& g=q.含义;
    if(!有效(q.来源.接收消息节点)||q.来源.原文起点!=0||q.来源.原文终点==0||!q.来源.根出现路径.empty()
        ||!有效(q.场景节点)||!有效(q.说话者节点)||!有效(q.现实范围根)||!有效(q.原文材料节点)
        ||!有效(g.语言节点)||g.出现组.empty()||g.定义图.节点组.empty()
        ||g.未核验来源语言记录节点||g.正式需求来源||g.被询正式内容)
        throw std::logic_error("adopted graph contains unsupported source envelope");
    std::set<std::int64_t> 定义号,出现号;
    for(const auto& d:g.定义图.节点组)if(d.局部编号<0||!定义号.insert(d.局部编号).second)
        throw std::logic_error("adopted graph definition number invalid");
    if(!定义号.contains(g.定义图.根含义编号))throw std::logic_error("adopted graph definition root missing");
    for(const auto& d:g.定义图.节点组) {
        using P=新语言知识参数角色;
        const bool 仅特征 = d.操作 == 新语言知识含义操作::特征描述
            && d.作用域 == 新语言知识作用域::需求目标范围 && !d.特征值分支;
        std::set<P> 必须;
        switch(d.操作) {
        case 新语言知识含义操作::行动请求:必须={P::受请求者,P::目标内容};break;
        case 新语言知识含义操作::需求描述:必须={P::主体,P::目标内容};break;
        case 新语言知识含义操作::特征描述:
            必须={P::主体,P::特征类型};
            if (!仅特征) 必须.insert(P::特征值);
            break;
        case 新语言知识含义操作::特征区间描述:必须={P::主体,P::特征类型,P::下界,P::上界};break;
        case 新语言知识含义操作::特征方向描述:必须={P::主体,P::特征类型};break;
        default:throw std::logic_error("adopted graph operation outside supported demand profiles");
        }
        if(d.参数组.size()!=必须.size()||d.角色组.size()!=必须.size()||d.确认范围
            ||d.子含义组.size()!=static_cast<std::size_t>(d.操作==新语言知识含义操作::行动请求||d.操作==新语言知识含义操作::需求描述)
            ||(d.特征值分支.has_value()!=(d.操作==新语言知识含义操作::特征描述 && !仅特征))
            ||(d.特征值分支&&d.特征值分支!=新语言知识特征值分支::准确值)
            ||(d.方向.has_value()!=(d.操作==新语言知识含义操作::特征方向描述))
            ||(d.方向&&d.方向!=新语言知识特征方向::增加&&d.方向!=新语言知识特征方向::减少))
            throw std::logic_error("adopted graph definition branch or cardinality corrupt");
        std::set<std::int64_t> 角色;
        for(const auto& p:d.参数组) {
            if(!必须.erase(p.参数)||!角色.insert(p.规则角色).second)throw std::logic_error("adopted graph parameter signature corrupt");
            const auto r=std::find_if(d.角色组.begin(),d.角色组.end(),[&](const auto& x){return x.局部编号==p.规则角色;});
            const auto 种类=p.参数==P::主体||p.参数==P::受请求者 ? 新语言知识角色种类::领域对象引用
                : p.参数==P::目标内容 ? 新语言知识角色种类::子含义引用
                : p.参数==P::特征类型 ? 新语言知识角色种类::特征类型引用 : 新语言知识角色种类::准确值;
            if(r==d.角色组.end()||r->种类!=种类)throw std::logic_error("adopted graph parameter role kind corrupt");
            if(r->必要约束组.size()!=1||r->必要约束组.front().被约束角色!=r->局部编号
                ||r->数量!=新语言知识角色数量::单项)throw std::logic_error("adopted graph role constraint corrupt");
            const auto& 类别=r->必要约束组.front().允许类别组;
            if((种类==新语言知识角色种类::领域对象引用&&类别!=std::vector{新语言知识角色类别::存在})
                ||(种类==新语言知识角色种类::子含义引用&&类别!=std::vector{新语言知识角色类别::子含义})
                ||(种类==新语言知识角色种类::特征类型引用&&类别!=std::vector{新语言知识角色类别::I64标量特征类型}
                    &&类别!=std::vector{新语言知识角色类别::正式特征类型})
                ||(种类==新语言知识角色种类::准确值&&类别!=std::vector{新语言知识角色类别::十进制整数}
                    &&类别!=std::vector{新语言知识角色类别::I64标量}))
                throw std::logic_error("adopted graph role category signature corrupt");
        }
    }
    for(const auto& o:g.出现组)if(o.出现编号<0||!有效(o.所用知识节点)
        ||!出现号.insert(o.出现编号).second||!定义号.contains(o.定义含义编号))
        throw std::logic_error("adopted graph occurrence identity invalid");
    if(!出现号.contains(g.根出现编号)||找采用出现(g,g.根出现编号).定义含义编号!=g.定义图.根含义编号)
        throw std::logic_error("adopted graph occurrence root differs");
    const bool 请求=是采用行动请求(g);
    if(请求) {
        if(g.正式指称作用域!=q.来源.接收消息节点)throw std::logic_error("adopted request reference scope differs from source message");
        const auto& 根=找采用出现(g,g.根出现编号);
        const auto* 受话者=std::get_if<语言图引用值>(&采用参数(g,根,新语言知识参数角色::受请求者));
        if(!受话者||受话者->类别!=新语言知识角色类别::存在||!有效(受话者->节点))
            throw std::logic_error("adopted request addressee binding invalid");
        if(受话者->来源概念||受话者->选用名称关系)
            throw std::logic_error("adopted request addressee is not a bare typed contextual binding");
        if(!根.结构项路径.empty()||!根.原文范围
            ||根.原文范围->first!=q.来源.原文起点||根.原文范围->second!=q.来源.原文终点)
            throw std::logic_error("adopted request root does not cover whole source message");
    }else if(g.正式指称作用域)throw std::logic_error("plain adopted demand contains request reference scope");
    std::set<std::pair<std::int64_t,std::int64_t>> 定位键;
    for(const auto& p:q.角色原文定位组) {
        if(!出现号.contains(p.出现编号)||p.原文起点>=p.原文终点
            ||p.原文起点<q.来源.原文起点||p.原文终点>q.来源.原文终点
            ||!定位键.emplace(p.出现编号,p.角色编号).second)
            throw std::logic_error("adopted graph alignment range invalid");
        const auto& o=找采用出现(g,p.出现编号);
        if(std::none_of(o.角色组.begin(),o.角色组.end(),[&](const auto& r){return r.角色编号==p.角色编号;})
            ||(o.原文范围&&(p.原文起点<o.原文范围->first||p.原文终点>o.原文范围->second)))
            throw std::logic_error("adopted graph alignment role differs");
    }
    std::set<std::int64_t> 活动,已到;
    const auto 访问=[&](auto&& self,std::int64_t n)->void {
        if(活动.contains(n))throw std::logic_error("adopted graph occurrence cycle");
        if(已到.contains(n))return;
        活动.insert(n);const auto& o=找采用出现(g,n);const auto& d=找采用定义(g,o.定义含义编号);
        if(o.有效作用域!=d.作用域||o.角色组.size()!=d.角色组.size()
            ||std::any_of(o.结构项路径.begin(),o.结构项路径.end(),[](auto i){return i<0;})
            ||(o.原文范围&&(o.原文范围->first>=o.原文范围->second
                ||o.原文范围->first<q.来源.原文起点||o.原文范围->second>q.来源.原文终点)))
            throw std::logic_error("adopted graph occurrence scope or shape invalid");
        std::set<std::int64_t> 角色号;
        for(const auto& r:o.角色组) {
            const auto rd=std::find_if(d.角色组.begin(),d.角色组.end(),[&](const auto& x){return x.局部编号==r.角色编号;});
            if(!角色号.insert(r.角色编号).second||rd==d.角色组.end())
                throw std::logic_error("adopted graph role cardinality invalid");
            新语言知识角色类别 类别;
            if(const auto* v=std::get_if<语言图引用值>(&r.值)) {
                类别=v->类别;
                if(!有效(v->节点)||类别<新语言知识角色类别::存在||类别>新语言知识角色类别::正式信息节点
                    ||(v->来源概念&&!有效(*v->来源概念))||(v->选用名称关系&&!有效(*v->选用名称关系))
                    ||(类别==新语言知识角色类别::存在&&!定位键.contains({n,r.角色编号})))
                    throw std::logic_error("adopted graph reference role invalid");
            } else if(const auto* v=std::get_if<语言图整数值>(&r.值)) {
                类别=新语言知识角色类别::十进制整数;
                if(!规范采用整数(v->规范十进制)||(v->单位&&!有效(*v->单位)))
                    throw std::logic_error("adopted graph integer role invalid");
            } else if(const auto* v=std::get_if<语言图子出现引用>(&r.值)) {
                类别=新语言知识角色类别::子含义;
                const auto e=std::find_if(d.子含义组.begin(),d.子含义组.end(),[&](const auto& x){return x.本节点角色编号==r.角色编号;});
                if(e==d.子含义组.end()||!出现号.contains(v->出现编号)
                    ||找采用出现(g,v->出现编号).定义含义编号!=e->子含义编号)
                    throw std::logic_error("adopted graph child edge invalid");
                const auto& 子=找采用出现(g,v->出现编号);
                if(请求&&(!o.原文范围||!子.原文范围
                    ||子.原文范围->first<o.原文范围->first||子.原文范围->second>o.原文范围->second
                    ||子.结构项路径.size()<=o.结构项路径.size()
                    ||!std::equal(o.结构项路径.begin(),o.结构项路径.end(),子.结构项路径.begin())))
                    throw std::logic_error("adopted request child range or structural path is outside parent");
                self(self,v->出现编号);
            } else throw std::logic_error("adopted graph unresolved value is not adoptable");
            const auto& allowed=rd->必要约束组[0].允许类别组;
            if(std::none_of(allowed.begin(),allowed.end(),[&](auto c){return c==类别
                ||(类别==新语言知识角色类别::十进制整数&&c==新语言知识角色类别::I64标量);}))
                throw std::logic_error("adopted graph role violates declared category");
        }
        活动.erase(n);已到.insert(n);
    };
    访问(访问,g.根出现编号);
    if(已到.size()!=g.出现组.size())throw std::logic_error("adopted graph orphan occurrence");
    std::set<std::int64_t> 已用定义;
    for(const auto& o:g.出现组)已用定义.insert(o.定义含义编号);
    if(已用定义!=定义号)throw std::logic_error("adopted graph contains unused definition");
    const auto p=投影采用需求({},g,q.来源);
    if(p.需求主体!=q.说话者节点)throw std::logic_error("adopted graph subject differs from session speaker");
}

bool 同采用联合(const 基础联合节点快照& a,const 基础联合节点快照& b) {
    return 基础结构相等(a.结构,b.结构)&&a.入向字段组==b.入向字段组
        &&a.入向外部关系组==b.入向外部关系组&&a.出向外部关系组==b.出向外部关系组;
}
void 合并采用保护(std::vector<基础联合节点快照>& out,const std::vector<基础联合节点快照>& in) {
    for(const auto& s:in) {
        const auto p=std::find_if(out.begin(),out.end(),[&](const auto& x){return x.结构.节点.编码==s.结构.节点.编码;});
        if(p==out.end())out.push_back(s);
        else if(!同采用联合(*p,s))throw 采用状态::前提已变化;
    }
}
void 复核采用保护(const std::vector<基础联合节点快照>& all) {
    std::vector<稳定编码> ids;for(const auto& x:all)ids.push_back(x.结构.节点.编码);
    const auto r=全局基础数据集.查询节点组完整结构(ids);
    if(r.状态==基础结构操作状态::资源失败)throw 采用状态::资源失败;
    if(r.状态!=基础结构操作状态::已完成||r.节点组.size()!=all.size())throw 采用状态::前提已变化;
    for(const auto& expected:all) {
        const auto p=std::find_if(r.节点组.begin(),r.节点组.end(),[&](const auto& x){return x.查询节点==expected.结构.节点.编码;});
        if(p==r.节点组.end()||!p->快照||!同采用联合(expected,*p->快照))throw 采用状态::前提已变化;
    }
}

std::optional<稳定编码> 查采用源已加锁(const 新接收认知来源键& k, U键 来源键=U键::来源消息) {
    if(!有效(采用键(来源键)))return {};
    const auto r=全局基础数据集.查询字段引用节点结构(k.接收消息节点,采用键(来源键));
    if(r.状态==基础结构操作状态::资源失败)throw 采用状态::资源失败;
    if(r.状态!=基础结构操作状态::已完成)throw 采用状态::前提已变化;
    std::optional<稳定编码> found;
    for(const auto& s:r.来源节点组) {
        知识读取现场 t;t.结构组.emplace(s.节点.编码,s);
        if(采用引用(t,s.节点.编码,来源键)!=k.接收消息节点)
            throw std::logic_error("adopted source reverse reference differs");
        const auto range=采用范围(t,s.节点.编码,U键::来源范围);
        if(range!=std::pair{k.原文起点,k.原文终点}
            ||采用材料<std::vector<std::int64_t>>(t,s.节点.编码,U键::来源路径)!=k.根出现路径)continue;
        if(found)throw std::logic_error("adopted source has duplicate meaning roots");
        found=s.节点.编码;
    }
    return found;
}

采用原始信息 读取采用原始已加锁(稳定编码 U) {
    if (!有效(U) || !有效(采用键(U键::采用类型))) throw 采用状态::未找到;
    const auto 初 = 全局基础数据集.查询完整节点结构(U);
    if (初.状态 == 基础结构操作状态::节点不存在) throw 采用状态::未找到;
    if (初.状态 == 基础结构操作状态::资源失败) throw 采用状态::资源失败;
    if (初.状态 != 基础结构操作状态::已完成 || !初.结构) throw std::logic_error("adopted meaning root read failed");
    const auto 类型 = std::find_if(初.结构->字段组.begin(), 初.结构->字段组.end(), [](const auto& 项) {
        return 项.字段节点 == 节点类型字段 && 项.内容 == 基础字段内容{采用键(U键::采用类型)};
    });
    if (类型 == 初.结构->字段组.end()) throw 采用状态::未找到;
    采用原始信息 结果;
    auto& 信息 = 结果.信息; auto& s = 结果.现场;
    s.结构组.emplace(U, *初.结构); 信息.节点 = U;
    for(const auto k:接收含义句柄)(void)s.节点(k);
    for(const auto k:知识句柄)(void)s.节点(k);
    (void)s.节点(节点类型字段);核采用技术状态(s.状态);
    核采用字段白名单(s, U, U键::采用类型, {U键::来源消息,U键::来源范围,U键::来源路径,
        U键::语言,U键::场景,U键::现实根,U键::原文材料,U键::根出现编号,U键::定义图,U键::出现成员,U键::定位成员});
    信息.来源.接收消息节点 = 采用引用(s,U,U键::来源消息);
    const auto 范围 = 采用范围(s,U,U键::来源范围);
    信息.来源.原文起点 = 范围.first; 信息.来源.原文终点 = 范围.second;
    信息.来源.根出现路径 = 采用材料<std::vector<std::int64_t>>(s,U,U键::来源路径);
    信息.场景节点 = 采用引用(s,U,U键::场景); 信息.现实范围根 = 采用引用(s,U,U键::现实根);
    信息.原文材料节点 = 采用引用(s,U,U键::原文材料);
    auto& 图 = 信息.含义; 图.语言节点 = 采用引用(s,U,U键::语言);
    图.根出现编号 = 采用材料<std::int64_t>(s,U,U键::根出现编号);
    const auto 定义根 = 采用引用(s,U,U键::定义图);
    // 固定图复用知识图字段，但不是知识目标，不使用U字段的空白名单。
    const auto* 图结构 = s.节点(定义根); 核采用技术状态(s.状态);
    std::size_t 图类型数=0;
    for (const auto& 字段 : 图结构->字段组) {
        if (字段.字段节点==节点类型字段) {
            ++图类型数;
            if (字段.内容!=基础字段内容{采用键(U键::定义图类型)})
                throw std::logic_error("adopted definition graph type invalid");
        } else if (字段.字段节点!=知识键(知识标识::目标图格式)
            && 字段.字段节点!=知识键(知识标识::目标图根编号)
            && 字段.字段节点!=知识键(知识标识::目标图成员))
            throw std::logic_error("adopted definition graph contains foreign field");
    }
    if (图类型数!=1 || 采用成员(s,U,U键::定义图)!=std::vector{定义根})
        throw std::logic_error("adopted definition graph ownership invalid");
    图.定义图 = 读含义图(s, 定义根); 核采用技术状态(s.状态);
    const auto 出现节点 = 采用成员(s,U,U键::出现成员);
    std::map<稳定编码,std::int64_t> 编号;
    std::map<稳定编码,std::vector<std::pair<std::int64_t,稳定编码>>> 子引用组;
    for (const auto 节点 : 出现节点) {
        核采用字段白名单(s,节点,U键::出现类型,{U键::出现宿主,U键::出现编号,U键::出现知识,
            U键::出现定义编号,U键::出现作用域,U键::出现路径,U键::出现范围,U键::出现角色});
        if (采用引用(s,节点,U键::出现宿主) != U) throw std::logic_error("meaning occurrence owner differs");
        语言图含义出现 项;
        项.出现编号=采用材料<std::int64_t>(s,节点,U键::出现编号);
        if (!编号.emplace(节点,项.出现编号).second || std::any_of(图.出现组.begin(),图.出现组.end(),[&](const auto& 前){return 前.出现编号==项.出现编号;}))
            throw std::logic_error("meaning occurrence number duplicated");
        项.所用知识节点=采用引用(s,节点,U键::出现知识);
        项.定义含义编号=采用材料<std::int64_t>(s,节点,U键::出现定义编号);
        项.有效作用域=static_cast<新语言知识作用域>(采用材料<std::int64_t>(s,节点,U键::出现作用域));
        项.结构项路径=采用材料<std::vector<std::int64_t>>(s,节点,U键::出现路径);
        if (!采用字段(s,节点,U键::出现范围).empty()) {
            const auto r=采用范围(s,节点,U键::出现范围); 项.原文范围=std::pair<std::size_t,std::size_t>{r.first,r.second};
        }
        for (const auto 角色 : 采用成员(s,节点,U键::出现角色)) {
            核采用字段白名单(s,角色,U键::角色类型,{U键::角色宿主,U键::角色编号,U键::值标签,U键::引用类别,
                U键::实际角色特征,U键::引用节点,U键::来源概念,U键::选用名称,U键::整数文本,U键::整数单位,U键::子出现});
            if (采用引用(s,角色,U键::角色宿主)!=节点) throw std::logic_error("meaning role owner differs");
            语言图角色绑定 绑定; 绑定.角色编号=采用材料<std::int64_t>(s,角色,U键::角色编号);
            const auto 标签=采用材料<std::int64_t>(s,角色,U键::值标签);
            const auto 有=[&](U键 键){return !采用字段(s,角色,键).empty();};
            if (标签==1) {
                语言图引用值 值;
                值.类别=static_cast<新语言知识角色类别>(采用材料<std::int64_t>(s,角色,U键::引用类别));
                if (值.类别==新语言知识角色类别::存在) {
                    if (有(U键::引用节点)) throw std::logic_error("meaning existence role mixes raw reference and feature");
                    结果.角色特征组.push_back({项.出现编号,绑定.角色编号,采用引用(s,角色,U键::实际角色特征)});
                } else {
                    if (有(U键::实际角色特征)) throw std::logic_error("meaning nonexistence role owns existence feature");
                    值.节点=采用引用(s,角色,U键::引用节点);
                }
                if (有(U键::来源概念)) 值.来源概念=采用引用(s,角色,U键::来源概念);
                if (有(U键::选用名称)) 值.选用名称关系=采用引用(s,角色,U键::选用名称);
                if (有(U键::整数文本)||有(U键::整数单位)||有(U键::子出现)) throw std::logic_error("meaning reference mixes value tags");
                绑定.值=值;
            } else if (标签==4) {
                const auto 类别=采用材料<std::int64_t>(s,角色,U键::引用类别);
                if(类别!=static_cast<std::int64_t>(新语言知识角色类别::存在)
                    ||有(U键::实际角色特征)||有(U键::来源概念)||有(U键::选用名称)
                    ||有(U键::整数文本)||有(U键::整数单位)||有(U键::子出现))
                    throw std::logic_error("meaning addressee reference has illegal category or payload");
                const auto* e=std::get_if<稳定编码>(&采用唯一内容(s,角色,U键::引用节点));
                if(!e||!有效(*e))throw std::logic_error("meaning addressee reference invalid");
                // 历史绑定只恢复强类型引用，不在本读口反查E今日的存在结构。
                绑定.值=语言图引用值{新语言知识角色类别::存在,*e,{}, {}};
                结果.受请求者定位组.emplace_back(项.出现编号,绑定.角色编号);
            } else if (标签==2) {
                语言图整数值 值{采用材料<std::string>(s,角色,U键::整数文本),{}};
                if (!规范采用整数(值.规范十进制)) throw std::logic_error("meaning integer is not canonical");
                if (有(U键::整数单位)) 值.单位=采用引用(s,角色,U键::整数单位);
                if (有(U键::引用类别)||有(U键::实际角色特征)||有(U键::引用节点)||有(U键::来源概念)||有(U键::选用名称)||有(U键::子出现))
                    throw std::logic_error("meaning integer mixes value tags");
                绑定.值=std::move(值);
            } else if (标签==3) {
                if (有(U键::引用类别)||有(U键::实际角色特征)||有(U键::引用节点)||有(U键::来源概念)||有(U键::选用名称)||有(U键::整数文本)||有(U键::整数单位))
                    throw std::logic_error("meaning child mixes value tags");
                子引用组[节点].push_back({绑定.角色编号,采用引用(s,角色,U键::子出现)});
                绑定.值=语言图子出现引用{};
            } else throw std::logic_error("meaning role value tag unsupported");
            项.角色组.push_back(std::move(绑定));
        }
        图.出现组.push_back(std::move(项));
    }
    for (const auto& [父,子组] : 子引用组) for (const auto& [角色,子] : 子组) {
        if (!编号.contains(子)) throw std::logic_error("meaning child outside occurrence owner");
        auto& 出现=*std::find_if(图.出现组.begin(),图.出现组.end(),[&](const auto& x){return x.出现编号==编号.at(父);});
        auto& 绑定=*std::find_if(出现.角色组.begin(),出现.角色组.end(),[&](const auto& x){return x.角色编号==角色;});
        绑定.值=语言图子出现引用{编号.at(子)};
    }
    for (const auto 节点 : 采用成员(s,U,U键::定位成员)) {
        核采用字段白名单(s,节点,U键::定位类型,{U键::定位宿主,U键::定位出现,U键::定位角色,U键::定位范围});
        const auto 出现=采用引用(s,节点,U键::定位出现);
        if (采用引用(s,节点,U键::定位宿主)!=U || !编号.contains(出现)) throw std::logic_error("meaning alignment owner invalid");
        const auto r=采用范围(s,节点,U键::定位范围);
        信息.角色原文定位组.push_back({编号.at(出现),采用材料<std::int64_t>(s,节点,U键::定位角色),r.first,r.second});
    }
    const auto 登记=采用字段(s,图.语言节点,U键::语言采用登记);
    if (std::count_if(登记.begin(),登记.end(),[&](const auto* f){return f->内容==基础字段内容{U};})!=1)
        throw std::logic_error("meaning language registration missing");
    return 结果;
}
} // namespace

新语言含义采用结果 新_语言类::读取采用含义(稳定编码 U,const 新_特征类& 特征) const {
    try {
        采用原始信息 原;
        std::vector<基础联合节点快照> 保护;
        {
            std::lock_guard 锁(新语言互斥);
            原=读取采用原始已加锁(U);
            核采用技术状态(核结构闭包(原.现场.结构组,&保护));
        }
        auto& g=原.信息.含义;
        const auto& graphRoot=找采用出现(g,g.根出现编号);
        const auto& root=取采用需求出现(g);
        const auto* childPointer=std::get_if<语言图子出现引用>(&采用参数(g,root,新语言知识参数角色::目标内容));
        if(!childPointer)throw std::logic_error("adopted demand target is not a child occurrence");
        const auto& child=*childPointer;
        if(是采用行动请求(g)) {
            const auto& def=找采用定义(g,graphRoot.定义含义编号);
            const auto rp=std::find_if(def.参数组.begin(),def.参数组.end(),[](const auto& p){return p.参数==新语言知识参数角色::受请求者;});
            if(rp==def.参数组.end()||原.受请求者定位组!=std::vector{std::pair{graphRoot.出现编号,rp->规则角色}})
                throw std::logic_error("adopted request addressee tag missing or misplaced");
            // 历史采用只恢复已绑定强类型引用，不声称今日E身份仍可读。
            g.正式指称作用域=原.信息.来源.接收消息节点;
        }else if(!原.受请求者定位组.empty())throw std::logic_error("plain adopted demand contains addressee tag");
        const auto subjectRole=[&](std::int64_t n) {
            const auto& d=找采用定义(g,找采用出现(g,n).定义含义编号);
            const auto p=std::find_if(d.参数组.begin(),d.参数组.end(),[](const auto& x){return x.参数==新语言知识参数角色::主体;});
            if(p==d.参数组.end())throw std::logic_error("adopted existence subject role missing");
            return p->规则角色;
        };
        if(原.角色特征组.size()!=2)throw std::logic_error("adopted demand must own two existence role features");
        std::set<稳定编码> 已读F;
        for(const auto& p:原.角色特征组) {
            const bool isH=p.出现==root.出现编号&&p.角色==subjectRole(root.出现编号);
            const bool isE=p.出现==child.出现编号&&p.角色==subjectRole(child.出现编号);
            if((!isH&&!isE)||!已读F.insert(p.特征).second)throw std::logic_error("adopted existence role feature reused or misplaced");
            const auto f=特征.读取特征完整保护(p.特征);
            if(f.状态==新特征完整读取状态::资源失败)throw 采用状态::资源失败;
            if(f.状态==新特征完整读取状态::前提已变化)throw 采用状态::前提已变化;
            if(f.状态!=新特征完整读取状态::已读取||!f.信息||f.信息->完整保护组.empty())
                throw std::logic_error("adopted existence role feature unreadable");
            const auto& fi=f.信息->特征;
            const auto* e = fi.当前值 ? std::get_if<稳定编码>(&*fi.当前值) : nullptr;
            if(!e||!有效(*e)||fi.上级特征节点||fi.历史不同值!=std::vector<新特征准确值>{新特征准确值{*e}})
                throw std::logic_error("adopted existence role feature value changed");
            // FT语义由先天槽正式owner核验，下面使用其已初始化的槽身份。
            概念_特征类 槽读取;
            const auto ft=槽读取.读取先天特征类型槽(isH?先天特征类型槽::需求主体:先天特征类型槽::需求目标存在);
            if(ft.状态==特征概念规则状态::资源失败)throw 采用状态::资源失败;
            if(ft.状态!=特征概念规则状态::已完成||!ft.类型根||*ft.类型根!=f.信息->特征类型根)
                throw std::logic_error("adopted existence role feature type differs");
            合并采用保护(保护,ft.完整保护组);合并采用保护(保护,f.信息->完整保护组);
            auto& o=*std::find_if(g.出现组.begin(),g.出现组.end(),[&](const auto& x){return x.出现编号==p.出现;});
            auto& r=*std::find_if(o.角色组.begin(),o.角色组.end(),[&](const auto& x){return x.角色编号==p.角色;});
            std::get<语言图引用值>(r.值).节点=*e;
            if(isH)原.信息.说话者节点=*e;
        }
        新语言含义采用请求 q{原.信息.来源,原.信息.场景节点,原.信息.说话者节点,
            原.信息.现实范围根,原.信息.原文材料节点,g,原.信息.角色原文定位组};
        核采用图结构(q);
        {
            std::lock_guard 锁(新语言互斥);
            复核采用保护(保护);
            const auto same=查采用源已加锁(原.信息.来源);
            if(!same||*same!=U)throw std::logic_error("adopted source registration differs");
        }
        return {采用状态::已采用,std::move(原.信息),std::move(保护)};
    } catch(采用状态 s){return {s,{},{}};}
    catch(const std::bad_alloc&){return {采用状态::资源失败,{},{}};}
    catch(const std::length_error&){return {采用状态::资源失败,{},{}};}
}

新语言含义采用结果 新_语言类::读取接收采用含义(const 新接收认知来源键& k,const 新_特征类& f) const {
    try {
        if(!有效(k.接收消息节点)||k.原文起点!=0||k.原文终点==0||!k.根出现路径.empty())return {};
        std::optional<稳定编码> u;
        {std::lock_guard 锁(新语言互斥);u=查采用源已加锁(k);}
        if(!u)return {采用状态::未找到,{},{}};
        auto r=读取采用含义(*u,f);
        if(r.信息&&r.信息->来源!=k)throw std::logic_error("adopted source lookup returned another source");
        return r;
    } catch(采用状态 s){return {s,{},{}};}
    catch(const std::bad_alloc&){return {采用状态::资源失败,{},{}};}
    catch(const std::length_error&){return {采用状态::资源失败,{},{}};}
}

namespace {
新语言需求目标投影 投影接收需求网(const 新接收统一含义&);
}

新语言需求目标投影结果 新_语言类::读取采用指定需求目标(
    稳定编码 u,const 新接收认知来源键& k,const 新_特征类& f) const {
    try {
        if(!有效(u)||!有效(k.接收消息节点)||k.原文起点>=k.原文终点
            ||std::any_of(k.根出现路径.begin(),k.根出现路径.end(),[](auto n){return n<0;}))return {};
        if(k.原文起点==0 && k.根出现路径.empty()) {
            auto 网=读取接收需求含义(k);
            if(网.状态==采用状态::已采用) {
                if(网.信息->节点!=u) return {采用状态::来源冲突};
                return {采用状态::已采用,投影接收需求网(*网.信息),std::move(网.完整保护)};
            }
            if(网.状态!=采用状态::未找到) return {网.状态};
        }
        auto r=读取采用含义(u,f);
        if(r.状态!=采用状态::已采用)return {r.状态,{},{}};
        if(!r.信息||r.完整保护.empty())throw std::logic_error("specified adopted demand read lacks protected payload");
        auto p=投影采用需求(u,r.信息->含义,r.信息->来源);
        if(p.需求来源!=k)return {采用状态::输入拒绝,{},{}};
        return {采用状态::已采用,std::move(p),std::move(r.完整保护)};
    }catch(采用状态 s){return {s,{},{}};}
    catch(const std::bad_alloc&){return {采用状态::资源失败,{},{}};}
    catch(const std::length_error&){return {采用状态::资源失败,{},{}};}
}

新语言行动请求投影结果 新_语言类::读取采用行动请求保护(
    稳定编码 u,稳定编码 e,const 新_特征类& f,const 新_存在类& 存在) const {
    try {
        if(!有效(u)||!有效(e))return {};
        auto r=读取采用含义(u,f);
        if(r.状态!=采用状态::已采用)return {r.状态,{},{}};
        if(!r.信息||r.完整保护.empty())throw std::logic_error("adopted request read lacks protected payload");
        const auto& g=r.信息->含义;
        if(!是采用行动请求(g))return {采用状态::输入拒绝,{},{}};
        const auto& 根=找采用出现(g,g.根出现编号);
        const auto* 受话者=std::get_if<语言图引用值>(&采用参数(g,根,新语言知识参数角色::受请求者));
        if(!受话者||受话者->类别!=新语言知识角色类别::存在||!有效(受话者->节点))
            throw std::logic_error("adopted request addressee reference corrupt");
        if(受话者->节点!=e)return {采用状态::输入拒绝,{},{}};
        const auto 身份=存在.读取存在身份保护(e);
        if(身份.状态==基础结构操作状态::资源失败)return {采用状态::资源失败,{},{}};
        if(身份.前提已变化||身份.状态==基础结构操作状态::节点不存在)return {采用状态::前提已变化,{},{}};
        if(身份.状态!=基础结构操作状态::已完成||!身份.信息||身份.信息->存在节点!=e||身份.预期节点组.empty())
            throw std::logic_error("adopted request addressee identity unreadable");
        合并采用保护(r.完整保护,身份.预期节点组);
        auto p=投影采用需求(u,g,r.信息->来源);
        新语言行动请求投影 结果{u,r.信息->说话者节点,e,r.信息->来源,p.需求来源,std::move(p)};
        复核采用保护(r.完整保护);
        return {采用状态::已采用,std::move(结果),std::move(r.完整保护)};
    }catch(采用状态 s){return {s,{},{}};}
    catch(const std::bad_alloc&){return {采用状态::资源失败,{},{}};}
    catch(const std::length_error&){return {采用状态::资源失败,{},{}};}
}


namespace {
// CONV-EXPR-STRUCT：仅语言owner使用的结构字段编解码。引用始终是L1引用；
// 局部编号/顺序是直接值，未把稳定编码藏入文本或整数向量。
enum class 组织键 : std::size_t { 登记根,类型,序号,值,引用,子项,知识登记,出站登记,场景,来源,组织知识,原文,关系实例树,定义,场景信息登记,自我写入登记,问题登记,答案,答案来源,词典材料登记,词典材料组登记,词典归类解读,出站被询定位,采用篇章,篇章说话者,指代消解结果,指代当前依据,
    词头来源语言,词头规范化,词头批次,词头原包,词头语种,词头记录键,
    指代关系组,指代关系F,指代实例归属,指代值分支,指代成员保护,指代关系格式,原消息角色依据,正式发送原文登记,已发原提问证据,整数所求规格,原提问内部场景,整数答复登记,有效答复,答复历史,
    答复单位,答复所求项,答复关系概念,答复前版,答复原提问,答复指明原整数,开放域答复资格,场景需求主体,场景需求内部场景,场景需求解释,场景需求特征概念,场景期望值答复,字段表达需求登记,类型化词义,
    单选选项,选中选项,正式回答句式,待决词序,词典递归上文,词典递归取材,词典概念行,词典概念词条,部分词序来源,本次词义依据,句式原话,句式说明,所学模式,总数 };
std::array<稳定编码,static_cast<std::size_t>(组织键::总数)> 组织句柄{};
constexpr std::array<结构键内部::键定义, static_cast<std::size_t>(组织键::总数)> 表达组织结构键{{
    {"HY-Ego/7232/表达组织/登记根/v1", &组织句柄[static_cast<std::size_t>(组织键::登记根)], true},
    {"HY-Ego/7232/表达组织/类型/v1", &组织句柄[static_cast<std::size_t>(组织键::类型)]},
    {"HY-Ego/7232/表达组织/序号/v1", &组织句柄[static_cast<std::size_t>(组织键::序号)]},
    {"HY-Ego/7232/表达组织/值/v1", &组织句柄[static_cast<std::size_t>(组织键::值)]},
    {"HY-Ego/7232/表达组织/引用/v1", &组织句柄[static_cast<std::size_t>(组织键::引用)]},
    {"HY-Ego/7232/表达组织/子项/v1", &组织句柄[static_cast<std::size_t>(组织键::子项)]},
    {"HY-Ego/7232/表达组织/知识登记/v1", &组织句柄[static_cast<std::size_t>(组织键::知识登记)]},
    {"HY-Ego/7232/表达组织/出站登记/v1", &组织句柄[static_cast<std::size_t>(组织键::出站登记)]},
    {"HY-Ego/7232/表达组织/场景/v1", &组织句柄[static_cast<std::size_t>(组织键::场景)]},
    {"HY-Ego/7232/表达组织/来源/v1", &组织句柄[static_cast<std::size_t>(组织键::来源)]},
    {"HY-Ego/7232/表达组织/组织知识/v1", &组织句柄[static_cast<std::size_t>(组织键::组织知识)]},
    {"HY-Ego/7232/表达组织/原文/v1", &组织句柄[static_cast<std::size_t>(组织键::原文)]},
    {"HY-Ego/7232/表达组织/关系实例树/v1", &组织句柄[static_cast<std::size_t>(组织键::关系实例树)]},
    {"HY-Ego/7232/表达组织/定义/v1", &组织句柄[static_cast<std::size_t>(组织键::定义)]},
    {"HY-Ego/7232/表达组织/场景信息登记/v1", &组织句柄[static_cast<std::size_t>(组织键::场景信息登记)]},
    {"HY-Ego/7232/表达组织/自我写入登记/v1", &组织句柄[static_cast<std::size_t>(组织键::自我写入登记)]},
    {"HY-Ego/7232/表达组织/问题登记/v1", &组织句柄[static_cast<std::size_t>(组织键::问题登记)]},
    {"HY-Ego/7232/表达组织/答案/v1", &组织句柄[static_cast<std::size_t>(组织键::答案)]},
    {"HY-Ego/7232/表达组织/答案来源/v1", &组织句柄[static_cast<std::size_t>(组织键::答案来源)]},
    {"HY-Ego/7232/表达组织/词典材料登记/v1", &组织句柄[static_cast<std::size_t>(组织键::词典材料登记)]},
    {"HY-Ego/7232/表达组织/词典材料组登记/v1", &组织句柄[static_cast<std::size_t>(组织键::词典材料组登记)]},
    {"HY-Ego/7232/表达组织/词典归类解读/v1", &组织句柄[static_cast<std::size_t>(组织键::词典归类解读)]},
    {"HY-Ego/7232/表达组织/出站被询定位/v1", &组织句柄[static_cast<std::size_t>(组织键::出站被询定位)]},
    {"HY-Ego/7232/表达组织/采用篇章/v1", &组织句柄[static_cast<std::size_t>(组织键::采用篇章)]},
    {"HY-Ego/7232/表达组织/篇章说话者/v1", &组织句柄[static_cast<std::size_t>(组织键::篇章说话者)]},
    {"HY-Ego/7232/表达组织/指代消解结果/v1", &组织句柄[static_cast<std::size_t>(组织键::指代消解结果)]},
    {"HY-Ego/7232/表达组织/指代当前依据/v1", &组织句柄[static_cast<std::size_t>(组织键::指代当前依据)]},
    {"HY-Ego/7232/表达组织/词头来源语言/v1", &组织句柄[static_cast<std::size_t>(组织键::词头来源语言)]},
    {"HY-Ego/7232/表达组织/词头规范化/v1", &组织句柄[static_cast<std::size_t>(组织键::词头规范化)]},
    {"HY-Ego/7232/表达组织/词头批次/v1", &组织句柄[static_cast<std::size_t>(组织键::词头批次)]},
    {"HY-Ego/7232/表达组织/词头原包/v1", &组织句柄[static_cast<std::size_t>(组织键::词头原包)]},
    {"HY-Ego/7232/表达组织/词头语种/v1", &组织句柄[static_cast<std::size_t>(组织键::词头语种)]},
    {"HY-Ego/7232/表达组织/词头记录键/v1", &组织句柄[static_cast<std::size_t>(组织键::词头记录键)]},
    {"HY-Ego/7232/表达组织/指代关系组/v1", &组织句柄[static_cast<std::size_t>(组织键::指代关系组)]},
    {"HY-Ego/7232/表达组织/指代关系F/v1", &组织句柄[static_cast<std::size_t>(组织键::指代关系F)]},
    {"HY-Ego/7232/表达组织/指代实例归属/v1", &组织句柄[static_cast<std::size_t>(组织键::指代实例归属)]},
    {"HY-Ego/7232/表达组织/指代值分支/v1", &组织句柄[static_cast<std::size_t>(组织键::指代值分支)]},
    {"HY-Ego/7232/表达组织/指代成员保护/v1", &组织句柄[static_cast<std::size_t>(组织键::指代成员保护)]},
    {"HY-Ego/7232/表达组织/指代关系格式/v1", &组织句柄[static_cast<std::size_t>(组织键::指代关系格式)]},
    {"HY-Ego/7232/表达组织/原消息角色依据/v1", &组织句柄[static_cast<std::size_t>(组织键::原消息角色依据)]},
    {"HY-Ego/7232/表达组织/正式发送原文登记/v1", &组织句柄[static_cast<std::size_t>(组织键::正式发送原文登记)]},
    {"HY-Ego/7232/表达组织/已发原提问证据/v1", &组织句柄[static_cast<std::size_t>(组织键::已发原提问证据)]},
    {"HY-Ego/7232/表达组织/整数所求规格/v1", &组织句柄[static_cast<std::size_t>(组织键::整数所求规格)]},
    {"HY-Ego/7232/表达组织/原提问内部场景/v1", &组织句柄[static_cast<std::size_t>(组织键::原提问内部场景)]},
    {"HY-Ego/7232/表达组织/整数答复登记/v1", &组织句柄[static_cast<std::size_t>(组织键::整数答复登记)]},
    {"HY-Ego/7232/表达组织/有效答复/v1", &组织句柄[static_cast<std::size_t>(组织键::有效答复)]},
    {"HY-Ego/7232/表达组织/答复历史/v1", &组织句柄[static_cast<std::size_t>(组织键::答复历史)]},
    {"HY-Ego/7232/表达组织/答复单位/v1", &组织句柄[static_cast<std::size_t>(组织键::答复单位)]},
    {"HY-Ego/7232/表达组织/答复所求项/v1", &组织句柄[static_cast<std::size_t>(组织键::答复所求项)]},
    {"HY-Ego/7232/表达组织/答复关系概念/v1", &组织句柄[static_cast<std::size_t>(组织键::答复关系概念)]},
    {"HY-Ego/7232/表达组织/答复前版/v1", &组织句柄[static_cast<std::size_t>(组织键::答复前版)]},
    {"HY-Ego/7232/表达组织/答复原提问/v1", &组织句柄[static_cast<std::size_t>(组织键::答复原提问)]},
    {"HY-Ego/7232/表达组织/答复指明原整数/v1", &组织句柄[static_cast<std::size_t>(组织键::答复指明原整数)]},
    {"HY-Ego/7232/表达组织/开放域答复资格/v1", &组织句柄[static_cast<std::size_t>(组织键::开放域答复资格)]},
    {"HY-Ego/7232/表达组织/场景需求主体/v1", &组织句柄[static_cast<std::size_t>(组织键::场景需求主体)]},
    {"HY-Ego/7232/表达组织/场景需求内部场景/v1", &组织句柄[static_cast<std::size_t>(组织键::场景需求内部场景)]},
    {"HY-Ego/7232/表达组织/场景需求解释/v1", &组织句柄[static_cast<std::size_t>(组织键::场景需求解释)]},
    {"HY-Ego/7232/表达组织/场景需求特征概念/v1", &组织句柄[static_cast<std::size_t>(组织键::场景需求特征概念)]},
    {"HY-Ego/7232/表达组织/场景期望值答复/v1", &组织句柄[static_cast<std::size_t>(组织键::场景期望值答复)]},
    {"HY-Ego/7232/表达组织/字段表达需求登记/v1", &组织句柄[static_cast<std::size_t>(组织键::字段表达需求登记)]},
    {"HY-Ego/7232/表达组织/类型化词义/v1", &组织句柄[static_cast<std::size_t>(组织键::类型化词义)]},
    {"HY-Ego/7232/表达组织/单选选项/v1", &组织句柄[static_cast<std::size_t>(组织键::单选选项)]},
    {"HY-Ego/7232/表达组织/选中选项/v1", &组织句柄[static_cast<std::size_t>(组织键::选中选项)]},
    {"HY-Ego/7232/表达组织/正式回答句式/v1", &组织句柄[static_cast<std::size_t>(组织键::正式回答句式)]},
    {"HY-Ego/7232/表达组织/待决词序/v1", &组织句柄[static_cast<std::size_t>(组织键::待决词序)]},
    {"HY-Ego/7232/表达组织/词典递归上文/v1", &组织句柄[static_cast<std::size_t>(组织键::词典递归上文)]},
    {"HY-Ego/7232/表达组织/词典递归取材/v1", &组织句柄[static_cast<std::size_t>(组织键::词典递归取材)]},
    {"HY-Ego/7232/表达组织/词典概念行/v1", &组织句柄[static_cast<std::size_t>(组织键::词典概念行)]},
    {"HY-Ego/7232/表达组织/词典概念词条/v1", &组织句柄[static_cast<std::size_t>(组织键::词典概念词条)]},
    {"HY-Ego/7232/表达组织/部分词序来源/v1", &组织句柄[static_cast<std::size_t>(组织键::部分词序来源)]},
    {"HY-Ego/7232/表达组织/本次词义依据/v1", &组织句柄[static_cast<std::size_t>(组织键::本次词义依据)]},
    {"HY-Ego/7232/表达组织/句式原话/v1", &组织句柄[static_cast<std::size_t>(组织键::句式原话)]},
    {"HY-Ego/7232/表达组织/句式说明/v1", &组织句柄[static_cast<std::size_t>(组织键::句式说明)]},
    {"HY-Ego/7232/表达组织/所学模式/v1", &组织句柄[static_cast<std::size_t>(组织键::所学模式)]},
}};
稳定编码 组键(组织键 k){return 组织句柄[static_cast<std::size_t>(k)];}
constexpr std::int64_t 字段表达需求记录类型=118;
void 组织要求(bool ok){if(!ok)throw std::logic_error("表达组织知识或出站含义记录结构不一致");}
struct 组织读取现场 {
    std::map<稳定编码,基础联合节点快照> 快照;
    bool 展开值引用=true;
    std::vector<std::pair<稳定编码,新疑问代词实例>>* 收集所求项=nullptr;
    const 基础节点结构& 读值结构(稳定编码 id) { return 读(id).结构; }
    const 基础联合节点快照& 读(稳定编码 id){
        if(auto i=快照.find(id);i!=快照.end())return i->second;
        const auto r=全局基础数据集.查询节点组完整结构({id});
        if(r.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
        组织要求(r.状态==基础结构操作状态::已完成&&r.节点组.size()==1&&r.节点组.front().快照.has_value());
        return 快照.emplace(id,*r.节点组.front().快照).first->second;
    }
    std::vector<基础字段内容> 字段(稳定编码 id,组织键 k){
        std::vector<基础字段内容> r;for(const auto& f:读值结构(id).字段组)if(f.字段节点==组键(k))r.push_back(f.内容);return r;
    }
    基础字段内容 唯一(稳定编码 id,组织键 k){const auto r=字段(id,k);组织要求(r.size()==1);return r.front();}
    std::int64_t 整数(稳定编码 id,组织键 k){return std::get<std::int64_t>(std::get<基础值>(唯一(id,k)).材料);}
    稳定编码 引用(稳定编码 id,组织键 k){return std::get<稳定编码>(唯一(id,k));}
    std::vector<基础联合节点快照> 保护() const {std::vector<基础联合节点快照> r;for(const auto& [id,v]:快照){(void)id;r.push_back(v);}return r;}
};
struct 接收指代条目数据 final {
    新接收指代作用域段 范围, 句段范围;
    std::vector<新接收指代作用域段> 作用域;
    std::string 原文, 角色;
    std::optional<稳定编码> 本作用域说话者;
    std::optional<新接收指代关系值> 值;
    friend bool operator==(const 接收指代条目数据&, const 接收指代条目数据&) = default;
};
auto 组织记录字段(新接收指代作用域段& v) { return std::tie(v.起始标量, v.结束标量); }
auto 组织记录字段(新指代特征值引用& v) { return std::tie(v.节点); }
auto 组织记录字段(新接收指代集合值& v) { return std::tie(v.材料节点, v.成员); }
auto 组织记录字段(接收指代条目数据& v) {
    return std::tie(v.范围, v.句段范围, v.作用域, v.原文, v.角色, v.本作用域说话者, v.值);
}
auto 组织记录字段(新出站整数所求规格& v) {
    return std::tie(v.目标存在,v.特征类型,v.单位,v.待完善字段,v.规范来源,v.下界,v.上界,v.已知成员版本,v.场景需求来源);
}
auto 组织记录字段(新绑定指称& v){(void)v;return std::tie(v.类别,v.节点,v.范围概念);}
auto 组织记录字段(新指代实例引用& v){(void)v;return std::tie(v.节点,v.局部指称编号);}
auto 组织记录字段(新疑问代词实例& v){(void)v;return std::tie(v.局部指称编号,v.待求类型概念,v.询问内容,v.类型取材步骤);}
auto 组织记录字段(新名称描述指称& v){(void)v;return std::tie(v.名称,v.描述内容);}
auto 组织记录字段(新类型化表达值& v){(void)v;return std::tie(v.类型,v.单位,v.准确值);}
auto 组织记录字段(新匿名表达对象& v){(void)v;return std::tie(v.局部指称编号,v.范围概念);}
auto 组织记录字段(新明确未知& v){(void)v;return std::tie();}
auto 组织记录字段(新规则角色变量& v){(void)v;return std::tie(v.角色);}
auto 组织记录字段(新模板局部指称& v){return std::tie(v.局部角色);}
auto 组织记录字段(新限域变量& v){return std::tie(v.绑定算子,v.局部编号,v.限域概念);}
auto 组织记录字段(新表达值域& v){return std::tie(v.值域概念);}
auto 组织记录字段(新表达概念条件& v){(void)v;return std::tie(v.概念);}
auto 组织记录字段(新特征值谓项::关系签名& v){return std::tie(v.定义,v.单位);}
auto 组织记录字段(新特征值谓项& v){return std::tie(v.特征类型,v.值,v.统一关系);}
auto 组织记录字段(新概念归属谓项& v){(void)v;return std::tie(v.概念);}
auto 组织记录字段(新同一指认谓项& v){(void)v;return std::tie(v.另一指称);}
auto 组织记录字段(新静态含义单元& v){(void)v;return std::tie(v.主体,v.谓项,v.时间,v.范围);}
auto 组织记录字段(新含义具名角色& v){(void)v;return std::tie(v.名称,v.指称);}
auto 组织记录字段(新动作发生含义& v){(void)v;return std::tie(v.主体,v.动作概念,v.对象角色组,v.方式);}
auto 组织记录字段(新状态变化含义& v){(void)v;return std::tie(v.对象,v.特征类型,v.前值,v.后值或方向,v.时间);}
auto 组织记录字段(新事件含义单元& v){(void)v;return std::tie(v.动作发生,v.状态变化);}
auto 组织记录字段(新共享角色端点& v){return std::tie(v.内容编号,v.局部角色);}
auto 组织记录字段(新共享角色映射& v){return std::tie(v.源角色,v.目标角色);}
auto 组织记录字段(新内容算子& v){(void)v;return std::tie(v.种类,v.角色组,v.共享角色映射,v.态度种类,v.确认范围,v.量化方式,v.数量值域);}
auto 组织记录字段(新篇章组合& v){(void)v;return std::tie(v.种类);}
auto 组织记录字段(新跨场景含义引用& v){(void)v;return std::tie(v.种类,v.目标语言场景,v.目标项或指代实例);}
auto 组织记录字段(新当前无法履行服务&){return std::tie();}
auto 组织记录字段(正式表达外部服务结果& v) {
    return std::tie(v.原需求,v.服务任务,v.候选材料,v.原消息,v.采用含义,v.内部场景,v.需求范围概念,v.原工作号,v.缺失方法头);
}
auto 组织记录字段(新招呼含义单元& v){(void)v;return std::tie(v.种类);}
auto 组织记录字段(新原始语言材料引用& v){return std::tie(v.范围节点);}
auto 组织记录字段(新模板原文槽& v){return std::tie(v.局部角色);}
auto 组织记录字段(新模板子含义槽& v){return std::tie(v.局部角色);}
auto 组织记录字段(新关系实例参数& v){return std::tie(v.逻辑位置,v.取值,v.待求单位);}
auto 组织记录字段(新定义关系实例& v){return std::tie(v.定义,v.参数组);}
auto 组织记录字段(新含义原文范围& v){(void)v;return std::tie(v.起始,v.长度);}
auto 组织记录字段(新关系出现& v){(void)v;return std::tie(v.编号,v.内容,v.原文范围组,v.所用知识组,v.角色映射);}
auto 组织记录字段(新组织取材步骤& v){(void)v;return std::tie(v.编号,v.算子,v.输出角色);}
auto 组织记录字段(新表达需求类型& v){(void)v;return std::tie(v.用途,v.对象种类);}
auto 组织记录字段(新表达组织知识定义::关系字段条件& v){return std::tie(v.字段,v.定义);}
// 目标句型单独按正式引用保存。编译出的实例树不属于取材记录。
struct 句型取材记录 { 新表达组织知识定义 规则; };
auto 组织记录字段(新句型取材对应& v){return std::tie(v.局部角色,v.来源);}
auto 组织记录字段(句型取材记录& item){
    auto& v=item.规则;
    return std::tie(v.适用类型,v.适用条件组,v.取材步骤组,v.取材对应,v.缺材处理,v.关系字段);
}
auto 组织记录字段(新表达组织知识定义& v){return std::tie(v.适用类型,v.适用条件组,v.取材步骤组,v.句型展开,v.缺材处理,v.零槽文面,v.关系字段);}
auto 组织记录字段(新前置语言缺口& v){
    return std::tie(v.种类,v.起始标量,v.结束标量,v.已取得相关节点);
}
auto 组织记录字段(新语言词条类型依据& v){
    return std::tie(v.起始标量,v.结束标量,v.词条,v.所需类别,v.构式依据组);
}
auto 组织记录字段(接收语言主体来源& v){
    return std::tie(v.词条,v.名称关系,v.已绑定存在,v.已证冲突候选);
}
auto 组织记录字段(接收语言主体关系& v){
    return std::tie(v.起始标量,v.结束标量,v.对象起始标量,v.对象结束标量,v.所用构式,v.指代概念,v.已确定,v.来源);
}
auto 组织记录字段(语言图引用值& v){
    return std::tie(v.类别,v.节点,v.来源概念,v.选用名称关系);
}
auto 组织记录字段(语言图整数值& v){
    return std::tie(v.规范十进制,v.单位);
}
auto 组织记录字段(接收语言已解释角色& v){
    return std::tie(v.角色编号,v.参数,v.起始标量,v.结束标量,v.值);
}
auto 组织记录字段(接收语言静态结构& v){
    return std::tie(v.所用构式,v.操作,v.角色组);
}
auto 组织记录字段(接收语言关系端点& v){
    return std::tie(v.角色键,v.参数,v.起始标量,v.结束标量,v.指称);
}
auto 组织记录字段(接收语言关系候选& v){
    return std::tie(v.关系概念,v.所用构式,v.种子键,v.源角色键,v.目标角色键,v.端点组);
}
auto 组织记录字段(接收语言关系观察& v){
    return std::tie(v.读取未完成,v.候选组);
}
auto 组织记录字段(接收语言句段解释& v){
    return std::tie(v.起始标量,v.结束标量,v.状态,v.图状态,v.缺口组,v.构式,v.主体关系,v.词条类型依据组,
        v.静态结构,v.关系观察);
}
auto 组织记录字段(新接收语言解释内容& v){
    return std::tie(v.来源场景,v.前置来源,v.语言节点,v.原文起点,v.原文终点,v.句段组,v.含义候选);
}
auto 组织记录字段(新明确回复传输定位& v){return std::tie(v.关联问题,v.输出消息,v.实际发送);}
auto 组织记录字段(新接收场景信息& v){return std::tie(v.种类,v.来源消息,v.来源场景,v.交互场景,v.说话者,v.主体存在,v.主体概念,v.特征类型,
    v.值种类,v.准确整数,v.区间下界,v.区间上界,v.单位,v.特征概念,v.方向,v.招呼操作,v.目标存在,
    v.原文起点,v.原文终点,v.时刻,v.回复传输);}
auto 组织记录字段(新自我写入语言信息& v){return std::tie(v.写入来源,v.来源场景,v.自我,v.主体存在,v.特征类型,
    v.值种类,v.准确整数,v.区间下界,v.区间上界,v.单位,v.特征概念,v.方向,v.时刻);}
auto 组织记录字段(新出站正式被询定位& v){return std::tie(v.信息节点,v.特征类型);}
auto 组织记录字段(新语言原文分界被询目标& v){return std::tie(v.范围,v.特征类型,v.外设场景,v.外设窗口,v.公开会话,v.对话框);}
auto 组织记录字段(新问题整数短答规格& v){return std::tie(v.被问字段,v.单位);}
auto 组织记录字段(新语言问题定义& v){return std::tie(v.出站来源场景,v.出站来源,v.交互场景,v.交互者,
    v.被认知需求,v.主体,v.被问栏,v.提问时刻,v.被问种类,v.分界目标,v.整数短答规格,v.场景需求);}
auto 组织记录字段(新词典概念依据& v) {
    return std::tie(v.主动作,v.交互场景,v.材料Q,v.语言场景,v.行或递归来源,v.可信词头,
        v.词条,v.中心词条,v.上位,v.消息,v.记录键,v.义项键,v.行号,v.起点,v.终点,v.结构,v.原词性,v.类别,v.释义词性,v.释词,v.参照词条,v.参照概念);
}
auto 组织记录字段(新词典递归来源& v) {
    return std::tie(v.主动作,v.材料Q,v.父,v.语言,v.父消息,v.行号,v.行起点,v.词段,v.语种);
}
auto 组织记录字段(新词典内层解读& v) {
    return std::tie(v.行号,v.结构,v.中心词,v.解读,v.修饰起点,v.修饰终点);
}
auto 组织记录字段(新词典释义依据& v) {
    return std::tie(v.消息,v.释义,v.例句原文,v.例句汉译,v.行组,v.记录键,v.义项键,v.原词性);
}
auto 组织记录字段(新词典递归取材& v) {
    return std::tie(v.查询记录,v.命中,v.词条,v.义项组);
}
auto 组织记录字段(新词典语言词段& v) {
    return std::tie(v.起始标量, v.结束标量, v.规范化词面, v.依据);
}
auto 组织记录字段(新词典归类材料定义& v) {
    return std::tie(v.材料Q, v.义项I, v.来源场景, v.说话者, v.释义语言, v.词条X,
        v.原行号, v.原文起始标量, v.原文结束标量, v.释义原文, v.规范化释义,
        v.状态, v.结构编号, v.词段组, v.中心词, v.修饰起始标量, v.修饰结束标量, v.词条N, v.诊断,v.记录键,v.义项键,v.原词性,v.义项消息);
}
auto 组织记录字段(新词典归类概念解读& v) {
    return std::tie(v.状态, v.依据词条N, v.候选概念组, v.采用概念);
}
auto 组织记录字段(新词典语言材料组定义& v) {
    return std::tie(v.来源场景, v.已处理行组);
}

auto 组织记录字段(新语言分界词段& v) { return std::tie(v.起始标量, v.结束标量, v.词条, v.用途); }
struct 分界回答定义 final { 稳定编码 问题, 回复, 说话者, 输出, 实际发送; };
struct 分界对齐定义 final { 稳定编码 范围; std::vector<新语言分界词段> 词段组; };
constexpr std::int64_t 分界回答组织类型 = 108, 分界对齐组织类型 = 109;
constexpr std::int64_t 整条确认答复组织类型 = 119;

struct 整条确认答复记录 final {
    稳定编码 原问题, 原提问, 发送, 输出, 回复, 内容版本, 被认知需求;
    稳定编码 内部交互场景, 询问者, 受询者, 接收角色, 发送角色;
    std::int64_t 结论;
    friend bool operator==(const 整条确认答复记录&,const 整条确认答复记录&)=default;
};

auto 组织记录字段(整条确认答复记录& v) {
    return std::tie(v.原问题,v.原提问,v.发送,v.输出,v.回复,v.内容版本,v.被认知需求,
        v.内部交互场景,v.询问者,v.受询者,v.接收角色,v.发送角色,v.结论);
}

auto 组织记录字段(分界回答定义& v) { return std::tie(v.问题,v.回复,v.说话者,v.输出,v.实际发送); }
auto 组织记录字段(分界对齐定义& v) { return std::tie(v.范围,v.词段组); }
auto 组织记录字段(新接收词序& v) { return std::tie(v.前置来源,v.模式,v.词段组,v.角色组); }
auto 组织记录字段(新语言分界候选路径& v) { return std::tie(v.词段组, v.规则应用记录组); }
auto 组织记录字段(新语言分界候选定义& v) { return std::tie(v.路径组); }
auto 组织记录字段(新语言规则分界来源& v) { return std::tie(v.正式匹配记录); }
auto 组织记录字段(新语言回答分界来源& v) { return std::tie(v.正式问题, v.正式回答, v.分段对齐材料); }
auto 组织记录字段(新语言正式分界取材& v) { return std::tie(v.已证明词段, v.来源); }
auto 组织记录字段(新语言分界依据定义& v) { return std::tie(v.候选材料, v.取材); }
auto 组织记录字段(新语言有效分界定义& v) { return std::tie(v.正式依据); }
auto 组织记录字段(新语言词条准入定义& v) { return std::tie(v.有效结果, v.词段组); }


auto 组织记录字段(正式内容引用定位& v) { return std::tie(v.信息节点,v.正式内容路径); }
auto 组织记录字段(正式表达名称方向& v) {
    return std::tie(v.原任务,v.词条,v.比较概念,v.原消息,v.采用含义,
        v.内部场景,v.左方,v.参照,v.比较类型,v.单位,v.方向类型,v.限本次);
}
auto 组织记录字段(正式表达服务需求内容& v) {
    return std::tie(v.原任务,v.服务对象,v.内部场景,v.登记来源,v.需求范围概念);
}
auto 组织记录字段(正式表达信息字段& v) { return std::tie(v.定位,v.范围概念,v.角色); }
auto 组织记录字段(新当次认知依据& v) { return std::tie(v.前置来源,v.依据,v.起始,v.结束,v.态度,v.否定); }
auto 组织记录字段(正式表达认知反馈& v) { return std::tie(v.原任务,v.原消息,v.内部场景,v.原角色,v.促进依据,v.认知); }
auto 组织记录字段(正式表达招呼& v) { return std::tie(v.种类,v.原任务,v.原消息,v.内部场景,v.原角色,v.促进依据); }
auto 组织记录字段(正式表达场景期望值& v) {
    return std::tie(v.场景需求,v.目标存在,v.特征概念,v.上位类型,v.目标词面,v.特征词面,v.保留容器限定);
}
auto 组织记录字段(正式表达成文参数& v) {
    return std::tie(v.语言节点,v.交互窗口,v.交互作用域,v.第三方指代概念,v.选用指代名称关系,v.槽完备度);
}
auto 组织记录字段(正式表达来源关联& v) { return std::tie(v.触发需求节点,v.触发方法节点,v.动作来源); }
auto 组织记录字段(正式表达需求& v) { return std::tie(v.表达用途,v.表达对象,v.说话者,v.受话者,v.来源关联,v.成文参数); }

template<class T> struct 组织可选 : std::false_type {};
template<class T> struct 组织可选<std::optional<T>> : std::true_type {};
template<class T> struct 组织数组 : std::false_type {};
template<class T> struct 组织数组<std::vector<T>> : std::true_type {};
template<class T> struct 组织变体 : std::false_type {};
template<class... T> struct 组织变体<std::variant<T...>> : std::true_type {};
struct 组织写入现场 {
    基础节点组追加请求 请求;
    std::set<稳定编码> 引用组;
    std::size_t 节点(std::int64_t tag,std::int64_t order){
        const auto n=请求.新节点组.size();
        请求.新节点组.push_back({{{组键(组织键::类型),基础值{tag}},{组键(组织键::序号),基础值{order}}}});return n;
    }
    void 值(std::size_t n,基础原始值 v){请求.新节点组[n].字段组.push_back({组键(组织键::值),基础值{std::move(v)}});}
    void 引用(std::size_t n,组织键 k,稳定编码 id){组织要求(有效(id));引用组.insert(id);请求.新节点组[n].字段组.push_back({组键(k),id});}
    void 子(std::size_t n,组织键 k,std::size_t child){请求.新节点组[n].字段组.push_back({组键(k),基础组内节点引用{child}});}
    std::size_t 写关系根(const 新关系实例树&,std::int64_t);
    template<class T> std::size_t 写(const T& v,std::int64_t order=0){
        std::size_t n=0;
        if constexpr(std::is_same_v<T,新关系实例树>) return 写关系根(v,order);
        else if constexpr(std::is_enum_v<T> || std::is_same_v<T,bool> || std::is_same_v<T,std::uint8_t>){n=节点(2,order);值(n,static_cast<std::int64_t>(v));}
        else if constexpr(std::is_same_v<T,std::int64_t>){n=节点(1,order);值(n,v);}
        else if constexpr(std::is_same_v<T,std::uint64_t>){
            n=节点(9,order);
            值(n,std::vector<std::uint64_t>{v});
        }
        else if constexpr(std::is_same_v<T,std::string>){n=节点(3,order);值(n,v);}
        else if constexpr(std::is_same_v<T,稳定编码>){n=节点(4,order);if(有效(v))引用(n,组织键::引用,v);}
        else if constexpr(组织数组<T>::value){n=节点(6,order);std::int64_t i=0;for(const auto& c:v){const auto child=写(c,i++);子(n,组织键::子项,child);}}
        else if constexpr(组织可选<T>::value){n=节点(7,order);if(v){const auto child=写(*v);子(n,组织键::子项,child);}}
        else if constexpr(组织变体<T>::value){
            n=节点(8,order);
            auto 编码=static_cast<std::int64_t>(v.index());
            // 退役的内部告知记录永不映射到新的外部陈述。
            if constexpr(std::is_same_v<T,decltype(正式表达需求::表达对象)>) {
                static_assert(std::is_same_v<std::variant_alternative_t<4,T>,正式表达外部服务结果>);
                static_assert(std::is_same_v<std::variant_alternative_t<5,T>,正式表达名称方向>);
                if(编码>=4) ++编码;
            } else if constexpr(std::is_same_v<T,decltype(新关系出现::内容)>) {
                static_assert(std::is_same_v<std::variant_alternative_t<10,T>,新当前无法履行服务>);
                if(编码==10) 编码=11;
            }
            值(n,编码);
            std::visit([&](const auto& x){const auto child=写(x);子(n,组织键::子项,child);},v);
        }
        else {
            n=节点(5,order);auto copy=v;std::int64_t i=0;
            const auto 写项=[&](const auto& 项){
                if constexpr(std::is_same_v<T,新语言问题定义>){
                    using 字段=std::decay_t<decltype(项)>;
                    if constexpr(std::is_same_v<字段,std::optional<新语言原文分界被询目标>>)
                        if(!项 && !v.整数短答规格 && !v.场景需求)return;
                    if constexpr(std::is_same_v<字段,std::optional<新问题整数短答规格>>)
                        if(!项 && !v.场景需求)return;
                    if constexpr(std::is_same_v<字段,std::optional<稳定编码>>)
                        if(!项)return;
                }
                if constexpr(std::is_same_v<T,新表达组织知识定义> || std::is_same_v<T,新特征值谓项>){
                    if constexpr(组织可选<std::decay_t<decltype(项)>>::value) if(!项)return;
                }
                if constexpr(std::is_same_v<T,新出站整数所求规格>){
                    using 字段=std::decay_t<decltype(项)>;
                    if constexpr(std::is_same_v<字段,std::vector<稳定编码>>)
                        if(项.empty()&&!v.场景需求来源)return;
                    if constexpr(std::is_same_v<字段,std::optional<稳定编码>>)
                        if(!项)return;
                }
                子(n,组织键::子项,写(项,i++));
            };
            std::apply([&](const auto&... 项){(写项(项),...);},组织记录字段(copy));
        }
        return n;
    }
    bool 保护(组织读取现场& 现场){
        for(auto id:组织句柄)引用组.insert(id);
        for(auto id:引用组)现场.读(id);
        请求.预期联合节点组=现场.保护();return true;
    }
};
// 组织键的子项顺位用于字段与有序边。边指向实际出现，不把局部编号当成外部身份。
constexpr std::int64_t 定义出现类型=10, 组合出现类型=11, 出现边类型=12;
std::vector<std::int64_t> 子出现序列(const 新关系出现& 项) {
    if (auto* x=std::get_if<新内容算子>(&项.内容)) return x->内容引用组;
    if (auto* x=std::get_if<新篇章组合>(&项.内容)) return x->有序子项组;
    if (auto* x=std::get_if<新事件含义单元>(&项.内容);x && x->关联主张)
        return {x->关联主张->动作发生引用,x->关联主张->状态变化引用};
    return {};
}

// 共享出现只建立一次。以活动路径判环，另一分支重用同一节点不构成环。
void 核对出现闭包(const 新关系实例树& 实例) {
    组织要求(实例.根.has_value());
    std::map<std::int64_t,const 新关系出现*> 位置;
    for (auto& 项:实例.内容项组)
        组织要求(项.编号>=0 && 位置.emplace(项.编号,&项).second);
    std::vector<std::pair<std::int64_t,bool>> 栈{{实例.根->内容引用,false}};
    std::set<std::int64_t> 活动,完成;
    while (!栈.empty()) {
        const auto [号,返回]=栈.back(); 栈.pop_back();
        if (返回) { 活动.erase(号); 完成.insert(号); continue; }
        if (完成.contains(号)) continue;
        组织要求(位置.contains(号) && 活动.insert(号).second);
        栈.emplace_back(号,true);
        for (auto 子号:子出现序列(*位置.at(号))) 栈.emplace_back(子号,false);
    }
    组织要求(完成.size()==位置.size());
}

std::size_t 组织写入现场::写关系根(const 新关系实例树& 实例,std::int64_t order) {
    核对出现闭包(实例);
    组织要求(!实例.身份); // 采用或表达身份只由外层所属记录提供
    std::map<std::int64_t,std::size_t> 位置;
    std::int64_t 顺位=0;
    for (const auto& 项:实例.内容项组) {
        const bool 根项=项.编号==实例.根->内容引用;
        auto* 定义项=std::get_if<新定义关系实例>(&项.内容);
        const auto n=节点(定义项 ? 定义出现类型 : 组合出现类型, 根项 ? order : 0);
        位置.emplace(项.编号,n);
        值(n,项.编号);
        std::int64_t i=0;
        const auto 加=[&](const auto& 材料){ 子(n,组织键::子项,写(材料,i++)); };
        if (根项) {
            加(实例.所属语言场景); 加(实例.根->语言出现编号); 加(实例.根->表达用途);
        }
        加(顺位++); 加(项.原文范围组); 加(项.所用知识组); 加(项.角色映射);
        if (定义项) {
            引用(n,组织键::引用,定义项->定义);
            加(定义项->参数组);
        } else 加(项.内容);
    }
    for (const auto& 项:实例.内容项组) {
        auto n=位置.at(项.编号);
        std::int64_t i=项.编号==实例.根->内容引用 ? 8 : 5;
        for (auto 号:子出现序列(项)) {
            const auto 边=节点(出现边类型,i++);
            子(边,组织键::引用,位置.at(号));
            子(n,组织键::子项,边);
        }
    }
    return 位置.at(实例.根->内容引用);
}

template<class T> T 组织读值(组织读取现场&,稳定编码,std::set<稳定编码>&,std::size_t 已核根扩展数=0);
新关系实例树 读关系根(组织读取现场& r,稳定编码 根,std::set<稳定编码>& path) {
    新关系实例树 实例;
    实例.根.emplace();
    std::vector<稳定编码> 待取{根};
    std::set<稳定编码> 已排{根};
    std::map<std::int64_t,新关系出现> 顺位表;
    for (std::size_t j=0;j<待取.size();++j) {
        const auto id=待取[j];
        if (id!=根) 组织要求(path.insert(id).second && r.整数(id,组织键::序号)==0);
        const auto 类=r.整数(id,组织键::类型);
        组织要求(类==定义出现类型 || 类==组合出现类型);
        新关系出现 项;
        项.编号=r.整数(id,组织键::值);
        const auto 子=r.字段(id,组织键::子项);
        std::vector<稳定编码> 有序(子.size());
        for (const auto& f:子) {
            const auto c=std::get<稳定编码>(f);
            const auto 序=r.整数(c,组织键::序号);
            组织要求(序>=0 && static_cast<std::size_t>(序)<子.size() && !有效(有序[序]));
            有序[序]=c;
        }
        组织要求(r.读值结构(id).字段组.size()==3+子.size()+(类==定义出现类型 ? 1 : 0));
        std::size_t i=0;
        const auto 取=[&](auto& 值) {
            组织要求(i<有序.size());
            值=组织读值<std::decay_t<decltype(值)>>(r,有序[i++],path);
        };
        if (id==根) {
            实例.根->内容引用=项.编号;
            取(实例.所属语言场景); 取(实例.根->语言出现编号); 取(实例.根->表达用途);
        }
        std::int64_t 顺位{};
        取(顺位); 取(项.原文范围组); 取(项.所用知识组); 取(项.角色映射);
        if (类==定义出现类型) {
            auto& 关系=项.内容.emplace<新定义关系实例>();
            关系.定义=r.引用(id,组织键::引用);
            组织要求(有效(关系.定义));
            if (r.展开值引用) r.读值结构(关系.定义);
            取(关系.参数组);
        } else {
            取(项.内容);
            组织要求(!std::holds_alternative<新定义关系实例>(项.内容));
        }
        std::vector<std::int64_t> 号组;
        for (;i<有序.size();++i) {
            const auto 边=有序[i];
            组织要求(r.整数(边,组织键::类型)==出现边类型 && r.读值结构(边).字段组.size()==3);
            const auto c=r.引用(边,组织键::引用);
            号组.push_back(r.整数(c,组织键::值));
            if (已排.insert(c).second) 待取.push_back(c);
        }
        if (auto* x=std::get_if<新内容算子>(&项.内容)) x->内容引用组=std::move(号组);
        else if (auto* p=std::get_if<新篇章组合>(&项.内容)) p->有序子项组=std::move(号组);
        else if (!号组.empty()) {
            auto* e=std::get_if<新事件含义单元>(&项.内容);
            组织要求(e && 号组.size()==2);
            e->关联主张=新关联主张含义{号组[0],号组[1]};
        }
        组织要求(顺位表.emplace(顺位,std::move(项)).second);
        if (id!=根) path.erase(id);
    }
    for (auto& [顺位,项]:顺位表) {
        组织要求(顺位==static_cast<std::int64_t>(实例.内容项组.size()));
        实例.内容项组.push_back(std::move(项));
    }
    核对出现闭包(实例);
    return 实例;
}


template<std::size_t I=0,class T> void 组织读变体(T& v,std::size_t index,组织读取现场& r,稳定编码 child,std::set<稳定编码>& path){
    if constexpr(I<std::variant_size_v<T>){if(I==index)v=组织读值<std::variant_alternative_t<I,T>>(r,child,path);else 组织读变体<I+1>(v,index,r,child,path);}
    else 组织要求(false);
}
template<class T> T 组织读值(组织读取现场& r,稳定编码 id,std::set<稳定编码>& path,std::size_t 已核根扩展数){
    组织要求(path.insert(id).second);T v{};std::vector<稳定编码> children;
    for(const auto& f:r.字段(id,组织键::子项))children.push_back(std::get<稳定编码>(f));
    std::sort(children.begin(),children.end(),[&](auto a,auto b){return r.整数(a,组织键::序号)<r.整数(b,组织键::序号);});
    for(std::size_t i=0;i<children.size();++i)组织要求(r.整数(children[i],组织键::序号)==static_cast<std::int64_t>(i));
    const auto tag=r.整数(id,组织键::类型);
    if constexpr(std::is_same_v<T,新关系实例树>) {
        组织要求(已核根扩展数==0);
        v=读关系根(r,id,path);
        path.erase(id);
        return v;
    }
    else if constexpr(std::is_enum_v<T>){
        组织要求(tag==2&&children.empty());
        const auto 原值=r.整数(id,组织键::值);
        if constexpr(std::is_same_v<T,新指称类别>)
            组织要求(原值>=1&&原值<=static_cast<std::int64_t>(新指称类别::正式信息));
        else if constexpr(std::is_same_v<T,新动作表达方式>)
            组织要求(原值==static_cast<std::int64_t>(新动作表达方式::尝试)
                || 原值==static_cast<std::int64_t>(新动作表达方式::完成));
        else if constexpr(std::is_same_v<T,新态度种类>)
            组织要求(原值>=static_cast<std::int64_t>(新态度种类::需要)
                && 原值<=static_cast<std::int64_t>(新态度种类::假设));
        else if constexpr(std::is_same_v<T,新确认范围>)
            组织要求(原值>=static_cast<std::int64_t>(新确认范围::真值)
                && 原值<=static_cast<std::int64_t>(新确认范围::单项选择));
        else if constexpr(std::is_same_v<T,新组织绑定角色>)
            组织要求(原值>=1&&原值<=static_cast<std::int64_t>(新组织绑定角色::比较类型));
        else if constexpr(std::is_same_v<T,新组织取材算子>)
            组织要求(原值>=1&&原值<=static_cast<std::int64_t>(新组织取材算子::正式字段值域概念));
        else if constexpr(std::is_same_v<T,新问题被问种类>)
            组织要求(原值>=1&&原值<=static_cast<std::int64_t>(新问题被问种类::整条需求确认));
        else if constexpr(std::is_same_v<T,新语言分界段用途>)
            组织要求(原值>=1&&原值<=static_cast<std::int64_t>(新语言分界段用途::分隔));
        v=static_cast<T>(原值);
    }
    else if constexpr(std::is_same_v<T,bool>){
        组织要求(tag==2&&children.empty());
        const auto 值=r.整数(id,组织键::值);
        组织要求(值==0||值==1);
        v=值!=0;
    }
    else if constexpr(std::is_same_v<T,std::uint8_t>){
        组织要求(tag==2 && children.empty());
        const auto 值=r.整数(id,组织键::值);
        组织要求(值>=0 && 值<=(std::numeric_limits<std::uint8_t>::max)());
        v=static_cast<std::uint8_t>(值);
    }
    else if constexpr(std::is_same_v<T,std::int64_t>){组织要求(tag==1&&children.empty());v=r.整数(id,组织键::值);}
    else if constexpr(std::is_same_v<T,std::uint64_t>){
        组织要求(tag==9&&children.empty());
        const auto 字段=r.唯一(id,组织键::值);
        const auto& 数组=std::get<std::vector<std::uint64_t>>(std::get<基础值>(字段).材料);
        组织要求(数组.size()==1);
        v=数组.front();
    }
    else if constexpr(std::is_same_v<T,std::string>){组织要求(tag==3&&children.empty());v=std::get<std::string>(std::get<基础值>(r.唯一(id,组织键::值)).材料);}
    else if constexpr(std::is_same_v<T,稳定编码>){组织要求(tag==4&&children.empty());const auto a=r.字段(id,组织键::引用);组织要求(a.size()<=1);if(!a.empty()){v=std::get<稳定编码>(a.front());if(r.展开值引用)r.读值结构(v);}}
    else if constexpr(组织数组<T>::value){组织要求(tag==6);for(auto c:children)v.push_back(组织读值<typename T::value_type>(r,c,path));}
    else if constexpr(组织可选<T>::value){组织要求(tag==7&&children.size()<=1);if(!children.empty())v=组织读值<typename T::value_type>(r,children.front(),path);}
    else if constexpr(组织变体<T>::value){
        组织要求(tag==8&&children.size()==1);
        auto index=r.整数(id,组织键::值);
        组织要求(index>=0);
        if constexpr(std::is_same_v<T,decltype(正式表达需求::表达对象)>) {
            组织要求(index!=4 && index<=7);
            if(index>4) --index;
        } else if constexpr(std::is_same_v<T,decltype(新关系出现::内容)>) {
            组织要求(index!=10);
            if(index==11) index=10;
        }
        组织读变体(v,static_cast<std::size_t>(index),r,children.front(),path);
    }
    else {
        组织要求(tag==5);auto fs=组织记录字段(v);
        constexpr auto 字段数=std::tuple_size_v<decltype(fs)>;
        if constexpr(std::is_same_v<T,新语言问题定义>)
            组织要求(children.size()>=字段数-3&&children.size()<=字段数);
        else if constexpr(std::is_same_v<T,接收语言句段解释>||std::is_same_v<T,新出站整数所求规格>)
            组织要求(children.size()>=字段数-2&&children.size()<=字段数);
        else if constexpr(std::is_same_v<T,新语言分界词段>
            ||std::is_same_v<T,接收语言主体来源>||std::is_same_v<T,接收语言主体关系>
            ||std::is_same_v<T,新接收语言解释内容>||std::is_same_v<T,新接收场景信息>
            ||std::is_same_v<T,新表达组织知识定义>||std::is_same_v<T,新特征值谓项>)
            组织要求(children.size()==字段数||children.size()==字段数-1);
        else 组织要求(children.size()==字段数);
        std::size_t i=0;
        const auto 读项=[&](auto& 项){
            if(i<children.size())项=组织读值<std::decay_t<decltype(项)>>(r,children[i++],path);
        };
        std::apply([&](auto&... 项){(读项(项),...);},fs);
    }
    const auto scalars=r.字段(id,组织键::值).size(),refs=r.字段(id,组织键::引用).size();
    std::size_t 扩展字段数=已核根扩展数;
    if constexpr(std::is_same_v<T,新疑问代词实例>) {
        const auto 当前=r.字段(id,组织键::有效答复);
        const auto 历史=r.字段(id,组织键::答复历史);
        std::set<稳定编码> 历史节点;
        for (const auto& 项:历史)
            组织要求(历史节点.insert(std::get<稳定编码>(项)).second);
        组织要求((当前.empty() && 历史.empty()) || (当前.size()==1
            && 历史节点.contains(std::get<稳定编码>(当前.front()))));
        扩展字段数=当前.size()+历史.size();
        if(r.收集所求项)r.收集所求项->emplace_back(id,v);
    }
    组织要求(r.读值结构(id).字段组.size()==2+children.size()+scalars+refs+扩展字段数);
    组织要求(scalars==static_cast<std::size_t>(tag==1||tag==2||tag==3||tag==8||tag==9));
    组织要求(tag==4||refs==0);
    path.erase(id);return v;
}
template<class T> void 核验组织模板绑定(const T& v,const std::map<std::int64_t,新组织绑定角色>& steps,
    const std::set<新组织绑定角色>& roles){
    if constexpr(std::is_same_v<T,新规则角色变量>){
        组织要求(v.角色==新组织绑定角色::说话者||v.角色==新组织绑定角色::受话者||roles.contains(v.角色));
    } else if constexpr(std::is_same_v<T,新模板局部指称> || std::is_same_v<T,新模板原文槽>
        || std::is_same_v<T,新模板子含义槽>) {
        // 旧的步骤绑定读口不提供正式局部材料。
        组织要求(false);
    } else if constexpr(std::is_same_v<T,新疑问代词实例>){
        组织要求(v.类型取材步骤&&steps.contains(*v.类型取材步骤)
            &&(steps.at(*v.类型取材步骤)==新组织绑定角色::字段值域概念||steps.at(*v.类型取材步骤)==新组织绑定角色::目标存在范围)
            &&!有效(v.待求类型概念));
    } else if constexpr(组织数组<T>::value){for(const auto& x:v)核验组织模板绑定(x,steps,roles);}
    else if constexpr(组织可选<T>::value){if(v)核验组织模板绑定(*v,steps,roles);}
    else if constexpr(组织变体<T>::value){std::visit([&](const auto& x){核验组织模板绑定(x,steps,roles);},v);}
    else if constexpr(!std::is_enum_v<T>&&!std::is_same_v<T,std::int64_t>&&!std::is_same_v<T,std::uint64_t>&&!std::is_same_v<T,std::string>&&!std::is_same_v<T,稳定编码>){
        auto copy=v;std::apply([&](const auto&... x){(核验组织模板绑定(x,steps,roles),...);},组织记录字段(copy));
    }
}
bool 核模板局部角色(const 新关系实例树& 网, std::span<const 新语言结构含义角色> 声明) {
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    std::set<std::string> 投影域;
    for (const auto& c:网.内容项组) {
        const auto* op=std::get_if<新内容算子>(&c.内容);
        if (!op || op->种类!=新内容算子种类::量化 || op->内容引用组.size()!=1) continue;
        const auto it=std::ranges::find(网.内容项组,op->内容引用组.front(),&新关系出现::编号);
        const auto* slot=it==网.内容项组.end()?nullptr:std::get_if<新模板子含义槽>(&it->内容);
        if (slot) for (const auto& r:op->角色组) {
            const auto* x=std::get_if<新模板局部指称>(&r.指称);
            if (r.名称=="限制域" && x && x->局部角色==slot->局部角色) 投影域.insert(x->局部角色);
        }
    }
    const auto 核 = [&](const auto& 自身, const auto& 值) -> bool {
        using T = std::decay_t<decltype(值)>;
        if constexpr (std::is_same_v<T,新模板局部指称> || std::is_same_v<T,新模板原文槽>
            || std::is_same_v<T,新模板子含义槽>) {
            const auto 角色 = std::ranges::find(声明, 值.局部角色, &新语言结构含义角色::局部编号);
            if (角色 == 声明.end() || 角色->允许类别组.empty()) return false;
            if constexpr (std::is_same_v<T,新模板局部指称>)
                return 角色->种类 != K::子含义引用 || 投影域.contains(值.局部角色);
            else return 角色->种类 == K::子含义引用
                && 角色->允许类别组 == std::vector{C::子含义};
        } else if constexpr (组织数组<T>::value) {
            return std::ranges::all_of(值, [&](const auto& 项) { return 自身(自身,项); });
        } else if constexpr (组织可选<T>::value) {
            return !值 || 自身(自身,*值);
        } else if constexpr (组织变体<T>::value) {
            return std::visit([&](const auto& 项) { return 自身(自身,项); },值);
        } else if constexpr (requires(T& copy) { 组织记录字段(copy); }) {
            auto copy = 值;
            return std::apply([&](const auto&... 项) { return (自身(自身,项) && ...); },组织记录字段(copy));
        }
        return true;
    };
    for (const auto& 项 : 网.内容项组) {
        const auto 槽 = 查找状态变化特征类型模板槽(项.角色映射);
        if (槽 == 项.角色映射.end()) continue;
        const auto* 局部 = std::get_if<新模板局部指称>(&槽->指称);
        if (!局部) return false;
        const auto 角色 = std::ranges::find(声明,局部->局部角色,&新语言结构含义角色::局部编号);
        // 文面可以省略类型，实例化仍须取得并核验本次状态变化的正式特征类型。
        if (角色 == 声明.end() || 角色->种类 != K::特征类型引用
            || 角色->参数角色 != 新语言知识参数角色::特征类型
            || 角色->允许类别组.empty()
            || !std::ranges::all_of(角色->允许类别组, [](C 类别) {
                return 类别 == C::正式特征类型 || 类别 == C::I64标量特征类型;
            })) return false;
    }
    return 核(核,网.内容项组);
}
void 核验组织定义(const 新表达组织知识定义& d){
    if (!d.零槽文面.empty()) {
        组织要求(d.适用类型.用途==新表达用途::招呼 && d.句型展开.内容项组.size()==1);
        std::set<std::string> 唯一;
        for (const auto& 文:d.零槽文面) 组织要求(!文.empty() && 唯一.insert(文).second);
    }
    组织要求(std::ranges::none_of(d.句型展开.内容项组, [](const auto& 项) {
        return std::holds_alternative<新模板原文槽>(项.内容)
            || std::holds_alternative<新模板子含义槽>(项.内容);
    }));
    if (d.关系字段) {
        组织要求(有效(d.关系字段->字段) && 有效(d.关系字段->定义)
            && d.适用类型.用途==新表达用途::疑问 && d.适用类型.对象种类==0
            && d.适用条件组==std::vector{新组织取材算子::需求字段内容状态}
            && !d.取材步骤组.empty() && !d.取材对应.empty());
        std::map<std::int64_t,新组织绑定角色> 步骤;
        std::set<新组织绑定角色> 角色;
        for(const auto& 项:d.取材步骤组) {
            组织要求(项.编号>0 && 项.算子==新组织取材算子::绑定角色
                && 步骤.emplace(项.编号,项.输出角色).second && 角色.insert(项.输出角色).second);
        }
        核验关系实例树结构(d.句型展开,true);
        核验组织模板绑定(d.句型展开.内容项组,步骤,角色);
        组织要求(d.句型展开.根.value().表达用途==新表达用途::疑问);
        return;
    }
    // 对象种类：0 需求字段（陈述/疑问/祈使）；1 招呼（用途招呼，无条件、无取材，CONV-EXPR-TEXT §3.5）；
    // 2 需求目标栏、3 正式信息字段、4 场景期望值、5 整条需求确认均用于疑问。
    if (d.适用类型.对象种类==10) {
        const auto& rows=d.句型展开.内容项组;
        组织要求(rows.size()>=3);
        const auto& atom=std::get<新静态含义单元>(rows.at(1).内容);
        auto ft=std::get<新绑定指称>(std::get<新特征值谓项>(atom.谓项).特征类型);
        组织要求(有效(ft.节点) && d==名称取材(概念所指结构(ft.节点,rows.size()-1)));
        return;
    }
    if (d.适用类型.对象种类==8 || d.适用类型.对象种类==9) {
        const auto& 网=d.句型展开;
        核验关系实例树结构(网,true);
        const auto 叶=std::ranges::find_if(网.内容项组,[](const auto& 项) {
            return std::holds_alternative<新静态含义单元>(项.内容);
        });
        组织要求(叶!=网.内容项组.end());
        const auto* p=std::get_if<新特征值谓项>(&std::get<新静态含义单元>(叶->内容).谓项);
        const auto* v=p ? std::get_if<新类型化表达值>(&p->值) : nullptr;
        if (d.适用类型.对象种类==9) {
            const auto* ft=p ? std::get_if<新绑定指称>(&p->特征类型) : nullptr;
            // 组织定义与其正式来源结构的完整取材映射由登记入口读回核同。
            // 这里只校验填项问的必要约束，不能另造某个名称问句作样板。
            const auto* value=p ? std::get_if<新表达指称>(&p->值) : nullptr;
            const auto* query=value ? std::get_if<新疑问代词实例>(value) : nullptr;
            组织要求(ft && 有效(ft->节点) && ft->类别==新指称类别::特征类型
                && 网.根 && 网.根->表达用途==新表达用途::疑问 && d.适用类型.用途==网.根->表达用途
                && query && query->类型取材步骤 && !有效(query->待求类型概念)
                && std::ranges::count(d.取材步骤组,新组织取材步骤{*query->类型取材步骤,新组织取材算子::绑定角色,新组织绑定角色::字段特征类型})==1);
            return;
        }
        组织要求(v && 有效(v->类型) && d==方向询问组织定义(v->类型));
        return;
    }
    if(d.适用类型.对象种类==7) {
        const auto& 网=d.句型展开;
        核验关系实例树结构(网,true);
        using R=新组织绑定角色;
        using O=新组织取材算子;
        组织要求(d.适用类型.用途==新表达用途::陈述 && !d.关系字段 && d.适用条件组.empty()
            && d.缺材处理==新组织缺材处理::必需不足
            && d.取材步骤组==std::vector<新组织取材步骤>{{1,O::绑定角色,R::说话者},{2,O::绑定角色,R::需求D}}
            && 网.内容项组.size()==1 && std::holds_alternative<新当前无法履行服务>(网.内容项组.front().内容));
        const auto& 组=网.内容项组.front().角色映射;
        组织要求(组[0].指称==新表达指称{新规则角色变量{R::说话者}}
            && 组[1].指称==新表达指称{新规则角色变量{R::需求D}});
        return;
    }
    组织要求((d.适用类型.对象种类==0&&d.适用类型.用途>=新表达用途::陈述&&d.适用类型.用途<=新表达用途::祈使)
        ||(d.适用类型.对象种类==2&&d.适用类型.用途==新表达用途::疑问)
        ||((d.适用类型.对象种类==3 || d.适用类型.对象种类==4 || d.适用类型.对象种类==5)&&d.适用类型.用途==新表达用途::疑问)
        ||(d.适用类型.对象种类==1&&d.适用类型.用途==新表达用途::招呼&&d.适用条件组.empty()&&d.取材步骤组.empty()));
    组织要求(d.缺材处理==新组织缺材处理::必需不足);
    const bool 通用=d.适用类型.对象种类==3;
    const bool 场景期望=d.适用类型.对象种类==4;
    const bool 整条确认=d.适用类型.对象种类==5;
    if(通用)组织要求(d.适用条件组==std::vector{新组织取材算子::正式字段内容状态});
    if(场景期望 || 整条确认)组织要求(d.适用条件组.empty());
    for(auto c:d.适用条件组)组织要求(c==(通用
        ? 新组织取材算子::正式字段内容状态 : 新组织取材算子::需求字段内容状态));
    std::set<std::int64_t> ids;std::set<新组织绑定角色> roles;std::map<std::int64_t,新组织绑定角色> steps;
    for(const auto& t:d.取材步骤组){
        组织要求(t.编号>0&&ids.insert(t.编号).second&&roles.insert(t.输出角色).second);steps.emplace(t.编号,t.输出角色);
        组织要求((t.算子==新组织取材算子::绑定角色
                &&(t.输出角色==新组织绑定角色::字段特征类型||t.输出角色==新组织绑定角色::说话者||t.输出角色==新组织绑定角色::受话者))
            ||(t.算子==新组织取材算子::绑定角色&&t.输出角色==新组织绑定角色::需求D&&!通用)
            ||(t.算子==新组织取材算子::绑定角色&&t.输出角色==新组织绑定角色::正式信息&&(通用||整条确认))
            ||(t.算子==新组织取材算子::绑定角色&&t.输出角色==新组织绑定角色::问题主体&&(d.适用类型.对象种类==2||场景期望||整条确认))
            ||((场景期望||整条确认)&&t.算子==新组织取材算子::绑定角色&&t.输出角色==新组织绑定角色::字段值域概念)
            ||(t.算子==新组织取材算子::需求字段值域概念&&t.输出角色==新组织绑定角色::字段值域概念&&!通用)
            ||(t.算子==新组织取材算子::正式字段值域概念&&t.输出角色==新组织绑定角色::字段值域概念&&通用)
            ||(t.算子==新组织取材算子::存在根概念&&t.输出角色==新组织绑定角色::目标存在范围&&!通用));
    }
    核验关系实例树结构(d.句型展开,true);
    核验组织模板绑定(d.句型展开.内容项组,steps,roles);
    组织要求(d.句型展开.根.value().表达用途==d.适用类型.用途);
    if(整条确认){
        const auto& 网=d.句型展开;
        组织要求(网.根.has_value());
        const auto 根=std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
        const auto* 询问=根==网.内容项组.end()?nullptr:std::get_if<新内容算子>(&根->内容);
        组织要求(询问 && 询问->种类==新内容算子种类::态度
            && 询问->态度种类==新态度种类::询问 && 询问->确认范围==新确认范围::真值);
    }
}

// 将已独读句型的局部角色投影到表达需求取材。组合、顺序和外参位置一律来自原句型。
新表达组织知识定义 编译句型取材(const 新语言结构概念信息& sc,新表达组织知识定义 d){
    const auto& def=sc.定义;
    组织要求(def.句型展开.has_value() && def.句型展开->根 &&
        def.句型展开->根->表达用途==d.适用类型.用途 && d.零槽文面.empty());
    if(d.关系字段) {
        组织要求(有效(sc.基础句型));
        const auto* leaf=std::get_if<新定义关系实例>(&def.句型展开->内容项组.back().内容);
        组织要求(leaf && leaf->定义==d.关系字段->定义);
    }
    using R=新组织绑定角色;
    using K=新语言知识角色种类;
    using C=新语言知识角色类别;
    std::map<std::string,新表达指称> slots;
    std::set<R> used;
    std::int64_t query=0;
    for(const auto& m:d.取材对应){
        const auto i=std::ranges::find(def.含义角色组,m.局部角色,&新语言结构含义角色::局部编号);
        组织要求(i!=def.含义角色组.end() && !slots.contains(m.局部角色));
        const auto step=std::ranges::find(d.取材步骤组,m.来源,&新组织取材步骤::输出角色);
        const bool participant=m.来源==R::说话者 || m.来源==R::受话者;
        组织要求(participant || step!=d.取材步骤组.end());
        used.insert(m.来源);
        if(i->种类==K::查询变量){
            组织要求(!participant && (m.来源==R::字段值域概念 || m.来源==R::目标存在范围));
            const auto& root=*def.句型展开->根;
            const auto ask=std::ranges::find(def.句型展开->内容项组,root.内容引用,&新关系出现::编号);
            组织要求(ask!=def.句型展开->内容项组.end());
            const auto* op=std::get_if<新内容算子>(&ask->内容);
            组织要求(op && op->态度种类==新态度种类::询问 && op->确认范围==新确认范围::填项内容);
            slots.emplace(m.局部角色,新疑问代词实例{query++,{},ask->编号,step->编号});
        }else{
            const auto accepts=[&](C c){return std::ranges::find(i->允许类别组,c)!=i->允许类别组.end();};
            if(participant || m.来源==R::问题主体) 组织要求(accepts(C::存在));
            else if(m.来源==R::需求D) 组织要求(accepts(C::正式信息节点));
            else if(m.来源==R::正式信息) 组织要求(accepts(C::正式信息节点)||accepts(C::存在));
            else 组织要求((m.来源==R::字段特征类型 || m.来源==R::字段值域概念)
                && (accepts(C::正式特征类型)||accepts(C::I64标量特征类型)));
            slots.emplace(m.局部角色,新规则角色变量{m.来源});
        }
    }
    组织要求(slots.size()==def.含义角色组.size());
    for(const auto& step:d.取材步骤组) 组织要求(used.contains(step.输出角色)
        || (d.关系字段 && step.输出角色==R::问题主体 && used.contains(R::受话者)));
    d.句型展开=*def.句型展开;
    std::set<std::string> seen;
    const auto 绑定=[&](const auto& self,auto& v)->void {
        using T=std::remove_cvref_t<decltype(v)>;
        if constexpr(std::is_same_v<T,新表达指称>){
            if(const auto* local=std::get_if<新模板局部指称>(&v)){
                seen.insert(local->局部角色);
                v=slots.at(local->局部角色);
            }
        }else if constexpr(组织数组<T>::value){for(auto& e:v) self(self,e);}
        else if constexpr(组织可选<T>::value){if(v)self(self,*v);}
        else if constexpr(组织变体<T>::value){std::visit([&](auto& e){self(self,e);},v);}
        else if constexpr(requires { 组织记录字段(v); }){
            std::apply([&](auto&... e){(self(self,e),...);},组织记录字段(v));
        }
    };
    绑定(绑定,d.句型展开.内容项组);
    组织要求(seen.size()==slots.size());
    核验组织定义(d);
    return d;
}
新表达组织知识定义 读结构取材(组织读取现场& r,稳定编码 sc,新表达组织知识定义 d={}){
    知识读取现场 s;std::vector<稳定编码> blocked;
    const auto 读=读结构概念(s,sc,blocked);
    if(s.状态==知识状态::额度不足)throw std::bad_alloc{};
    组织要求(s.状态==知识状态::已完成 && 读.节点==sc && blocked.empty());
    for(const auto& [key,snap]:s.结构组)组织要求(基础结构相等(r.读(key).结构,snap));
    if(!d.取材对应.empty()) return 编译句型取材(读,std::move(d));
    return 名称取材(读.定义);
}
新表达组织知识信息 读组织知识(组织读取现场& r,稳定编码 id){
    组织要求(r.整数(id,组织键::类型)==100);
    std::set<稳定编码> path;
    if(!r.字段(id,组织键::引用).empty()){
        const auto sc=r.引用(id,组织键::引用);
        新表达组织知识定义 d;
        if(!r.字段(id,组织键::定义).empty()){
            d=组织读值<句型取材记录>(r,r.引用(id,组织键::定义),path).规则;
            组织要求(!d.取材对应.empty());
        }
        return {id,读结构取材(r,sc,std::move(d)),r.保护(),sc};
    }
    auto d=组织读值<新表达组织知识定义>(r,r.引用(id,组织键::定义),path);
    组织要求(d.适用类型.用途==新表达用途::招呼 && !d.零槽文面.empty());
    核验组织定义(d);
    return {id,std::move(d),r.保护()};
}
std::vector<新表达组织知识信息> 读全部组织知识(组织读取现场& r){
    组织要求(有效(组键(组织键::登记根)));
    for(auto k:组织句柄)r.读(k);
    std::vector<新表达组织知识信息> out;std::set<稳定编码> unique;
    for(const auto& f:r.字段(组键(组织键::登记根),组织键::知识登记)){
        const auto id=std::get<稳定编码>(f);组织要求(unique.insert(id).second);out.push_back(读组织知识(r,id));
    }
    return out;
}
bool 整数所求值域合法(const 新出站整数所求规格& 规格) {
    if (规格.场景需求来源)
        return 有效(*规格.场景需求来源) && 规格.已知成员版本.empty() && 规格.下界==0 && 规格.上界==0;
    if (规格.已知成员版本.empty()) return 规格.下界 <= 规格.上界;
    const auto& 组=规格.已知成员版本;
    return 规格.下界==0 && 规格.上界==0 && std::ranges::is_sorted(组,{}, &稳定编码::值)
        && std::ranges::adjacent_find(组)==组.end()
        && std::ranges::all_of(组,[](稳定编码 n){ return 有效(n); });
}

std::optional<新正式提问所求项> 取原提问所求项(const 新出站具体表达信息&,std::uint64_t);
constexpr std::string_view 容器特征问模式 = "场景期望询问.容器特征";

const 新关系出现* 取场景问项(const 新关系实例树& 网, std::int64_t 编号) {
    const auto 项 = std::ranges::find(网.内容项组,编号,&新关系出现::编号);
    return 项 != 网.内容项组.end() ? &*项 : nullptr;
}

struct 正式场景期望问端 final {
    稳定编码 模式;
    新正式提问所求项 所求项;
    const 新关系出现* 静态叶;
    const 新名称描述指称* 目标描述;
    std::int64_t 正文标量数;
};

std::optional<正式场景期望问端> 解码正式场景期望问(const 新出站具体表达信息& 记录) {
    const auto& 网 = 记录.关系实例树;
    const auto& 规格 = 记录.整数所求;
    if (有效(记录.所用组织知识) || !有效(记录.场景) || !有效(记录.来源)
        || 网.所属语言场景 != 记录.场景 || 记录.正式被询定位
        || !规格 || 规格->场景需求来源 != 记录.来源 || 有效(规格->目标存在)
        || !有效(规格->特征类型) || !有效(规格->待完善字段) || !有效(规格->单位)
        || !有效(规格->规范来源) || !整数所求值域合法(*规格)
        || 记录.候选话语原文.empty() || !新_语言类::严格UTF8字节串有效(记录.候选话语原文)) return {};
    const auto 长度 = std::ranges::count_if(记录.候选话语原文,
        [](unsigned char 字节) { return (字节 & 0xc0u) != 0x80u; });
    if (!std::in_range<std::int64_t>(长度)) return {};
    const auto 所求项 = 取原提问所求项(记录,static_cast<std::uint64_t>(长度));
    if (!所求项 || 所求项->所求角色 != 新正式所求项角色::场景期望值
        || 所求项->被询特征类型 != 规格->待完善字段) return {};
    const auto* 根 = 取场景问项(网,所求项->询问内容编号);
    const auto* 叶 = 取场景问项(网,所求项->被询内容编号);
    const auto* 静态 = 叶 ? std::get_if<新静态含义单元>(&叶->内容) : nullptr;
    const auto* 名称 = 静态 ? std::get_if<新名称描述指称>(&静态->主体) : nullptr;
    const auto* 特征 = 静态 ? std::get_if<新特征值谓项>(&静态->谓项) : nullptr;
    const auto* 疑问 = 根 ? std::get_if<新内容算子>(&根->内容) : nullptr;
    if (!疑问 || 疑问->角色组.size() != 2 || 根->所用知识组.size() != 1
        || !有效(根->所用知识组.front()) || !名称 || !特征 || 特征->统一关系 || 网.身份) return {};
    const auto* 期望项 = 取场景问项(网,疑问->内容引用组.front());
    const auto& 期望 = std::get<新内容算子>(期望项->内容);
    const auto 无额外绑定 = [](const 新内容算子& 算子) {
        return 算子.共享角色映射.empty() && !算子.量化方式 && !算子.数量值域
            && std::ranges::all_of(算子.角色组,[](const auto& 角色) {
                const auto* 绑定 = std::get_if<新绑定指称>(&角色.指称);
                return 绑定 && !有效(绑定->范围概念);
            });
    };
    if (!无额外绑定(*疑问) || !无额外绑定(期望) || 期望.确认范围
        || !期望项->原文范围组.empty() || !根->角色映射.empty() || !期望项->角色映射.empty()
        || !叶->角色映射.empty() || !期望项->所用知识组.empty() || !叶->所用知识组.empty()
        || 有效(std::get<新绑定指称>(特征->特征类型).范围概念)) return {};
    return 正式场景期望问端{根->所用知识组.front(),*所求项,叶,名称,static_cast<std::int64_t>(长度)};
}

bool 是正式场景期望问模式(组织读取现场& 读, 稳定编码 节点, bool 只核容器) {
    const auto& 字段 = 读.读(节点).结构.字段组;
    const auto 类型 = std::ranges::find(字段,节点类型字段,&基础字段关系::字段节点);
    if (类型 == 字段.end() || 类型->内容 != 基础字段内容{知识键(结构键::表达模式类型)}) return false;
    组织要求(std::ranges::count(字段,节点类型字段,&基础字段关系::字段节点) == 1);
    const auto 读字符串 = [&](结构键 键) -> const std::string& {
        const auto 编码 = 知识键(键);
        const auto 项 = std::ranges::find(字段,编码,&基础字段关系::字段节点);
        组织要求(项 != 字段.end() && std::ranges::count(字段,编码,&基础字段关系::字段节点) == 1);
        return std::get<std::string>(std::get<基础值>(项->内容).材料);
    };
    const auto& 标识 = 读字符串(结构键::表达模式标识);
    if (标识 != 容器特征问模式 && (只核容器 || 标识 != "场景期望询问.对象特征")) return false;
    const auto 键 = 知识键(结构键::表达模式结构概念);
    const auto 项 = std::ranges::find(字段,键,&基础字段关系::字段节点);
    组织要求(项 != 字段.end() && std::ranges::count(字段,键,&基础字段关系::字段节点) == 1);
    const auto& 概念字段 = 读.读(std::get<稳定编码>(项->内容)).结构.字段组;
    const auto 名键 = 知识键(结构键::结构概念标识);
    const auto 名 = std::ranges::find(概念字段,名键,&基础字段关系::字段节点);
    组织要求(名 != 概念字段.end() && std::ranges::count(概念字段,名键,&基础字段关系::字段节点) == 1);
    return std::get<std::string>(std::get<基础值>(名->内容).材料) == "SC-场景期望静态取值填项";
}

bool 核正式出站回答句式(组织读取现场& r, const 新关系实例树& 网, 稳定编码 模式) {
    if (!有效(模式) || 网.根.has_value()==false || 网.根.value().表达用途!=新表达用途::陈述)
        return false;
    const auto* 根=取场景问项(网,网.根.value().内容引用);
    if (!根 || std::ranges::count(根->所用知识组,模式)!=1) return false;
    const auto& 字段=r.读(模式).结构.字段组;
    return std::ranges::count_if(字段,[&](const auto& f){
        return f.字段节点==节点类型字段 && f.内容==基础字段内容{知识键(结构键::表达模式类型)};
    })==1;
}

std::optional<新出站具体表达信息> 读出站(组织读取现场& r,稳定编码 key){
    std::optional<新出站具体表达信息> out;
    for(const auto& f:r.字段(组键(组织键::登记根),组织键::出站登记)){
        const auto id=std::get<稳定编码>(f);组织要求(r.整数(id,组织键::类型)==101);
        const auto scene=r.引用(id,组织键::场景),source=r.引用(id,组织键::来源);
        if(scene!=key&&source!=key)continue;
        组织要求(!out);std::set<稳定编码> path;
        const auto 组织知识 = r.字段(id,组织键::组织知识);
        组织要求(组织知识.size() <= 1);
        const auto 旧知识 = 组织知识.empty() ? 稳定编码{} : std::get<稳定编码>(组织知识.front());
        if (!组织知识.empty()) 组织要求(有效(旧知识) && r.整数(旧知识,组织键::类型) == 100);
        新出站具体表达信息 v{id,scene,旧知识,source,
            组织读值<新关系实例树>(r,r.引用(id,组织键::关系实例树),path),
            std::get<std::string>(std::get<基础值>(r.唯一(id,组织键::原文)).材料)};
        const auto 被询=r.字段(id,组织键::出站被询定位);
        组织要求(被询.size()<=1);
        if(!被询.empty()){
            v.正式被询定位=组织读值<新出站正式被询定位>(r,std::get<稳定编码>(被询.front()),path);
            组织要求(v.正式被询定位->信息节点==source&&有效(v.正式被询定位->特征类型));
        }
        const auto 规格=r.字段(id,组织键::整数所求规格);
        组织要求(规格.size()<=1);
        if(!规格.empty()) {
            v.整数所求=组织读值<新出站整数所求规格>(r,std::get<稳定编码>(规格.front()),path);
            const auto& s=*v.整数所求;
            组织要求((有效(s.目标存在)||s.场景需求来源)&&有效(s.特征类型)&&有效(s.单位)&&有效(s.待完善字段)
                &&有效(s.规范来源)&&整数所求值域合法(s));
        }
        核验关系实例树结构(v.关系实例树);
        组织要求(!v.候选话语原文.empty());
        const auto 回答句式=r.字段(id,组织键::正式回答句式);
        组织要求(回答句式.size()<=1);
        if (!回答句式.empty()) {
            v.所用回答句式=std::get<稳定编码>(回答句式.front());
            组织要求(!有效(旧知识) && !v.正式被询定位 && !v.整数所求
                && 核正式出站回答句式(r,v.关系实例树,*v.所用回答句式));
            (void)r.读(source);
        } else if (!有效(旧知识)) {
            const auto 形状 = 解码正式场景期望问(v);
            组织要求(形状 && 是正式场景期望问模式(r,形状->模式,true));
        } else {
            const auto* 根 = 取场景问项(v.关系实例树,v.关系实例树.根.value().内容引用);
            for (const auto 知识 : 根->所用知识组)
                组织要求(!是正式场景期望问模式(r,知识,false));
        }
        out=std::move(v);
    }
    return out;
}
} // namespace
void 新_语言类::初始化表达组织知识结构(){
    std::lock_guard lock(新语言互斥);组织要求(结构仍存在());
    // 登记根自身还持有知识、出站和原问等登记字段，不能按空字段键处理。
    组织要求(结构键内部::绑定字段键(全局基础数据集, 表达组织结构键));
}
namespace {
std::optional<稳定编码> 交往原消息(const 正式表达需求& e) {
    if (const auto* g=std::get_if<正式表达招呼>(&e.表达对象)) return g->原消息;
    if (const auto* c=std::get_if<正式表达认知反馈>(&e.表达对象)) return c->原消息;
    return {};
}
bool 是字段表达需求定义(const 正式表达需求& 值) {
    const auto* 字段=std::get_if<正式表达信息字段>(&值.表达对象);
    const auto 是有效指称=[](const 新绑定指称& 指称) {
        return 指称.类别==新指称类别::存在 && 有效(指称.节点);
    };
    const auto 合格交往=[&](const auto& g) {
        return 有效(g.原任务) && 有效(g.原消息) && 有效(g.内部场景) && 有效(g.原角色)
            && g.促进依据.size()>=2 && 是有效指称(值.说话者) && 是有效指称(值.受话者)
            && 值.说话者.节点!=值.受话者.节点 && 有效(值.成文参数.语言节点)
            && 有效(值.成文参数.交互窗口) && 有效(值.成文参数.交互作用域)
            && 值.来源关联.触发需求节点 && 有效(*值.来源关联.触发需求节点)
            && !值.来源关联.触发方法节点 && !值.来源关联.动作来源;
    };
    if (const auto* g=std::get_if<正式表达招呼>(&值.表达对象))
        return 值.表达用途==新表达用途::招呼 && 合格交往(*g);
    if (const auto* c=std::get_if<正式表达认知反馈>(&值.表达对象)) {
        const auto& a=c->认知;
        return 值.表达用途==新表达用途::陈述 && 合格交往(*c)
            && 有效(a.前置来源) && 有效(a.依据) && a.起始<a.结束
            && (a.态度==新态度种类::理解 || (a.态度==新态度种类::知道 && a.否定));
    }
    if (std::holds_alternative<正式表达名称方向>(值.表达对象))
        return 新_语言类::核名称方向表达定义(值);
    if (const auto* x=std::get_if<正式表达外部服务结果>(&值.表达对象))
        return 值.表达用途==新表达用途::陈述 && 有效(x->原需求) && 有效(x->服务任务)
            && 有效(x->原消息) && 有效(x->采用含义) && 有效(x->候选材料) && x->原工作号
            && 有效(x->缺失方法头)
            && 有效(x->内部场景) && 有效(x->需求范围概念)
            && 是有效指称(值.说话者) && 是有效指称(值.受话者) && 值.说话者.节点!=值.受话者.节点
            && 有效(值.成文参数.语言节点) && 有效(值.成文参数.交互窗口) && 有效(值.成文参数.交互作用域)
            && 值.来源关联.触发需求节点 && 有效(*值.来源关联.触发需求节点)
            && *值.来源关联.触发需求节点!=x->原需求 && !值.来源关联.触发方法节点 && !值.来源关联.动作来源;
    if (const auto* d=std::get_if<正式表达服务需求内容>(&值.表达对象))
        return 值.表达用途==新表达用途::疑问 && 有效(d->原任务) && 有效(d->服务对象)
            && 有效(d->内部场景) && 有效(d->登记来源) && 有效(d->需求范围概念)
            && 是有效指称(值.说话者) && 是有效指称(值.受话者) && 值.说话者.节点!=值.受话者.节点
            && 有效(值.成文参数.语言节点) && 有效(值.成文参数.交互窗口) && 有效(值.成文参数.交互作用域)
            && 值.来源关联.触发需求节点 && 有效(*值.来源关联.触发需求节点)
            && !值.来源关联.触发方法节点 && !值.来源关联.动作来源;
    return 值.表达用途==新表达用途::疑问 && 字段
        && (字段->角色==正式表达字段角色::载荷栏 || 字段->角色==正式表达字段角色::目标栏)
        && 有效(字段->定位.信息节点) && 字段->定位.正式内容路径.size()==1
        && 有效(字段->定位.正式内容路径.front()) && 有效(字段->范围概念)
        && 是有效指称(值.说话者) && 是有效指称(值.受话者) && 值.说话者.节点!=值.受话者.节点
        && 有效(值.成文参数.语言节点) && 有效(值.成文参数.交互窗口) && 有效(值.成文参数.交互作用域)
        && 值.来源关联.触发需求节点 && 有效(*值.来源关联.触发需求节点)
        && 值.来源关联.触发方法节点 && 有效(*值.来源关联.触发方法节点)
        && !值.来源关联.动作来源;
}
正式表达需求 读字段表达需求(组织读取现场& 现场,稳定编码 节点) {
    组织要求(现场.整数(节点,组织键::类型)==字段表达需求记录类型);
    现场.展开值引用=false;
    std::set<稳定编码> 路径;
    auto 结果=组织读值<正式表达需求>(现场,现场.引用(节点,组织键::定义),路径);
    组织要求(是字段表达需求定义(结果)
        && 结果.来源关联.触发需求节点==现场.引用(节点,组织键::来源));
    return 结果;
}
} // namespace

新字段表达需求发布结果 新_语言类::建立或取得字段表达需求(const 正式表达需求& 定义) {
    return 建立或取得字段表达需求(定义,{},{});
}

namespace {
新询问学习决策 查学习表达登记(组织读取现场& 读,const 正式表达需求& 定义,
    std::span<const 基础字段内容> 登记) {
    using S=新学习询问状态;
    const auto 问=取得学习问题(定义);
    if (!问) return {};
    新询问学习决策 结果{S::可发问,{}};
    bool 待核同项回答=false;
    for (const auto& f:读.读(问->需求).入向字段组) {
        if (f.字段节点!=组键(组织键::来源)) continue;
        const auto n=std::ranges::count(登记,基础字段内容{f.所属节点});
        if (!n) continue;
        组织要求(n==1);
        const auto e=读字段表达需求(读,f.所属节点);
        const auto 原=取得学习问题(e);
        if (!原 || !问->同一事项(*原)) return {S::来源冲突,{}};
        const auto 答案=读.字段(f.所属节点,组织键::答案);
        组织要求(答案.empty() || (答案.size()==1 && std::holds_alternative<稳定编码>(答案.front())
            && 有效(std::get<稳定编码>(答案.front()))));
        if (!问->同一问题(*原)) {
            // 同一资料不能通过重新排列角色产生另一问题；待核答复也不能被新发问越过。
            if (问->所求==原->所求) {
                if (问->依据==原->依据) return {S::来源冲突,{}};
                if (!答案.empty()) 待核同项回答=true;
            }
            continue;
        }
        组织要求(!结果.表达需求);
        if (e!=定义) return {S::来源冲突,{}};
        结果={答案.empty()?S::等待原问:S::待核答据,f.所属节点};
    }
    // 旧问题仍能按各自原定义独读，不能以另一问的答复代替它。
    if (结果.可发问() && 待核同项回答) return {S::待核答据,{}};
    return 结果;
}

std::optional<稳定编码> 查原服务反馈(组织读取现场& 读,稳定编码 T,稳定编码 S,稳定编码 D) {
    const auto 登记=读.字段(组键(组织键::登记根),组织键::字段表达需求登记);
    std::optional<稳定编码> 已有;
    for (const auto& f:读.读(S).入向字段组) {
        if (f.字段节点!=组键(组织键::来源)) continue;
        const auto n=std::ranges::count(登记,基础字段内容{f.所属节点});
        if (!n) continue;
        const auto e=读字段表达需求(读,f.所属节点);
        const auto* x=std::get_if<正式表达外部服务结果>(&e.表达对象);
        组织要求(n==1 && !已有 && x && x->服务任务==T && x->原需求==D && e.来源关联.触发需求节点==S);
        已有=f.所属节点;
    }
    return 已有;
}

std::optional<稳定编码> 查服务需求表达(组织读取现场& 读,稳定编码 T,稳定编码 P,稳定编码 H) {
    const auto 登记=读.字段(组键(组织键::登记根),组织键::字段表达需求登记);
    std::optional<稳定编码> 结果;
    for (const auto& f:读.读(P).入向字段组) {
        if (f.字段节点!=组键(组织键::来源)) continue;
        const auto n=std::ranges::count(登记,基础字段内容{f.所属节点});
        if (!n) continue;
        const auto e=读字段表达需求(读,f.所属节点);
        if (交往原消息(e)) continue;
        const auto* d=std::get_if<正式表达服务需求内容>(&e.表达对象);
        组织要求(n==1 && d && e.来源关联.触发需求节点==P);
        if (d->原任务!=T || d->服务对象!=H) continue;
        组织要求(!结果);
        结果=f.所属节点;
    }
    return 结果;
}

新字段表达需求发布结果 发表正式表达(const 正式表达需求& 定义,
    std::span<const 基础联合节点快照> 保护,const 基础只读预期& 预期,
    const 新方向询问关联* 方向=nullptr) {
    if (std::holds_alternative<正式表达名称方向>(定义.表达对象) && !方向) return {};
    if (方向 && !std::holds_alternative<正式表达名称方向>(定义.表达对象)
        && !std::holds_alternative<正式表达信息字段>(定义.表达对象)) return {};
    using S=新字段表达需求发布状态;
    if (!是字段表达需求定义(定义)) return {};
    std::optional<稳定编码> 已发表;
    try {
        std::lock_guard 锁(新语言互斥);
        const auto 登记根=组键(组织键::登记根);
        const auto 登记字段=组键(组织键::字段表达需求登记);
        if (!有效(登记根) || !有效(登记字段)) return {S::前提已变化,{}};
        组织读取现场 现场;
        std::optional<稳定编码> 已有;
        const auto 补问=*定义.来源关联.触发需求节点;
        if (方向) {
            std::vector<稳定编码> 节点;
            for (const auto& n:保护) 节点.push_back(n.结构.节点.编码);
            std::sort(节点.begin(),节点.end());
            节点.erase(std::unique(节点.begin(),节点.end()),节点.end());
            auto 批=全局基础数据集.查询节点组完整结构(节点);
            using B=基础结构操作状态;
            if (批.状态==B::资源失败) return {S::资源失败,{}};
            if (批.状态==B::节点不存在 || 批.状态==B::引用不存在) return {S::前提已变化,{}};
            组织要求(批.状态==B::已完成 && 批.节点组.size()==节点.size());
            for (auto& 项:批.节点组) {
                if (!项.快照) return {S::前提已变化,{}};
                const auto id=项.快照->结构.节点.编码;
                组织要求(现场.快照.emplace(id,std::move(*项.快照)).second);
            }
        }
        const auto 登记=现场.字段(登记根,组织键::字段表达需求登记);
        if (std::holds_alternative<正式表达名称方向>(定义.表达对象))
        {
            const auto 问=查学习表达登记(现场,定义,登记);
            if (!问.可发问() && !问.表达需求) return {S::来源冲突,{}};
            已有=问.表达需求;
        }
        else if (const auto 原消息=交往原消息(定义)) {
            // 一次来话不因重排、重读或父任务重建而重复表达。
            for (const auto& 项:登记) {
                const auto id=std::get<稳定编码>(项);
                const auto e=读字段表达需求(现场,id);
                const auto a=交往原消息(e);
                if (a!=原消息) continue;
                组织要求(!已有);
                已有=id;
            }
        }
        else if (const auto* d=std::get_if<正式表达服务需求内容>(&定义.表达对象))
            已有=查服务需求表达(现场,d->原任务,补问,d->服务对象);
        else if (const auto* 反馈=std::get_if<正式表达外部服务结果>(&定义.表达对象))
            已有=查原服务反馈(现场,反馈->服务任务,补问,反馈->原需求);
        else for (const auto& 项 : 现场.读(补问).入向字段组) {
            if (项.字段节点!=组键(组织键::来源)
                || std::ranges::find(登记,基础字段内容{项.所属节点})==登记.end()) continue;
            组织要求(!已有);
            已有=项.所属节点;
        }
        if (方向) {
            // 只认同一次原子发表。没有本次关联的已有 E 不得补挂。
            const auto& 组=现场.读(方向->执行).结构.字段组;
            const auto i=std::ranges::find(组,方向->结果字段,[](const auto& f){return f.字段节点;});
            if (i!=组.end()) {
                if (!已有 || i->内容!=基础字段内容{*已有}
                    || std::count_if(组.begin(),组.end(),[&](const auto& f){return f.字段节点==方向->结果字段;})!=1)
                    return {S::来源冲突,{}};
            } else if (已有) return {S::来源冲突,{}};
        }
        if (已有) {
            if (读字段表达需求(现场,*已有)!=定义) return {S::来源冲突,{}};
            return {S::已复用,已有};
        }

        for (const auto& n:保护)
            if (!同采用联合(现场.读(n.结构.节点.编码),n)) return {S::前提已变化,{}};
        组织写入现场 写入;
        const auto 记录=写入.节点(字段表达需求记录类型,0);
        写入.子(记录,组织键::定义,写入.写(定义));
        写入.引用(记录,组织键::来源,补问);
        写入.请求.追加字段组.push_back({登记根,登记字段,基础组内节点引用{记录}});
        if (方向) 写入.请求.追加字段组.push_back({方向->执行,方向->结果字段,基础组内节点引用{记录}});
        写入.保护(现场);
        写入.请求.只读预期=预期;
        const auto 发表=全局基础数据集.原子追加节点组(写入.请求);
        using P=基础节点组追加状态;
        if (发表.状态==P::预期不符) return {S::前提已变化,{}};
        if (发表.状态==P::资源失败) return {S::资源失败,{}};
        if (方向 && (发表.状态==P::节点不存在 || 发表.状态==P::引用不存在)) return {S::前提已变化,{}};
        组织要求(发表.状态==P::已完成 && 发表.新节点组.size()==写入.请求.新节点组.size());
        const auto 节点=发表.新节点组[记录];
        if (方向) 已发表=节点;
        组织读取现场 读回;
        const auto 最终登记=读回.字段(登记根,组织键::字段表达需求登记);
        组织要求(std::ranges::count(最终登记,基础字段内容{节点})==1 && 读字段表达需求(读回,节点)==定义);
        return {S::已建立,节点};
    } catch (const std::bad_alloc&) {
        return {S::资源失败,已发表};
    } catch (const std::length_error&) {
        return {S::资源失败,已发表};
    }
}

} // namespace

新字段表达需求发布结果 新_语言类::建立或取得交往表达(const 正式表达需求& e,
    std::span<const 基础联合节点快照> 保护,const 基础只读预期& 预期) {
    if (!交往原消息(e) || 保护.empty() || 预期.字段集合组.empty()) return {};
    return 发表正式表达(e,保护,预期);
}
std::optional<新招呼种类> 新_语言类::解释交往文面(const std::string& 原文) const {
    std::optional<新招呼种类> 唯一;
    const auto 组=查询适用表达组织知识({新表达用途::招呼,1});
    for (const auto& k:组.候选组) {
        const auto& d=k.定义;
        if (std::ranges::find(d.零槽文面,原文)==d.零槽文面.end()) continue;
        const auto& 项=d.句型展开.内容项组.front();
        const auto* g=std::get_if<新招呼含义单元>(&项.内容);
        组织要求(g && d.句型展开.根 && d.句型展开.根->内容引用==项.编号);
        if (唯一 && *唯一!=g->种类) return {};
        唯一=g->种类;
    }
    return 唯一;
}

新字段表达需求发布结果 新_语言类::建立或取得字段表达需求(const 正式表达需求& 定义,
    std::span<const 基础联合节点快照> 保护,const 基础只读预期& 预期,const 新方向询问关联* 关联) {
    const auto* f=std::get_if<正式表达信息字段>(&定义.表达对象);
    if (!f || f->角色!=正式表达字段角色::载荷栏) return {};
    return 发表正式表达(定义,保护,预期,关联);
}

bool 新_语言类::核名称方向表达定义(const 正式表达需求& e) noexcept {
    const auto* x=std::get_if<正式表达名称方向>(&e.表达对象);
    const auto& p=e.成文参数;
    const auto& s=e.来源关联;
    if (!x || e.表达用途!=新表达用途::疑问 || !s.触发需求节点 || !s.触发方法节点 || s.动作来源
        || e.说话者.类别!=新指称类别::存在 || e.受话者.类别!=新指称类别::存在
        || e.说话者.节点==e.受话者.节点
        || (!x->求句义() && x->词条==x->比较概念) || x->原消息==x->采用含义 || x->原任务==*s.触发需求节点)
        return false;
    for (const auto id : {*s.触发需求节点,*s.触发方法节点,e.说话者.节点,e.受话者.节点,
            p.语言节点,p.交互窗口,p.交互作用域,x->原任务,x->求句义() ? x->采用含义 : x->词条,
            x->原消息,x->采用含义,x->内部场景,x->方向类型})
        if (!有效(id)) return false;
    if (x->限本次 && !x->用词序()) return false;
    if (x->用词序()) return !有效(x->左方) && !有效(x->参照) && !有效(x->比较类型) && !有效(x->单位);
    return 有效(x->比较概念) && 有效(x->左方) && 有效(x->参照) && 有效(x->比较类型) && 有效(x->单位);
}

新询问学习决策 新_语言类::读取学习询问(const 正式表达需求& e) const {
    if (!核名称方向表达定义(e)) return {};
    std::lock_guard 锁(新语言互斥);
    if (!有效(组键(组织键::登记根)) || !有效(组键(组织键::字段表达需求登记))) return {};
    组织读取现场 读;
    return 查学习表达登记(读,e,读.字段(组键(组织键::登记根),组织键::字段表达需求登记));
}

新字段表达需求发布结果 新_语言类::建立或取得名称方向询问(const 新方向询问关联& 关联,const 正式表达需求& e,
    std::span<const 基础联合节点快照> 保护,const 基础只读预期& 预期) {
    if (!核名称方向表达定义(e) || 预期.字段集合组.empty()) return {};
    const auto& x=std::get<正式表达名称方向>(e.表达对象);
    const auto 有据=[&](稳定编码 id) {
        return std::ranges::any_of(保护,[&](const auto& n){return n.结构.节点.编码==id;});
    };
    if (!x.用词序() && !有据(x.比较概念)) return {};
    for (const auto id : {*e.来源关联.触发需求节点,x.原任务,x.求句义() ? x.采用含义 : x.词条,x.采用含义,关联.执行})
        if (!有据(id)) return {};
    return 发表正式表达(e,保护,预期,&关联);
}

std::optional<稳定编码> 新_语言类::查询服务反馈(稳定编码 T,稳定编码 P,稳定编码 D) const {
    if (!有效(T) || !有效(P) || !有效(D)) return {};
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    return 查原服务反馈(读,T,P,D);
}

新字段表达需求发布结果 新_语言类::建立或取得服务反馈(const 正式表达需求& 定义,
    std::span<const 基础联合节点快照> 保护,const 基础只读预期& 预期) {
    if (!std::holds_alternative<正式表达外部服务结果>(定义.表达对象) || 保护.empty() || 预期.字段集合组.empty()) return {};
    return 发表正式表达(定义,保护,预期);
}

新字段表达需求发布结果 新_语言类::建立或取得服务需求表达(const 正式表达需求& 定义,
    std::span<const 基础联合节点快照> 保护,const 基础只读预期& 预期) {
    if (!std::holds_alternative<正式表达服务需求内容>(定义.表达对象)
        || 保护.empty() || 预期.字段集合组.empty()) return {};
    return 发表正式表达(定义,保护,预期);
}

std::optional<稳定编码> 新_语言类::查询服务需求表达(稳定编码 T,稳定编码 P,稳定编码 H) const {
    std::lock_guard 锁(新语言互斥);
    if (!有效(T) || !有效(P) || !有效(H) || !有效(组键(组织键::登记根))) return {};
    组织读取现场 读;
    return 查服务需求表达(读,T,P,H);
}

namespace {
bool 对应双栏定位(const 正式表达需求& 定义,const 新主动双栏定位& p) {
    if (!是字段表达需求定义(定义) || !std::holds_alternative<正式表达信息字段>(定义.表达对象)) return false;
    const auto& f=std::get<正式表达信息字段>(定义.表达对象);
    const auto Q=*定义.来源关联.触发需求节点;
    const auto 栏=f.定位.正式内容路径.front();
    return f.角色==正式表达字段角色::目标栏 && f.定位.信息节点==p.被问需求
        && ((Q==p.存在补问 && 栏==p.存在字段) || (Q==p.类型补问 && 栏==p.类型字段));
}

std::optional<稳定编码> 查双栏登记(组织读取现场& 读,const 新主动双栏定位& p) {
    for (auto k:{p.内容父任务,p.内容父需求,p.被问需求,p.需求主体,p.存在补问,p.类型补问,p.存在字段,p.类型字段})
        组织要求(有效(k));
    组织要求(p.存在补问!=p.类型补问 && p.存在字段!=p.类型字段);
    const auto 全部=读.字段(组键(组织键::登记根),组织键::字段表达需求登记);
    std::set<稳定编码> 登记;
    std::optional<稳定编码> 结果;
    for (const auto& 项:全部) {
        const auto E=std::get<稳定编码>(项);
        组织要求(登记.insert(E).second && 读.整数(E,组织键::类型)==字段表达需求记录类型);
        const auto Q=读.引用(E,组织键::来源);
        if (Q!=p.存在补问 && Q!=p.类型补问) continue;
        组织要求(!结果 && 对应双栏定位(读字段表达需求(读,E),p));
        结果=E;
    }
    std::optional<稳定编码> 反查;
    for (auto Q:{p.存在补问,p.类型补问}) {
        for (const auto& 项:读.读(Q).入向字段组) {
            if (项.字段节点!=组键(组织键::来源)) continue;
            const auto 类型=读.字段(项.所属节点,组织键::类型);
            if (类型.size()!=1 || !std::holds_alternative<基础值>(类型.front())) continue;
            const auto* 码=std::get_if<std::int64_t>(&std::get<基础值>(类型.front()).材料);
            if (!码 || *码!=字段表达需求记录类型) continue;
            组织要求(!反查 && 登记.contains(项.所属节点) && 读.引用(项.所属节点,组织键::来源)==Q);
            反查=项.所属节点;
        }
    }
    组织要求(反查==结果);
    return 结果;
}
}

std::optional<稳定编码> 新_语言类::读取双栏表达登记(const 新主动双栏定位& p) const {
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    return 查双栏登记(读,p);
}

新字段表达需求发布结果 新_语言类::建立或取得双栏表达需求(const 正式表达需求& 定义,
    const 新主动双栏定位& p,std::span<const 基础联合节点快照> 保护,const 基础只读预期& 预期,const 新方向询问关联* 关联) {
    using S=新字段表达需求发布状态;
    if (!对应双栏定位(定义,p) || 保护.empty() || 预期.节点组.empty()) return {};
    try {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        if (const auto 旧=查双栏登记(读,p)) {
        if (关联) {
            const auto& 组=读.读(关联->执行).结构.字段组;
            const auto 现有=std::ranges::find(组,关联->结果字段,[](const auto& f){return f.字段节点;});
            if (现有==组.end() || 现有->内容!=基础字段内容{*旧} || std::ranges::count_if(组,[&](const auto& 项){return 项.字段节点==关联->结果字段;})!=1) return {S::来源冲突,{}};
        }
            if (读字段表达需求(读,*旧)!=定义 || !读.字段(*旧,组织键::答案).empty())
                return {S::来源冲突,{}};
            return {S::已复用,旧};
        }
        for (const auto& n:保护)
            if (!同采用联合(读.读(n.结构.节点.编码),n)) return {S::前提已变化,{}};
        组织写入现场 写;
        const auto 记录=写.节点(字段表达需求记录类型,0);
        写.子(记录,组织键::定义,写.写(定义));
        写.引用(记录,组织键::来源,*定义.来源关联.触发需求节点);
        写.请求.追加字段组.push_back({组键(组织键::登记根),组键(组织键::字段表达需求登记),基础组内节点引用{记录}});
    if (关联) {
        const auto& 组=读.读(关联->执行).结构.字段组;
        if (std::ranges::any_of(组,[&](const auto& f){return f.字段节点==关联->结果字段;})) return {S::来源冲突,{}};
        写.请求.追加字段组.push_back({关联->执行,关联->结果字段,基础组内节点引用{记录}});
    }
        写.保护(读);
        写.请求.只读预期=预期;
        const auto r=全局基础数据集.原子追加节点组(写.请求);
        using P=基础节点组追加状态;
        if (r.状态==P::资源失败) return {S::资源失败,{}};
        if (r.状态==P::预期不符) return {S::前提已变化,{}};
        组织要求(r.状态==P::已完成 && r.新节点组.size()==写.请求.新节点组.size());
        const auto E=r.新节点组[记录];
        组织读取现场 回;
        组织要求(查双栏登记(回,p)==E && 读字段表达需求(回,E)==定义);
        return {S::已建立,E};
    } catch (const std::bad_alloc&) { return {S::资源失败,{}}; }
      catch (const std::length_error&) { return {S::资源失败,{}}; }
}

std::optional<正式表达需求> 新_语言类::读取正式表达需求(稳定编码 节点) const {
    std::lock_guard 锁(新语言互斥);
    if (!有效(节点) || !有效(组键(组织键::登记根))) return {};
    组织读取现场 现场;
    const auto 登记=现场.字段(组键(组织键::登记根),组织键::字段表达需求登记);
    const auto 次数=std::ranges::count(登记,基础字段内容{节点});
    if (次数==0) return {};
    组织要求(次数==1);
    return 读字段表达需求(现场,节点);
}

namespace {
const 新关系出现& 取原问根(const 新关系实例树& 网) {
    const auto 根=std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    组织要求(根!=网.内容项组.end());
    return *根;
}

bool 原问单选映射合法(const 新关系实例树& 网,std::span<const 新提问单选绑定> 单选) {
    const auto* 根=std::get_if<新内容算子>(&取原问根(网).内容);
    if (!根 || 根->确认范围!=新确认范围::单项选择) return 单选.empty();
    if (单选.size()!=根->内容引用组.size() || 单选.size()<2) return false;
    std::set<std::int64_t> 内容编号;
    std::set<decltype(新类型化表达值::准确值)> 成员组;
    const auto& 首=单选.front().成员;
    if (!有效(首.类型)) return false;
    for (const auto& 绑定:单选) {
        const auto& v=绑定.成员;
        if (v.类型!=首.类型 || v.准确值.index()!=首.准确值.index() || 有效(v.单位)
            || std::ranges::find(根->内容引用组,绑定.内容编号)==根->内容引用组.end()
            || !内容编号.insert(绑定.内容编号).second || !成员组.insert(v.准确值).second) return false;
        if (const auto* id=std::get_if<稳定编码>(&v.准确值)) {
            const auto i=std::ranges::find(网.内容项组,绑定.内容编号,&新关系出现::编号);
            if (!有效(*id) || i==网.内容项组.end()
                || std::ranges::count_if(i->角色映射,[&](const auto& r){
                    const auto* c=std::get_if<新绑定指称>(&r.指称);
                    return c && c->类别==新指称类别::概念 && c->节点==*id;
                })!=1) return false;
        } else if (!std::holds_alternative<std::int64_t>(v.准确值)) return false;
    }
    return true;
}

bool 方向原问映射核同(const 正式表达需求& e,const 新关系实例树& 网,
    std::span<const 新提问单选绑定> 选项) {
    if (std::holds_alternative<正式表达名称方向>(e.表达对象))
        return 核名称问项映射(e,网,选项);
    return 原问单选映射合法(网,选项);
}

std::vector<新正式提问单选项> 读原问单选(组织读取现场& 读,稳定编码 E,稳定编码 原网,
    const 新关系实例树& 网) {
    std::vector<新正式提问单选项> 结果;
    std::vector<新提问单选绑定> 映射;
    for (const auto& 引用:读.字段(E,组织键::单选选项)) {
        const auto 项=std::get<稳定编码>(引用);
        组织要求(读.读(项).结构.字段组.size()==4 && 读.整数(项,组织键::类型)==0
            && 读.引用(项,组织键::引用)==原网);
        std::set<稳定编码> 路径;
        auto 值=组织读值<新类型化表达值>(读,读.引用(项,组织键::值),路径);
        映射.push_back({读.整数(项,组织键::序号),std::move(值)});
        结果.push_back({项,映射.back()});
    }
    组织要求(方向原问映射核同(读字段表达需求(读,E),网,映射));
    return 结果;
}

std::optional<稳定编码> 读答复选中项(组织读取现场& 读,稳定编码 A) {
    const auto 字段=读.字段(A,组织键::选中选项);
    if (字段.empty()) return {};
    组织要求(字段.size()==1);
    return std::get<稳定编码>(字段.front());
}

// 核对从原填项问中仅替换一个带单位待求值形成的期望答复。
bool 期望取值答复一致(const 新关系实例树& 原问,const 新关系实例树& 答网,
    const 正式表达需求& 表达) {
    const auto& 问项=取原问根(原问);
    const auto* 问=std::get_if<新内容算子>(&问项.内容);
    if (!问 || 问->态度种类!=新态度种类::询问 || 问->确认范围!=新确认范围::填项内容
        || 问->内容引用组.size()!=1) return true;
    const auto 找=[&](std::int64_t 编号) -> const 新关系出现& {
        return *std::ranges::find(原问.内容项组,编号,&新关系出现::编号);
    };
    const auto& 期望项=找(问->内容引用组.front());
    const auto* 期望=std::get_if<新内容算子>(&期望项.内容);
    if (!期望 || 期望->态度种类!=新态度种类::期望 || 期望->内容引用组.size()!=1) return true;
    const auto& 取值项=找(期望->内容引用组.front());
    const auto* 原关系=std::get_if<新定义关系实例>(&取值项.内容);
    if (!原关系) return true;

    const auto 定义=关系概念类{}.读取首批特征取值身份();
    if (定义.状态==统一关系状态::资源失败) throw std::bad_alloc{};
    if (!定义.身份 || 原关系->定义!=*定义.身份) return false;
    const auto 参数=读取特征取值外参(*原关系);
    if (!参数 || !有效(参数->值->待求单位) || 原问.根.has_value()==false || 原问.内容项组.size()!=3
        || 答网.根.has_value()==false || 答网.内容项组.size()!=2
        || 答网.根.value()!=新关系根定位{{},新表达用途::陈述,期望项.编号}) return false;
    const auto* 待求=std::get_if<新疑问代词实例>(&参数->值->取值);
    const auto 有角色=[](const 新内容算子& 项,std::string_view 名称,const 新绑定指称& 指称) {
        const auto 角色=std::ranges::find(项.角色组,名称,&新含义具名角色::名称);
        return 角色!=项.角色组.end() && 角色->指称==新表达指称{指称};
    };
    if (!待求 || 待求->待求类型概念!=参数->类型->节点 || 待求->询问内容!=问项.编号
        || 问->角色组.size()!=2 || !有角色(*问,"询问者",表达.说话者) || !有角色(*问,"受询者",表达.受话者)
        || 期望->角色组.size()!=1 || 期望->角色组.front().名称!="持有者"
        || !问->共享角色映射.empty() || !问项.角色映射.empty()) return false;

    const auto& 答期望=取原问根(答网);
    const auto 答取值=std::ranges::find(答网.内容项组,取值项.编号,&新关系出现::编号);
    if (答期望.内容!=期望项.内容 || 答期望.角色映射!=期望项.角色映射
        || 答取值==答网.内容项组.end() || 答取值->角色映射!=取值项.角色映射) return false;
    const auto* 答关系=std::get_if<新定义关系实例>(&答取值->内容);
    const auto 答参数=答关系 ? 读取特征取值外参(*答关系) : std::nullopt;
    const auto* 值=答参数 ? std::get_if<新类型化表达值>(&答参数->值->取值) : nullptr;
    if (!值 || 值->类型!=参数->类型->节点 || 值->单位!=参数->值->待求单位
        || !std::holds_alternative<std::int64_t>(值->准确值)) return false;
    auto 预期=*原关系;
    预期.参数组.back().取值=*值;
    预期.参数组.back().待求单位={};
    return *答关系==预期;
}

bool 是本人需求答网(const 新关系实例树&,稳定编码);
bool 完整双栏答网(const 新关系实例树& 网,稳定编码 说话者);
bool 答复所求投影一致(组织读取现场& 读,稳定编码 E,std::span<const 新正式提问单选项> 单选,
    std::optional<稳定编码> 选中项,const 新关系实例树& 原问,const 新关系实例树& 答网) {
    if (单选.empty()) {
        if (选中项) return false;
        const auto 定义=读字段表达需求(读,E);
        if (const auto* n=std::get_if<正式表达名称方向>(&定义.表达对象); n && n->求句义())
            return 核名称填项原问(原问,定义) && 方向答语内部::完整说明(答网);
        if (const auto* n=std::get_if<正式表达名称方向>(&定义.表达对象); n && n->首次名称())
            return 核名称填项原问(原问,定义) && 读取同义答复概念(答网,定义).has_value();
        if (std::holds_alternative<正式表达服务需求内容>(定义.表达对象))
            return 服务需求原问核同(原问,定义) && 是本人需求答网(答网,定义.受话者.节点);
        const auto* 字段=std::get_if<正式表达信息字段>(&定义.表达对象);
        if (字段 && 字段->角色==正式表达字段角色::目标栏) {
            const auto p=读取双栏原问所求(原问);
            return p && p->询问者==定义.说话者.节点 && p->受询者==定义.受话者.节点
                && p->目标存在.待求类型概念!=p->目标特征类型.待求类型概念
                && 完整双栏答网(答网,p->受询者);
        }
        return 期望取值答复一致(原问,答网,定义);
    }
    if (!选中项 || 答网.内容项组.size()!=1) return false;
    const auto 对应=std::ranges::find(单选,*选中项,&新正式提问单选项::节点);
    if (对应==单选.end()) return false;
    const auto 表达=读字段表达需求(读,E);
    if (std::holds_alternative<正式表达名称方向>(表达.表达对象))
        return 方向答网核同(表达,原问,对应->绑定,答网);
    const auto* 字段=std::get_if<正式表达信息字段>(&表达.表达对象);
    const auto& 项=取原问根(答网);
    const auto* 陈述=std::get_if<新静态含义单元>(&项.内容);
    if (!字段 || 字段->定位.正式内容路径.size()!=1 || !陈述 || 陈述->时间 || 陈述->范围
        || !项.角色映射.empty()) return false;
    const auto* 主体=std::get_if<新绑定指称>(&陈述->主体);
    const auto* 谓项=std::get_if<新特征值谓项>(&陈述->谓项);
    if (!主体 || 主体->类别!=新指称类别::需求 || 主体->节点!=字段->定位.信息节点
        || !谓项 || 谓项->统一关系) return false;
    const auto* 类型=std::get_if<新绑定指称>(&谓项->特征类型);
    const auto* 值=std::get_if<新类型化表达值>(&谓项->值);
    return 类型 && 类型->类别==新指称类别::特征类型 && 类型->节点==字段->定位.正式内容路径.front()
        && 值 && *值==对应->绑定.成员;
}
} // namespace

std::optional<新关系实例树> 新_语言类::读取提问原含义(稳定编码 E,
    std::vector<基础联合节点快照>& 完整保护,std::vector<新正式提问单选项>* 单选) const {
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    if (!有效(E) || !有效(组键(组织键::登记根))) return {};
    const auto 登记=读.字段(组键(组织键::登记根),组织键::字段表达需求登记);
    if (std::ranges::find(登记,基础字段内容{E})==登记.end()) return {};
    const auto 含义=读.字段(E,组织键::关系实例树);
    if (含义.empty()) return {};
    组织要求(含义.size()==1);
    读.展开值引用=false;
    const auto 节点=std::get<稳定编码>(含义.front());
    std::set<稳定编码> 路径;
    auto 网=组织读值<新关系实例树>(读,节点,路径);
    核验关系实例树结构(网);
    组织要求(网.所属语言场景 && 网.根.value().表达用途==新表达用途::疑问);
    auto 选项=读原问单选(读,E,节点,网);
    if (单选) *单选=std::move(选项);
    网.身份=节点;
    完整保护=读.保护();
    return 网;
}

基础节点组追加状态 新_语言类::保存提问原含义(稳定编码 E,const 新关系实例树& 网,
    std::span<const 基础联合节点快照> 取材保护,std::span<const 新提问单选绑定> 单选) {
    using S=基础节点组追加状态;
    if (!有效(E) || !网.所属语言场景 || 网.身份 || 取材保护.empty()) return S::入口拒绝;
    核验关系实例树结构(网);
    if (网.根.value().表达用途!=新表达用途::疑问) return S::入口拒绝;
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    const auto 登记=读.字段(组键(组织键::登记根),组织键::字段表达需求登记);
    if (std::ranges::find(登记,基础字段内容{E})==登记.end()) return S::预期不符;
    const auto 定义=读字段表达需求(读,E);
    if (定义.表达用途!=新表达用途::疑问 || !方向原问映射核同(定义,网,单选)) return S::入口拒绝;
    if (std::holds_alternative<正式表达服务需求内容>(定义.表达对象)
        && !服务需求原问核同(网,定义)) return S::入口拒绝;
    const auto 旧网=读.字段(E,组织键::关系实例树);
    if (!旧网.empty()) {
        组织要求(旧网.size()==1);
        std::set<稳定编码> 路径;
        读.展开值引用=false;
        const auto 原网节点=std::get<稳定编码>(旧网.front());
        const auto 原网=组织读值<新关系实例树>(读,原网节点,路径);
        if (原网!=网) return S::预期不符;
        const auto 已存=读原问单选(读,E,原网节点,原网);
        if (已存.size()!=单选.size()) return S::预期不符;
        for (const auto& 选项:已存)
            if (std::ranges::find(单选,选项.绑定)==单选.end()) return S::预期不符;
        return S::已完成;
    }
    for (const auto& 快照:取材保护) {
        const auto& 当前=读.读(快照.结构.节点.编码);
        if (当前.结构.节点!=快照.结构.节点 || 当前.结构.字段组!=快照.结构.字段组
            || 当前.入向字段组!=快照.入向字段组 || 当前.入向外部关系组!=快照.入向外部关系组
            || 当前.出向外部关系组!=快照.出向外部关系组) return S::预期不符;
    }
    组织写入现场 写;
    const auto 节点=写.写(网);
    写.请求.追加字段组.push_back({E,组键(组织键::关系实例树),基础组内节点引用{节点}});
    for (const auto& 绑定:单选) {
        const auto 项=写.节点(0,绑定.内容编号);
        写.子(项,组织键::引用,节点);
        写.子(项,组织键::值,写.写(绑定.成员));
        写.请求.追加字段组.push_back({E,组键(组织键::单选选项),基础组内节点引用{项}});
    }
    写.保护(读);
    return 全局基础数据集.原子追加节点组(写.请求).状态;
}

新表达组织知识信息 新_语言类::建立或取得表达组织知识(const 新表达组织知识定义& 输入,稳定编码 来源结构){
    auto d=输入;std::sort(d.句型展开.内容项组.begin(),d.句型展开.内容项组.end(),[](const auto& a,const auto& b){return a.编号<b.编号;});
    std::lock_guard lock(新语言互斥);组织读取现场 r;
    组织要求(有效(来源结构)==(d.适用类型.用途!=新表达用途::招呼));
    if(有效(来源结构)){
        auto compiled=读结构取材(r,来源结构,d);
        if(d.取材对应.empty() || d.句型展开.根) 组织要求(compiled==d);
        d=std::move(compiled);
    }
    核验组织定义(d);
    const auto all=读全部组织知识(r);
    for(const auto& i:all)if(i.目标句型==来源结构 && i.定义==d)return i;
    组织写入现场 w;const auto root=w.节点(100,0);
    if(有效(来源结构)){
        w.引用(root,组织键::引用,来源结构);
        if(!d.取材对应.empty())w.子(root,组织键::定义,w.写(句型取材记录{d}));
    }else w.子(root,组织键::定义,w.写(d));
    w.请求.追加字段组.push_back({组键(组织键::登记根),组键(组织键::知识登记),基础组内节点引用{root}});
    w.保护(r);const auto p=全局基础数据集.原子追加节点组(w.请求);
    组织要求(p.状态==基础节点组追加状态::已完成&&p.新节点组.size()==w.请求.新节点组.size());
    组织读取现场 back;auto out=读组织知识(back,p.新节点组[root]);组织要求(out.目标句型==来源结构 && out.定义==d);return out;
}
新表达组织知识候选 新_语言类::查询适用表达组织知识(const 新表达需求类型& t) const {
    std::lock_guard lock(新语言互斥);组织读取现场 r;新表达组织知识候选 out;
    for(auto& i:读全部组织知识(r))if(i.定义.适用类型==t)out.候选组.push_back(std::move(i));out.完整保护=r.保护();return out;
}
新表达组织知识信息 新_语言类::读取表达组织知识(稳定编码 id) const {
    std::lock_guard lock(新语言互斥);组织读取现场 r;const auto all=读全部组织知识(r);
    for(const auto& i:all)if(i.节点==id)return i;throw std::logic_error("组织知识不在语言owner完整登记内");
}
std::optional<新出站具体表达信息> 新_语言类::读取出站具体表达(稳定编码 key,
    std::vector<基础联合节点快照>* 保护) const {
    if (保护) 保护->clear();
    std::lock_guard lock(新语言互斥);组织读取现场 r;
    auto v=读出站(r,key);
    if (v && 保护) *保护=r.保护();
    return v;
}
namespace {
// 值陈述与自我写入信息共用的值形状核验（值种类与载荷一一对应）。
void 核值形状(新值陈述值种类 k,const std::optional<std::string>& 准确整数,const std::optional<std::string>& 下界,
    const std::optional<std::string>& 上界,const std::optional<稳定编码>& 单位,const std::optional<稳定编码>& 特征概念,
    const std::optional<新语言知识特征方向>& 方向){
    using K=新值陈述值种类;
    const bool 整数=准确整数.has_value(),区间=下界||上界;
    switch(k){
    case K::准确整数:组织要求(整数&&!区间&&!方向&&!特征概念);break;
    case K::整数闭区间:组织要求(!整数&&下界&&上界&&!方向&&!特征概念);break;
    case K::变化方向:组织要求(!整数&&!区间&&方向&&!特征概念&&!单位);break;
    case K::特征概念条件:组织要求(!整数&&!区间&&!方向&&特征概念&&!单位);break;
    case K::待求:组织要求(!整数&&!区间&&!方向&&!特征概念&&!单位);break;
    default:组织要求(false);
    }
}
void 核接收场景信息(const 新接收场景信息& v){
    组织要求(有效(v.来源消息)&&有效(v.来源场景)&&有效(v.交互场景)&&有效(v.说话者)
        &&v.原文起点>=0&&v.原文起点<v.原文终点&&(!v.主体存在||!v.主体概念));
    if(v.种类==新接收场景信息种类::明确整数短答){
        组织要求(v.回复传输 && 有效(v.回复传输->关联问题) && 有效(v.回复传输->输出消息)
            && 有效(v.回复传输->实际发送) && v.时刻>0 && v.值种类==新值陈述值种类::准确整数
            && v.单位 && 有效(*v.单位) && !v.主体存在 && !v.主体概念 && !v.特征类型
            && !v.招呼操作 && !v.目标存在);
        核值形状(*v.值种类,v.准确整数,v.区间下界,v.区间上界,v.单位,v.特征概念,v.方向);
        return;
    }
    组织要求(!v.回复传输);
    if(v.种类==新接收场景信息种类::招呼){
        组织要求(v.招呼操作&&新语言含义操作是招呼(*v.招呼操作)&&!v.值种类&&!v.主体存在&&!v.主体概念&&!v.特征类型
            &&!v.准确整数&&!v.区间下界&&!v.区间上界&&!v.单位&&!v.特征概念&&!v.方向&&!v.目标存在);
        return;
    }
    if(v.种类==新接收场景信息种类::需求信息){
        // R121：需求主体、目标存在、目标特征类型能确定的记、不能确定的记未知；记了的须为有效身份。
        组织要求(!v.招呼操作&&!v.主体概念&&(!v.主体存在||有效(*v.主体存在))&&(!v.目标存在||有效(*v.目标存在))
            &&(!v.特征类型||有效(*v.特征类型))&&v.时刻>0);
        if(v.值种类){组织要求(*v.值种类!=新值陈述值种类::待求);核值形状(*v.值种类,v.准确整数,v.区间下界,v.区间上界,v.单位,v.特征概念,v.方向);}
        else 组织要求(!v.准确整数&&!v.区间下界&&!v.区间上界&&!v.单位&&!v.特征概念&&!v.方向);
        return;
    }
    组织要求(v.种类==新接收场景信息种类::值陈述&&!v.招呼操作&&v.值种类&&v.特征类型&&!v.目标存在);
    核值形状(*v.值种类,v.准确整数,v.区间下界,v.区间上界,v.单位,v.特征概念,v.方向);
}
void 核自我写入信息(const 新自我写入语言信息& v){
    组织要求(有效(v.写入来源)&&有效(v.来源场景)&&有效(v.自我)&&有效(v.主体存在)&&有效(v.特征类型)
        &&v.时刻>0&&v.值种类!=新值陈述值种类::待求);
    核值形状(v.值种类,v.准确整数,v.区间下界,v.区间上界,v.单位,v.特征概念,v.方向);
}
void 核问题定义(const 新语言问题定义& v){
    组织要求(有效(v.出站来源场景)&&有效(v.出站来源)&&有效(v.交互场景)&&有效(v.交互者)&&v.提问时刻>0);
    if(v.被问种类==新问题被问种类::场景期望值){
        组织要求(v.场景需求==v.出站来源 && !有效(v.被认知需求) && 有效(v.主体)
            &&有效(v.被问栏) && !v.分界目标 && !v.整数短答规格);
        return;
    }
    组织要求(!v.场景需求);
    if(v.被问种类==新问题被问种类::整条需求确认){
        组织要求(有效(v.被认知需求)&&有效(v.主体)&&有效(v.被问栏)
            &&v.被认知需求!=v.出站来源&&!v.分界目标&&!v.整数短答规格);
        return;
    }
    if(v.被问种类==新问题被问种类::原文分界){
        组织要求(v.分界目标&&!v.整数短答规格&&!有效(v.被认知需求)&&!有效(v.主体)&&!有效(v.被问栏));
        const auto& 目标=*v.分界目标;
        组织要求(目标.范围==v.出站来源&&有效(目标.特征类型)&&有效(目标.外设场景)
            &&有效(目标.外设窗口)&&!目标.公开会话.empty()&&!目标.对话框.empty());
        return;
    }
    组织要求(!v.分界目标&&有效(v.被认知需求)&&有效(v.主体)&&有效(v.被问栏)
        &&(v.被问种类==新问题被问种类::载荷栏||v.被问种类==新问题被问种类::目标栏));
    if(v.整数短答规格)
        组织要求(v.被问种类==新问题被问种类::载荷栏&&有效(v.整数短答规格->被问字段)
            &&有效(v.整数短答规格->单位));
}
新值陈述信息 读场景信息(组织读取现场& r,稳定编码 id){
    组织要求(r.整数(id,组织键::类型)==102);
    std::set<稳定编码> path;
    auto v=组织读值<新接收场景信息>(r,r.引用(id,组织键::定义),path);
    核接收场景信息(v);
    组织要求(r.引用(id,组织键::来源)==v.来源消息&&r.引用(id,组织键::场景)==v.来源场景);
    const auto 主体=r.字段(id,组织键::场景需求主体);
    if(主体.empty())return {id,std::move(v)};
    组织要求(主体.size()==1&&v.种类==新接收场景信息种类::需求信息
        &&v.主体存在==std::optional{v.说话者}&&!v.值种类
        &&std::get<稳定编码>(主体.front())==v.说话者);
    新说话者调整需求依据 依据{
        r.引用(id,组织键::场景需求内部场景),r.引用(id,组织键::原消息角色依据),
        r.引用(id,组织键::场景需求解释),r.引用(id,组织键::场景需求特征概念)};
    组织要求(!v.特征类型 || v.特征类型==依据.目标特征概念);
    const auto 答复=r.字段(id,组织键::场景期望值答复);
    组织要求(答复.size()<=1);
    return {id,std::move(v),依据,答复.empty()?std::nullopt:std::optional{std::get<稳定编码>(答复.front())}};
}
std::vector<新值陈述信息> 读全部场景信息(组织读取现场& r){
    组织要求(有效(组键(组织键::登记根)));
    for(auto k:组织句柄)r.读(k);
    std::vector<新值陈述信息> out;
    std::set<稳定编码> 节点,来源;
    for(const auto& f:r.字段(组键(组织键::登记根),组织键::场景信息登记)){
        const auto id=std::get<稳定编码>(f);
        组织要求(节点.insert(id).second);
        auto 信息=读场景信息(r,id);
        组织要求(来源.insert(信息.内容.来源消息).second);
        out.push_back(std::move(信息));
    }
    return out;
}
struct 自我写入记录 final { 稳定编码 节点{}; 新自我写入语言信息 内容; };
std::vector<自我写入记录> 读全部自我写入(组织读取现场& r){
    组织要求(有效(组键(组织键::登记根)));
    for(auto k:组织句柄)r.读(k);
    std::vector<自我写入记录> out;std::set<稳定编码> unique;
    for(const auto& f:r.字段(组键(组织键::登记根),组织键::自我写入登记)){
        const auto id=std::get<稳定编码>(f);组织要求(unique.insert(id).second&&r.整数(id,组织键::类型)==105);
        std::set<稳定编码> path;
        auto v=组织读值<新自我写入语言信息>(r,r.引用(id,组织键::定义),path);核自我写入信息(v);
        组织要求(r.引用(id,组织键::来源)==v.写入来源&&r.引用(id,组织键::场景)==v.来源场景);
        组织要求(std::none_of(out.begin(),out.end(),[&](const auto& x){return x.内容.写入来源==v.写入来源;}));
        out.push_back({id,std::move(v)});
    }
    return out;
}
bool 明确整数短答与问题一致(const 新语言问题信息& q,const 新接收场景信息& v){
    const auto& 定义=q.定义;
    if(v.种类!=新接收场景信息种类::明确整数短答 || !v.回复传输 || !v.准确整数
        || v.回复传输->关联问题!=q.问题节点 || 定义.被问种类!=新问题被问种类::载荷栏
        || !定义.整数短答规格 || v.单位!=定义.整数短答规格->单位 || v.交互场景!=定义.交互场景
        || v.说话者!=定义.交互者 || v.时刻<=定义.提问时刻)
        return false;
    const auto& 文=*v.准确整数;
    std::int64_t 数值=0;
    const auto 解析=std::from_chars(文.data(),文.data()+文.size(),数值);
    return 解析.ec==std::errc{} && 解析.ptr==文.data()+文.size();
}
// 问题根节点：类型103；场景＝出站来源场景，来源＝出站来源，定义＝被问结构；答案与答案来源成对追加，至多一次。
std::vector<新语言问题信息> 读全部问题(组织读取现场& r){
    组织要求(有效(组键(组织键::登记根)));
    for(auto k:组织句柄)r.读(k);
    std::set<稳定编码> 场景信息,自我写入;
    const auto 已存信息=读全部场景信息(r);
    std::map<稳定编码,const 新接收场景信息*> 短答;
    for(const auto& x:已存信息){
        if(x.内容.种类==新接收场景信息种类::明确整数短答)短答.emplace(x.陈述节点,&x.内容);
        else if(x.内容.种类==新接收场景信息种类::值陈述||x.内容.种类==新接收场景信息种类::需求信息)
            场景信息.insert(x.陈述节点);
    }
    for(const auto& x:读全部自我写入(r))自我写入.insert(x.节点);
    std::vector<新语言问题信息> out;std::set<稳定编码> unique;
    for(const auto& f:r.字段(组键(组织键::登记根),组织键::问题登记)){
        const auto id=std::get<稳定编码>(f);组织要求(unique.insert(id).second&&r.整数(id,组织键::类型)==103);
        std::set<稳定编码> path;
        新语言问题信息 q{id,组织读值<新语言问题定义>(r,r.引用(id,组织键::定义),path),std::nullopt};核问题定义(q.定义);
        组织要求(r.引用(id,组织键::来源)==q.定义.出站来源&&r.引用(id,组织键::场景)==q.定义.出站来源场景);
        const auto a=r.字段(id,组织键::答案),k=r.字段(id,组织键::答案来源);
        组织要求(a.size()==k.size()&&a.size()<=1);
        if(!a.empty()){
            const auto kind=static_cast<新问题答案来源>(r.整数(id,组织键::答案来源));
            const auto info=std::get<稳定编码>(a.front());
            if(q.定义.被问种类==新问题被问种类::原文分界)
                组织要求(kind==新问题答案来源::原文分界回答&&r.整数(info,组织键::类型)==分界回答组织类型);
            else if(q.定义.被问种类==新问题被问种类::整条需求确认)
                组织要求(kind==新问题答案来源::整条需求确认&&r.整数(info,组织键::类型)==整条确认答复组织类型);
            else if(const auto 材料=短答.find(info);材料!=短答.end())
                组织要求(kind==新问题答案来源::消息转换&&明确整数短答与问题一致(q,*材料->second));
            else
                组织要求((kind==新问题答案来源::消息转换&&场景信息.contains(info))||(kind==新问题答案来源::自我写入&&自我写入.contains(info)));
            q.答案=新问题答案引用{info,kind};
        }
        组织要求(std::none_of(out.begin(),out.end(),[&](const auto& x){return x.定义.出站来源==q.定义.出站来源;}));
        out.push_back(std::move(q));
    }
    return out;
}
// 按结构比对：主体存在＝问题主体、特征类型＝被问栏、时刻严格晚于提问。不做文本匹配；主体待定不算一致。
bool 结构一致(const 新语言问题定义& q,const std::optional<稳定编码>& 主体,const std::optional<稳定编码>& 特征类型,std::int64_t 时刻){
    return 主体&&*主体==q.主体&&特征类型&&*特征类型==q.被问栏&&时刻>q.提问时刻;
}
bool 是值陈述答案(const 新接收场景信息& v){
    return v.种类==新接收场景信息种类::值陈述&&v.值种类&&*v.值种类!=新值陈述值种类::待求;
}
// 值陈述的结构比对（顶层裁决 2026-11-12，依计划既有规则放宽）：主体已绑定时按结构一致；主体待定时，
// 说话者是该问题所在交互的交互者（同一交互场景、说话者＝提问时的交互者）、特征类型＝被问栏、时刻晚于提问，也算答案。
bool 值陈述结构一致(const 新语言问题定义& q,const 新接收场景信息& v){
    if(q.被问种类==新问题被问种类::原文分界
        || q.被问种类==新问题被问种类::整条需求确认 || q.场景需求)return false;
    // R121（7240 §5.5第3项）：目标栏问题的答案是需求主体与问题主体一致、出现在提问之后的需求信息；载荷栏比对不变。
    if(q.被问种类==新问题被问种类::目标栏)
        return v.种类==新接收场景信息种类::需求信息&&v.主体存在==std::optional{q.主体}&&v.时刻>q.提问时刻;
    if(!是值陈述答案(v))return false;
    if(v.主体存在)return 结构一致(q,v.主体存在,v.特征类型,v.时刻);
    return v.交互场景==q.交互场景&&v.说话者==q.交互者&&v.特征类型&&*v.特征类型==q.被问栏&&v.时刻>q.提问时刻;
}
新问题答案查询结果 查答案已加锁(组织读取现场& r,const 新语言问题信息& q){
    const auto& 定义=q.定义;
    if(定义.被问种类==新问题被问种类::原文分界)return {};
    新问题答案查询结果 out;
    if(定义.被问种类==新问题被问种类::整条需求确认){
        if(q.答案)out.答案组.push_back(*q.答案);
        return out;
    }
    for(const auto& x:读全部场景信息(r))
        if(!x.说话者调整需求&&(明确整数短答与问题一致(q,x.内容)||值陈述结构一致(定义,x.内容)))
            out.答案组.push_back({x.陈述节点,新问题答案来源::消息转换});
    if(定义.被问种类==新问题被问种类::载荷栏)for(const auto& x:读全部自我写入(r))
        if(结构一致(定义,x.内容.主体存在,x.内容.特征类型,x.内容.时刻))
            out.答案组.push_back({x.节点,新问题答案来源::自我写入});
    return out;
}
// 新信息可能回答的尚无答案的问题（就绪通知键）。
std::vector<稳定编码> 待通知问题(组织读取现场& r,const std::optional<稳定编码>& 主体,const std::optional<稳定编码>& 特征类型,std::int64_t 时刻){
    std::vector<稳定编码> out;
    for(const auto& q:读全部问题(r))if(!q.答案&&q.定义.被问种类==新问题被问种类::载荷栏&&结构一致(q.定义,主体,特征类型,时刻))out.push_back(q.问题节点);
    return out;
}
std::vector<稳定编码> 待通知问题(组织读取现场& r,const 新接收场景信息& v){
    std::vector<稳定编码> out;
    for(const auto& q:读全部问题(r))if(!q.答案&&值陈述结构一致(q.定义,v))out.push_back(q.问题节点);
    return out;
}
// 问题答案就绪通知端口：独立互斥，不取语言锁；投递时持端口互斥，解除时等待在途投递结束。
std::mutex 问题答案通知互斥;
const void* 问题答案通知所有者=nullptr;
std::function<void(稳定编码)> 问题答案通知;
void 发出问题答案就绪通知(std::span<const 稳定编码> 问题组) noexcept {
    try {
        std::lock_guard lock(问题答案通知互斥);
        if(问题答案通知)for(const auto q:问题组)问题答案通知(q);
    } catch(...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"发出问题答案就绪通知",L"端口互斥或投递发生工程故障。");
    }
}
} // namespace

void 新_语言类::登记类型化词义(稳定编码 词,const 新类型化表达值& 值) {
    组织要求(有效(词) && 有效(值.类型));
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    读.展开值引用=false;
    const auto 根=组键(组织键::登记根);
    const auto 登记=读.字段(根,组织键::类型化词义);
    for (const auto& 项 : 读.读(词).入向字段组) {
        if (项.字段节点!=组键(组织键::来源)
            || std::ranges::find(登记,基础字段内容{项.所属节点})==登记.end()) continue;
        std::set<稳定编码> 路径;
        if (组织读值<新类型化表达值>(读,读.引用(项.所属节点,组织键::定义),路径)==值) return;
    }
    组织写入现场 写;
    const auto 节点=写.节点(0,0);
    写.引用(节点,组织键::来源,词);
    写.子(节点,组织键::定义,写.写(值));
    写.请求.追加字段组.push_back({根,组键(组织键::类型化词义),基础组内节点引用{节点}});
    写.保护(读);
    const auto 状态=全局基础数据集.原子追加节点组(写.请求).状态;
    if (状态==基础节点组追加状态::资源失败) throw std::bad_alloc{};
    组织要求(状态==基础节点组追加状态::已完成);
}

std::vector<新类型化表达值> 新_语言类::读取类型化词义(稳定编码 词,
    std::vector<基础联合节点快照>& 完整保护) const {
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    读.展开值引用=false;
    std::vector<新类型化表达值> 值组;
    const auto 登记=读.字段(组键(组织键::登记根),组织键::类型化词义);
    for (const auto& 项 : 读.读(词).入向字段组) {
        if (项.字段节点!=组键(组织键::来源)
            || std::ranges::find(登记,基础字段内容{项.所属节点})==登记.end()) continue;
        std::set<稳定编码> 路径;
        值组.push_back(组织读值<新类型化表达值>(读,读.引用(项.所属节点,组织键::定义),路径));
    }
    完整保护=读.保护();
    return 值组;
}

namespace {
void 合入指代只读字段(基础只读预期&, const 基础只读预期&);

std::optional<std::pair<稳定编码,稳定编码>> 读取字段答复定位(
    组织读取现场& 读,稳定编码 Q,std::span<const 基础字段内容> 登记) {
    std::optional<std::pair<稳定编码,稳定编码>> 结果;
    for (const auto& 项 : 读.读(Q).入向字段组) {
        if (项.字段节点!=组键(组织键::来源)
            || std::ranges::find(登记,基础字段内容{项.所属节点})==登记.end()) continue;
        const auto E=项.所属节点;
        if (!std::holds_alternative<正式表达信息字段>(读字段表达需求(读,E).表达对象)) continue;
        const auto 答案组=读.字段(E,组织键::答案);
        if (答案组.empty()) continue;
        组织要求(!结果 && 答案组.size()==1);
        结果.emplace(E,std::get<稳定编码>(答案组.front()));
    }
    return 结果;
}

新提问回答 读字段答复(组织读取现场& 读,稳定编码 E,稳定编码 A) {
    const auto 发送=读.引用(A,组织键::原文);
    const auto 接收=读.引用(A,组织键::来源);
    组织要求(有效(发送) && 有效(接收) && 发送!=接收);
    std::set<稳定编码> 原问路径;
    const auto 原网=读.引用(E,组织键::关系实例树);
    const auto 原问=组织读值<新关系实例树>(读,原网,原问路径);
    核验关系实例树结构(原问);
    组织要求(!原问.身份 && 原问.所属语言场景 && 原问.根.value().表达用途==新表达用途::疑问);
    const auto 单选=读原问单选(读,E,原网,原问);
    std::set<稳定编码> 路径;
    auto 网=组织读值<新关系实例树>(读,读.引用(A,组织键::关系实例树),路径);
    核验关系实例树结构(网);
    组织要求(!网.身份 && 网.所属语言场景 && 网.根.value().表达用途==新表达用途::陈述);
    组织要求(答复所求投影一致(读,E,单选,读答复选中项(读,A),原问,网));
    网.身份=A;
    return {A,E,发送,接收,std::move(网),读.保护()};
}
} // namespace

std::optional<新提问回答> 新_语言类::读取服务需求表达回答(稳定编码 E) const {
    std::lock_guard 锁(新语言互斥);
    if (!有效(E) || !有效(组键(组织键::登记根))) return {};
    组织读取现场 读;
    const auto 登记=读.字段(组键(组织键::登记根),组织键::字段表达需求登记);
    const auto n=std::ranges::count(登记,基础字段内容{E});
    if (!n) return {};
    组织要求(n==1);
    if (!std::holds_alternative<正式表达服务需求内容>(读字段表达需求(读,E).表达对象)) return {};
    const auto 答案=读.字段(E,组织键::答案);
    if (答案.empty()) return {};
    组织要求(答案.size()==1);
    return 读字段答复(读,E,std::get<稳定编码>(答案.front()));
}

std::optional<新提问回答> 新_语言类::读取提问回答(稳定编码 Q) const {
    std::lock_guard 锁(新语言互斥);
    if (!有效(Q) || !有效(组键(组织键::登记根))) return {};
    组织读取现场 读;
    读.展开值引用=false;
    const auto 登记=读.字段(组键(组织键::登记根),组织键::字段表达需求登记);
    const auto 定位=读取字段答复定位(读,Q,登记);
    if (!定位) return {};
    return 读字段答复(读,定位->first,定位->second);
}

namespace {
std::optional<新提问回答> 读方向回答(组织读取现场& 读,稳定编码 E,const 正式表达需求* 预期) {
    if (!有效(E) || !有效(组键(组织键::登记根))) return {};
    const auto 登记=读.字段(组键(组织键::登记根),组织键::字段表达需求登记);
    const auto n=std::ranges::count(登记,基础字段内容{E});
    if (!n) return {};
    组织要求(n==1);
    const auto e=读字段表达需求(读,E);
    if (!新_语言类::核名称方向表达定义(e)) return {};
    if (预期 && (*预期!=e || !查学习表达登记(读,e,登记).核同原问(E)))
        throw 采用状态::前提已变化;
    const auto 答案=读.字段(E,组织键::答案);
    if (答案.empty()) return {};
    组织要求(答案.size()==1);
    return 读字段答复(读,E,std::get<稳定编码>(答案.front()));
}
}

std::optional<新提问回答> 新_语言类::读取名称方向回答(稳定编码 E) const {
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    return 读方向回答(读,E,nullptr);
}

新接收指代调用结果<新名称方向答据> 读取名称方向答据(const 新_语言类& 语言,
    稳定编码 E,const 正式表达需求& 预期,std::stop_token 停止) {
    using R=新接收指代调用状态;
    using S=基础节点组追加状态;
    if (!有效(E) || !新_语言类::核名称方向表达定义(预期)) return {R::输入拒绝};
    try {
        if (停止.stop_requested()) return {R::前提已变化};
        新名称方向答据 据;
        {
            std::lock_guard 锁(新语言互斥);
            组织读取现场 读;
            auto a=读方向回答(读,E,&预期);
            if (!a) return {R::未找到};
            据.回答=std::move(*a);
        }
        std::vector<基础联合节点快照> 原含义保护;
        const auto 核=方向答语内部::核答复来源(语言,预期,据,原含义保护,停止);
        if (核!=R::已完成) return {核};
        合并采用保护(据.回答.完整保护,原含义保护);
        const auto 状态=[](S s) {
            switch(s) {
            case S::已完成: return R::已完成;
            case S::资源失败: return R::资源失败;
            case S::预期不符: case S::节点不存在: case S::引用不存在: return R::前提已变化;
            default: return R::结构不一致;
            }
        };
        const auto 网=状态(全局基础数据集.核验联合节点预期(据.回答.完整保护));
        if (网!=R::已完成) return {网};
        const auto 消息=状态(全局基础数据集.核验只读预期(据.消息保护));
        if (消息!=R::已完成) return {消息};
        if (停止.stop_requested()) return {R::前提已变化};
        return {R::已完成,std::move(据)};
    } catch (采用状态 s) {
        if (s==采用状态::前提已变化) return {R::前提已变化};
        throw;
    } catch (const std::bad_alloc&) { return {R::资源失败}; }
      catch (const std::length_error&) { return {R::资源失败}; }
}

基础节点组追加状态 新_语言类::关联名称方向回答(
    std::span<const std::pair<稳定编码,稳定编码>> 候选,稳定编码 接收,
    const 基础只读预期& 来源保护,std::stop_token 停止,稳定编码& 命中) {
    using S=基础节点组追加状态;
    using L=新来源子场景状态;
    命中={};
    if (!有效(接收) || 候选.empty() || 来源保护.节点组.empty()
        || 来源保护.字段集合组.empty()) return S::入口拒绝;
    const auto 读=[&]{
        std::lock_guard 锁(新语言互斥);
        if (!接收正式语言依赖_) throw std::logic_error("direction answer providers unavailable");
        return *接收正式语言依赖_;
    }();
    // 仅在全部候选检查完后才建立答语来源场景。重入同一已发表消息只独读。
    std::optional<正式表达需求> 唯一;
    稳定编码 E{},发送{};
    方向省略匹配 据;
    for (const auto& [问,发]:候选) {
        if (停止.stop_requested()) return S::预期不符;
        if (!有效(问) || !有效(发) || 发==接收) return S::入口拒绝;
        const auto e=读取正式表达需求(问);
        if (!e || !核名称方向表达定义(*e)) return S::预期不符;
        if (const auto 已存=读取名称方向回答(问)) {
            if (已存->接收消息!=接收) continue;
            if (已存->发送消息!=发) return S::入口拒绝;
            const auto 核=全局基础数据集.核验只读预期(来源保护);
            if (核==S::已完成) 命中=问;
            return 核;
        }
        方向省略匹配 本项;
        const auto 核=核取方向回答(读,*e,问,发,接收,本项,停止);
        if (核==S::入口拒绝 && !本项.歧义) continue;
        if (核!=S::已完成) return 核;
        if (唯一) return S::入口拒绝;
        唯一=*e;
        E=问;
        发送=发;
        据=std::move(本项);
    }
    if (!唯一) return S::入口拒绝;
    if (停止.stop_requested()) return S::预期不符;
    auto& 网=据.网;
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
    据.保护.insert(据.保护.end(),实读.完整保护.begin(),实读.完整保护.end());
    const auto 写=保存已核提问回答(E,发送,接收,网,据.保护,来源保护,据.选中,&*唯一,停止,
        {&据.原消息,&据.回话,&据.出站});
    if (写!=S::已完成) return 写;
    const auto 复核=读取名称方向回答(E);
    if (!复核 || 复核->发送消息!=发送 || 复核->接收消息!=接收) return S::预期不符;
    网.身份=复核->节点;
    if (复核->含义!=网) return S::内部不一致;
    命中=E;
    return S::已完成;
}

基础节点组追加状态 新_语言类::保存提问回答(稳定编码 E,稳定编码 发送,稳定编码 接收,
    const 新关系实例树& 网,std::span<const 基础联合节点快照> 匹配保护,const 基础只读预期& 来源保护,
    std::optional<稳定编码> 选中项) {
    return 保存已核提问回答(E,发送,接收,网,匹配保护,来源保护,选中项,nullptr,{},{});
}

基础节点组追加状态 新_语言类::保存已核提问回答(稳定编码 E,稳定编码 发送,稳定编码 接收,
    const 新关系实例树& 网,std::span<const 基础联合节点快照> 匹配保护,const 基础只读预期& 来源保护,
    std::optional<稳定编码> 选中项,const 正式表达需求* 方向定义,std::stop_token 停止,
    std::initializer_list<const 基础只读预期*> 依据) {
    using S=基础节点组追加状态;
    if (!有效(E) || !有效(发送) || !有效(接收) || 发送==接收
        || 网.身份 || !网.所属语言场景 || 匹配保护.empty()) return S::入口拒绝;
    核验关系实例树结构(网);
    if (网.根.value().表达用途!=新表达用途::陈述) return S::入口拒绝;

    // 角色和实际发送由交互所有者读取，进入语言锁前取得事实及保护。
    using R=新接收指代调用状态;
    const auto 发=读取正式消息角色(发送,新外设消息方向::发送);
    const auto 收=读取正式消息角色(接收,新外设消息方向::接收);
    for (const auto 状态 : {发.状态,收.状态}) {
        if (状态==R::资源失败) return S::资源失败;
        if (状态==R::结构不一致 || 状态==R::发布未知) return S::内部不一致;
        if (状态==R::输入拒绝) return S::入口拒绝;
        if (状态!=R::已完成) return S::预期不符;
    }
    if (!发.信息 || !收.信息) return S::内部不一致;
    const auto& 问=*发.信息;
    const auto& 答=*收.信息;
    const auto& 输出=问.对应待发输出;
    if (!问.事实 || !答.事实 || !问.内部交互场景 || !答.内部交互场景
        || !问.说话者 || !问.受话者 || !答.说话者 || !答.受话者) return S::预期不符;
    if (!输出 || 输出->表达需求!=E
        || 问.内部交互场景!=答.内部交互场景
        || 问.说话者!=答.受话者 || 问.受话者!=答.说话者
        || 问.消息.窗口节点!=答.消息.窗口节点 || 问.消息.场景节点!=答.消息.场景节点
        || 问.消息.来源.公开宿主会话!=答.消息.来源.公开宿主会话
        || 问.消息.来源.对话框标识!=答.消息.来源.对话框标识
        || 问.消息.正式记录时间.纳秒>=答.消息.正式记录时间.纳秒
        || (答.消息.回应消息节点 && 答.消息.回应消息节点!=输出->消息节点))
        return S::入口拒绝;
    auto 只读保护=来源保护;
    合入指代只读字段(只读保护,问.证据预期);
    合入指代只读字段(只读保护,答.证据预期);

    // 完整需求答复必须逐项来自本次接收的正式含义，不用原问补出任何目标。
    const auto 已发定义=读取正式表达需求(E);
    if (!已发定义) return S::预期不符;
    if (已发定义->表达用途!=新表达用途::疑问) return S::入口拒绝;
    const auto* 方向=std::get_if<正式表达名称方向>(&已发定义->表达对象);
    if (方向 && !方向定义) return S::入口拒绝;
    if (方向定义) {
        if (!方向 || *方向定义!=*已发定义) return S::预期不符;
        if (方向->开放询问()==选中项.has_value() || 方向->内部场景!=问.内部交互场景) return S::入口拒绝;
        for (const auto* p:依据) 合入指代只读字段(只读保护,*p);
    }
    const auto* 字段=std::get_if<正式表达信息字段>(&已发定义->表达对象);
    const auto* 开放=std::get_if<正式表达服务需求内容>(&已发定义->表达对象);
    if (开放 && 开放->内部场景!=问.内部交互场景) return S::入口拒绝;
    const bool 需求陈述=开放 || (字段 && 字段->角色==正式表达字段角色::目标栏);
    std::vector<基础联合节点快照> 含义保护;
    if (需求陈述) {
        const auto 长度=static_cast<std::uint64_t>(std::ranges::count_if(答.消息.UTF8正文,
            [](unsigned char b){return (b & 0xc0)!=0x80;}));
        auto U=读取接收需求含义({接收,0,长度,{}});
        if (U.状态==采用状态::资源失败) return S::资源失败;
        if (U.状态==采用状态::前提已变化) return S::预期不符;
        if (U.状态!=采用状态::已采用 || !U.信息 || U.完整保护.empty()
            || U.信息->说话者!=答.说话者 || U.信息->受话者!=答.受话者
            || U.信息->原文材料!=答.消息.正文材料节点 || U.信息->语言!=已发定义->成文参数.语言节点)
            return S::入口拒绝;
        U.信息->网.身份.reset();
        if (U.信息->网!=网) return S::入口拒绝;
        含义保护=std::move(U.完整保护);
    }

    稳定编码 Q;
    {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        const auto 登记=读.字段(组键(组织键::登记根),组织键::字段表达需求登记);
        if (std::ranges::find(登记,基础字段内容{E})==登记.end()) return S::预期不符;
        const auto 表达=读字段表达需求(读,E);
        if (表达.成文参数.交互窗口!=问.消息.窗口节点 || 表达.成文参数.交互作用域!=问.消息.场景节点
            || 表达.说话者.节点!=问.说话者 || 表达.受话者.节点!=问.受话者)
            return S::入口拒绝;
        Q=*表达.来源关联.触发需求节点;
        读.展开值引用=false;
        const auto 原网=读.引用(E,组织键::关系实例树);
        std::set<稳定编码> 原问路径;
        const auto 原问=组织读值<新关系实例树>(读,原网,原问路径);
        核验关系实例树结构(原问);
        const auto 单选=读原问单选(读,E,原网,原问);
        if (!答复所求投影一致(读,E,单选,选中项,原问,网)) return S::入口拒绝;
        if (std::holds_alternative<正式表达名称方向>(表达.表达对象)!=(方向!=nullptr)) return S::预期不符;
        if (需求陈述 || 方向) {
            if (表达!=*已发定义) return S::预期不符;
            for (const auto& 项:登记) {
                const auto 其他=std::get<稳定编码>(项);
                if (其他==E) continue;
                for (const auto& a:读.字段(其他,组织键::答案))
                    if (读.引用(std::get<稳定编码>(a),组织键::来源)==接收) return S::入口拒绝;
            }
            for (const auto& 快照:含义保护)
                if (!同采用联合(读.读(快照.结构.节点.编码),快照)) return S::预期不符;
            for (const auto& 快照:匹配保护)
                if (!同采用联合(读.读(快照.结构.节点.编码),快照)) return S::预期不符;
        }
        const auto 答案组=读.字段(E,组织键::答案);
        if (!答案组.empty()) {
            组织要求(答案组.size()==1);
            const auto A=std::get<稳定编码>(答案组.front());
            if (读.引用(A,组织键::原文)!=发送 || 读.引用(A,组织键::来源)!=接收
                || 读答复选中项(读,A)!=选中项)
                return S::入口拒绝;
            std::set<稳定编码> 路径;
            const auto 原答=组织读值<新关系实例树>(读,读.引用(A,组织键::关系实例树),路径);
            核验关系实例树结构(原答);
            if (原答!=网) return S::入口拒绝;
            return 全局基础数据集.核验只读预期(只读保护);
        }
        // 合流至同一读取现场，每个稳定编码只生成一份联合预期。
        if (!需求陈述 && !方向) for (const auto& 快照 : 匹配保护)
            if (!同采用联合(读.读(快照.结构.节点.编码),快照)) return S::预期不符;
        组织写入现场 写;
        const auto A=写.节点(0,0);
        写.子(A,组织键::关系实例树,写.写(网));
        写.引用(A,组织键::来源,接收);
        写.引用(A,组织键::原文,发送);
        if (选中项) 写.引用(A,组织键::选中选项,*选中项);
        写.请求.追加字段组.push_back({E,组键(组织键::答案),基础组内节点引用{A}});
        写.保护(读);
        写.请求.只读预期=std::move(只读保护);
        if (停止.stop_requested()) return S::预期不符;
        const auto 发表=全局基础数据集.原子追加节点组(写.请求);
        if (发表.状态!=S::已完成) return 发表.状态;
    }
    // 学习按实际表达 E 等待。同一学习 D 可以有多个问题。
    if (方向) 发出问题答案就绪通知({&E,1});
    else if (!开放) 发出问题答案就绪通知({&Q,1});
    return S::已完成;
}

namespace {
constexpr std::int64_t 接收语言解释记录类型=112;
constexpr std::int64_t 接收篇章采用记录类型=113;
constexpr std::int64_t 接收指代实例记录类型=114;
constexpr std::int64_t 接收指代绑定事实类型 = 116;
using 接收指代范围 = std::pair<std::uint64_t, std::uint64_t>;

接收指代范围 读接收指代范围(组织读取现场&, 稳定编码);
void 核接收指代来源(组织读取现场&, 稳定编码, const 新语言前置来源信息&,
    const 新接收语言解释场景绑定&);

bool 是篇章主体指代(const 接收语言句段解释& 句) noexcept {
    return 句.主体关系 && 句.主体关系->指代概念.has_value();
}

新语言分界工程状态 接收语言解释场景状态(const 新接收语言解释场景结果& 结果) {
    using S = 新语言分界工程状态;
    switch (结果.状态) {
    case 新来源子场景状态::已存在:
        组织要求(结果.绑定.has_value());
        return S::已完成;
    case 新来源子场景状态::未建立: return S::未找到;
    case 新来源子场景状态::前提已变化: return S::前提已变化;
    case 新来源子场景状态::资源失败: return S::资源失败;
    default: return S::输入拒绝;
    }
}

const 接收语言已解释角色* 取静态角色(const 接收语言静态结构& 结构, 新语言知识参数角色 参数) {
    const auto 项=std::ranges::find(结构.角色组, 参数, &接收语言已解释角色::参数);
    return 项==结构.角色组.end() ? nullptr : &*项;
}

bool 可投影接收静态句(const 接收语言句段解释& 句) {
    using O = 新语言知识含义操作;
    return 句.静态结构 && (句.静态结构->操作 == O::概念归类 || 句.静态结构->操作 == O::特征描述);
}

template<class T>
const T* 静态角色值(const 接收语言已解释角色* 角色) {
    return 角色 && 角色->值 ? std::get_if<T>(&*角色->值) : nullptr;
}

新表达特征值 静态特征值(const 语言图引用值* 类型, const 接收语言已解释角色* 角色) {
    using C=新语言知识角色类别;
    if (const auto* 概念=静态角色值<语言图引用值>(角色); 概念 && 概念->类别==C::特征概念)
        return 新表达概念条件{概念->节点};
    if (const auto* 数=静态角色值<语言图整数值>(角色); 数 && 类型 && 类型->类别==C::I64标量特征类型) {
        std::int64_t 准确值=0;
        const auto& 文=数->规范十进制;
        const auto 解析=std::from_chars(文.data(),文.data()+文.size(),准确值);
        if (解析.ec==std::errc{} && 解析.ptr==文.data()+文.size())
            return 新类型化表达值{类型->节点,数->单位.value_or(稳定编码{}),准确值};
    }
    return 新表达指称{新明确未知{}};
}


bool 接收语言解释内容有效(const 新接收语言解释内容& 内容, const 新语言前置来源信息& 来源,
    const 新接收语言解释场景绑定& 场景) {
    if (内容.来源场景 != 场景.场景() || 内容.前置来源 != 来源.节点 || !有效(内容.语言节点)
        || 内容.原文起点 != 来源.来源.原文起点 || 内容.原文终点 != 来源.来源.原文终点
        || 内容.句段组.empty()) return false;
    auto 前段末 = 内容.原文起点;
    std::map<std::pair<std::uint64_t,std::uint64_t>,const 接收语言主体关系*> 已称名;
    std::set<稳定编码> 正式前文对象;
    for (const auto& 句 : 内容.句段组) {
        if (句.起始标量 < 前段末 || 句.起始标量 >= 句.结束标量 || 句.结束标量 > 内容.原文终点)
            return false;
        前段末 = 句.结束标量;
        const auto 在段内 = [&](std::uint64_t 起, std::uint64_t 末) {
            return 句.起始标量 <= 起 && 起 < 末 && 末 <= 句.结束标量;
        };
        for (const auto& 缺口 : 句.缺口组) {
            if (!在段内(缺口.起始标量,缺口.结束标量)
                || 缺口.种类 < 新前置语言缺口种类::词面未登记 || 缺口.种类 > 新前置语言缺口种类::角色原文待确认)
                return false;
        }
        if (句.关系观察) for (const auto& 候选 : 句.关系观察->候选组) {
            if (!有效(候选.关系概念) || !有效(候选.所用构式) || 候选.种子键.empty()
                || 候选.源角色键.empty() || 候选.目标角色键.empty() || 候选.端点组.size()<2)
                return false;
            for (const auto& 端点 : 候选.端点组) {
                if (端点.角色键.empty()
                    || ((端点.起始标量 || 端点.结束标量) && !在段内(端点.起始标量,端点.结束标量))
                    || (端点.指称 && !有效(端点.指称->节点))) return false;
            }
        }
        for (const auto& 依据 : 句.词条类型依据组) {
            using C=新语言知识角色类别;
            if (!在段内(依据.起始标量,依据.结束标量) || !有效(依据.词条) || 依据.构式依据组.empty()
                || (依据.所需类别!=C::存在概念 && 依据.所需类别!=C::特征概念 && 依据.所需类别!=C::正式特征类型))
                return false;
        }
        if (句.静态结构) {
            const auto& 结构 = *句.静态结构;
            using O=新语言知识含义操作;
            if (!有效(结构.所用构式) || 结构.角色组.empty()
                || (!可投影接收静态句(句) && 结构.操作!=O::特征子类型定义 && 结构.操作!=O::信息请求 && 结构.操作!=O::特征有序大于
                    && 结构.操作!=O::特征新增请求 && 结构.操作!=O::近期完成上升描述 && 结构.操作!=O::需求描述
                    && 结构.操作!=O::任务用途描述 && 结构.操作!=O::任务当前等待描述
                    && 结构.操作!=O::未分解具名特征声明 && 结构.操作!=O::身份自述))
                return false;
            std::set<std::int64_t> 角色编号;
            std::set<新语言知识参数角色> 参数组;
            for (const auto& 角色 : 结构.角色组) {
                using P=新语言知识参数角色;
                if (!在段内(角色.起始标量,角色.结束标量) || !角色编号.insert(角色.角色编号).second
                    || 角色.参数 < P::主体 || !参数组.insert(角色.参数).second
                    || (角色.参数 > P::后值
                        && !(结构.操作 == O::任务用途描述 && 角色.参数 == P::需求主体)))
                    return false;
                if (!角色.值) continue;
                if (const auto* 引用=std::get_if<语言图引用值>(&*角色.值)) {
                    using C=新语言知识角色类别;
                    if (引用->类别<C::存在 || 引用->类别>C::查询存在 || !有效(引用->节点)
                        || (引用->来源概念 && !有效(*引用->来源概念))
                        || (引用->选用名称关系 && !有效(*引用->选用名称关系)))
                        return false;
                } else {
                    const auto& 整数=std::get<语言图整数值>(*角色.值);
                    if (整数.规范十进制.empty() || (整数.单位 && !有效(*整数.单位))) return false;
                }
            }
            if (结构.操作==O::信息请求) {
                using P=新语言知识参数角色;
                using C=新语言知识角色类别;
                const auto* 主体 = 取静态角色(结构, P::主体);
                const auto* 类型 = 取静态角色(结构, P::特征类型);
                const auto* 值 = 取静态角色(结构, P::特征值);
                const auto* 目标 = 取静态角色(结构, P::目标存在);
                const auto* 主体引用 = 静态角色值<语言图引用值>(主体);
                const auto* 类型引用 = 静态角色值<语言图引用值>(类型);
                if (目标) {
                    // 整条确认只留有来源的主张结构。当前值填项仍须留空。
                    const auto* 目标引用 = 静态角色值<语言图引用值>(目标);
                    const auto* 数值 = 静态角色值<语言图整数值>(值);
                    if (参数组.size()!=4 || !句.构式 || !主体引用 || 主体引用->类别!=C::存在
                        || !目标引用 || 目标引用->类别!=C::存在 || !类型引用
                        || 类型引用->类别!=C::I64标量特征类型 || !数值 || !数值->单位
                        || !std::holds_alternative<新类型化表达值>(静态特征值(类型引用, 值))) return false;
                } else {
                    if (!主体 || !类型 || !值 || 值->值 || 参数组.size()!=3 || 句.缺口组.empty()) return false;
                    if (主体->值 && (!主体引用 || (主体引用->类别!=C::存在 && 主体引用->类别!=C::存在概念)))
                        return false;
                    if (类型->值 && (!类型引用 || (类型引用->类别!=C::正式特征类型 && (类型引用->类别!=C::特征概念
                        || 类型引用->来源概念!=类型引用->节点 || !类型引用->选用名称关系)))) return false;
                }
            }
            if (结构.操作 == O::任务用途描述 || 结构.操作 == O::任务当前等待描述) {
                using P = 新语言知识参数角色;
                using C = 新语言知识角色类别;
                const auto* T = 取静态角色(结构,P::主体);
                if (!T || T->值 || 句.缺口组.empty()) return false;
                if (结构.操作 == O::任务当前等待描述) {
                    if (参数组.size() != 1) return false;
                } else if (const auto* 主体 = 取静态角色(结构,P::需求主体)) {
                    const auto* FT = 取静态角色(结构,P::特征类型);
                    const auto* 类型 = 静态角色值<语言图引用值>(FT);
                    if (参数组.size() != 3 || 主体->值 || !类型 || 类型->类别 != C::I64标量特征类型
                        || !类型->选用名称关系 || T->结束标量 > 主体->起始标量
                        || 主体->结束标量 > FT->起始标量) return false;
                } else {
                    const auto* H = 取静态角色(结构,P::受请求者);
                    const auto* E = 取静态角色(结构,P::目标存在);
                    const auto* FT = 取静态角色(结构,P::特征类型);
                    const auto* V = 取静态角色(结构,P::特征值);
                    if (!H || !E || !FT || !V || 参数组.size()!=5 || T->结束标量>H->起始标量
                        || H->结束标量>E->起始标量 || E->结束标量>FT->起始标量 || FT->结束标量>V->起始标量)
                        return false;
                    const auto* 受话 = 静态角色值<语言图引用值>(H);
                    const auto* 对象 = 静态角色值<语言图引用值>(E);
                    const auto* 类型 = 静态角色值<语言图引用值>(FT);
                    const auto* 数 = 静态角色值<语言图整数值>(V);
                    if ((H->值 && (!受话 || 受话->类别 != C::存在))
                        || (E->值 && (!对象 || (对象->类别 != C::存在 && 对象->类别 != C::存在概念)))
                        || (FT->值 && (!类型 || !类型->选用名称关系 || (类型->类别 != C::I64标量特征类型
                            && (类型->类别 != C::特征概念 || 类型->来源概念 != 类型->节点))))
                        || !数 || !数->单位) return false;
                }
            }
            if (结构.操作 == O::需求描述) {
                using P = 新语言知识参数角色;
                using C = 新语言知识角色类别;
                const auto* 主体 = 取静态角色(结构,P::主体);
                const auto* 对象 = 取静态角色(结构,P::目标存在);
                const auto* 类型 = 取静态角色(结构,P::特征类型);
                const auto* 值 = 取静态角色(结构,P::特征值);
                if (!主体 || !对象 || !类型 || 句.缺口组.empty() || 参数组.size() != (值 ? 4 : 3)
                    || 主体->结束标量 > 对象->起始标量 || 对象->结束标量 > 类型->起始标量) return false;
                const auto* H = 主体->值 ? std::get_if<语言图引用值>(&*主体->值) : nullptr;
                const auto* E = 对象->值 ? std::get_if<语言图引用值>(&*对象->值) : nullptr;
                const auto* FT = 类型->值 ? std::get_if<语言图引用值>(&*类型->值) : nullptr;
                const auto* 数 = 值 && 值->值 ? std::get_if<语言图整数值>(&*值->值) : nullptr;
                if ((主体->值 && (!H || H->类别 != C::存在))
                    || (对象->值 && (!E || (E->类别 != C::存在 && E->类别 != C::存在概念)))
                    || (类型->值 && (!FT || !FT->选用名称关系 || (FT->类别 != C::I64标量特征类型
                        && (FT->类别 != C::特征概念 || FT->来源概念 != FT->节点))))
                    || (值 && (!数 || !数->单位 || 类型->结束标量 > 值->起始标量))) return false;
            }
            if (结构.操作 == O::近期完成上升描述) {
                using P = 新语言知识参数角色;
                using C = 新语言知识角色类别;
                const auto* 主体 = 取静态角色(结构,P::主体);
                const auto* 类型 = 取静态角色(结构,P::特征类型);
                const auto* 前 = 取静态角色(结构,P::前值);
                const auto* 后 = 取静态角色(结构,P::后值);
                if (!主体 || !类型 || !前 || !后 || 参数组.size()!=4 || 句.缺口组.empty()
                    || !前->值 || !后->值 || 前->结束标量 > 后->起始标量) return false;
                const auto* 前数 = std::get_if<语言图整数值>(&*前->值);
                const auto* 后数 = std::get_if<语言图整数值>(&*后->值);
                const auto* E = 主体->值 ? std::get_if<语言图引用值>(&*主体->值) : nullptr;
                const auto* FT = 类型->值 ? std::get_if<语言图引用值>(&*类型->值) : nullptr;
                if (!前数 || !后数 || !前数->单位 || 前数->单位 != 后数->单位
                    || (主体->值 && (!E || (E->类别 != C::存在 && E->类别 != C::存在概念)))
                    || (类型->值 && (!FT || !FT->选用名称关系 || (FT->类别 != C::正式特征类型
                        && (FT->类别 != C::特征概念 || FT->来源概念 != FT->节点))))) return false;
            }
            if (结构.操作 == O::身份自述) {
                using P = 新语言知识参数角色;
                using C = 新语言知识角色类别;
                const auto* 主体 = 取静态角色(结构, P::主体);
                const auto* 目标 = 取静态角色(结构, P::目标存在);
                if (!主体 || !目标 || 参数组.size() != 2 || !句.缺口组.empty()
                    || 主体->结束标量 >= 目标->起始标量 || !主体->值 || !目标->值) return false;
                const auto* 说话者 = std::get_if<语言图引用值>(&*主体->值);
                const auto* 专名 = std::get_if<语言图引用值>(&*目标->值);
                if (!说话者 || 说话者->类别 != C::存在 || !专名 || 专名->类别 != C::存在
                    || 说话者->节点 == 专名->节点 || 说话者->来源概念 || 说话者->选用名称关系 || 专名->来源概念 || 专名->选用名称关系) return false;
            }
            if (结构.操作 == O::未分解具名特征声明) {
                using P = 新语言知识参数角色;
                using C = 新语言知识角色类别;
                const auto* 主体 = 取静态角色(结构, P::主体);
                const auto* 类型 = 取静态角色(结构, P::特征类型);
                if (!主体 || !类型 || 参数组.size() != 2 || 句.缺口组.empty()
                    || 主体->结束标量 > 类型->起始标量) return false;
                const auto* E = 主体->值 ? std::get_if<语言图引用值>(&*主体->值) : nullptr;
                const auto* C候选 = 类型->值 ? std::get_if<语言图引用值>(&*类型->值) : nullptr;
                if ((主体->值 && (!E || E->类别 != C::存在))
                    || (类型->值 && (!C候选 || C候选->类别 != C::特征概念
                        || C候选->来源概念 != C候选->节点 || !C候选->选用名称关系))) return false;
            }
            if (结构.操作 == O::特征新增请求) {
                using P = 新语言知识参数角色;
                using C = 新语言知识角色类别;
                const auto* 主体 = 取静态角色(结构,P::主体);
                const auto* 类型 = 取静态角色(结构,P::特征类型);
                if (!主体 || !类型 || 参数组.size() != 2 || 句.缺口组.empty()) return false;
                const auto* E = 主体->值 ? std::get_if<语言图引用值>(&*主体->值) : nullptr;
                const auto* FT = 类型->值 ? std::get_if<语言图引用值>(&*类型->值) : nullptr;
                if ((主体->值 && (!E || (E->类别 != C::存在 && E->类别 != C::存在概念)))
                    || (类型->值 && (!FT || FT->类别 != C::正式特征类型))) return false;
            }
            if (结构.操作==O::特征有序大于) {
                using P = 新语言知识参数角色;
                using C = 新语言知识角色类别;
                const auto 相容 = [&](P 参数, C 类别) {
                    const auto* 角色 = 取静态角色(结构, 参数);
                    if (!角色 || !角色->值) return 角色 != nullptr;
                    const auto* 值 = std::get_if<语言图引用值>(&*角色->值);
                    if (!值) return false;
                    if (类别 == C::存在) return 值->类别 == C::存在 || 值->类别 == C::存在概念;
                    return 值->类别 == 类别 && 值->来源概念 == 值->节点 && 值->选用名称关系;
                };
                if (参数组.size() != 3 || !相容(P::主体, C::存在) || !相容(P::参照对象, C::存在)
                    || !相容(P::特征类型, C::I64标量特征类型)) return false;
            }
            if (结构.操作==O::特征子类型定义) {
                using P=新语言知识参数角色;
                using C=新语言知识角色类别;
                const auto 类型相容 = [&](P 参数, C 类别) {
                    const auto* 角色 = 取静态角色(结构, 参数);
                    if (!角色 || !角色->值) return 角色 != nullptr;
                    const auto* 引用 = std::get_if<语言图引用值>(&*角色->值);
                    return 引用 && 引用->类别 == 类别;
                };
                const auto* 下 = 取静态角色(结构, P::下界);
                const auto* 上 = 取静态角色(结构, P::上界);
                const auto 是整数角色 = [](const 接收语言已解释角色* 角色) {
                    return !角色->值 || std::holds_alternative<语言图整数值>(*角色->值);
                };
                if (!类型相容(P::主体, C::特征概念) || !类型相容(P::特征类型, C::I64标量特征类型)
                    || !类型相容(P::适用对象, C::存在概念) || (下==nullptr)!=(上==nullptr)
                    || 参数组.size() != (下 ? 5 : 3)
                    || (下 && (!是整数角色(下) || !是整数角色(上)))) return false;
            }
        }
        if (句.主体关系) {
            const auto& 关系 = *句.主体关系;
            if (!在段内(关系.起始标量,关系.结束标量) || !有效(关系.所用构式)) return false;
            using O = 新语言知识含义操作;
            using P = 新语言知识参数角色;
            if (句.静态结构 && 句.静态结构->操作 == O::任务当前等待描述) {
                const auto& 前句 = 内容.句段组.front();
                const auto* 先 = 前句.静态结构 ? 取静态角色(*前句.静态结构,P::主体) : nullptr;
                const auto* 后 = 取静态角色(*句.静态结构,P::主体);
                if (内容.句段组.size()!=2 || &句!=&内容.句段组.back()
                    || !先 || !后 || 前句.静态结构->操作!=O::任务用途描述
                    || 关系.所用构式!=句.静态结构->所用构式 || 关系.已确定 || 关系.来源 || 关系.指代概念
                    || 关系.对象起始标量!=先->起始标量 || 关系.对象结束标量!=先->结束标量
                    || 关系.起始标量!=后->起始标量 || 关系.结束标量!=后->结束标量)
                    return false;
                continue;
            }
            if (关系.来源) {
                const auto& 依据=*关系.来源;
                if ((依据.词条 && !有效(*依据.词条)) || (依据.已绑定存在 && !有效(*依据.已绑定存在))
                    || (依据.名称关系 && (!依据.词条 || !有效(*依据.名称关系)))
                    || (关系.指代概念 && !依据.名称关系) || (依据.已绑定存在 && !关系.已确定))
                    return false;
                const auto& 冲突 = 依据.已证冲突候选;
                if (!冲突.empty() && (!关系.指代概念 || 关系.已确定 || 关系.对象起始标量
                    || 关系.对象结束标量 || 冲突.size() != 2 || 冲突.front() == 冲突.back()
                    || !正式前文对象.contains(冲突.front()) || !正式前文对象.contains(冲突.back())))
                    return false;
            }
            const auto 绑定存在=关系.来源 ? 关系.来源->已绑定存在 : std::nullopt;
            const auto 对象范围 = std::pair{关系.对象起始标量,关系.对象结束标量};
            if (关系.指代概念) {
                if (!有效(*关系.指代概念)) return false;
                // 空半开范围表示仅取得出现依据，尚无唯一目标。
                if (关系.对象起始标量==0 && 关系.对象结束标量==0) {
                    if (关系.已确定 || 绑定存在 || !关系.来源 || !关系.来源->名称关系) return false;
                    continue;
                }
                const auto 前文=已称名.find(对象范围);
                if (前文==已称名.end()
                    || (关系.已确定 && !前文->second->已确定)) return false;
                const auto& 前文来源=前文->second->来源;
                if (绑定存在!=(前文来源 ? 前文来源->已绑定存在 : std::nullopt)) return false;
            } else {
                if (对象范围 != std::pair{关系.起始标量,关系.结束标量}) return false;
                if (绑定存在) {
                    using P=新语言知识参数角色;
                    using C=新语言知识角色类别;
                    if (!句.静态结构 || 句.静态结构->所用构式!=关系.所用构式) return false;
                    const auto* 角色=取静态角色(*句.静态结构,P::主体);
                    const auto* 引用=静态角色值<语言图引用值>(角色);
                    if (!引用 || 引用->类别!=C::存在 || 引用->节点!=*绑定存在
                        || 角色->起始标量!=关系.起始标量 || 角色->结束标量!=关系.结束标量) return false;
                    正式前文对象.insert(*绑定存在);
                }
                已称名.emplace(对象范围,&关系);
            }
        }
    }
    return true;
}


新接收语言解释内容 读接收语言解释定义(组织读取现场& 读, 稳定编码 定义,
    const 新语言前置来源信息& 来源, const 新接收语言解释场景绑定& 场景) {
    const auto 格式 = 读.字段(定义, 组织键::指代关系格式);
    const auto 绑定组 = 读.字段(定义, 组织键::指代关系组);
    if (格式.empty()) {
        组织要求(绑定组.empty());
    } else {
        组织要求(格式.size() == 1 && 格式.front() == 基础字段内容{基础值{std::int64_t{1}}});
        std::set<稳定编码> 已核绑定;
        for (const auto& 绑定 : 绑定组) {
            const auto* B = std::get_if<稳定编码>(&绑定);
            组织要求(B && 有效(*B) && 已核绑定.insert(*B).second);
            组织要求(读.整数(*B, 组织键::类型) == 接收指代绑定事实类型);
            核接收指代来源(读, 读.引用(*B, 组织键::指代实例归属), 来源, 场景);
        }
    }

    // 格式及绑定是定义根的正式扩展，嵌套字段仍按通用结构严格读取。
    std::set<稳定编码> 路径;
    auto 内容 = 组织读值<新接收语言解释内容>(读, 定义, 路径, 格式.size() + 绑定组.size());
    组织要求(接收语言解释内容有效(内容,来源,场景));
    if (内容.含义候选) {
        const auto& 网=*内容.含义候选;
        组织要求(!网.身份 && 网.所属语言场景==场景.场景() && std::in_range<std::int64_t>(内容.原文终点));
        核验关系实例树结构(网);
        const auto& 顶=网.根.value();
        组织要求(顶.表达用途==新表达用途::陈述 && !顶.语言出现编号);
        const 新篇章组合* 文本顺序=nullptr;
        std::vector<std::int64_t> 静态项顺序;
        auto 句=内容.句段组.begin();
        for (const auto& 项 : 网.内容项组) {
            if (const auto* 顺序=std::get_if<新篇章组合>(&项.内容)) {
                组织要求(!文本顺序 && 顺序->种类==新篇章组合种类::文本顺序 && 项.编号==顶.内容引用);
                文本顺序=顺序;
                continue;
            }
            const auto* 静态=std::get_if<新静态含义单元>(&项.内容);
            组织要求(静态 && 项.原文范围组.size()==1 && 项.所用知识组.size()==1
                && (std::holds_alternative<新概念归属谓项>(静态->谓项)
                    || std::holds_alternative<新特征值谓项>(静态->谓项)));
            句=std::find_if(句,内容.句段组.end(),可投影接收静态句);
            组织要求(句!=内容.句段组.end()
                && 项.原文范围组.front()==新含义原文范围{static_cast<std::int64_t>(句->起始标量),
                    static_cast<std::int64_t>(句->结束标量-句->起始标量)}
                && 项.所用知识组.front()==句->静态结构->所用构式);
            静态项顺序.push_back(项.编号);
            ++句;
        }
        组织要求(std::none_of(句,内容.句段组.end(),可投影接收静态句));
        if (文本顺序) 组织要求(文本顺序->有序子项组==静态项顺序);
        else 组织要求(静态项顺序.size()==1 && 静态项顺序.front()==顶.内容引用);
    }
    return 内容;
}

新接收语言解释信息 读接收语言解释记录(组织读取现场& 读, 稳定编码 记录,
    const 新语言前置来源信息& 来源, const 新接收语言解释场景绑定& 场景) {
    组织要求(读.整数(记录,组织键::类型)==接收语言解释记录类型
        && 读.引用(记录,组织键::场景)==场景.场景()
        && 读.引用(记录,组织键::来源)==来源.节点);
    const auto 当前=读.引用(记录,组织键::定义);
    新接收语言解释信息 成果{记录,读接收语言解释定义(读,当前,来源,场景),{},当前};
    const auto 采用组=读.字段(记录,组织键::采用篇章);
    组织要求(采用组.size()<=1);
    if (采用组.empty()) return 成果;

    const auto 采用=std::get<稳定编码>(采用组.front());
    组织要求(读.整数(采用,组织键::类型)==接收篇章采用记录类型
        && 读.引用(采用,组织键::场景)==场景.场景()
        && 读.引用(采用,组织键::来源)==来源.节点);
    const auto 定义=读.引用(采用,组织键::定义);
    const auto 说话者=读.引用(采用,组织键::篇章说话者);
    const auto 定义历史=读.字段(记录,组织键::子项);
    组织要求(有效(说话者) && std::ranges::find(定义历史,基础字段内容{定义})!=定义历史.end());
    auto 已采用=定义==当前 ? 成果.内容 : 读接收语言解释定义(读,定义,来源,场景);
    组织要求(已采用.含义候选.has_value());
    std::vector<新接收篇章指代目标> 指代目标组;
    const auto 采用网组 = 读.字段(采用, 组织键::关系实例树);
    组织要求(采用网组.size() <= 1);
    if (!采用网组.empty()) {
        std::set<稳定编码> 路径;
        auto 采用网 = 组织读值<新关系实例树>(读, std::get<稳定编码>(采用网组.front()), 路径);
        核验关系实例树结构(采用网);
        auto 复原网 = 采用网;
        const auto& 原网 = *已采用.含义候选;
        组织要求(采用网.内容项组.size() == 原网.内容项组.size()
            && 已采用.句段组.size() <= 采用网.内容项组.size());
        for (std::size_t i = 0; i < 已采用.句段组.size(); ++i) {
            const auto& 句 = 已采用.句段组[i];
            if (!是篇章主体指代(句)) continue;
            auto& 主体 = std::get<新静态含义单元>(复原网.内容项组[i].内容).主体;
            const auto* 指代 = std::get_if<新指代实例引用>(&主体);
            const auto& 原主体 = std::get<新静态含义单元>(原网.内容项组[i].内容).主体;
            const auto* 目标 = std::get_if<新绑定指称>(&原主体);
            const auto& 关系 = *句.主体关系;
            组织要求(指代 && 指代->节点 && !指代->局部指称编号 && 目标 && 目标->类别 == 新指称类别::存在
                && 关系.来源 && 关系.来源->已绑定存在 == 目标->节点);
            const auto P = *指代->节点;
            // 采用提交已保护场景成员；历史读回只使用实例的固定来源。
            核接收指代来源(读, P, 来源, 场景);
            组织要求(读接收指代范围(读, P) == 接收指代范围{关系.起始标量, 关系.结束标量});
            指代目标组.push_back({复原网.内容项组[i].编号, P, *目标});
            主体 = 原主体;
        }
        组织要求(!指代目标组.empty() && 复原网 == 原网);
        已采用.含义候选 = std::move(采用网);
    }
    已采用.含义候选->身份=采用;
    成果.篇章采用=新接收篇章采用信息{采用,说话者,std::move(已采用),std::move(指代目标组)};
    return 成果;
}

新状态强时间 取得分界当前UTC();

bool 可保存主体指代(const 接收语言主体关系& 出现) {
    return 出现.指代概念 && 出现.来源 && 出现.来源->词条 && 出现.来源->名称关系;
}

bool 同一主体指代角色(const 接收语言主体关系& 一, const 接收语言主体关系& 二) {
    return 一.所用构式 == 二.所用构式 && 一.指代概念 == 二.指代概念
        && 一.来源->词条 == 二.来源->词条 && 一.来源->名称关系 == 二.来源->名称关系;
}

std::optional<稳定编码> 读接收指代当前依据(const 基础节点结构& P) {
    std::optional<稳定编码> 依据;
    for (const auto& 字段 : P.字段组) {
        if (字段.字段节点 != 组键(组织键::指代当前依据)) continue;
        const auto* 引用 = std::get_if<稳定编码>(&字段.内容);
        组织要求(!依据 && 引用 && 有效(*引用));
        依据 = *引用;
    }
    return 依据;
}

接收指代范围 读接收指代范围(组织读取现场& 读, 稳定编码 P) {
    const auto 字段 = 读.唯一(P, 组织键::原文);
    const auto& 范围 = std::get<std::vector<std::uint64_t>>(std::get<基础值>(字段).材料);
    组织要求(范围.size() == 2 && 范围.front() < 范围.back());
    return {范围.front(), 范围.back()};
}

const 接收语言主体关系* 查找接收主体指代(
    const 新接收语言解释内容& 内容, const 接收指代范围& 范围) {
    for (const auto& 句 : 内容.句段组) {
        if (!句.主体关系) continue;
        const auto& 出现 = *句.主体关系;
        if (可保存主体指代(出现) && 接收指代范围{出现.起始标量, 出现.结束标量} == 范围)
            return &出现;
    }
    return nullptr;
}

void 核接收指代来源(组织读取现场& 读, 稳定编码 P, const 新语言前置来源信息& 来源,
    const 新接收语言解释场景绑定& 场景) {
    组织要求(读.整数(P, 组织键::类型) == 接收指代实例记录类型
        && 读.引用(P, 组织键::来源) == 来源.节点
        && 读.引用(P, 组织键::场景) == 场景.场景());
}
} // namespace



新语言分界调用结果<新接收语言解释信息> 新_语言类::读取接收语言解释(
    const 新接收认知来源键& 来源键, const 新_自然语言世界树类& 世界,
    const 新语言分界消息读取接口& 消息读取) const {
    using S=新语言分界工程状态;
    try {
        const auto 来源=读取前置来源(来源键,消息读取);
        if (来源.状态!=S::已完成 || !来源.信息) return {来源.状态,{},{}};
        const auto 场景=世界.读取接收语言解释场景(来源键.接收消息节点);
        const auto 状态=接收语言解释场景状态(场景);
        if (状态!=S::已完成) return {状态,{},{}};
        const auto 记录=场景.绑定->记录();
        if (!记录) return {S::未找到,{},{}};
        std::lock_guard 锁(新语言互斥);
        if (!有效(组织句柄.front())) return {S::未初始化,{},{}};
        组织读取现场 读;
        return {S::已完成,读接收语言解释记录(读,*记录,*来源.信息,*场景.绑定),{}};
    } catch (const std::bad_alloc&) { return {S::资源失败,{},{}}; }
      catch (const std::length_error&) { return {S::资源失败,{},{}}; }
}

新语言分界调用结果<新接收语言解释定义来源信息> 新_语言类::读取接收语言解释定义来源(
    稳定编码 定义, const 新_自然语言世界树类& 世界, const 新语言分界消息读取接口& 消息读取,
    std::vector<基础联合节点快照>* 完整保护, std::optional<稳定编码>* 正式采用含义) const {
    using S = 新语言分界工程状态;
    using B = 基础结构操作状态;
    if (完整保护) 完整保护->clear();
    if (正式采用含义) 正式采用含义->reset();
    if (!有效(定义)) return {S::输入拒绝, {}, {}};
    try {
        稳定编码 记录;
        分界来源记录 定位;
        {
            std::lock_guard 锁(新语言互斥);
            if (!有效(组织句柄.front()) || !分界结构就绪已加锁()) return {S::未初始化, {}, {}};
            const auto 反向 = 全局基础数据集.查询字段引用节点结构(定义, 组键(组织键::子项));
            if (反向.状态 == B::资源失败) return {S::资源失败, {}, {}};
            if (反向.状态 == B::节点不存在 || 反向.状态 == B::引用不存在)
                return {S::未找到, {}, {}};
            组织要求(反向.状态 == B::已完成);
            for (const auto& 候选 : 反向.来源节点组) {
                const auto 类型 = std::ranges::find(候选.字段组, 组键(组织键::类型), &基础字段关系::字段节点);
                if (类型 == 候选.字段组.end()
                    || 类型->内容 != 基础字段内容{基础值{接收语言解释记录类型}}) continue;
                组织要求(!有效(记录));
                记录 = 候选.节点.编码;
            }
            if (!有效(记录)) return {S::未找到, {}, {}};
            组织读取现场 读;
            const auto 前置 = 读.引用(记录, 组织键::来源);
            定位 = 解析分界来源(读.读(前置).结构);
        }

        新语言分界调用结果<新语言前置来源信息> 前置;
        std::optional<新外设消息信息> 消息;
        访问分界来源(定位.来源, 消息读取, false, 前置, &消息);
        if (前置.状态 == S::未找到) return {S::前提已变化, {}, {}};
        if (前置.状态 != S::已完成) return {前置.状态, {}, {}};
        组织要求(前置.信息 && 消息);
        if (前置.信息->节点 != 定位.节点) return {S::前提已变化, {}, {}};

        const auto 场景 = 世界.读取接收语言解释场景(定位.来源.接收消息节点);
        const auto 状态 = 接收语言解释场景状态(场景);
        if (状态 == S::未找到) return {S::前提已变化, {}, {}};
        if (状态 != S::已完成) return {状态, {}, {}};
        const auto& 绑定 = *场景.绑定;
        if (绑定.记录() != 记录) return {S::前提已变化, {}, {}};
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        组织要求(读.整数(记录, 组织键::类型) == 接收语言解释记录类型
            && 读.引用(记录, 组织键::场景) == 绑定.场景()
            && 读.引用(记录, 组织键::来源) == 前置.信息->节点);
        const auto 子项 = 读.字段(记录, 组织键::子项);
        if (std::ranges::find(子项, 基础字段内容{定义}) == 子项.end())
            return {S::前提已变化, {}, {}};
        auto 内容 = 读接收语言解释定义(读, 定义, *前置.信息, 绑定);
        std::optional<稳定编码> 已采用身份;
        if (正式采用含义) {
            const auto 采用组 = 读.字段(记录,组织键::采用篇章);
            组织要求(采用组.size() <= 1);
            if (!采用组.empty()) {
                const auto A = std::get<稳定编码>(采用组.front());
                const auto 核验 = 读接收语言解释记录(读,记录,*前置.信息,绑定);
                组织要求(核验.篇章采用 && 核验.篇章采用->节点 == A &&
                    核验.篇章采用->内容.含义候选 && 核验.篇章采用->内容.含义候选->身份 == A);
                if (读.引用(A,组织键::定义) == 定义) 已采用身份 = A;
            }
        }
        if (完整保护 || 正式采用含义) {
            const auto& 场景快照 = 读.读(绑定.场景());
            for (const auto& 预期 : 绑定.绑定预期().字段集合组) {
                if (预期.节点 != 绑定.场景() || !预期.字段节点 || !预期.排除字段键组.empty())
                    return {S::前提已变化, {}, {}};
                std::vector<基础字段关系> 当前;
                for (const auto& 项 : 场景快照.结构.字段组)
                    if (项.字段节点 == *预期.字段节点) 当前.push_back(项);
                if (当前 != 预期.字段组) return {S::前提已变化, {}, {}};
            }
            const auto 已核前置 = 解析分界来源(读.读(前置.信息->节点).结构);
            if (已核前置.来源 != 定位.来源 || 已核前置.节点 != 定位.节点)
                return {S::前提已变化, {}, {}};
            using V = 基础节点组追加状态;
            const auto 场景核验 = 全局基础数据集.核验只读预期(绑定.绑定预期());
            if (场景核验 == V::资源失败) return {S::资源失败, {}, {}};
            if (场景核验 != V::已完成) return {S::前提已变化, {}, {}};
            auto 证据 = 读.保护();
            const auto 核验 = 全局基础数据集.核验联合节点预期(证据);
            if (核验 == V::资源失败) return {S::资源失败, {}, {}};
            if (核验 != V::已完成) return {S::前提已变化, {}, {}};
            if (完整保护) *完整保护 = std::move(证据);
        }
        if (正式采用含义) *正式采用含义 = 已采用身份;
        return {S::已完成, 新接收语言解释定义来源信息{
            记录, 定义, std::move(*前置.信息), std::move(*消息), std::move(内容)}, {}};
    } catch (const 分界前提变化&) { return {S::前提已变化, {}, {}}; }
      catch (const 分界输入拒绝&) { return {S::输入拒绝, {}, {}}; }
      catch (const std::bad_alloc&) { return {S::资源失败, {}, {}}; }
      catch (const std::length_error&) { return {S::资源失败, {}, {}}; }
}

新语言分界调用结果<新接收语言解释句段来源信息> 新_语言类::读取接收语言解释句段来源(
    稳定编码 定义, std::uint64_t 起始标量, std::uint64_t 结束标量,
    const 新_自然语言世界树类& 世界, const 新语言分界消息读取接口& 消息读取) const {
    using S = 新语言分界工程状态;
    if (起始标量 >= 结束标量) return {S::输入拒绝, {}, {}};
    try {
        auto 读取 = 读取接收语言解释定义来源(定义, 世界, 消息读取);
        if (读取.状态 != S::已完成) return {读取.状态, {}, {}};
        组织要求(读取.信息.has_value());
        auto& 来源 = *读取.信息;
        const auto 句 = std::ranges::find_if(来源.内容.句段组, [&](const auto& 项) {
            return 项.起始标量 == 起始标量 && 项.结束标量 == 结束标量;
        });
        if (句 == 来源.内容.句段组.end()) return {S::未找到, {}, {}};
        auto 原句 = 截取已校验UTF8标量范围(来源.前置来源.固定UTF8原文, 起始标量, 结束标量);
        return {S::已完成, 新接收语言解释句段来源信息{
            来源.记录节点, 来源.解释定义节点, 来源.内容.来源场景, std::move(来源.前置来源),
            std::move(来源.接收消息), std::move(*句), std::move(原句)}, {}};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}, {}}; }
      catch (const std::length_error&) { return {S::资源失败, {}, {}}; }
}

namespace {
using 指代状态 = 新接收指代调用状态;

指代状态 转指代状态(新语言分界工程状态 状态) {
    using S = 新语言分界工程状态;
    switch (状态) {
    case S::已完成: return 指代状态::已完成;
    case S::输入拒绝: return 指代状态::输入拒绝;
    case S::未找到: return 指代状态::未找到;
    case S::材料未就绪: return 指代状态::材料未就绪;
    case S::前提已变化: return 指代状态::前提已变化;
    case S::资源失败: return 指代状态::资源失败;
    default: return 指代状态::结构不一致;
    }
}

指代状态 转指代发布状态(基础节点组追加状态 状态) {
    using A = 基础节点组追加状态;
    switch (状态) {
    case A::已完成: return 指代状态::已完成;
    case A::预期不符: case A::节点不存在: case A::引用不存在: return 指代状态::前提已变化;
    case A::资源失败: return 指代状态::资源失败;
    case A::入口拒绝: return 指代状态::输入拒绝;
    default: return 指代状态::结构不一致;
    }
}

std::optional<稳定编码> 指代值端点(const std::optional<新接收指代关系值>& 值) {
    if (!值) return {};
    if (const auto* 集合 = std::get_if<新接收指代集合值>(&*值)) return 集合->材料节点;
    return std::visit([](const auto& x) { return x.节点; }, std::get<新接收指代直接目标>(*值));
}

std::int64_t 接收指代分支(const std::optional<新接收指代关系值>& 值) {
    if (!值) return 0;
    return std::holds_alternative<新接收指代集合值>(*值) ? 2 : 1;
}

bool 同一接收指代出现(const 接收指代条目数据& 一, const 接收指代条目数据& 二) {
    return 一.范围 == 二.范围 && 一.作用域 == 二.作用域;
}

void 合入指代只读字段(基础只读预期& 目标, const 基础只读预期& 来源) {
    目标.节点组.insert(目标.节点组.end(), 来源.节点组.begin(), 来源.节点组.end());
    目标.字段集合组.insert(目标.字段集合组.end(), 来源.字段集合组.begin(), 来源.字段集合组.end());
    目标.外部关系集合组.insert(目标.外部关系集合组.end(),
        来源.外部关系集合组.begin(), 来源.外部关系集合组.end());
}

struct 接收指代已保存项 final {
    稳定编码 实例, F;
    std::int64_t 分支;
    接收指代条目数据 数据;
    std::optional<稳定编码> 原消息角色依据;
};

std::vector<接收指代已保存项> 读接收指代关系组(组织读取现场& 读, 稳定编码 定义,
    稳定编码 前置, 稳定编码 场景) {
    std::vector<接收指代已保存项> 结果;
    for (const auto& 项 : 读.字段(定义, 组织键::指代关系组)) {
        const auto B = std::get<稳定编码>(项);
        组织要求(读.整数(B, 组织键::类型) == 接收指代绑定事实类型);
        const auto P = 读.引用(B, 组织键::指代实例归属);
        组织要求(读.整数(P, 组织键::类型) == 接收指代实例记录类型
            && 读.引用(P, 组织键::来源) == 前置 && 读.引用(P, 组织键::场景) == 场景);
        std::set<稳定编码> 路径;
        auto 数据 = 组织读值<接收指代条目数据>(读, 读.引用(B, 组织键::值), 路径);
        const auto 成员引用 = 读.字段(B, 组织键::指代成员保护);
        const auto* 集合 = 数据.值 ? std::get_if<新接收指代集合值>(&*数据.值) : nullptr;
        组织要求(成员引用.size() == (集合 ? 集合->成员.size() : 0));
        if (集合) {
            std::set<稳定编码> 实际成员;
            for (const auto& f : 成员引用) {
                const auto* E = std::get_if<稳定编码>(&f);
                组织要求(E && 实际成员.insert(*E).second);
            }
            组织要求(std::ranges::equal(实际成员, 集合->成员));
        }
        const auto 分支 = 读.整数(P, 组织键::指代值分支);
        组织要求(分支 >= 0 && 分支 <= 2
            && (!数据.值 || 接收指代分支(数据.值) == 分支));
        组织要求(!std::ranges::any_of(结果, [&](const auto& x) { return 同一接收指代出现(x.数据, 数据); }));
        const auto 角色依据组 = 读.字段(B, 组织键::原消息角色依据);
        组织要求(角色依据组.size() <= 1);
        std::optional<稳定编码> 角色依据;
        if (!角色依据组.empty()) {
            角色依据 = 读.引用(B, 组织键::原消息角色依据);
            组织要求(读.读(*角色依据).结构.节点.编码 == *角色依据);
        }
        结果.push_back({P, 读.引用(P, 组织键::指代关系F), 分支, std::move(数据), 角色依据});
    }
    return 结果;
}

bool 接收指代条目范围有效(const 接收指代条目数据& 项, const 新接收语言解释内容& 内容) {
    const auto& 范围 = 项.范围;
    auto 上层 = 项.句段范围;
    if (范围.起始标量 >= 范围.结束标量 || 项.角色.empty()
        || !std::ranges::any_of(内容.句段组, [&](const auto& 句) {
            return 句.起始标量 == 上层.起始标量 && 句.结束标量 == 上层.结束标量;
        })) return false;
    for (const auto& 域 : 项.作用域) {
        if (域.起始标量 < 上层.起始标量 || 域.结束标量 > 上层.结束标量
            || 域.起始标量 >= 域.结束标量) return false;
        上层 = 域;
    }
    return 上层.起始标量 <= 范围.起始标量 && 范围.结束标量 <= 上层.结束标量;
}
} // namespace

新接收指代调用状态 新_语言类::配置指代关系(稳定编码 概念, 新_特征类& 特征,
    新_特征值类& 特征值, 新_状态类& 状态,
    std::function<新接收指代调用结果<新指代目标保护>(const 新接收指代关系值&)> 取保护) {
    using S = 新接收指代调用状态;
    if (!有效(概念) || !取保护) return S::输入拒绝;
    std::lock_guard 锁(新语言互斥);
    if (!有效(组织句柄.front()) || 指代关系参与者_) return S::输入拒绝;
    指代关系参与者_.emplace(指代关系参与者{概念, &特征, &特征值, &状态, std::move(取保护)});
    return S::已完成;
}

新接收指代调用状态 新_语言类::配置正式消息角色读取(正式消息角色读取 读取) {
    using S = 新接收指代调用状态;
    std::lock_guard 锁(新语言互斥);
    if (!读取 || 正式消息角色读取_) return S::输入拒绝;
    正式消息角色读取_ = std::move(读取);
    return S::已完成;
}

bool 新_语言类::配置接收正式语言读取(新_自然语言世界树类& 世界, const 新_存在类& 存在,
    const 概念_存在类& 存在概念, const 概念_动态类& 动作概念, const 新_词类& 词,
    概念_名称关系类& 名称, const 新_特征类& 特征, const 概念_特征类& 特征概念,
    稳定编码 人类存在概念) noexcept {
    std::lock_guard 锁(新语言互斥);
    const 接收正式语言读取依赖 依赖{&世界,&存在,&存在概念,&动作概念,&词,&名称,&特征,&特征概念,人类存在概念};
    if (接收正式语言依赖_) return *接收正式语言依赖_ == 依赖;
    接收正式语言依赖_ = 依赖;
    return true;
}

新接收指代调用结果<新正式消息角色材料> 新_语言类::读取入站文本角色(稳定编码 M) const {
    const auto r=读取正式消息角色(M,新外设消息方向::文件读取);
    if (r.状态!=新接收指代调用状态::未找到) return r;
    return 读取正式消息角色(M,新外设消息方向::接收);
}

新接收指代调用结果<新正式消息角色材料> 新_语言类::读取正式消息角色(
    稳定编码 M, 新外设消息方向 方向) const {
    using S = 新接收指代调用状态;
    try {
        if (!有效(M) || (方向 != 新外设消息方向::接收 && 方向 != 新外设消息方向::发送 && 方向!=新外设消息方向::文件读取))
            return {S::输入拒绝};
        正式消息角色读取 读取;
        {
            std::lock_guard 锁(新语言互斥);
            读取 = 正式消息角色读取_;
        }
        if (!读取) return {S::目标保护未装配};
        auto 结果 = 读取(M, 方向);
        if (结果.状态 != S::已完成) return 结果;
        if (!结果.信息 || 结果.信息->消息.消息节点 != M || 结果.信息->消息.来源.方向 != 方向
            || (!结果.信息->事实 && (结果.信息->说话者 || 结果.信息->受话者)))
            return {S::结构不一致};
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
}

新接收指代调用结果<新语言前置来源信息> 新_语言类::取得正式发送原文(
    稳定编码 M, const 新正式消息角色材料* 建立材料) const {
    using S = 新接收指代调用状态;
    using A = 基础节点组追加状态;
    try {
        if (!有效(M)) return {S::输入拒绝};
        std::vector<std::uint64_t> 预期来源;
        if (建立材料) {
            const auto& 消息 = 建立材料->消息;
            if (消息.消息节点 != M || 消息.来源.方向 != 新外设消息方向::发送)
                return {S::输入拒绝};
            预期来源 = {M.值,消息.场景节点.值,消息.窗口节点.值,消息.正文材料节点.值,
                static_cast<std::uint64_t>(消息.来源.方向)};
        }
        const auto 来源信息 = [&](稳定编码 N, const std::string& 正文) {
            组织要求(!正文.empty() && 严格UTF8字节串有效(正文));
            const auto 字数 = static_cast<std::uint64_t>(std::ranges::count_if(正文,
                [](unsigned char 字节) { return (字节 & 0xc0u) != 0x80u; }));
            return 新语言前置来源信息{N,{},{M,0,字数,{}},正文};
        };
        std::optional<新语言前置来源信息> 已有;
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        const auto 根 = 组键(组织键::登记根);
        for (const auto& 字段 : 读.字段(根, 组织键::正式发送原文登记)) {
            const auto N = std::get<稳定编码>(字段);
            const auto 来源组 = 读.字段(N, 组织键::来源);
            组织要求(来源组.size() == 1 && 读.整数(N,组织键::类型) == 117);
            const auto& 来源 = std::get<std::vector<std::uint64_t>>(std::get<基础值>(来源组.front()).材料);
            组织要求(来源.size() == 5 && 来源.back() == static_cast<std::uint64_t>(新外设消息方向::发送));
            if (来源.front() != M.值) continue;
            const auto 正文 = std::get<std::string>(std::get<基础值>(读.唯一(N,组织键::原文)).材料);
            const auto 事实组 = 读.字段(N,组织键::原消息角色依据);
            if (已有 || 事实组.size() > 1) return {S::结构不一致};
            if (!事实组.empty()) 组织要求(有效(std::get<稳定编码>(事实组.front())));
            if (建立材料 && (来源 != 预期来源 || 正文 != 建立材料->消息.UTF8正文
                || (建立材料->事实 ? 事实组 != std::vector<基础字段内容>{*建立材料->事实} : !事实组.empty())))
                return {S::结构不一致};
            已有 = 来源信息(N,正文);
        }
        if (已有) return {S::已完成,std::move(已有)};
        if (!建立材料) return {S::未找到};
        auto 输出 = 来源信息({},建立材料->消息.UTF8正文);
        组织写入现场 写;
        const auto N = 写.节点(117,0);
        写.请求.新节点组[N].字段组.push_back({组键(组织键::来源),基础值{预期来源}});
        写.请求.新节点组[N].字段组.push_back({组键(组织键::原文),基础值{输出.固定UTF8原文}});
        if (建立材料->事实) 写.引用(N,组织键::原消息角色依据,*建立材料->事实);
        写.请求.只读预期 = 建立材料->证据预期;
        for (const auto n : 写.引用组) 写.请求.只读预期.节点组.push_back({n});
        写.请求.预期联合节点组.push_back(读.读(根));
        写.请求.追加字段组.push_back({根,组键(组织键::正式发送原文登记),基础组内节点引用{N}});
        const auto 提交 = 全局基础数据集.原子追加节点组(写.请求);
        if (提交.状态 != A::已完成) return {转指代发布状态(提交.状态)};
        if (提交.新节点组.size() <= N) return {S::发布未知};
        输出.节点 = 提交.新节点组[N];
        return {S::已完成,std::move(输出)};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (const std::logic_error&) { return {S::结构不一致}; }
      catch (const std::bad_variant_access&) { return {S::结构不一致}; }
}


新接收指代调用结果<std::pair<稳定编码,稳定编码>> 新_语言类::读取正式指代实例原概念保护(
    稳定编码 P,const 新_自然语言世界树类& 世界,const 新语言分界消息读取接口& 消息读取,
    std::vector<基础联合节点快照>& 保护) const {
    using S = 新接收指代调用状态;
    using B = 基础结构操作状态;
    using V = 基础节点组追加状态;
    if (!有效(P)) return {S::输入拒绝};
    try {
        组织读取现场 读;
        分界来源记录 来源;
        稳定编码 I, 场景身份;
        {
            std::lock_guard 锁(新语言互斥);
            if (!有效(组键(组织键::登记根))) return {S::目标保护未装配};
            const auto 批 = 全局基础数据集.查询节点组完整结构({P});
            if (批.状态 == B::资源失败) return {S::资源失败};
            if (批.状态 != B::已完成 || 批.节点组.size() != 1 || !批.节点组.front().快照)
                return {S::未找到};
            读.快照.emplace(P,*批.节点组.front().快照);
            if (读.整数(P,组织键::类型) != 接收指代实例记录类型) return {S::输入拒绝};
            const auto S0 = 读.引用(P,组织键::来源);
            const auto& s = 读.读(S0);
            if (std::ranges::any_of(s.入向字段组,[&](const auto& f){
                return f.所属节点 == 组键(组织键::登记根) && f.字段节点 == 组键(组织键::正式发送原文登记);
            })) return {S::材料未就绪};
            来源 = 解析分界来源(s.结构);
            I = 读.引用(P,组织键::定义);
            场景身份 = 读.引用(P,组织键::场景);
        }
        std::vector<基础联合节点快照> 解释保护;
        const auto 解释 = 读取接收语言解释定义来源(I,世界,消息读取,&解释保护);
        if (解释.状态 != 新语言分界工程状态::已完成) return {转指代状态(解释.状态)};
        if (!解释.信息 || 解释保护.empty() || 解释.信息->前置来源.节点 != 来源.节点 ||
            解释.信息->内容.来源场景 != 场景身份 ||
            解释.信息->接收消息.消息节点 != 来源.来源.接收消息节点) return {S::前提已变化};
        const auto 当前场景 = 世界.读取接收语言解释场景(来源.来源.接收消息节点);
        const auto 状态 = 接收语言解释场景状态(当前场景);
        if (状态 != 新语言分界工程状态::已完成) return {转指代状态(状态)};
        const auto& 绑定 = *当前场景.绑定;
        if (绑定.场景() != 场景身份 || std::ranges::count(绑定.指代实例组(),P) != 1)
            return {S::前提已变化};
        const auto cs = std::ranges::find_if(解释保护,[&](const auto& s){return s.结构.节点.编码 == 场景身份;});
        if (cs == 解释保护.end()) return {S::前提已变化};
        const auto& 预期 = 绑定.指代成员预期();
        std::vector<基础字段关系> 成员;
        for (const auto& f : cs->结构.字段组)
            if (f.字段节点 == 预期.字段节点) 成员.push_back(f);
        if (成员 != 预期.字段组) return {S::前提已变化};
        const auto* 出现 = 查找接收主体指代(解释.信息->内容,读接收指代范围(读,P));
        if (!出现 || !出现->指代概念 || !出现->来源 || !出现->来源->词条) return {S::材料未就绪};
        for (auto& s : 解释保护) {
            const auto [it,新] = 读.快照.try_emplace(s.结构.节点.编码,std::move(s));
            if (!新 && !同采用联合(it->second,s)) return {S::前提已变化};
        }
        auto 证据 = 读.保护();
        const auto 核验 = 全局基础数据集.核验联合节点预期(证据);
        if (核验 != V::已完成) return {转指代发布状态(核验)};
        保护 = std::move(证据);
        return {S::已完成,std::pair{*出现->指代概念,*出现->来源->词条}};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (...) { return {S::结构不一致}; }
}

新接收指代调用结果<bool> 新_语言类::判断正式指代实例所指保护(
    稳定编码 P,const 新接收指代关系值& 候选,const 新_自然语言世界树类& 世界,
    const 新语言分界消息读取接口& 消息读取,std::vector<基础联合节点快照>& 保护) const {
    using S = 新接收指代调用状态;
    using B = 基础结构操作状态;
    using A = 基础节点组追加状态;
    if (!有效(P)) return {S::输入拒绝};
    try {
        const auto 候选端点 = 指代值端点(候选);
        if (!候选端点 || !有效(*候选端点)) return {S::输入拒绝};
        稳定编码 来源;
        新接收认知来源键 键;
        auto 方向 = 新外设消息方向::接收;
        std::optional<指代关系参与者> 服务;
        基础只读预期 预期;
        {
            std::lock_guard 锁(新语言互斥);
            组织读取现场 读;
            const auto 原实例 = 全局基础数据集.查询节点组完整结构({P});
            if (原实例.状态 == B::资源失败) return {S::资源失败};
            if (原实例.状态 != B::已完成 || 原实例.节点组.size()!=1 ||
                !原实例.节点组.front().快照) return {S::未找到};
            if (读.字段(P,组织键::类型).size()!=1 ||
                读.整数(P,组织键::类型)!=接收指代实例记录类型 ||
                读.字段(P,组织键::指代关系F).size()!=1) return {S::输入拒绝};
            来源 = 读.引用(P,组织键::来源);
            const auto& S0 = 读.读(来源);
            const auto& 入向 = S0.入向字段组;
            if (std::ranges::any_of(入向,[&](const auto& v){
                return v.所属节点==组键(组织键::登记根) && v.字段节点==组键(组织键::正式发送原文登记);
            })) {
                方向 = 新外设消息方向::发送;
                const auto 原 = 读.字段(来源,组织键::来源);
                if (原.size()!=1) return {S::结构不一致};
                const auto* f = std::get_if<基础值>(&原.front());
                const auto* v = f ? std::get_if<std::vector<std::uint64_t>>(&f->材料) : nullptr;
                if (!v || v->size()!=5 || v->back()!=static_cast<std::uint64_t>(方向))
                    return {S::结构不一致};
                键.接收消息节点 = 稳定编码{v->front()};
            } else {
                键 = 解析分界来源(S0.结构).来源;
            }
            服务 = 指代关系参与者_;
        }
        if (!服务) return {S::目标保护未装配};
        std::optional<新语言前置来源信息> 信息;
        if (方向 == 新外设消息方向::发送) {
            auto r = 取得正式发送原文(键.接收消息节点,nullptr);
            if (r.状态 != S::已完成) return {r.状态};
            信息 = std::move(r.信息);
            const auto 角色 = 读取正式消息角色(键.接收消息节点,方向);
            if (角色.状态 != S::已完成) return {角色.状态};
            if (!角色.信息 || !信息 || 角色.信息->消息.UTF8正文 != 信息->固定UTF8原文)
                return {S::前提已变化};
            合入指代只读字段(预期,角色.信息->证据预期);
        } else {
            auto r = 读取前置来源(键,消息读取);
            if (r.状态 != 新语言分界工程状态::已完成) return {转指代状态(r.状态)};
            信息 = std::move(r.信息);
        }
        if (!信息 || 信息->节点 != 来源) return {S::前提已变化};
        基础只读预期 当次预期;
        const auto 组 = 读取已核消息指代关系(*信息,{},方向,世界,&当次预期);
        if (组.状态 != S::已完成) return {组.状态};
        if (!组.信息) return {S::结构不一致};
        const auto 找到 = std::ranges::find(*组.信息,P,&新接收指代读回项::已登记实例);
        if (找到 == 组.信息->end()) return {S::未找到}; // 历史实例不据当前别项补答
        if (std::find_if(std::next(找到),组.信息->end(),[&](const auto& i){return i.已登记实例==P;})
            != 组.信息->end()) return {S::结构不一致};
        合入指代只读字段(预期,当次预期);
        const auto 目标 = 服务->取保护(候选);
        if (目标.状态 != S::已完成) return {目标.状态};
        if (!目标.信息 || 目标.信息->目标() != 候选端点) return {S::结构不一致};
        合入指代只读字段(预期,目标.信息->材料预期());
        std::set<稳定编码> ids{P,来源,键.接收消息节点};
        for (const auto& p : 预期.节点组) ids.insert(p.编码);
        for (const auto& p : 预期.字段集合组) ids.insert(p.节点);
        for (const auto& p : 预期.外部关系集合组) ids.insert(p.节点);
        const auto 批 = 全局基础数据集.查询节点组完整结构({ids.begin(),ids.end()});
        if (批.状态 == B::资源失败) return {S::资源失败};
        if (批.状态 != B::已完成 || 批.节点组.size()!=ids.size()) return {S::前提已变化};
        std::vector<基础联合节点快照> 事实;
        for (const auto& n : 批.节点组) {
            if (!n.快照) return {S::前提已变化};
            事实.push_back(*n.快照);
        }
        const auto 状态 = 全局基础数据集.核验只读预期(预期);
        if (状态 != A::已完成) return {转指代发布状态(状态)};
        保护.reserve(保护.size()+事实.size());
        for (auto& s : 事实) 保护.push_back(std::move(s));
        if (!找到->值) return {S::已完成};
        return {S::已完成,*找到->值==候选};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (const std::logic_error&) { return {S::结构不一致}; }
}

新接收指代调用结果<std::vector<新接收指代读回项>> 新_语言类::读取当前正式发送指代关系组(
    稳定编码 M, const 新_自然语言世界树类& 世界) const {
    using S = 新接收指代调用状态;
    const auto 来源 = 取得正式发送原文(M,nullptr);
    if (来源.状态 != S::已完成) return {来源.状态};
    return 读取已核消息指代关系(*来源.信息,{},新外设消息方向::发送,世界);
}



新接收指代调用结果<std::vector<新接收指代读回项>> 新_语言类::读取接收指代关系(
    const 新接收认知来源键& 键, std::optional<稳定编码> 指定采用,
    const 新_自然语言世界树类& 世界, const 新语言分界消息读取接口& 消息读取) const {
    const auto 前置 = 读取前置来源(键,消息读取);
    if (前置.状态 != 新语言分界工程状态::已完成 || !前置.信息) return {转指代状态(前置.状态)};
    return 读取已核消息指代关系(*前置.信息,指定采用,新外设消息方向::接收,世界);
}

新接收指代调用结果<std::vector<新接收指代读回项>> 新_语言类::读取已核消息指代关系(
    const 新语言前置来源信息& 前置, std::optional<稳定编码> 指定采用,
    新外设消息方向 方向, const 新_自然语言世界树类& 世界, 基础只读预期* 输出预期) const {
    using S = 新接收指代调用状态;
    using A = 基础节点组追加状态;
    try {
        const auto& 键 = 前置.来源;
        const auto 场景结果 = 方向 == 新外设消息方向::发送 ? 世界.读取出站表达解释场景(前置.节点)
            : 世界.读取接收语言解释场景(键.接收消息节点);
        const auto 场景状态 = 接收语言解释场景状态(场景结果);
        if (场景状态 != 新语言分界工程状态::已完成) return {转指代状态(场景状态)};
        const auto& 场景 = *场景结果.绑定;
        if (!场景.记录()) return {S::未找到};
        std::optional<指代关系参与者> 服务;
        std::vector<接收指代已保存项> 项组;
        稳定编码 定义;
        新接收语言解释内容 内容;
        基础只读预期 预期;
        {
            std::lock_guard 锁(新语言互斥);
            服务 = 指代关系参与者_;
            组织读取现场 读;
            const auto R = *场景.记录();
            组织要求(读.整数(R, 组织键::类型) == 接收语言解释记录类型
                && 读.引用(R, 组织键::场景) == 场景.场景()
                && 读.引用(R, 组织键::来源) == 前置.节点);
            if (指定采用) {
                const auto 采用组 = 读.字段(R, 组织键::采用篇章);
                组织要求(采用组.size() <= 1);
                if (采用组.empty() || 采用组.front() != 基础字段内容{*指定采用})
                    return {S::未找到};
                组织要求(读.整数(*指定采用, 组织键::类型) == 接收篇章采用记录类型
                    && 读.引用(*指定采用, 组织键::场景) == 场景.场景()
                    && 读.引用(*指定采用, 组织键::来源) == 前置.节点);
                定义 = 读.引用(*指定采用, 组织键::定义);
                const auto 历史 = 读.字段(R, 组织键::子项);
                组织要求(std::ranges::find(历史, 基础字段内容{定义}) != 历史.end());
            } else {
                定义 = 读.引用(R, 组织键::定义);
            }
            内容 = 读接收语言解释定义(读, 定义, 前置, 场景);
            if (读.字段(定义, 组织键::指代关系格式).empty()) return {S::未找到};
            项组 = 读接收指代关系组(读, 定义, 前置.节点, 场景.场景());
            预期 = 场景.绑定预期();
            if (方向 == 新外设消息方向::发送) static_cast<void>(读.读(前置.节点));
            // 只使用读取时确实参与的字段；不以新的 F 当前值推翻旧采用。
            for (const auto& [节点, 快照] : 读.快照) {
                预期.节点组.push_back({节点});
                std::map<稳定编码, std::vector<基础字段关系>> 按键;
                for (const auto& f : 快照.结构.字段组) 按键[f.字段节点].push_back(f);
                if (节点 == R && 指定采用) 按键.erase(组键(组织键::定义));
                for (auto& [字段, 字段组] : 按键) {
                    预期.节点组.push_back({字段});
                    预期.字段集合组.push_back({节点, 字段, {}, std::move(字段组)});
                }
            }
        }
        if (!项组.empty() && !服务) return {S::目标保护未装配};
        std::vector<新接收指代读回项> 输出;
        for (const auto& 项 : 项组) {
            新接收指代出现键 出现{键, 项.数据.范围, 项.数据.作用域};
            if (!接收指代条目范围有效(项.数据, 内容)
                || 项.数据.原文 != 截取已校验UTF8标量范围(前置.固定UTF8原文,
                    项.数据.范围.起始标量, 项.数据.范围.结束标量))
                return {S::结构不一致};
            if (!指定采用) {
                const auto F = 服务->特征->读取特征直接引用当前值(项.F, 服务->概念, 项.实例, true);
                if (F.状态 == 新特征类型读取状态::资源失败) return {S::资源失败};
                if (F.状态 != 新特征类型读取状态::已读取
                    || F.当前引用 != 指代值端点(项.数据.值)) return {S::前提已变化};
                合入指代只读字段(预期, F.特征当前预期);
            }
            if (项.数据.值) {
                const auto p = 服务->取保护(*项.数据.值);
                if (p.状态 == S::引用失效) return {p.状态, {}, 出现};
                if (p.状态 != S::已完成) return {p.状态};
                if (!p.信息 || p.信息->目标() != 指代值端点(项.数据.值)) return {S::结构不一致};
                合入指代只读字段(预期, p.信息->材料预期());
            }
            std::optional<std::int64_t> 采用项;
            if (指定采用 && 内容.含义候选) {
                const auto& 句 = 项.数据.句段范围;
                const auto& 内容组 = 内容.含义候选->内容项组;
                const auto 项位置 = std::ranges::find_if(内容组, [&](const auto& x) {
                    return std::ranges::any_of(x.原文范围组, [&](const auto& 范围) {
                        return std::cmp_equal(范围.起始, 句.起始标量)
                            && std::cmp_equal(范围.长度, 句.结束标量 - 句.起始标量);
                    });
                });
                if (项位置 != 内容组.end()) 采用项 = 项位置->编号;
            }
            输出.push_back({std::move(出现), 项.数据.句段范围, 项.F, 定义,
                项.数据.原文, 项.数据.值, 指定采用, 采用项, 项.数据.角色, 项.原消息角色依据, 项.实例});
        }
        const auto 核验 = 全局基础数据集.核验只读预期(预期);
        if (核验 != A::已完成) return {转指代发布状态(核验)};
        if (输出预期) *输出预期 = std::move(预期);
        return {S::已完成, std::move(输出)};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (const std::logic_error&) { return {S::结构不一致}; }
}

新接收指代调用结果<std::vector<新接收指代读回项>> 新_语言类::读取当前接收指代关系组(
    const 新接收认知来源键& 键, const 新_自然语言世界树类& 世界, const 新语言分界消息读取接口& 消息读取) const {
    return 读取接收指代关系(键, {}, 世界, 消息读取);
}

新接收指代调用结果<std::vector<新接收指代读回项>> 新_语言类::读取指定接收指代采用(
    const 新接收认知来源键& 键, 稳定编码 采用, const 新_自然语言世界树类& 世界,
    const 新语言分界消息读取接口& 消息读取) const {
    if (!有效(采用)) return {新接收指代调用状态::输入拒绝};
    return 读取接收指代关系(键, 采用, 世界, 消息读取);
}


新语言分界工程状态 新_语言类::配置指代消解结果(稳定编码 类型, 新_特征类& 特征) {
    using S = 新语言分界工程状态;
    if (!有效(类型)) return S::输入拒绝;
    std::lock_guard 锁(新语言互斥);
    if (!有效(组织句柄.front())) return S::未初始化;
    if (指代特征服务_)
        return 指代特征服务_ == &特征 && 指代消解结果特征类型_ == 类型 ? S::已完成 : S::输入拒绝;
    指代消解结果特征类型_ = 类型;
    指代特征服务_ = &特征;
    return S::已完成;
}

新语言分界调用结果<稳定编码> 新_语言类::同步接收指代实例(
    const 新接收认知来源键& 来源键, const 新_自然语言世界树类& 世界,
    const 新语言分界消息读取接口& 消息读取, 新_场景类& 场景服务, 新_状态类& 状态服务) {
    using S = 新语言分界工程状态;
    using L1 = 基础节点组追加状态;
    const auto 发布失败 = [](L1 状态) {
        if (状态 == L1::资源失败) return S::资源失败;
        if (状态 == L1::预期不符 || 状态 == L1::节点不存在 || 状态 == L1::引用不存在)
            return S::前提已变化;
        throw std::logic_error("reference resolution publication failed");
    };
    std::optional<稳定编码> 本次已发表;
    try {
        const auto 来源 = 读取前置来源(来源键, 消息读取);
        if (来源.状态 != S::已完成 || !来源.信息) return {来源.状态, {}, {}};
        for (;;) {
            const auto 场景结果 = 世界.读取接收语言解释场景(来源键.接收消息节点);
            const auto 状态 = 接收语言解释场景状态(场景结果);
            if (状态 != S::已完成) return {状态, {}, 本次已发表};
            const auto& 场景 = *场景结果.绑定;
            const auto 记录 = 场景.记录();
            if (!记录) return {S::未找到, {}, 本次已发表};

            组织写入现场 写;
            std::optional<std::size_t> 新宿主;
            std::optional<稳定编码> 实例, 结果特征, 目标;
            稳定编码 类型;
            新_特征类* 特征;
            {
                std::lock_guard 锁(新语言互斥);
                if (!指代特征服务_) return {S::未初始化, {}, 本次已发表};
                类型 = 指代消解结果特征类型_;
                特征 = 指代特征服务_;
                组织读取现场 读;
                const auto 当前定义 = 读.引用(*记录, 组织键::定义);
                const auto 内容 = 读接收语言解释定义(读, 当前定义, *来源.信息, 场景);
                std::map<接收指代范围, 稳定编码> 按范围;
                for (const auto P : 场景.指代实例组()) {
                    if (!读.字段(P, 组织键::指代关系F).empty()) continue;
                    核接收指代来源(读, P, *来源.信息, 场景);
                    组织要求(按范围.emplace(读接收指代范围(读, P), P).second);
                }
                for (const auto& 句 : 内容.句段组) {
                    if (!句.主体关系 || !可保存主体指代(*句.主体关系)) continue;
                    const auto& 出现 = *句.主体关系;
                    const 接收指代范围 范围{出现.起始标量, 出现.结束标量};
                    const auto 既有 = 按范围.find(范围);
                    if (既有 == 按范围.end()) {
                        新宿主 = 写.节点(接收指代实例记录类型, 0);
                        写.引用(*新宿主, 组织键::场景, 场景.场景());
                        写.引用(*新宿主, 组织键::来源, 来源.信息->节点);
                        写.引用(*新宿主, 组织键::定义, 当前定义);
                        写.请求.新节点组[*新宿主].字段组.push_back({组键(组织键::原文),
                            基础值{std::vector<std::uint64_t>{范围.first, 范围.second}}});
                        break;
                    }
                    if (!出现.来源->已绑定存在 && 出现.来源->已证冲突候选.empty()) continue;
                    const auto P = 既有->second;
                    const auto& P快照 = 读.读(P);
                    if (读接收指代当前依据(P快照.结构) == 当前定义) continue;
                    const auto 初始定义 = 读.引用(P, 组织键::定义);
                    if (初始定义 != 当前定义) {
                        const auto 初始内容 = 读接收语言解释定义(读, 初始定义, *来源.信息, 场景);
                        const auto* 初始出现 = 查找接收主体指代(初始内容, 范围);
                        组织要求(初始出现 != nullptr);
                        if (!同一主体指代角色(*初始出现, 出现)) continue;
                    }
                    实例 = P;
                    结果特征 = 读.引用(P, 组织键::指代消解结果);
                    目标 = 出现.来源->已绑定存在;
                    // P 的完整 L1 预期同时保护 S 的入向成员引用、当前依据及 F 持有。
                    写.请求.预期联合节点组.push_back(P快照);
                    写.请求.只读预期 = 场景.绑定预期();
                    写.请求.当前字段赋值组.push_back({P, 组键(组织键::指代当前依据), 当前定义});
                    写.引用组.insert(当前定义);
                    break;
                }
                if (!新宿主 && !实例) return {S::已完成, 本次已发表, 本次已发表};
                const auto 定义键 = 组键(组织键::定义);
                写.请求.只读预期.节点组.push_back({*记录});
                写.请求.只读预期.节点组.push_back({定义键});
                基础只读字段集合预期 定义预期{*记录, 定义键, {}, {}};
                for (const auto& 字段 : 读.读(*记录).结构.字段组)
                    if (字段.字段节点 == 定义预期.字段节点) 定义预期.字段组.push_back(字段);
                写.请求.只读预期.字段集合组.push_back(std::move(定义预期));
            }
            if (新宿主) {
                组织要求(世界.合并接收指代实例挂接(场景, 写.请求, 基础组内节点引用{*新宿主}));
            }
            for (const auto 引用 : 写.引用组) 写.请求.只读预期.节点组.push_back({引用});
            if (新宿主) {
                const auto 发布 = 特征->建立新宿主及空信息引用特征(类型, std::move(写.请求),
                    基础组内节点引用{*新宿主}, 组键(组织键::指代消解结果));
                if (发布.状态 == 新特征写入状态::前提已变化) return {S::前提已变化, {}, 本次已发表};
                if (发布.状态 == 新特征写入状态::资源失败) return {S::资源失败, {}, 本次已发表};
                组织要求(发布.状态 == 新特征写入状态::已完成 && 发布.宿主节点 && 发布.特征节点);
                本次已发表 = 发布.宿主节点;
                continue;
            }
            const auto 场景绑定 = 场景服务.取得场景状态参与绑定(场景.场景());
            const auto 状态绑定 = 状态服务.取得特征状态构造绑定();
            const auto 值 = 目标 ? std::optional{新特征准确值{*目标}} : std::nullopt;
            auto 准备 = 特征->准备特征当前值组({{*结果特征, 值, false}});
            using Z = 新特征I64准备状态;
            if (准备.状态 == Z::资源失败) return {S::资源失败, {}, 本次已发表};
            if (准备.状态 == Z::预期已变化 || 准备.状态 == Z::特征不存在
                || 准备.状态 == Z::联合更新占用) return {S::前提已变化, {}, 本次已发表};
            if (准备.状态 == Z::材料类型不相容) return {S::材料未就绪, {}, 本次已发表};
            组织要求(准备.状态 == Z::已准备 && 准备.准备);
            const auto 候选 = 特征->读取准备当前值候选(*准备.准备, *结果特征);
            const auto 封存 = [&] {
                if (!候选.已改变_)
                    return 全局基础数据集.封存原子追加片段(写.请求);
                auto 材料 = 状态服务.准备特征状态(状态绑定, 候选, *实例,
                    取得分界当前UTC(), std::move(写.请求));
                return 场景服务.封存场景状态挂接(场景绑定, std::move(材料)).封存;
            }();
            if (封存.状态 != L1::已完成) {
                特征->取消特征当前值组(*准备.准备);
                return {发布失败(封存.状态), {}, 本次已发表};
            }
            组织要求(封存.片段.has_value());
            const auto 发布 = 特征->提交特征当前值组(*准备.准备, {*封存.片段});
            if (发布.状态 != L1::已完成) {
                特征->取消特征当前值组(*准备.准备);
                return {发布失败(发布.状态), {}, 本次已发表};
            }
            本次已发表 = 实例;
            (void)特征->完成特征当前值组(*准备.准备);
            特征->结束特征当前值组(*准备.准备);
        }
    } catch (L1 状态) { return {发布失败(状态), {}, 本次已发表}; }
      catch (const std::bad_alloc&) { return {S::资源失败, {}, 本次已发表}; }
      catch (const std::length_error&) { return {S::资源失败, {}, 本次已发表}; }
}

新语言分界调用结果<std::vector<新接收指代实例信息>> 新_语言类::读取接收指代实例组(
    const 新接收认知来源键& 来源键, const 新_自然语言世界树类& 世界,
    const 新语言分界消息读取接口& 消息读取) const {
    using S = 新语言分界工程状态;
    try {
        const auto 来源 = 读取前置来源(来源键, 消息读取);
        if (来源.状态 != S::已完成 || !来源.信息) return {来源.状态, {}, {}};
        const auto 场景结果 = 世界.读取接收语言解释场景(来源键.接收消息节点);
        const auto 状态 = 接收语言解释场景状态(场景结果);
        if (状态 != S::已完成) return {状态, {}, {}};
        const auto& 场景 = *场景结果.绑定;
        if (场景.指代实例组().empty()) return {S::已完成, std::vector<新接收指代实例信息>{}, {}};
        组织要求(场景.记录().has_value());

        std::vector<新接收指代实例信息> 结果;
        稳定编码 类型, 当前;
        新接收语言解释内容 当前内容;
        std::vector<基础字段内容> 历史定义;
        const 新_特征类* 特征;
        {
            std::lock_guard 锁(新语言互斥);
            if (!指代特征服务_) return {S::未初始化, {}, {}};
            特征 = 指代特征服务_;
            类型 = 指代消解结果特征类型_;
            组织读取现场 读;
            当前 = 读.引用(*场景.记录(), 组织键::定义);
            当前内容 = 读接收语言解释定义(读, 当前, *来源.信息, 场景);
            历史定义 = 读.字段(*场景.记录(), 组织键::子项);
            std::set<接收指代范围> 已保存范围;
            for (const auto P : 场景.指代实例组()) {
                核接收指代来源(读, P, *来源.信息, 场景);
                if (!读.字段(P, 组织键::指代关系F).empty()) continue;
                const auto 定义 = 读.引用(P, 组织键::定义);
                组织要求(std::ranges::find(历史定义, 基础字段内容{定义}) != 历史定义.end());
                const auto 范围 = 读接收指代范围(读, P);
                组织要求(已保存范围.insert(范围).second);
                const auto 保存内容 = 定义 == 当前 ? 当前内容 : 读接收语言解释定义(读, 定义, *来源.信息, 场景);
                const auto* 出现 = 查找接收主体指代(保存内容, 范围);
                组织要求(出现 != nullptr);
                const auto F = 读.引用(P, 组织键::指代消解结果);
                结果.push_back({P, 场景.场景(), 来源.信息->节点, 定义, F, {}, *出现});
            }
        }
        for (auto& 项 : 结果) {
            const auto F = 特征->读取特征直接引用当前值(项.消解结果特征, 类型, 项.节点);
            if (F.状态 == 新特征类型读取状态::资源失败) return {S::资源失败, {}, {}};
            组织要求(F.状态 == 新特征类型读取状态::已读取 && F.特征概念节点 && F.同批节点);
            项.特征类型 = *F.特征概念节点;
            项.当前目标 = F.当前引用;
            项.当前依据 = 读接收指代当前依据(*F.同批节点);
            const auto* 本轮出现 = 查找接收主体指代(当前内容, {项.出现.起始标量, 项.出现.结束标量});
            if (!本轮出现 || !同一主体指代角色(项.出现, *本轮出现)) continue;
            if (!本轮出现->来源->已绑定存在 && 本轮出现->来源->已证冲突候选.empty()) {
                项.当前适用 = !项.当前依据 && !项.当前目标 && *本轮出现 == 项.出现;
                continue;
            }
            if (!项.当前依据 || 项.当前目标 != 本轮出现->来源->已绑定存在) continue;
            if (项.当前依据 == 当前) {
                项.当前适用 = true;
                continue;
            }
            if (std::ranges::find(历史定义, 基础字段内容{*项.当前依据}) == 历史定义.end()) continue;
            std::lock_guard 锁(新语言互斥);
            组织读取现场 读;
            const auto 采用内容 = 读接收语言解释定义(读, *项.当前依据, *来源.信息, 场景);
            const auto* 采用出现 = 查找接收主体指代(采用内容, {项.出现.起始标量, 项.出现.结束标量});
            项.当前适用 = 采用出现 && *采用出现 == *本轮出现;
        }
        return {S::已完成, std::move(结果), {}};
    } catch (const std::bad_alloc&) { return {S::资源失败, {}, {}}; }
      catch (const std::length_error&) { return {S::资源失败, {}, {}}; }
}

namespace {
bool 明确回复传输一致(const 新语言明确回复事实& 事实) {
    const auto& M=事实.回复;
    const auto& O=事实.输出;
    const auto& Send=事实.实际发送;
    using 方向=新外设消息方向;
    if (!有效(事实.说话者) || !有效(M.消息节点) || !有效(O.消息节点) || !有效(Send.消息节点)
        || M.来源.方向!=方向::接收 || O.来源.方向!=方向::输出 || Send.来源.方向!=方向::发送
        || M.回应消息节点!=O.消息节点 || Send.对应输出消息节点!=O.消息节点
        || !O.关联问题 || !有效(*O.关联问题) || M.正式记录时间.纳秒<=Send.正式记录时间.纳秒)
        return false;
    auto 发送键=O.来源;
    发送键.方向=方向::发送;
    const auto 同一对话框=[&](const 新外设消息信息& 消息) {
        return 消息.场景节点==O.场景节点 && 消息.窗口节点==O.窗口节点
            && 消息.来源.公开宿主会话==O.来源.公开宿主会话 && 消息.来源.对话框标识==O.来源.对话框标识;
    };
    return Send.来源==发送键 && Send.UTF8正文==O.UTF8正文 && 同一对话框(M) && 同一对话框(Send);
}
} // namespace

新接收场景信息保存结果 新_语言类::建立或取得接收场景信息(const 新接收场景信息& v){
    if(v.回复传输 || v.种类==新接收场景信息种类::明确整数短答)
        return {新接收场景信息保存状态::输入拒绝,{}};
    return 保存接收场景信息(v,{});
}

新接收场景信息保存结果 新_语言类::保存接收场景信息(const 新接收场景信息& v,
    std::span<const 基础联合节点快照> 传输保护,const 新说话者调整需求依据* 调整依据,
    const 基础只读预期* 角色保护, bool 现代来源) {
    using S=新接收场景信息保存状态;
    核接收场景信息(v);
    新接收场景信息保存结果 out;std::vector<稳定编码> 通知组;
    {
        std::unique_lock lock(新语言互斥);组织读取现场 r;
        for(const auto& x:读全部场景信息(r))if(x.内容.来源消息==v.来源消息){
            const auto 来源相符 = [&] {
                if (!调整依据 || !x.说话者调整需求
                    || x.说话者调整需求->解释定义 == 调整依据->解释定义) return true;
                if (现代来源) return false;
                const auto& 字段 = r.读(x.说话者调整需求->解释定义).结构.字段组;
                return std::ranges::none_of(字段,[](const auto& 项) {
                    return 项.字段节点 == 节点类型字段
                        && 项.内容 == 基础字段内容{采用键(U键::关系根采用类型)};
                });
            };
            const bool 依据一致=调整依据 ? x.说话者调整需求
                && x.说话者调整需求->内部交互场景==调整依据->内部交互场景
                && x.说话者调整需求->原消息角色事实==调整依据->原消息角色事实
                && x.说话者调整需求->目标特征概念==调整依据->目标特征概念
                && 来源相符() : !x.说话者调整需求;
            const auto 状态=x.内容==v&&依据一致 ? S::精确重复 : S::来源冲突;
            if (现代来源 && 状态==S::精确重复) {
                复核采用保护(std::vector<基础联合节点快照>{传输保护.begin(),传输保护.end()});
                using P = 基础节点组追加状态;
                const auto 角色状态 = 全局基础数据集.核验只读预期(*角色保护);
                if (角色状态==P::资源失败) return {S::资源失败};
                if (角色状态==P::预期不符 || 角色状态==P::节点不存在 || 角色状态==P::引用不存在)
                    return {S::前提已变化};
                组织要求(角色状态==P::已完成);
            }
            if(状态==S::精确重复&&v.回复传输){
                lock.unlock();
                发出问题答案就绪通知({&v.回复传输->关联问题,1});
            }
            return {状态,x.陈述节点};
        }
        组织写入现场 w;const auto root=w.节点(102,0),def=w.写(v);
        w.引用(root,组织键::场景,v.来源场景);w.引用(root,组织键::来源,v.来源消息);w.子(root,组织键::定义,def);
        w.请求.追加字段组.push_back({组键(组织键::登记根),组键(组织键::场景信息登记),基础组内节点引用{root}});
        if(调整依据){
            w.引用(root,组织键::场景需求主体,v.说话者);
            w.引用(root,组织键::场景需求内部场景,调整依据->内部交互场景);
            w.引用(root,组织键::原消息角色依据,调整依据->原消息角色事实);
            w.引用(root,组织键::场景需求解释,调整依据->解释定义);
            w.引用(root,组织键::场景需求特征概念,调整依据->目标特征概念);
            (void)r.读(调整依据->解释定义);
            合入指代只读字段(w.请求.只读预期,*角色保护);
        }
        if (现代来源) {
            for (const auto& 快照 : 传输保护) {
                const auto [位置,新增] = r.快照.try_emplace(快照.结构.节点.编码,快照);
                if (!新增 && !同采用联合(位置->second,快照)) return {S::前提已变化};
            }
        } else {
            for (const auto& 项 : 传输保护) w.请求.预期既有节点组.push_back(项.结构);
        }
        w.保护(r);
        const auto p=全局基础数据集.原子追加节点组(w.请求);
        if(p.状态==基础节点组追加状态::预期不符)return {S::前提已变化,{}};
        if(!传输保护.empty()||调整依据){
            if(p.状态==基础节点组追加状态::资源失败)return {S::资源失败,{}};
            if(p.状态==基础节点组追加状态::节点不存在 || p.状态==基础节点组追加状态::引用不存在)
                return {S::前提已变化,{}};
        }
        组织要求(p.状态==基础节点组追加状态::已完成&&p.新节点组.size()==w.请求.新节点组.size());
        组织读取现场 back;
        for(const auto& x:读全部场景信息(back))if(x.内容.来源消息==v.来源消息){
            组织要求(x.陈述节点==p.新节点组[root]&&x.内容==v
                &&x.说话者调整需求==(调整依据 ? std::optional{*调整依据} : std::nullopt));
            out={S::已保存,x.陈述节点};
        }
        组织要求(out.状态==S::已保存);
        if(!v.回复传输&&!调整依据)通知组=待通知问题(back,v);
    }
    if(v.回复传输)发出问题答案就绪通知({&v.回复传输->关联问题,1});
    else 发出问题答案就绪通知(通知组);
    return out;
}
std::optional<新值陈述信息> 新_语言类::按来源消息读取接收场景信息(稳定编码 来源消息) const {
    组织要求(有效(来源消息));
    std::lock_guard lock(新语言互斥);
    const auto 登记根 = 组键(组织键::登记根);
    const auto 来源键 = 组键(组织键::来源);
    const auto 登记键 = 组键(组织键::场景信息登记);
    for (const auto 键 : {登记根, 来源键, 登记键})
        组织要求(有效(键) && 全局基础数据集.查询节点(键).has_value());

    const auto 源 = 全局基础数据集.查询节点组完整结构({来源消息});
    if (源.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    组织要求(源.状态 == 基础结构操作状态::已完成 && 源.节点组.size() == 1);
    const auto& 原消息 = 源.节点组.front().快照;
    if (!原消息) return std::nullopt;

    组织读取现场 读;
    std::optional<新值陈述信息> 结果;
    for (const auto& 引用 : 原消息->入向字段组) {
        if (引用.字段节点 != 来源键) continue;
        const auto 条目 = 引用.所属节点;
        const auto& 候选 = 读.读(条目);
        const auto 登记次数 = std::ranges::count_if(候选.入向字段组, [&](const auto& 字段) {
            return 字段.所属节点 == 登记根 && 字段.字段节点 == 登记键;
        });
        if (登记次数 == 0) continue;
        组织要求(登记次数 == 1 && !结果);
        auto 信息 = 读场景信息(读, 条目);
        组织要求(信息.内容.来源消息 == 来源消息);
        结果 = std::move(信息);
    }
    return 结果;
}
新自我写入信息保存结果 新_语言类::建立或取得自我写入信息(const 新自我写入语言信息& v){
    using S=新接收场景信息保存状态;
    核自我写入信息(v);
    新自我写入信息保存结果 out;std::vector<稳定编码> 通知组;
    {
        std::lock_guard lock(新语言互斥);组织读取现场 r;
        for(const auto& x:读全部自我写入(r))if(x.内容.写入来源==v.写入来源)
            return {x.内容==v ? S::精确重复 : S::来源冲突,x.节点};
        组织写入现场 w;const auto root=w.节点(105,0),def=w.写(v);
        w.引用(root,组织键::场景,v.来源场景);w.引用(root,组织键::来源,v.写入来源);w.子(root,组织键::定义,def);
        w.请求.追加字段组.push_back({组键(组织键::登记根),组键(组织键::自我写入登记),基础组内节点引用{root}});
        w.保护(r);const auto p=全局基础数据集.原子追加节点组(w.请求);
        if(p.状态==基础节点组追加状态::预期不符)return {S::前提已变化,{}};
        组织要求(p.状态==基础节点组追加状态::已完成&&p.新节点组.size()==w.请求.新节点组.size());
        组织读取现场 back;
        for(const auto& x:读全部自我写入(back))if(x.内容.写入来源==v.写入来源){
            组织要求(x.节点==p.新节点组[root]&&x.内容==v);out={S::已保存,x.节点};
        }
        组织要求(out.状态==S::已保存);
        通知组=待通知问题(back,v.主体存在,v.特征类型,v.时刻);
    }
    发出问题答案就绪通知(通知组);
    return out;
}
新语言问题建立结果 新_语言类::建立或取得出站问题(const 新语言问题定义& v){
    using S=新语言问题建立状态;
    核问题定义(v);
    std::lock_guard lock(新语言互斥);组织读取现场 r;
    for(const auto& q:读全部问题(r))if(q.定义.出站来源==v.出站来源)
        return {q.定义==v ? S::已存在 : S::来源冲突,q.问题节点};
    // 问题只随已留档的出站问句建立：出站来源场景须有同来源的出站具体表达。
    const auto 出站=读出站(r,v.出站来源场景);
    if(!出站||出站->场景!=v.出站来源场景||出站->来源!=v.出站来源)return {S::出站留档不符,{}};
    if(v.场景需求){
        const auto 原需求=读场景信息(r,*v.场景需求);
        if(!原需求.说话者调整需求 || 原需求.内容.说话者!=v.交互者 || v.主体!=v.交互者
            || 原需求.内容.交互场景!=v.交互场景
            || 原需求.说话者调整需求->目标特征概念!=v.被问栏
            || !出站->整数所求 || 出站->整数所求->场景需求来源!=v.场景需求
            || 原需求.内容.目标存在.value_or(稳定编码{})!=出站->整数所求->目标存在)
            return {S::出站留档不符,{}};
    }
    if(v.分界目标 && 出站->正式被询定位!=std::optional{新出站正式被询定位{
            v.分界目标->范围,v.分界目标->特征类型}})return {S::出站留档不符,{}};
    if(v.被问种类==新问题被问种类::整条需求确认){
        if(出站->正式被询定位!=std::optional{新出站正式被询定位{v.出站来源,v.被问栏}}
            || !严格UTF8字节串有效(出站->候选话语原文))return {S::出站留档不符,{}};
        const auto 长度=static_cast<std::uint64_t>(std::ranges::count_if(出站->候选话语原文,
            [](unsigned char 字节){return (字节&0xc0u)!=0x80u;}));
        const auto 项=取原提问所求项(*出站,长度);
        if(!项 || 项->所求角色!=新正式所求项角色::整条需求确认
            || 项->受询者!=v.交互者 || 项->整条需求主体!=v.主体)return {S::出站留档不符,{}};
    }
    组织写入现场 w;const auto root=w.节点(103,0),def=w.写(v);
    w.引用(root,组织键::场景,v.出站来源场景);w.引用(root,组织键::来源,v.出站来源);w.子(root,组织键::定义,def);
    w.请求.追加字段组.push_back({组键(组织键::登记根),组键(组织键::问题登记),基础组内节点引用{root}});
    w.保护(r);const auto p=全局基础数据集.原子追加节点组(w.请求);
    using B = 基础节点组追加状态;
    const bool 现代场景问题 = v.场景需求 && !有效(出站->所用组织知识);
    if (现代场景问题 && p.状态 == B::资源失败) throw std::bad_alloc{};
    if (p.状态 == B::预期不符 || (现代场景问题 && (p.状态 == B::节点不存在 || p.状态 == B::引用不存在)))
        return {S::前提已变化,{}};
    组织要求(p.状态==B::已完成&&p.新节点组.size()==w.请求.新节点组.size());
    组织读取现场 back;
    for(const auto& q:读全部问题(back))if(q.定义.出站来源==v.出站来源){
        组织要求(q.问题节点==p.新节点组[root]&&q.定义==v&&!q.答案);return {S::已建立,q.问题节点};
    }
    组织要求(false);return {};
}
namespace {
using 原提问状态 = 新正式发送原提问状态;

std::optional<新正式提问所求项> 取原提问所求项(const 新出站具体表达信息& 原文, std::uint64_t 长度) {
    bool 已到句末 = false;
    for (std::size_t i = 0; i < 原文.候选话语原文.size();) {
        const auto 字 = 读取已校验码点(原文.候选话语原文,i);
        if (字 == 0x20 || 字 == 0x09 || 字 == 0x3000) continue;
        if (字 == 0x0a || 字 == 0x0d || 字 == U'!' || 字 == U'?' || 字 == U'.' || 字 == 0x3002
            || 字 == 0xff01 || 字 == 0xff1f) {
            已到句末 = true;
        } else if (已到句末) return {};
    }
    const auto& 网 = 原文.关系实例树;
    if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::疑问)
        return {};
    const auto& 顶 = 网.根.value();
    const auto 按编号 = [&](std::int64_t 编号) {
        return std::ranges::find(网.内容项组,编号,&新关系出现::编号);
    };
    const auto* 场景规格 = 原文.整数所求 && 原文.整数所求->场景需求来源 ? &*原文.整数所求 : nullptr;
    const auto 根 = 按编号(顶.内容引用);
    const auto* 询问 = 根 == 网.内容项组.end() ? nullptr : std::get_if<新内容算子>(&根->内容);
    const bool 整条确认=询问 && 询问->确认范围==新确认范围::真值
        && 原文.正式被询定位 && !原文.整数所求
        && 原文.正式被询定位->信息节点==原文.来源;
    if (!询问 || 根->编号 < 0 || 询问->种类 != 新内容算子种类::态度
        || 询问->态度种类 != 新态度种类::询问
        || (!整条确认 && 询问->确认范围 != 新确认范围::填项内容)
        || 询问->内容引用组.size() != 1 || 网.内容项组.size() != (场景规格 || 整条确认 ? 3u : 2u)) return {};
    if (!根->原文范围组.empty() && 根->原文范围组 != std::vector<新含义原文范围>{
        {0,static_cast<std::int64_t>(长度)}}) return {};
    const auto 人 = [&](std::string_view 名称) -> std::optional<稳定编码> {
        const auto 项 = std::ranges::find_if(询问->角色组,[&](const auto& 角色) { return 角色.名称 == 名称; });
        if (项 == 询问->角色组.end()) return {};
        const auto* 绑定 = std::get_if<新绑定指称>(&项->指称);
        if (!绑定 || 绑定->类别 != 新指称类别::存在 || !有效(绑定->节点)) return {};
        return 绑定->节点;
    };
    const auto 询问者 = 人("询问者"), 受询者 = 人("受询者");
    if (!询问者 || !受询者 || 询问者 == 受询者) return {};
    auto 内容 = 按编号(询问->内容引用组.front());
    if (内容 == 网.内容项组.end() || 内容 == 根 || 内容->编号 < 0) return {};
    const auto 有疑问角色 = [](const auto& 角色组) {
        return std::ranges::any_of(角色组,[](const auto& r) {
            return std::holds_alternative<新疑问代词实例>(r.指称);
        });
    };
    if (有疑问角色(询问->角色组) || 有疑问角色(根->角色映射) || 有疑问角色(内容->角色映射)) return {};
    if (整条确认) {
        if(询问->角色组.size()!=2) return {};
        const auto* 期望=std::get_if<新内容算子>(&内容->内容);
        if(!期望 || 期望->种类!=新内容算子种类::态度
            || (期望->态度种类!=新态度种类::需要 && 期望->态度种类!=新态度种类::期望)
            || 期望->角色组.size()!=1 || 期望->角色组.front().名称!="持有者"
            || 期望->内容引用组.size()!=1) return {};
        const auto* 持有者=std::get_if<新绑定指称>(&期望->角色组.front().指称);
        if(!持有者 || 持有者->类别!=新指称类别::存在 || !有效(持有者->节点)) return {};
        const auto 后件=按编号(期望->内容引用组.front());
        if(后件==内容 || 后件==根 || 后件==网.内容项组.end() || 后件->编号<0 || 有疑问角色(后件->角色映射)) return {};
        const auto* 静态=std::get_if<新静态含义单元>(&后件->内容);
        if(!静态 || 静态->时间 || 静态->范围) return {};
        const auto* 主体=std::get_if<新绑定指称>(&静态->主体);
        const auto* 谓项=std::get_if<新特征值谓项>(&静态->谓项);
        if(!主体 || 主体->类别!=新指称类别::存在 || !有效(主体->节点) || !谓项) return {};
        const auto* 特征=std::get_if<新绑定指称>(&谓项->特征类型);
        const auto* 值=std::get_if<新类型化表达值>(&谓项->值);
        if(const auto* 指称=std::get_if<新表达指称>(&谓项->值))
            值=std::get_if<新类型化表达值>(指称);
        const auto FT=原文.正式被询定位->特征类型;
        if(!特征 || 特征->类别!=新指称类别::特征类型 || 特征->节点!=FT
            || !值 || 值->类型!=FT || !有效(值->单位) || !std::holds_alternative<std::int64_t>(值->准确值)) return {};
        return 新正式提问所求项{根->编号,内容->编号,后件->编号,FT,*询问者,*受询者,
            新正式所求项角色::整条需求确认,FT,持有者->节点};
    }
    if (场景规格) {
        const auto* 期望 = std::get_if<新内容算子>(&内容->内容);
        if (!期望 || 期望->种类!=新内容算子种类::态度 || 期望->态度种类!=新态度种类::期望
            || 期望->角色组.size()!=1 || 期望->角色组.front().名称!="持有者"
            || 期望->内容引用组.size()!=1) return {};
        const auto* 持有者=std::get_if<新绑定指称>(&期望->角色组.front().指称);
        if (!持有者 || 持有者->类别!=新指称类别::存在 || 持有者->节点!=*受询者) return {};
        const auto 目标=按编号(期望->内容引用组.front());
        if (目标==内容 || 目标==根 || 目标==网.内容项组.end() || 有疑问角色(目标->角色映射)) return {};
        内容=目标;
    }
    const 新疑问代词实例* 待求 = nullptr;
    std::optional<稳定编码> 特征类型;
    auto 角色 = 新正式所求项角色::目标存在;
    if (const auto* 静态 = std::get_if<新静态含义单元>(&内容->内容)) {
        const auto 是疑问 = [](const auto& 指称) { return std::holds_alternative<新疑问代词实例>(指称); };
        if (是疑问(静态->主体) || (静态->时间 && 是疑问(*静态->时间))
            || (静态->范围 && 是疑问(*静态->范围))) return {};
        const auto* 谓项 = std::get_if<新特征值谓项>(&静态->谓项);
        const auto* 被问特征 = 谓项 ? std::get_if<新绑定指称>(&谓项->特征类型) : nullptr;
        const auto* 指称 = 谓项 ? std::get_if<新表达指称>(&谓项->值) : nullptr;
        if (!被问特征 || 被问特征->类别 != (场景规格 ? 新指称类别::概念 : 新指称类别::特征类型)
            || !有效(被问特征->节点)) return {};
        if (场景规格) {
            if (有效(场景规格->目标存在)) {
                const auto* 主体=std::get_if<新绑定指称>(&静态->主体);
                if(!主体 || 主体->类别!=新指称类别::存在 || 主体->节点!=场景规格->目标存在) return {};
            } else {
                const auto* 主体=std::get_if<新名称描述指称>(&静态->主体);
                if(!主体 || 主体->名称.empty() || 主体->描述内容) return {};
            }
            if (被问特征->节点!=场景规格->待完善字段 || 静态->时间 || 静态->范围) return {};
        }
        if (指称) 待求 = std::get_if<新疑问代词实例>(指称);
        特征类型 = 被问特征->节点;
        角色 = 场景规格 ? 新正式所求项角色::场景期望值 : 新正式所求项角色::特征载荷;
    } else if (const auto* 需要 = std::get_if<新内容算子>(&内容->内容)) {
        if (需要->种类 != 新内容算子种类::态度 || 需要->态度种类 != 新态度种类::需要) return {};
        for (const auto& r : 需要->角色组) {
            const auto* 实例 = std::get_if<新疑问代词实例>(&r.指称);
            if (!实例) continue;
            if (r.名称 != "目标存在" || 待求) return {};
            待求 = 实例;
        }
    }
    if (!待求 || 待求->局部指称编号 < 0 || 待求->询问内容 != 根->编号
        || !有效(待求->待求类型概念) || 待求->类型取材步骤) return {};
    if (场景规格 && (角色!=新正式所求项角色::场景期望值 || 待求->待求类型概念!=场景规格->特征类型)) return {};
    return 新正式提问所求项{根->编号,内容->编号,待求->局部指称编号,待求->待求类型概念,*询问者,*受询者,角色,特征类型};
}

std::vector<std::uint64_t> 编码原提问证据(const 新外设消息信息& Send,稳定编码 O,
    std::uint64_t 长度,const 新正式提问所求项& 项) {
    return {Send.消息节点.值,Send.场景节点.值,Send.窗口节点.值,O.值,
        static_cast<std::uint64_t>(Send.来源.方向),static_cast<std::uint64_t>(Send.正式记录时间.纳秒),
        0,长度,static_cast<std::uint64_t>(项.询问内容编号),static_cast<std::uint64_t>(项.被询内容编号),
        static_cast<std::uint64_t>(项.待求编号)};
}

std::optional<std::vector<std::uint64_t>> 读原提问证据(组织读取现场& 读,稳定编码 节点) {
    const auto 字段 = 读.字段(节点,组织键::已发原提问证据);
    if (字段.empty()) return {};
    组织要求(字段.size() == 1);
    const auto& 数值 = std::get<std::vector<std::uint64_t>>(std::get<基础值>(字段.front()).材料);
    组织要求(数值.size() == 11 && 数值[0] && 数值[1] && 数值[2] && 数值[3]
        && 数值[4] == static_cast<std::uint64_t>(新外设消息方向::发送)
        && std::in_range<std::int64_t>(数值[5]) && 数值[6] == 0 && 数值[7]
        && std::in_range<std::int64_t>(数值[7]));
    return 数值;
}

新正式发送原提问结果 回读原提问(组织读取现场& 读,稳定编码 M) {
    std::optional<新正式发送原提问信息> 结果;
    for (const auto& 字段 : 读.字段(组键(组织键::登记根),组织键::出站登记)) {
        const auto 节点 = std::get<稳定编码>(字段);
        const auto 证据 = 读原提问证据(读,节点);
        if (!证据 || 证据->front() != M.值) continue;
        if (结果) return {原提问状态::结构不一致};
        auto 原文 = 读出站(读,读.引用(节点,组织键::场景));
        if (!原文 || 原文->节点 != 节点) return {原提问状态::结构不一致};
        const auto& 值 = *证据;
        if (!新_语言类::严格UTF8字节串有效(原文->候选话语原文)) return {原提问状态::结构不一致};
        const auto 长度 = static_cast<std::uint64_t>(std::ranges::count_if(原文->候选话语原文,
            [](unsigned char 字节) { return (字节 & 0xc0u) != 0x80u; }));
        auto 项 = 取原提问所求项(*原文,长度);
        if (!项 || 长度 != 值[7] || !std::cmp_equal(项->询问内容编号,值[8])
            || !std::cmp_equal(项->被询内容编号,值[9]) || !std::cmp_equal(项->待求编号,值[10]))
            return {原提问状态::结构不一致};
        结果 = 新正式发送原提问信息{M,稳定编码{值[1]},稳定编码{值[2]},稳定编码{值[3]},
            static_cast<std::int64_t>(值[5]),{值[6],值[7]},std::move(*原文),*项};
    }
    return 结果 ? 新正式发送原提问结果{原提问状态::已完成,std::move(结果)}
        : 新正式发送原提问结果{原提问状态::未找到};
}
}


新正式发送原提问结果 新_语言类::同步正式发送原提问(稳定编码 M) {
    using S = 新正式发送原提问状态;
    using R = 新接收指代调用状态;
    using A = 基础节点组追加状态;
    try {
        auto 材料 = 读取正式消息角色(M,新外设消息方向::发送);
        switch (材料.状态) {
        case R::已完成: break;
        case R::未找到: return {S::未找到};
        case R::输入拒绝: return {S::输入拒绝};
        case R::前提已变化: return {S::前提已变化};
        case R::资源失败: return {S::资源失败};
        default: return {S::结构不一致};
        }
        const auto& Send = 材料.信息->消息;
        const auto& O = 材料.信息->对应待发输出;
        if (!O || !O->关联问题) return {S::未找到};
        if (Send.对应输出消息节点 != O->消息节点 || O->来源.方向 != 新外设消息方向::输出
            || Send.场景节点 != O->场景节点 || Send.窗口节点 != O->窗口节点
            || Send.来源.来源序号 != O->来源.来源序号 || Send.UTF8正文 != O->UTF8正文
            || Send.正式记录时间.纳秒 < O->正式记录时间.纳秒)
            return {S::结构不一致};
        const auto 长度 = static_cast<std::uint64_t>(std::ranges::count_if(Send.UTF8正文,
            [](unsigned char 字节) { return (字节 & 0xc0u) != 0x80u; }));
        if (!长度 || !std::in_range<std::int64_t>(长度)) return {S::范围未支持};
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        std::optional<新语言问题信息> 运输定位;
        for (const auto& q : 读全部问题(读))
            if (q.问题节点 == O->关联问题) 运输定位 = q;
        if (!运输定位 || 运输定位->定义.交互场景 != Send.场景节点
            || 运输定位->定义.提问时刻 > Send.正式记录时间.纳秒)
            return {S::前提已变化};
        const auto 原文 = 读出站(读,运输定位->定义.出站来源场景);
        if (!原文 || 原文->来源 != 运输定位->定义.出站来源 || 原文->候选话语原文 != Send.UTF8正文)
            return {S::前提已变化};
        const auto 所求 = 取原提问所求项(*原文,长度);
        if (!所求) return {S::范围未支持};
        if ((材料.信息->说话者 && 材料.信息->说话者 != 所求->询问者)
            || (材料.信息->受话者 && 材料.信息->受话者 != 所求->受询者))
            return {S::前提已变化};
        if (运输定位->定义.场景需求
            && (材料.信息->内部交互场景!=读场景信息(读,*运输定位->定义.场景需求).说话者调整需求->内部交互场景 || !材料.信息->事实
                || 材料.信息->说话者!=所求->询问者 || 材料.信息->受话者!=所求->受询者))
            return {S::前提已变化};
        const bool 整条确认=所求->所求角色==新正式所求项角色::整条需求确认;
        if(整条确认!=(运输定位->定义.被问种类==新问题被问种类::整条需求确认)
            || (整条确认 && (!材料.信息->内部交互场景 || !材料.信息->事实
                || 材料.信息->说话者!=所求->询问者 || 材料.信息->受话者!=所求->受询者)))
            return {S::前提已变化};
        const auto 编码 = 编码原提问证据(Send,O->消息节点,长度,*所求);
        auto 现行 = 回读原提问(读,M);
        if (现行.状态 == S::已完成) {
            if (!现行.信息 || 现行.信息->原提问.节点 != 原文->节点
                || 读原提问证据(读,原文->节点) != 编码) return {S::前提已变化};
            return 现行;
        }
        if (现行.状态 != S::未找到) return 现行;
        if (读原提问证据(读,原文->节点)) return {S::前提已变化};
        组织写入现场 写;
        const auto 已发键 = 组键(组织键::已发原提问证据);
        写.请求.追加字段组.push_back({原文->节点,已发键,基础值{编码}});
        写.保护(读);
        写.请求.只读预期.节点组.push_back({已发键});
        if ((原文->整数所求 || 整条确认) && 材料.信息->内部交互场景 && 材料.信息->事实
            && 材料.信息->说话者==所求->询问者 && 材料.信息->受话者==所求->受询者) {
            写.请求.追加字段组.push_back({原文->节点,组键(组织键::原提问内部场景),
                *材料.信息->内部交互场景});
            写.请求.追加字段组.push_back({原文->节点,组键(组织键::原消息角色依据),*材料.信息->事实});
            写.请求.只读预期.节点组.push_back({组键(组织键::原提问内部场景)});
            写.请求.只读预期.节点组.push_back({组键(组织键::原消息角色依据)});
            写.请求.只读预期.节点组.push_back({*材料.信息->内部交互场景});
        }
        合入指代只读字段(写.请求.只读预期,材料.信息->证据预期);
        const auto 发布 = 全局基础数据集.原子追加节点组(写.请求);
        if (发布.状态 == A::预期不符) return {S::前提已变化};
        if (发布.状态 == A::资源失败) return {S::资源失败};
        if (发布.状态 != A::已完成) return {S::结构不一致};
        组织读取现场 最新;
        auto 回读 = 回读原提问(最新,M);
        if (回读.状态 != S::已完成 || !回读.信息 || 回读.信息->原提问.节点 != 原文->节点)
            return {S::结构不一致};
        return 回读;
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (const std::logic_error&) { return {S::结构不一致}; }
      catch (const std::bad_variant_access&) { return {S::结构不一致}; }
}

namespace {
std::optional<新问题答案查询结果> 投影原所求项答复(组织读取现场&,const 新语言问题定义&);
void 投影问题当前答复(组织读取现场& r,新语言问题信息& q) {
    if(const auto 结果=投影原所求项答复(r,q.定义))
        q.答案=结果->答案组.empty() ? std::nullopt : std::optional{结果->答案组.front()};
}
}

std::optional<新语言问题信息> 新_语言类::读取问题(稳定编码 问题节点) const {
    std::lock_guard lock(新语言互斥);组织读取现场 r;
    for(auto& q:读全部问题(r))if(q.问题节点==问题节点){
        投影问题当前答复(r,q);
        return std::move(q);
    }
    return std::nullopt;
}
std::optional<新语言问题信息> 新_语言类::按出站来源读取问题(稳定编码 出站来源) const {
    组织要求(有效(出站来源));
    std::lock_guard lock(新语言互斥);组织读取现场 r;
    for(auto& q:读全部问题(r))if(q.定义.出站来源==出站来源){
        投影问题当前答复(r,q);
        return std::move(q);
    }
    return std::nullopt;
}
std::vector<新语言问题信息> 新_语言类::查询同结构问题(稳定编码 被认知需求,稳定编码 主体,稳定编码 被问栏) const {
    组织要求(有效(被认知需求)&&有效(主体)&&有效(被问栏));
    std::lock_guard lock(新语言互斥);组织读取现场 r;std::vector<新语言问题信息> out;
    for(auto& q:读全部问题(r))
        if(q.定义.被问种类!=新问题被问种类::原文分界&&q.定义.被认知需求==被认知需求
            &&q.定义.主体==主体&&q.定义.被问栏==被问栏) {
            投影问题当前答复(r,q);
            out.push_back(std::move(q));
        }
    return out;
}
std::optional<新整条需求确认答复> 新_语言类::保存正式整条需求确认答复(
    稳定编码 M,稳定编码 接收来源场景) {
    if(!有效(接收来源场景))return {};
    return 处理正式整条需求确认答复(M,接收来源场景);
}

std::optional<新整条需求确认答复> 新_语言类::读取正式整条需求确认答复(稳定编码 M) const {
    return 处理正式整条需求确认答复(M,{});
}

std::optional<新整条需求确认答复> 新_语言类::处理正式整条需求确认答复(
    稳定编码 M,std::optional<稳定编码> 接收来源场景) const {
    using R=新接收指代调用状态;
    if(!有效(M))return {};
    const auto 核角色读取=[](const auto& 角色){
        if(角色.状态==R::资源失败)throw std::bad_alloc{};
        if(角色.状态==R::结构不一致)throw std::logic_error("整条需求确认读取正式消息角色失败");
        return 角色.状态==R::已完成;
    };
    const auto 接收=读取正式消息角色(M,新外设消息方向::接收);
    if(!核角色读取(接收))return {};
    组织要求(接收.信息.has_value());
    const auto& 收=*接收.信息;
    const auto O=收.消息.回应消息节点;
    if(!O || !收.事实 || !收.说话者 || !收.受话者 || !收.内部交互场景
        || (接收来源场景 && *接收来源场景!=收.消息.场景节点))return {};
    const auto& 原文=收.消息.UTF8正文;
    const auto 结论=原文=="确认。"?1:原文=="不确认。"?2:0;
    if(!结论)return {};

    // 先按正式发送凭据取得 Send，再在语言锁外读原消息角色。
    稳定编码 Send;
    {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        for(const auto& q:读全部问题(读)){
            if(q.定义.被问种类!=新问题被问种类::整条需求确认
                || q.定义.交互场景!=收.消息.场景节点)continue;
            const auto 文=读出站(读,q.定义.出站来源场景);
            if(!文)continue;
            const auto 证据=读原提问证据(读,文->节点);
            if(!证据 || (*证据)[3]!=O->值)continue;
            组织要求(!有效(Send));
            Send=稳定编码{证据->front()};
        }
    }
    if(!有效(Send))return {};
    const auto 发送=读取正式消息角色(Send,新外设消息方向::发送);
    if(!核角色读取(发送))return {};
    组织要求(发送.信息.has_value());
    const auto& 发=*发送.信息;
    if(!发.对应待发输出 || !发.事实 || !发.说话者 || !发.受话者
        || 发.内部交互场景!=收.内部交互场景 || 发.说话者!=收.受话者 || 发.受话者!=收.说话者
        || !明确回复传输一致({收.消息,*发.对应待发输出,发.消息,*收.说话者,{}}))return {};
    const auto Q=*发.对应待发输出->关联问题;
    基础只读预期 角色预期=收.证据预期;
    合入指代只读字段(角色预期,发.证据预期);

    std::lock_guard 锁(新语言互斥);
    const auto 读取问答=[&](组织读取现场& 读) -> std::optional<std::pair<新语言问题信息,整条确认答复记录>> {
        const auto 问题组=读全部问题(读);
        const auto 问题=std::ranges::find(问题组,Q,&新语言问题信息::问题节点);
        if(问题==问题组.end() || 问题->定义.被问种类!=新问题被问种类::整条需求确认
            || 问题->定义.交互场景!=收.消息.场景节点 || 问题->定义.交互者!=*收.说话者)return {};
        const auto 原提问=回读原提问(读,Send);
        组织要求(原提问.状态!=原提问状态::结构不一致);
        if(!原提问.信息 || 原提问.信息->对应O!=*O
            || 原提问.信息->外设窗口!=收.消息.窗口节点
            || 原提问.信息->原提问.来源!=问题->定义.出站来源
            || 原提问.信息->原提问.场景!=问题->定义.出站来源场景
            || 原提问.信息->原提问.候选话语原文!=发.消息.UTF8正文
            || 原提问.信息->所求项.所求角色!=新正式所求项角色::整条需求确认
            || 原提问.信息->所求项.整条需求主体!=问题->定义.主体
            || 原提问.信息->所求项.被询特征类型!=问题->定义.被问栏
            || 原提问.信息->所求项.询问者!=*发.说话者
            || 原提问.信息->所求项.受询者!=*收.说话者
            || 读.引用(原提问.信息->原提问.节点,组织键::原提问内部场景)!=*收.内部交互场景
            || 读.引用(原提问.信息->原提问.节点,组织键::原消息角色依据)!=*发.事实)return {};
        return std::pair{*问题,整条确认答复记录{Q,原提问.信息->原提问.节点,Send,*O,M,
            问题->定义.出站来源,问题->定义.被认知需求,*收.内部交互场景,
            *发.说话者,*收.说话者,*收.事实,*发.事实,结论}};
    };
    const auto 投影=[&](组织读取现场& 读,const 新语言问题信息& 问题,
            const 整条确认答复记录& 期望) -> std::optional<新整条需求确认答复> {
        if(!问题.答案)return {};
        const auto A=问题.答案->答案信息;
        std::set<稳定编码> 路径;
        const auto 材料=组织读值<整条确认答复记录>(读,读.引用(A,组织键::定义),路径);
        组织要求(读.引用(A,组织键::来源)==材料.回复 && 材料.原问题==Q
            && (材料.结论==1 || 材料.结论==2));
        if(材料!=期望 || 读.引用(A,组织键::场景)!=收.消息.场景节点)return {};
        auto 完整保护=读.保护();
        std::erase_if(完整保护,[](const auto& 节点){
            return 节点.结构.节点.编码==组键(组织键::登记根);
        });
        return 新整条需求确认答复{A,Q,材料.原提问,Send,*O,M,材料.内容版本,材料.被认知需求,
            材料.内部交互场景,材料.询问者,材料.受询者,材料.结论==1,角色预期,std::move(完整保护)};
    };
    组织读取现场 读;
    const auto 问答=读取问答(读);
    if(!问答)return {};
    const auto& [问题,材料]=*问答;
    if(问题.答案 || !接收来源场景)return 投影(读,问题,材料);
    组织写入现场 写;
    const auto A=写.节点(整条确认答复组织类型,0);
    写.引用(A,组织键::来源,M);
    写.引用(A,组织键::场景,*接收来源场景);
    写.子(A,组织键::定义,写.写(材料));
    写.请求.追加字段组.push_back({Q,组键(组织键::答案),基础组内节点引用{A}});
    写.请求.追加字段组.push_back({Q,组键(组织键::答案来源),
        基础值{static_cast<std::int64_t>(新问题答案来源::整条需求确认)}});
    写.保护(读);
    写.请求.只读预期=std::move(角色预期);
    const auto 发布=全局基础数据集.原子追加节点组(写.请求);
    if(发布.状态==基础节点组追加状态::预期不符)return {};
    if(发布.状态==基础节点组追加状态::资源失败)throw std::bad_alloc{};
    组织要求(发布.状态==基础节点组追加状态::已完成 && 发布.新节点组.size()==写.请求.新节点组.size());
    组织读取现场 回读;
    const auto 已保存=读取问答(回读);
    组织要求(已保存 && 已保存->first.答案 && 已保存->first.答案->答案信息==发布.新节点组[A]);
    合入指代只读字段(角色预期,收.证据预期);
    合入指代只读字段(角色预期,发.证据预期);
    const auto 结果=投影(回读,已保存->first,材料);
    组织要求(结果.has_value());
    return 结果;
}

namespace {
constexpr std::int64_t 原消息整数答复类型=118;
using 原答复状态=新原所求项答复状态;

std::optional<稳定编码> 读可选组织引用(组织读取现场& r,稳定编码 id,组织键 k) {
    const auto 组=r.字段(id,k);
    组织要求(组.size()<=1);
    return 组.empty() ? std::nullopt : std::optional{std::get<稳定编码>(组.front())};
}

新原所求项答复信息 读正式场景整数答复(组织读取现场& r,稳定编码 A);

新原所求项答复信息 读原消息整数答复(组织读取现场& r,稳定编码 A) {
    if (r.整数(A,组织键::类型) == 0) return 读正式场景整数答复(r,A);
    组织要求(r.整数(A,组织键::类型)==原消息整数答复类型);
    const auto 字段=r.唯一(A,组织键::来源);
    const auto& 来源=std::get<std::vector<std::uint64_t>>(std::get<基础值>(字段).材料);
    组织要求(来源.size()==3 && 来源[0] && std::in_range<std::int64_t>(来源[1]) && 来源[2]);
    const auto 原文=std::get<std::string>(std::get<基础值>(r.唯一(A,组织键::原文)).材料);
    const auto 所求项=读可选组织引用(r,A,组织键::答复所求项);
    const auto 关系=读可选组织引用(r,A,组织键::答复关系概念);
    const auto 前版=读可选组织引用(r,A,组织键::答复前版);
    const auto 旧值组=r.字段(A,组织键::答复指明原整数);
    组织要求(旧值组.size()<=1 && 所求项.has_value()==关系.has_value() && (!前版 || 所求项));
    const auto 旧值=旧值组.empty() ? std::nullopt : std::optional{r.整数(A,组织键::答复指明原整数)};
    const auto 资格组=r.字段(A,组织键::开放域答复资格);
    组织要求(资格组.size()<=1 && (资格组.empty()||!所求项));
    auto 保存状态=所求项 ? 原答复状态::已关联 : 原答复状态::待确认;
    if(!资格组.empty()) {
        const auto 码=r.整数(A,组织键::开放域答复资格);
        组织要求(码>=static_cast<std::int64_t>(原答复状态::值域未覆盖)
            &&码<=static_cast<std::int64_t>(原答复状态::问题值域版本过期));
        保存状态=static_cast<原答复状态>(码);
    }
    return {A,稳定编码{来源[0]},r.引用(A,组织键::场景),r.引用(A,组织键::答复单位),
        所求项,关系,前版,static_cast<std::int64_t>(来源[1]),r.整数(A,组织键::值),来源[2],原文,旧值,保存状态};
}

std::optional<稳定编码> 查原消息整数答复(组织读取现场& 读,稳定编码 M) {
    std::optional<稳定编码> 命中;
    for (const auto& 项:读.字段(组键(组织键::登记根),组织键::整数答复登记)) {
        const auto A=std::get<稳定编码>(项);
        const auto 类型=读.整数(A,组织键::类型);
        const auto 来源字段=读.唯一(A,组织键::来源);
        稳定编码 来源;
        if (类型==0) {
            来源=std::get<稳定编码>(来源字段);
        } else {
            组织要求(类型==原消息整数答复类型);
            const auto& 历史来源=std::get<std::vector<std::uint64_t>>(std::get<基础值>(来源字段).材料);
            组织要求(历史来源.size()==3);
            来源=稳定编码{历史来源.front()};
        }
        组织要求(有效(来源));
        if (来源!=M) continue;
        组织要求(!命中);
        命中=A;
    }
    return 命中;
}

void 复核整数答复来源(const 组织读取现场& 读) {
    using P=基础节点组追加状态;
    const auto 核验=全局基础数据集.核验联合节点预期(读.保护());
    if (核验==P::资源失败) throw 采用状态::资源失败;
    if (核验==P::预期不符 || 核验==P::节点不存在 || 核验==P::引用不存在)
        throw 采用状态::前提已变化;
    组织要求(核验==P::已完成);
}

struct 原整数所求项 final {
    稳定编码 节点, 原提问;
    新正式提问所求项 语义;
    新出站整数所求规格 规格;
};

std::optional<原整数所求项> 读原整数所求项(组织读取现场& r,稳定编码 原提问,
    const std::vector<std::uint64_t>& 证据) {
    std::vector<std::pair<稳定编码,新疑问代词实例>> 实例组;
    auto* const 先前收集=std::exchange(r.收集所求项,&实例组);
    const auto 原文=读出站(r,r.引用(原提问,组织键::场景));
    r.收集所求项=先前收集;
    组织要求(原文 && 原文->节点==原提问);
    if(!原文->整数所求)return {};
    const auto 项=取原提问所求项(*原文,证据[7]);
    组织要求(项&&项->所求角色==(原文->整数所求->场景需求来源 ? 新正式所求项角色::场景期望值 : 新正式所求项角色::特征载荷)&&项->被询特征类型==原文->整数所求->待完善字段
        &&std::cmp_equal(项->询问内容编号,证据[8])&&std::cmp_equal(项->被询内容编号,证据[9])
        &&std::cmp_equal(项->待求编号,证据[10]));
    组织要求(实例组.size()==1);
    const auto& [节点,实例]=实例组.front();
    组织要求(实例.局部指称编号==项->待求编号 && 实例.询问内容==项->询问内容编号
        &&实例.待求类型概念==项->待求类型概念);
    return 原整数所求项{节点,原提问,*项,*原文->整数所求};
}

新关系实例树 形成正式场景整数答网(const 新出站具体表达信息& 原问,
    const 新正式提问所求项& 所求,稳定编码 场景,std::int64_t 数值,std::int64_t 长度,稳定编码 单位词) {
    const auto& 原网=原问.关系实例树.内容项组;
    const auto 根=std::ranges::find(原网,所求.询问内容编号,&新关系出现::编号);
    const auto 静态叶=std::ranges::find(原网,所求.被询内容编号,&新关系出现::编号);
    组织要求(根!=原网.end() && 静态叶!=原网.end() && 原问.整数所求);
    const auto& 询问=std::get<新内容算子>(根->内容);
    组织要求(询问.内容引用组.size()==1);
    const auto 期望=std::ranges::find(原网,询问.内容引用组.front(),&新关系出现::编号);
    组织要求(期望!=原网.end());
    const auto& 态度=std::get<新内容算子>(期望->内容);
    组织要求(态度.态度种类==新态度种类::期望 && 态度.内容引用组==std::vector{静态叶->编号});

    auto 静态=std::get<新静态含义单元>(静态叶->内容);
    auto& 谓项=std::get<新特征值谓项>(静态.谓项);
    const auto& 规格=*原问.整数所求;
    谓项.值=新类型化表达值{规格.特征类型,规格.单位,数值};
    新关系实例树 网;
    网.所属语言场景=场景;
    网.根=新关系根定位{{},新表达用途::陈述,期望->编号};
    网.内容项组.push_back({期望->编号,态度});
    网.内容项组.push_back({静态叶->编号,std::move(静态),{{0,长度}}});
    if (有效(单位词)) 网.内容项组.back().所用知识组.push_back(单位词);
    核验关系实例树结构(网);
    return 网;
}

新原所求项答复信息 读正式场景整数答复(组织读取现场& r,稳定编码 A) {
    const auto 原提问=r.引用(A,组织键::答复原提问);
    const auto 证据=读原提问证据(r,原提问);
    组织要求(证据.has_value());
    const auto 原问=读出站(r,r.引用(原提问,组织键::场景));
    const auto H=读原整数所求项(r,原提问,*证据);
    const auto 场景=r.引用(A,组织键::场景);
    const auto M=r.引用(A,组织键::来源);
    const auto 关系=r.引用(A,组织键::答复关系概念);
    const auto 历史=r.字段(r.引用(A,组织键::答复所求项),组织键::答复历史);
    组织要求(原问 && 原问->节点==原提问 && H && H->节点==r.引用(A,组织键::答复所求项)
        && H->语义.所求角色==新正式所求项角色::场景期望值
        && std::ranges::count(历史,基础字段内容{A})==1
        && r.引用(A,组织键::原提问内部场景)==r.引用(原提问,组织键::原提问内部场景));
    const auto 正文=std::get<std::string>(std::get<基础值>(r.唯一(A,组织键::原文)).材料);
    组织要求(!正文.empty() && 新_语言类::严格UTF8字节串有效(正文));
    const auto 长度=std::ranges::count_if(正文,[](unsigned char b){return (b&0xc0u)!=0x80u;});
    std::set<稳定编码> 路径;
    const auto UTC=组织读值<std::int64_t>(r,r.引用(A,组织键::定义),路径);
    const auto 网=组织读值<新关系实例树>(r,r.引用(A,组织键::关系实例树),路径);
    组织要求(UTC>static_cast<std::int64_t>((*证据)[5]) && 网.内容项组.size()==2);
    const auto& 叶=网.内容项组.back();
    const auto& 值=std::get<新类型化表达值>(std::get<新特征值谓项>(std::get<新静态含义单元>(叶.内容).谓项).值);
    const auto 数值=std::get<std::int64_t>(值.准确值);
    组织要求(叶.所用知识组.size()<=1 && 网==形成正式场景整数答网(*原问,H->语义,场景,数值,长度,
        叶.所用知识组.empty() ? 稳定编码{} : 叶.所用知识组.front()));
    return {A,M,场景,值.单位,H->节点,关系,{},UTC,数值,static_cast<std::uint64_t>(长度),
        正文,{},原答复状态::已关联,稳定编码{证据->front()}};
}
std::optional<稳定编码> 读原提问等待键(组织读取现场& r,稳定编码 原提问) {
    const auto 来源=r.引用(原提问,组织键::来源);
    const auto 场景=r.引用(原提问,组织键::场景);
    std::optional<稳定编码> 结果;
    for(const auto& f:r.字段(组键(组织键::登记根),组织键::问题登记)) {
        const auto Q=std::get<稳定编码>(f);
        if(r.引用(Q,组织键::来源)!=来源||r.引用(Q,组织键::场景)!=场景)continue;
        组织要求(!结果&&r.整数(Q,组织键::类型)==103);
        结果=Q;
    }
    return 结果;
}

新正式整数补问答复结果 读正式整数补问答复(组织读取现场& r,const 新出站具体表达信息& 原文,
    稳定编码 答复关系,std::optional<稳定编码> 历史答复={},稳定编码 正式答复关系={},
    std::optional<稳定编码> 固定场景答复={}) {
    using S=新正式整数补问答复状态;
    if(!原文.整数所求)return {S::非本类};
    if(!有效(答复关系) && !有效(正式答复关系))return {S::正式材料暂不可用};
    const auto Send=读原提问证据(r,原文.节点);
    const auto 场景=读可选组织引用(r,原文.节点,组织键::原提问内部场景);
    if(!Send||!场景)return {S::等待};
    组织要求(读可选组织引用(r,原文.节点,组织键::原消息角色依据).has_value());
    const auto 项=读原整数所求项(r,原文.节点,*Send);
    组织要求(项.has_value());
    const auto 内容=std::ranges::find(原文.关系实例树.内容项组,项->语义.被询内容编号,&新关系出现::编号);
    组织要求(内容!=原文.关系实例树.内容项组.end());
    const auto* 静态=std::get_if<新静态含义单元>(&内容->内容);
    const auto* 主体=静态 ? std::get_if<新绑定指称>(&静态->主体) : nullptr;
    const auto& 规格=*原文.整数所求;
    if(规格.场景需求来源 && !有效(规格.目标存在)) {
        const auto* 描述=静态 ? std::get_if<新名称描述指称>(&静态->主体) : nullptr;
        组织要求(描述&&!描述->名称.empty()&&!描述->描述内容);
    } else {
        const auto 主体类型=规格.场景需求来源 ? 新指称类别::存在 : 新指称类别::需求;
        组织要求(主体&&有效(主体->节点)&&主体->类别==主体类型);
    }
    if(历史答复) {
        const auto 历史组=r.字段(项->节点,组织键::答复历史);
        组织要求(std::ranges::any_of(历史组,[&](const auto& f){
            return std::get<稳定编码>(f)==*历史答复;
        }));
    }
    组织要求(!固定场景答复 || (!历史答复 && 规格.场景需求来源 && 有效(正式答复关系)));
    const auto 选定=固定场景答复 ? 固定场景答复 : 读可选组织引用(r,项->节点,组织键::有效答复);
    if(!选定)return {S::等待};
    auto 答复=读原消息整数答复(r,*选定);
    const auto 关系=答复.发送 ? 正式答复关系 : 答复关系;
    if(!有效(关系))return {S::正式材料暂不可用};
    组织要求((!固定场景答复 || 答复.发送)
        &&答复.所求项==项->节点&&答复.关系概念==关系&&答复.单位==项->规格.单位
        &&(!答复.发送 || 答复.发送==稳定编码{Send->front()})
        &&读可选组织引用(r,*选定,组织键::原提问内部场景)==场景
        &&r.引用(*选定,组织键::答复原提问)==原文.节点
        &&(项->规格.场景需求来源||!项->规格.已知成员版本.empty()
            ||(答复.准确整数>=项->规格.下界&&答复.准确整数<=项->规格.上界)));
    基础只读预期 预期;
    for(const auto N:{原文.节点,项->节点,*选定,答复.来源场景}) {
        const auto& 对象=r.读(N).结构;
        预期.节点组.push_back(对象.节点);
        预期.字段集合组.push_back({N,std::nullopt,{},对象.字段组});
    }
    return {S::已读取,新正式整数补问答复材料{原文.节点,稳定编码{Send->front()},项->节点,
        规格.场景需求来源 ? *规格.场景需求来源 : 主体->节点,
        *场景,项->语义.询问者,项->语义.受询者,项->规格,std::move(答复),std::move(预期)}};
}

bool 核同场景整数答复传输(const 新正式发送原提问信息& 问, const 新正式发送原提问答复读据& 依据,
    const 新正式消息角色材料& 发方, const 新正式消息角色材料& 收方) {
    const auto& O = 发方.对应待发输出;
    const auto& 回复 = 收方.消息;
    return O && O->消息节点 == 问.对应O && O->关联问题 == 依据.原问题
        && 发方.事实 && 发方.事实 == 依据.发送角色事实 && 收方.事实
        && 依据.内部交互场景 && 发方.内部交互场景 == 依据.内部交互场景
        && 收方.内部交互场景 == 依据.内部交互场景
        && 发方.说话者 == 问.所求项.询问者 && 发方.受话者 == 问.所求项.受询者
        && 收方.说话者 == 问.所求项.受询者 && 收方.受话者 == 问.所求项.询问者
        && 发方.消息.UTF8正文 == 问.原提问.候选话语原文
        && 问.外设场景 == 回复.场景节点 && 问.外设窗口 == 回复.窗口节点
        && 回复.来源.公开宿主会话 == 发方.消息.来源.公开宿主会话
        && 回复.来源.对话框标识 == 发方.消息.来源.对话框标识
        && 发方.消息.正式记录时间.纳秒 == 问.发送UTC && 问.发送UTC < 回复.正式记录时间.纳秒
        && (!回复.回应消息节点 || 回复.回应消息节点 == O->消息节点);
}

std::optional<新问题答案查询结果> 投影原所求项答复(组织读取现场& r,const 新语言问题定义& q) {
    if(q.被问种类!=新问题被问种类::载荷栏&&!q.场景需求)return std::nullopt;
    const bool 上次=r.展开值引用;
    r.展开值引用=false;
    const auto 原文=读出站(r,q.出站来源场景);
    r.展开值引用=上次;
    if(!原文 || !原文->整数所求)return {};
    组织要求(原文->来源==q.出站来源);
    const auto 已发=读原提问证据(r,原文->节点);
    新问题答案查询结果 结果;
    if(!已发)return 结果;
    r.展开值引用=false;
    const auto 项=读原整数所求项(r,原文->节点,*已发);
    r.展开值引用=上次;
    组织要求(项.has_value());
    if(const auto A=读可选组织引用(r,项->节点,组织键::有效答复)) {
        组织要求(读原消息整数答复(r,*A).所求项==项->节点);
        结果.答案组.push_back({*A,新问题答案来源::消息转换});
    }
    return 结果;
}
}

新正式发送原提问结果 新_语言类::读取正式发送原提问(稳定编码 M,
    std::optional<新正式发送原提问答复读据>* 答复读据) const {
    using S = 新正式发送原提问状态;
    using P = 基础节点组追加状态;
    if (答复读据) 答复读据->reset();
    if (!有效(M)) return {S::输入拒绝};

    try {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        auto 结果 = 回读原提问(读,M);
        if (!答复读据 || 结果.状态 != S::已完成) return 结果;
        组织要求(结果.信息.has_value());
        const auto& 信息 = *结果.信息;
        const auto& 原文 = 信息.原提问;
        const auto& 所求 = 信息.所求项;

        const auto Q = 读原提问等待键(读,原文.节点);
        if (!Q) return {S::前提已变化};
        std::set<稳定编码> 路径;
        const auto 定义 = 组织读值<新语言问题定义>(读,读.引用(*Q,组织键::定义),路径);
        核问题定义(定义);
        const bool 整条确认 = 所求.所求角色 == 新正式所求项角色::整条需求确认;
        组织要求(定义.出站来源场景 == 原文.场景 && 定义.出站来源 == 原文.来源
            && 定义.交互场景 == 信息.外设场景 && 定义.交互者 == 所求.受询者
            && 定义.提问时刻 <= 信息.发送UTC
            && 整条确认 == (定义.被问种类 == 新问题被问种类::整条需求确认));

        新正式发送原提问答复读据 依据{};
        依据.原问题 = *Q;
        依据.内部交互场景 = 读可选组织引用(读,原文.节点,组织键::原提问内部场景);
        依据.发送角色事实 = 读可选组织引用(读,原文.节点,组织键::原消息角色依据);
        组织要求(依据.内部交互场景.has_value() == 依据.发送角色事实.has_value());

        if (原文.整数所求) {
            const auto 证据 = 读原提问证据(读,原文.节点);
            组织要求(证据.has_value());
            const auto 项 = 读原整数所求项(读,原文.节点,*证据);
            组织要求(项 && 项->语义.待求编号 == 所求.待求编号
                && 项->语义.待求类型概念 == 所求.待求类型概念 && 项->语义.所求角色 == 所求.所求角色);
            依据.所求项节点 = 项->节点;
            依据.当前整数答复 = 读可选组织引用(读,项->节点,组织键::有效答复);
            if (const auto A = 依据.当前整数答复) {
                const auto 历史 = 读.字段(项->节点,组织键::答复历史);
                组织要求(std::ranges::count(历史,基础字段内容{*A}) == 1
                    && 读.引用(*A,组织键::答复原提问) == 原文.节点
                    && 读.引用(*A,组织键::答复所求项) == 项->节点);
            }
        }
        if (所求.所求角色 == 新正式所求项角色::场景期望值) {
            组织要求(依据.内部交互场景 && 依据.发送角色事实 && 依据.所求项节点
                && 定义.被问种类 == 新问题被问种类::场景期望值 && 定义.场景需求 == 原文.来源
                && 定义.主体 == 所求.受询者 && 定义.被问栏 == 所求.被询特征类型);
        }

        依据.完整保护 = 读.保护();
        const auto 核验 = 全局基础数据集.核验联合节点预期(依据.完整保护);
        if (核验 == P::资源失败) return {S::资源失败};
        if (核验 == P::预期不符 || 核验 == P::节点不存在 || 核验 == P::引用不存在)
            return {S::前提已变化};
        组织要求(核验 == P::已完成);
        *答复读据 = std::move(依据);
        return 结果;
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (const std::logic_error&) { return {S::结构不一致}; }
      catch (const std::bad_variant_access&) { return {S::结构不一致}; }
}

新正式发送原提问状态 新_语言类::读取问题实际答复保护(
    稳定编码 Q, 新正式发送原提问信息& 原问, std::optional<稳定编码>& 回复,
    std::vector<基础联合节点快照>& 保护) const {
    using S = 新正式发送原提问状态;
    if (!有效(Q)) return S::输入拒绝;
    try {
        std::lock_guard 锁(新语言互斥);
        if (!有效(组键(组织键::登记根))) return S::前提已变化;
        组织读取现场 读;
        读.展开值引用 = false;
        const auto 登记 = 读.字段(组键(组织键::登记根),组织键::问题登记);
        const auto 次数 = std::ranges::count(登记,基础字段内容{Q});
        if (!次数) return S::未找到;
        组织要求(次数 == 1 && 读.整数(Q,组织键::类型) == 103);
        std::set<稳定编码> 路径;
        const auto 定义 = 组织读值<新语言问题定义>(读,读.引用(Q,组织键::定义),路径);
        核问题定义(定义);
        组织要求(读.引用(Q,组织键::来源) == 定义.出站来源 && 读.引用(Q,组织键::场景) == 定义.出站来源场景);
        const auto 原文 = 读出站(读,定义.出站来源场景);
        if (!原文) return S::未找到;
        组织要求(原文->来源 == 定义.出站来源 && 原文->场景 == 定义.出站来源场景);
        const auto 证据 = 读原提问证据(读,原文->节点);
        if (!证据) return S::未找到;
        const auto Send = 稳定编码{证据->front()};
        const auto r = 回读原提问(读,Send);
        if (r.状态 != S::已完成) return r.状态;
        组织要求(r.信息 && r.信息->原提问.节点 == 原文->节点 &&
            r.信息->外设场景 == 定义.交互场景 && r.信息->所求项.受询者 == 定义.交互者 &&
            r.信息->发送UTC >= 定义.提问时刻);
        const auto& F = *r.信息;
        std::optional<稳定编码> 结果;
        if (定义.被问种类 == 新问题被问种类::整条需求确认) {
            组织要求(F.所求项.所求角色 == 新正式所求项角色::整条需求确认 &&
                F.所求项.被询特征类型 == 定义.被问栏 && F.所求项.整条需求主体 == 定义.主体);
            const auto A = 读可选组织引用(读,Q,组织键::答案);
            const auto 来源 = 读.字段(Q,组织键::答案来源);
            组织要求(来源.size() == static_cast<std::size_t>(A.has_value()));
            if (A) {
                组织要求(读.整数(Q,组织键::答案来源) == static_cast<std::int64_t>(新问题答案来源::整条需求确认)
                    && 读.整数(*A,组织键::类型) == 整条确认答复组织类型);
                std::set<稳定编码> 答复路径;
                const auto a = 组织读值<整条确认答复记录>(读,读.引用(*A,组织键::定义),答复路径);
                组织要求(a.原问题 == Q && a.原提问 == 原文->节点 && a.发送 == Send && a.输出 == F.对应O &&
                    有效(a.回复) && a.回复 != Send && a.回复 == 读.引用(*A,组织键::来源) &&
                    a.内容版本 == 定义.出站来源 && a.被认知需求 == 定义.被认知需求 &&
                    a.内部交互场景 == 读.引用(原文->节点,组织键::原提问内部场景) &&
                    a.询问者 == F.所求项.询问者 && a.受询者 == F.所求项.受询者 &&
                    a.发送角色 == 读.引用(原文->节点,组织键::原消息角色依据) &&
                    有效(a.接收角色) && (a.结论 == 1 || a.结论 == 2));
                (void)读.读(a.接收角色);
                结果 = a.回复;
            }
        } else if (原文->整数所求) {
            if (!有效(原所求项答复关系_)) return S::范围未支持;
            const auto 项 = 读原整数所求项(读,原文->节点,*证据);
            组织要求(项 && 项->语义.被询特征类型 == 定义.被问栏);
            if (const auto A = 读可选组织引用(读,项->节点,组织键::有效答复)) {
                const auto a = 读原消息整数答复(读,*A);
                组织要求(a.保存状态 == 原答复状态::已关联 && a.发送 == Send && a.所求项 == 项->节点 &&
                    a.关系概念 == 原所求项答复关系_ && a.单位 == 项->规格.单位 &&
                    a.来源场景 == 定义.交互场景 && a.UTC纳秒 > F.发送UTC && 有效(a.原消息));
                结果 = a.原消息;
            }
        } else return S::范围未支持;
        复核整数答复来源(读);
        原问 = F;
        回复 = 结果;
        保护 = 读.保护();
        return S::已完成;
    } catch (const 采用状态& s) {
        if (s == 采用状态::资源失败) return S::资源失败;
        return s == 采用状态::前提已变化 ? S::前提已变化 : S::结构不一致;
    } catch (const std::bad_alloc&) { return S::资源失败; }
      catch (const std::length_error&) { return S::资源失败; }
      catch (const std::logic_error&) { return S::结构不一致; }
      catch (const std::bad_variant_access&) { return S::结构不一致; }
}

新正式发送原提问状态 新_语言类::读取原提问所求项保护(
    稳定编码 问题, 稳定编码 待核所求, 新正式发送原提问信息& 发送, 稳定编码& 所求, std::vector<基础联合节点快照>& 保护) const {
    using S = 新正式发送原提问状态;
    if (!有效(问题) || !有效(待核所求)) return S::输入拒绝;
    try {
        std::lock_guard 锁(新语言互斥);
        if (!有效(组键(组织键::登记根))) return S::前提已变化;
        组织读取现场 读;
        const auto 登记 = 读.字段(组键(组织键::登记根),组织键::问题登记);
        const auto 次数 = std::ranges::count(登记,基础字段内容{问题});
        if (!次数) return S::未找到;
        组织要求(次数 == 1 && 读.整数(问题,组织键::类型) == 103);
        std::set<稳定编码> 路径;
        const auto 定义 = 组织读值<新语言问题定义>(读,读.引用(问题,组织键::定义),路径);
        核问题定义(定义);
        组织要求(读.引用(问题,组织键::来源) == 定义.出站来源 &&
            读.引用(问题,组织键::场景) == 定义.出站来源场景);
        std::vector<std::pair<稳定编码,新疑问代词实例>> 项组;
        读.收集所求项 = &项组;
        const auto 原文 = 读出站(读,定义.出站来源场景);
        读.收集所求项 = nullptr;
        if (!原文) return S::未找到;
        组织要求(原文->场景 == 定义.出站来源场景 && 原文->来源 == 定义.出站来源);
        const auto 证据 = 读原提问证据(读,原文->节点);
        if (!证据) return S::未找到;
        const auto Send = 稳定编码{证据->front()};
        const auto 正式 = 回读原提问(读,Send);
        if (正式.状态 != S::已完成) return 正式.状态;
        组织要求(正式.信息 && 正式.信息->原提问.节点 == 原文->节点 &&
            正式.信息->外设场景 == 定义.交互场景 && 正式.信息->发送UTC >= 定义.提问时刻 &&
            正式.信息->所求项.受询者 == 定义.交互者);
        const auto& 槽 = 正式.信息->所求项;
        // 整条确认使用确认范围，不冒充带持久身份的疑问代词槽位。
        if (槽.所求角色 == 新正式所求项角色::整条需求确认) {
            组织要求(定义.被问种类 == 新问题被问种类::整条需求确认);
            return S::范围未支持;
        }
        组织要求(定义.被问种类 != 新问题被问种类::整条需求确认);
        if (槽.被询特征类型)
            组织要求(*槽.被询特征类型 == 定义.被问栏);
        if (槽.所求角色 == 新正式所求项角色::场景期望值)
            组织要求(定义.被问种类 == 新问题被问种类::场景期望值 && 定义.场景需求 == 原文->来源);
        const auto 是本项 = [&](const auto& 项) {
            const auto& v = 项.second;
            return v.局部指称编号 == 槽.待求编号 && v.询问内容 == 槽.询问内容编号 &&
                v.待求类型概念 == 槽.待求类型概念 && !v.类型取材步骤;
        };
        const auto 项 = std::ranges::find_if(项组,是本项);
        组织要求(项 != 项组.end() && std::ranges::count_if(项组,是本项) == 1);
        if (待核所求 != 项->first) {
            const auto 材料 = 全局基础数据集.查询节点组完整结构({待核所求});
            using B = 基础结构操作状态;
            if (材料.状态 == B::资源失败) return S::资源失败;
            if (材料.状态 == B::节点不存在) return S::未找到;
            组织要求(材料.状态 == B::已完成 && 材料.节点组.size() == 1 && 材料.节点组.front().快照);
            读.快照.emplace(待核所求,*材料.节点组.front().快照);
            std::set<稳定编码> 另一项路径;
            try {
                const auto 另一项 = 组织读值<新疑问代词实例>(读,待核所求,另一项路径);
                if (!有效(另一项.待求类型概念) || 另一项.局部指称编号 < 0 || 另一项.询问内容 < 0)
                    return S::输入拒绝;
            } catch (const std::logic_error&) { return S::输入拒绝; }
              catch (const std::bad_variant_access&) { return S::输入拒绝; }
        }
        复核整数答复来源(读);
        发送 = *正式.信息;
        所求 = 项->first;
        保护 = 读.保护();
        return S::已完成;
    } catch (const 采用状态& s) {
        if (s == 采用状态::资源失败) return S::资源失败;
        return s == 采用状态::前提已变化 ? S::前提已变化 : S::结构不一致;
    } catch (const std::bad_alloc&) { return S::资源失败; }
      catch (const std::length_error&) { return S::资源失败; }
      catch (const std::logic_error&) { return S::结构不一致; }
      catch (const std::bad_variant_access&) { return S::结构不一致; }
}

新原所求项答复结果 新_语言类::保存正式整数所求答复(稳定编码 Send,稳定编码 M,稳定编码 语言,
    const std::vector<基础联合节点快照>& 候选保护,const 基础只读预期& 传输保护) {
    using S=新原所求项答复状态;
    using Q=新正式发送原提问状态;
    using R=新接收指代调用状态;
    using P=基础节点组追加状态;
    using K=新语言知识状态;
    if (!有效(Send) || !有效(M) || !有效(语言) || Send==M || 候选保护.empty()
        || 传输保护.节点组.empty() || 传输保护.字段集合组.empty()) return {S::输入拒绝};

    std::optional<稳定编码> 已发表;
    try {
        std::optional<接收正式语言读取依赖> 依赖;
        {
            std::lock_guard 锁(新语言互斥);
            依赖=接收正式语言依赖_;
        }
        if (!依赖 || !依赖->世界 || !依赖->词) return {S::正式材料暂不可用};
        std::optional<新正式发送原提问答复读据> 答据;
        const auto 所读=读取正式发送原提问(Send,&答据);
        if (所读.状态==Q::资源失败) return {S::资源失败};
        if (所读.状态==Q::前提已变化 || 所读.状态==Q::未找到) return {S::前提已变化};
        if (所读.状态!=Q::已完成 || !所读.信息 || !答据) return {S::结构不一致};
        const auto& 问=*所读.信息;
        const auto& 规格=问.原提问.整数所求;
        if (!规格 || !规格->场景需求来源 || !答据->所求项节点
            || 问.所求项.所求角色!=新正式所求项角色::场景期望值 || 有效(问.原提问.所用组织知识))
            return {S::输入拒绝};

        const auto 发=读取正式消息角色(Send,新外设消息方向::发送);
        const auto 收=读取正式消息角色(M,新外设消息方向::接收);
        for (const auto 状态:{发.状态,收.状态}) {
            if (状态==R::资源失败) return {S::资源失败};
            if (状态==R::结构不一致 || 状态==R::发布未知) return {S::结构不一致};
            if (状态!=R::已完成) return {S::前提已变化};
        }
        组织要求(发.信息 && 收.信息);
        const auto& 发方=*发.信息;
        const auto& 收方=*收.信息;
        const auto& 回复=收方.消息;
        if (!核同场景整数答复传输(问,*答据,发方,收方)) return {S::输入拒绝};

        const auto 留档=读取正式场景期望问留档(问.原提问.来源);
        if (留档.状态==采用状态::资源失败) return {S::资源失败};
        if (留档.状态==采用状态::前提已变化 || 留档.状态==采用状态::未找到) return {S::前提已变化};
        组织要求(留档.状态==采用状态::已采用 && 留档.信息 && 留档.信息->节点==问.原提问.节点
            && 留档.信息->场景==问.原提问.场景 && 留档.信息->来源==问.原提问.来源
            && 留档.信息->候选话语原文==问.原提问.候选话语原文 && 留档.信息->关系实例树==问.原提问.关系实例树
            && 留档.信息->整数所求==问.原提问.整数所求);
        const auto 问端=解码正式场景期望问(问.原提问);
        组织要求(问端.has_value());
        const auto 模式=获取表达模式(问端->模式,*依赖->词);
        if (模式.状态==K::工程未完成 || 模式.状态==K::额度不足) return {S::资源失败};
        if (模式.状态==K::读取漂移 || 模式.状态==K::未找到 || 模式.状态==K::引用不可读)
            return {S::前提已变化};
        组织要求(模式.状态==K::已完成 && 模式.信息 && !模式.完整保护.empty());
        if (模式.信息->语言节点!=语言) return {S::输入拒绝};

        const auto 场景=依赖->世界->读取接收来源场景(M);
        if (场景.状态==新来源子场景状态::资源失败) return {S::资源失败};
        if (场景.状态!=新来源子场景状态::已存在) return {S::前提已变化};
        组织要求(场景.信息 && !场景.完整保护.empty());
        const auto 关系=关系概念类{}.读取语言问题实际答复关系定义();
        if (关系.状态==统一关系状态::资源失败) return {S::资源失败};
        if (关系.状态==统一关系状态::前提已变化) return {S::前提已变化};
        if (关系.状态==统一关系状态::定义未登记 || 关系.状态==统一关系状态::依赖未就绪)
            return {S::正式材料暂不可用};
        组织要求(关系.状态==统一关系状态::已读取 && 关系.闭包.size()==1 && !关系.读据.empty());
        const auto B108=关系.闭包.front().身份;

        const auto& 正文=回复.UTF8正文;
        组织要求(严格UTF8字节串有效(正文));
        const auto 长度=std::ranges::count_if(正文,[](unsigned char b){return (b&0xc0u)!=0x80u;});
        const auto 词面=读取短答词面(正文);
        const auto 带单位=读取显式带单位I64(语言,词面,*依赖->词);
        using W=新语言分界工程状态;
        if (带单位.状态==W::资源失败) return {S::资源失败};
        if (带单位.状态==W::前提已变化) return {S::前提已变化};
        std::optional<std::int64_t> 数值;
        if (带单位.状态==W::已完成) {
            组织要求(带单位.信息.has_value());
            if (带单位.信息->单位!=规格->单位) return {S::答复单位不符};
            数值=带单位.信息->值;
        } else if (带单位.状态==W::输入拒绝 || 带单位.状态==W::未找到) {
            数值=读取无单位整数答语(词面);
        } else return {S::结构不一致};
        if (!数值) return {S::待确认};
        const auto 网=形成正式场景整数答网(问.原提问,问.所求项,场景.信息->场景节点,*数值,长度,
            带单位.信息 ? 带单位.信息->词条 : 稳定编码{});

        {
            std::lock_guard 锁(新语言互斥);
            if (接收正式语言依赖_!=依赖) return {S::前提已变化};
            组织读取现场 读;
            读.展开值引用=false;
            const auto H=*答据->所求项节点;
            const auto 当前=读可选组织引用(读,H,组织键::有效答复);
            if (const auto A=查原消息整数答复(读,M)) {
                auto 原答=读原消息整数答复(读,*A);
                组织要求(原答.原消息==M);
                复核整数答复来源(读);
                if (原答.发送==Send && 原答.所求项==H && 原答.关系概念==B108 && 原答.原文==正文
                    && 原答.准确整数==*数值 && 原答.来源场景==网.所属语言场景
                    && 当前==A && 读.引用(*A,组织键::答复原提问)==问.原提问.节点)
                    return {S::已关联,std::move(原答)};
                return {S::输入拒绝};
            }
            if (当前) return {S::前提已变化};

            组织写入现场 写;
            const auto A=写.节点(0,0);
            写.引用(A,组织键::来源,M);
            写.引用(A,组织键::场景,*网.所属语言场景);
            写.请求.新节点组[A].字段组.push_back({组键(组织键::原文),基础值{正文}});
            写.子(A,组织键::定义,写.写(回复.正式记录时间.纳秒));
            写.引用(A,组织键::原提问内部场景,*答据->内部交互场景);
            写.引用(A,组织键::答复原提问,问.原提问.节点);
            写.引用(A,组织键::答复所求项,H);
            写.引用(A,组织键::答复关系概念,B108);
            写.子(A,组织键::关系实例树,写.写(网));
            for (const auto 字段:{组织键::有效答复,组织键::答复历史})
                写.请求.追加字段组.push_back({H,组键(字段),基础组内节点引用{A}});
            写.请求.追加字段组.push_back({组键(组织键::登记根),组键(组织键::整数答复登记),基础组内节点引用{A}});
            写.保护(读);
            auto& 快照=写.请求.预期联合节点组;
            const std::array<const std::vector<基础联合节点快照>*,6> 保护组{
                &候选保护,&答据->完整保护,&留档.完整保护,&模式.完整保护,&场景.完整保护,&关系.读据};
            for (const auto* 保护:保护组) 合并采用保护(快照,*保护);
            if (带单位.信息) 合并采用保护(快照,带单位.信息->保护);
            写.请求.只读预期=传输保护;
            for (const auto* 保护:{&发方.证据预期,&收方.证据预期,&留档.只读预期})
                合入指代只读字段(写.请求.只读预期,*保护);
            const auto 发布=全局基础数据集.原子追加节点组(写.请求);
            if (发布.状态==P::资源失败) return {S::资源失败};
            if (发布.状态==P::预期不符 || 发布.状态==P::节点不存在 || 发布.状态==P::引用不存在)
                return {S::前提已变化};
            组织要求(发布.状态==P::已完成 && 发布.新节点组.size()==写.请求.新节点组.size());
            已发表=发布.新节点组[A];
        }
        auto 回读=按原消息读取整数答复(M);
        回读.本次已发表身份=已发表;
        if (回读.状态==S::资源失败 || 回读.状态==S::前提已变化) return 回读;
        组织要求(回读.状态==S::已关联 && 回读.信息 && 回读.信息->答复==*已发表
            && 回读.信息->发送==Send && 回读.信息->所求项==答据->所求项节点
            && 回读.信息->关系概念==B108 && 回读.信息->准确整数==*数值);
        return 回读;
    } catch (const 采用状态& 状态) {
        if (状态 == 采用状态::资源失败) return {S::资源失败,{},已发表};
        if (状态 == 采用状态::前提已变化) return {S::前提已变化,{},已发表};
        return {S::结构不一致,{},已发表};
    } catch (const std::bad_alloc&) { return {S::资源失败,{},已发表}; }
      catch (const std::length_error&) { return {S::资源失败,{},已发表}; }
      catch (const std::logic_error&) { return {S::结构不一致,{},已发表}; }
      catch (const std::bad_variant_access&) { return {S::结构不一致,{},已发表}; }
}
新接收指代调用结果<bool> 新_语言类::判断原答复前版保护(
    稳定编码 新,稳定编码 旧,std::vector<基础联合节点快照>& 保护) const {
    using S = 新接收指代调用状态;
    using V = 基础节点组追加状态;
    if (!有效(新) || !有效(旧)) return {S::输入拒绝};
    try {
        std::lock_guard 锁(新语言互斥);
        if (!有效(组键(组织键::登记根))) return {S::目标保护未装配};
        组织读取现场 读;
        读.展开值引用 = false;
        const auto N = 查原消息整数答复(读,新);
        const auto O = 查原消息整数答复(读,旧);
        if (!N || !O) return {S::未找到};
        const auto a = 读原消息整数答复(读,*N);
        const auto b = 读原消息整数答复(读,*O);
        using R = 新原所求项答复状态;
        if (a.原消息!=新 || b.原消息!=旧) return {S::结构不一致};
        if (a.保存状态!=R::已关联 || b.保存状态!=R::已关联 ||
            !a.所求项 || !a.关系概念 || !b.所求项 || !b.关系概念)
            return {S::材料未就绪};
        if (a.前版答复) {
            const auto p = 读原消息整数答复(读,*a.前版答复);
            if (p.答复 == a.答复 || p.原消息 == a.原消息 ||
                p.保存状态!=R::已关联 || p.所求项!=a.所求项 || p.关系概念!=a.关系概念 ||
                p.来源场景!=a.来源场景 || (p.发送 && a.发送 && p.发送!=a.发送))
                return {S::结构不一致};
        }
        复核整数答复来源(读);
        std::vector<基础联合节点快照> 证据;
        证据.reserve(读.快照.size());
        for (const auto& [_,s] : 读.快照) 证据.push_back(s);
        if (证据.empty()) return {S::结构不一致};
        const auto 核验 = 全局基础数据集.核验联合节点预期(证据);
        if (核验 != V::已完成) return {转指代发布状态(核验)};
        保护.reserve(保护.size()+证据.size());
        for (auto& s : 证据) 保护.push_back(std::move(s));
        // 缺正式前版字段时不按先后顺序认定更正。
        if (!a.前版答复) return {S::已完成};
        return {S::已完成,a.前版答复 == *O};
    } catch (const 采用状态& 状态) {
        if (状态==采用状态::资源失败) return {S::资源失败};
        if (状态==采用状态::前提已变化) return {S::前提已变化};
        return {S::结构不一致};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (...) { return {S::结构不一致}; }
}

新原所求项答复结果 新_语言类::按原消息读取整数答复(稳定编码 M) const {
    using S=新原所求项答复状态;
    if (!有效(M)) return {S::输入拒绝};
    try {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        读.展开值引用=false;
        const auto A=查原消息整数答复(读,M);
        if (!A) {
            复核整数答复来源(读);
            return {S::未找到};
        }
        auto 信息=读原消息整数答复(读,*A);
        组织要求(信息.原消息==M);
        复核整数答复来源(读);
        return {信息.保存状态,std::move(信息)};
    } catch (const 采用状态& 状态) {
        if (状态==采用状态::资源失败) return {S::资源失败};
        if (状态==采用状态::前提已变化) return {S::前提已变化};
        throw;
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
}

新正式整数补问答复结果 新_语言类::补全说话者场景期望值(稳定编码 M,稳定编码 自我,
    std::optional<新值陈述信息>* 已采用原条目) {
    using S=新正式整数补问答复状态;
    using R=新接收指代调用状态;
    using P=基础节点组追加状态;
    if (已采用原条目) 已采用原条目->reset();
    try {
        const auto 来源=按原消息读取整数答复(M);
        if (来源.状态==原答复状态::资源失败) return {S::资源失败};
        if (来源.状态==原答复状态::前提已变化) return {S::前提已变化};
        if(!来源.信息 || !来源.信息->所求项) return {S::非本类};
        const auto A=来源.信息->答复;
        统一关系定义读取 正式关系;
        if(来源.信息->发送) {
            正式关系=关系概念类{}.读取语言问题实际答复关系定义();
            if(正式关系.状态==统一关系状态::资源失败) return {S::资源失败};
            if(正式关系.状态==统一关系状态::前提已变化) return {S::前提已变化};
            if(正式关系.状态==统一关系状态::定义未登记 || 正式关系.状态==统一关系状态::依赖未就绪)
                return {S::正式材料暂不可用};
            组织要求(正式关系.状态==统一关系状态::已读取 && 正式关系.闭包.size()==1 && !正式关系.读据.empty());
        }
        const auto 角色=读取正式消息角色(M,新外设消息方向::接收);
        if(角色.状态==R::资源失败) return {S::资源失败};
        if(角色.状态==R::结构不一致 || 角色.状态==R::发布未知) return {S::结构不一致};
        if(角色.状态!=R::已完成) return {S::前提已变化};
        组织要求(角色.信息 && 角色.信息->事实 && 角色.信息->内部交互场景
            && 角色.信息->受话者==自我 && 角色.信息->消息.消息节点==M);

        稳定编码 场景需求;
        {
            std::unique_lock 锁(新语言互斥);
            组织读取现场 读;
            读.展开值引用=false;
            const auto 原提问=读.引用(A,组织键::答复原提问);
            const auto 出站=读出站(读,读.引用(原提问,组织键::场景));
            组织要求(出站 && 出站->节点==原提问);
            if(!出站->整数所求 || !出站->整数所求->场景需求来源) return {S::非本类};
            const auto 现代=正式关系.闭包.empty() ? 稳定编码{} : 正式关系.闭包.front().身份;
            const auto 回读=读正式整数补问答复(读,*出站,原所求项答复关系_,{},现代);
            if (!回读.信息) return 回读;
            if (有效(现代) && 回读.信息->答复.答复 != A) return {S::前提已变化};
            组织要求(回读.信息->答复.答复==A && 回读.信息->答复.原消息==M
                && 回读.信息->内部交互场景==角色.信息->内部交互场景
                && 回读.信息->询问者==自我 && 回读.信息->受询者==角色.信息->说话者);
            场景需求=回读.信息->被问信息;
            const auto 条目=读场景信息(读,场景需求);
            组织要求(条目.说话者调整需求 && 条目.内容.说话者==回读.信息->受询者
                && 条目.内容.目标存在.value_or(稳定编码{})==回读.信息->规格.目标存在
                && 条目.说话者调整需求->内部交互场景==回读.信息->内部交互场景
                && 条目.说话者调整需求->目标特征概念==回读.信息->规格.待完善字段);
            if (条目.期望值答复) {
                组织要求(条目.期望值答复==A);
            } else {
                新正式整数补问答复结果 固定答复;
                std::optional<新场景期望值答复来源读据> 固定来源;
                if (有效(现代)) {
                    锁.unlock();
                    固定答复 = 读取场景期望值答复来源(场景需求,A,&固定来源);
                    if (固定答复.状态 != S::已读取) return 固定答复;
                    组织要求(固定答复.信息 && 固定来源
                        && 固定答复.信息->被问信息 == 场景需求 && 固定答复.信息->答复.原消息 == M
                        && 固定答复.信息->询问者 == 自我
                        && 固定答复.信息->原提问 == 回读.信息->原提问
                        && 固定答复.信息->发送 == 回读.信息->发送
                        && 固定答复.信息->所求项 == 回读.信息->所求项
                        && 固定答复.信息->内部交互场景 == 回读.信息->内部交互场景);
                    if (固定来源->当前有效答复 != A || 固定来源->原条目.期望值答复)
                        return {S::前提已变化};
                    锁.lock();
                }
                组织写入现场 写;
                写.请求.追加字段组.push_back({场景需求,组键(组织键::场景期望值答复),A});
                写.保护(读);
                if (固定来源) {
                    合并采用保护(写.请求.预期联合节点组,固定来源->完整保护);
                    合入指代只读字段(写.请求.只读预期,固定答复.信息->有效预期);
                } else {
                    合入指代只读字段(写.请求.只读预期,角色.信息->证据预期);
                }
                const auto 发布=全局基础数据集.原子追加节点组(写.请求);
                if(发布.状态==P::资源失败) return {S::资源失败};
                if(发布.状态==P::预期不符 || 发布.状态==P::节点不存在 || 发布.状态==P::引用不存在)
                    return {S::前提已变化};
                组织要求(发布.状态==P::已完成);
            }
        }

        新正式整数补问答复结果 结果;
        std::optional<新场景期望值答复来源读据> 现代读据;
        if (来源.信息->发送) {
            结果=读取场景期望值答复来源(场景需求,A,&现代读据);
            if (结果.状态 == S::已读取) {
                组织要求(现代读据.has_value());
                if (现代读据->原条目.期望值答复 != A || 现代读据->当前有效答复 != A)
                    return {S::前提已变化};
            }
        } else {
            结果=读取已补场景期望值(场景需求);
        }
        if (结果.状态==S::等待) return {S::前提已变化};
        if (结果.状态!=S::已读取) return 结果;
        组织要求(结果.信息 && 结果.信息->被问信息==场景需求
            && 结果.信息->答复.答复==A && 结果.信息->答复.原消息==M);
        if (已采用原条目) {
            if (现代读据) {
                已采用原条目->emplace(std::move(现代读据->原条目));
            } else {
                std::lock_guard 锁(新语言互斥);
                组织读取现场 读;
                auto 条目 = 读场景信息(读,场景需求);
                组织要求(条目.说话者调整需求
                    && 条目.内容.说话者 == 结果.信息->受询者
                    && 条目.说话者调整需求->内部交互场景 == 结果.信息->内部交互场景);
                if (条目.期望值答复 != A) return {S::前提已变化};
                已采用原条目->emplace(std::move(条目));
            }
        }
        return 结果;
    } catch (const 采用状态& 状态) {
        if (状态==采用状态::资源失败) return {S::资源失败};
        if (状态==采用状态::前提已变化) return {S::前提已变化};
        return {S::结构不一致};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (const std::logic_error&) { return {S::结构不一致}; }
      catch (const std::bad_variant_access&) { return {S::结构不一致}; }
}

新正式整数补问答复结果 新_语言类::读取已补场景期望值(稳定编码 场景需求) const {
    using S = 新正式整数补问答复状态;
    稳定编码 A;
    {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        读.展开值引用 = false;
        const auto 条目 = 读场景信息(读,场景需求);
        if (!条目.说话者调整需求) return {S::非本类};
        if (!条目.期望值答复) return {S::等待};
        A = *条目.期望值答复;
        if (读.整数(A,组织键::类型) != 0) {
            const auto 原提问 = 读.引用(A,组织键::答复原提问);
            const auto 出站 = 读出站(读,读.引用(原提问,组织键::场景));
            组织要求(出站 && 出站->节点 == 原提问 && 出站->整数所求
                && 出站->整数所求->场景需求来源 == 场景需求);
            auto 结果 = 读正式整数补问答复(读,*出站,原所求项答复关系_);
            if (结果.状态 == S::正式材料暂不可用) return 结果;
            组织要求(结果.信息 && 结果.信息->答复.答复 == A);
            return 结果;
        }
    }

    std::optional<新场景期望值答复来源读据> 来源;
    auto 结果 = 读取场景期望值答复来源(场景需求,A,&来源);
    if (结果.状态 == S::资源失败 || 结果.状态 == S::正式材料暂不可用
        || 结果.状态 == S::前提已变化) return 结果;
    if (结果.状态 == S::等待) return {S::前提已变化};
    组织要求(结果.状态 == S::已读取 && 结果.信息 && 来源
        && 结果.信息->被问信息 == 场景需求 && 结果.信息->答复.答复 == A);
    if (来源->原条目.期望值答复 != A || 来源->当前有效答复 != A)
        return {S::前提已变化};
    return 结果;
}

新正式整数补问答复结果 新_语言类::按出站来源读取正式整数补问答复(稳定编码 出站来源) const {
    using S=新正式整数补问答复状态;
    try {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        读.展开值引用=false;
        const auto 原文=读出站(读,出站来源);
        if(!原文)return {S::非本类};
        if(原文->来源!=出站来源)return {S::结构不一致};
        if(原文->整数所求 && 原文->整数所求->场景需求来源)return {S::正式材料暂不可用};
        return 读正式整数补问答复(读,*原文,原所求项答复关系_);
    } catch(const std::bad_alloc&) {return {S::资源失败};}
      catch(const std::length_error&) {return {S::资源失败};}
      catch(const std::logic_error&) {return {S::结构不一致};}
      catch(const std::bad_variant_access&) {return {S::结构不一致};}
}

新正式整数补问答复结果 新_语言类::按历史答复读取正式整数补问答复(稳定编码 历史答复) const {
    using S=新正式整数补问答复状态;
    try {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        读.展开值引用=false;
        const auto 类型=读.字段(历史答复,组织键::类型);
        if(类型.empty()||读.整数(历史答复,组织键::类型)!=原消息整数答复类型)return {S::非本类};
        const auto A=读原消息整数答复(读,历史答复);
        if(!A.所求项)return {S::等待};
        const auto 原提问=读.引用(历史答复,组织键::答复原提问);
        const auto 原文=读出站(读,读.引用(原提问,组织键::场景));
        组织要求(原文&&原文->节点==原提问&&原文->整数所求.has_value());
        if(原文->整数所求->场景需求来源)return {S::正式材料暂不可用};
        return 读正式整数补问答复(读,*原文,原所求项答复关系_,历史答复);
    } catch(const std::bad_alloc&) {return {S::资源失败};}
      catch(const std::length_error&) {return {S::资源失败};}
      catch(const std::logic_error&) {return {S::结构不一致};}
      catch(const std::bad_variant_access&) {return {S::结构不一致};}
}

新语言分界调用结果<新提问回答所据> 新_语言类::按答案节点读取提问回答(稳定编码 A) const {
    using S=新语言分界工程状态;
    using B=基础结构操作状态;
    using P=基础节点组追加状态;
    if (!有效(A)) return {S::输入拒绝};
    try {
        std::lock_guard 锁(新语言互斥);
        const auto 根=组键(组织键::登记根);
        if (!有效(根)) return {S::未初始化};
        auto 答案批=全局基础数据集.查询节点组完整结构({A});
        if (答案批.状态==B::资源失败) return {S::资源失败};
        组织要求(答案批.状态==B::已完成 && 答案批.节点组.size()==1);
        auto& 答案快照=答案批.节点组.front().快照;
        if (!答案快照) return {S::前提已变化};

        组织读取现场 读;
        读.展开值引用=false;
        读.快照.emplace(A,std::move(*答案快照));
        const auto 登记=读.字段(根,组织键::字段表达需求登记);
        std::optional<稳定编码> 表达需求;
        for (const auto& 项 : 读.读(A).入向字段组) {
            if (项.字段节点!=组键(组织键::答案)
                || std::ranges::find(登记,基础字段内容{项.所属节点})==登记.end()) continue;
            组织要求(!表达需求 && 项.内容==基础字段内容{A});
            表达需求=项.所属节点;
        }
        if (!表达需求) {
            const auto 类型=读.字段(A,组织键::类型);
            组织要求(!类型.empty() && 读.整数(A,组织键::类型)==原消息整数答复类型);
            (void)读原消息整数答复(读,A);
            return {S::未支持};
        }

        if (!std::holds_alternative<正式表达信息字段>(读字段表达需求(读,*表达需求).表达对象))
            return {S::未支持};
        const auto Q=读.引用(*表达需求,组织键::来源);
        const auto 定位=读取字段答复定位(读,Q,登记);
        组织要求(定位 && 定位->first==*表达需求 && 定位->second==A);
        auto 答复=读字段答复(读,*表达需求,A);
        const auto 核验=全局基础数据集.核验联合节点预期(答复.完整保护);
        if (核验==P::资源失败) return {S::资源失败};
        if (核验==P::预期不符 || 核验==P::节点不存在 || 核验==P::引用不存在)
            return {S::前提已变化};
        组织要求(核验==P::已完成);
        return {S::已完成,新提问回答所据{Q,std::move(答复)}};
    } catch (const std::bad_alloc&) {return {S::资源失败};}
      catch (const std::length_error&) {return {S::资源失败};}
      catch (const std::exception& 异常) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"按答案节点读取提问回答",L"正式答复来源读取异常",异常.what());
      } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"按答案节点读取提问回答",L"正式答复来源读取未知异常");
      }
}

新原所求项答复结果 新_语言类::读取原所求项答复(稳定编码 Send,
    std::optional<稳定编码> 指定历史答复) const {
    using S=原答复状态;
    if(!有效(Send)||(指定历史答复&&!有效(*指定历史答复)))return {S::输入拒绝};
    try {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        读.展开值引用=false;
        const auto 结果=回读原提问(读,Send);
        if(结果.状态==原提问状态::未找到)return {S::未找到};
        if(!结果.信息)return {S::结构不一致};
        const auto 原文=结果.信息->原提问.节点;
        if(!结果.信息->原提问.整数所求)return {S::未找到};
        if(!有效(原所求项答复关系_))return {S::正式材料暂不可用};
        const auto 项=读原整数所求项(读,原文,*读原提问证据(读,原文));
        组织要求(项.has_value());
        const auto A=指定历史答复 ? 指定历史答复 : 读可选组织引用(读,项->节点,组织键::有效答复);
        if(!A)return {S::未找到};
        if(指定历史答复 && std::ranges::none_of(读.字段(项->节点,组织键::答复历史),
            [&](const auto& f){return std::get<稳定编码>(f)==*A;}))return {S::未找到};
        auto v=读原消息整数答复(读,*A);
        组织要求(v.所求项==项->节点&&v.关系概念==原所求项答复关系_&&v.单位==项->规格.单位);
        return {S::已关联,std::move(v)};
    } catch(const std::bad_alloc&) {return {S::资源失败};}
      catch(const std::length_error&) {return {S::资源失败};}
      catch(const std::logic_error&) {return {S::结构不一致};}
      catch(const std::bad_variant_access&) {return {S::结构不一致};}
}

新问题答案查询结果 新_语言类::查找问题答案(稳定编码 问题节点) const {
    std::lock_guard lock(新语言互斥);组织读取现场 r;
    for(const auto& q:读全部问题(r))if(q.问题节点==问题节点){
        if(auto 新答复=投影原所求项答复(r,q.定义))return *新答复;
        return 查答案已加锁(r,q);
    }
    throw std::logic_error("问题节点不在语言owner问题登记内");
}
新问题答案登记结果 新_语言类::登记问题答案(稳定编码 问题节点,稳定编码 答案信息节点,新问题答案来源 来源种类){
    using S=新问题答案登记状态;
    组织要求(有效(问题节点)&&有效(答案信息节点)
        &&(来源种类==新问题答案来源::消息转换||来源种类==新问题答案来源::自我写入));
    const 新问题答案引用 want{答案信息节点,来源种类};
    std::lock_guard lock(新语言互斥);组织读取现场 r;
    std::optional<新语言问题信息> q;
    for(auto& x:读全部问题(r))if(x.问题节点==问题节点)q=std::move(x);
    if(!q)throw std::logic_error("问题节点不在语言owner问题登记内");
    if(const auto 只读=投影原所求项答复(r,q->定义)) {
        if(只读->答案组.empty())return {S::不是该问题的答案,{}};
        const auto& 当前=只读->答案组.front();
        return {当前==want ? S::精确重复 : S::已有其它答案,当前};
    }
    if(q->答案)return {*q->答案==want ? S::精确重复 : S::已有其它答案,q->答案};
    const auto found=查答案已加锁(r,*q);
    if(std::find(found.答案组.begin(),found.答案组.end(),want)==found.答案组.end())return {S::不是该问题的答案,std::nullopt};
    组织写入现场 w;w.引用组.insert(答案信息节点);
    w.请求.追加字段组.push_back({问题节点,组键(组织键::答案),答案信息节点});
    w.请求.追加字段组.push_back({问题节点,组键(组织键::答案来源),基础值{static_cast<std::int64_t>(来源种类)}});
    w.保护(r);const auto p=全局基础数据集.原子追加节点组(w.请求);
    if(p.状态==基础节点组追加状态::预期不符)return {S::前提已变化,std::nullopt};
    组织要求(p.状态==基础节点组追加状态::已完成&&p.新节点组.empty());
    组织读取现场 back;
    for(const auto& x:读全部问题(back))if(x.问题节点==问题节点){
        组织要求(x.答案==std::optional{want});return {S::已登记,want};
    }
    组织要求(false);return {};
}
std::optional<新问题答案信息> 新_语言类::读取问题答案信息(稳定编码 信息节点) const {
    组织要求(有效(信息节点));
    std::lock_guard lock(新语言互斥);组织读取现场 r;
    if (节点仍存在(信息节点) && r.字段(信息节点,组织键::类型).size()==1
        && r.整数(信息节点,组织键::类型)==原消息整数答复类型) {
        r.展开值引用=false;
        const auto v=读原消息整数答复(r,信息节点);
        if(!v.所求项 || !有效(原所求项答复关系_))return std::nullopt;
        const auto 原提问=r.引用(信息节点,组织键::答复原提问);
        const auto 已发=读原提问证据(r,原提问);
        组织要求(已发.has_value());
        const auto 项=读原整数所求项(r,原提问,*已发);
        组织要求(项&&项->节点==v.所求项&&v.关系概念==原所求项答复关系_&&v.单位==项->规格.单位);
        const auto 目标=有效(项->规格.目标存在) ? std::optional{项->规格.目标存在} : std::nullopt;
        return 新问题答案信息{信息节点,新问题答案来源::消息转换,目标,项->规格.特征类型,
            新值陈述值种类::准确整数,std::to_string(v.准确整数),{},{},v.单位,{},{}};
    }
    for(const auto& x:读全部场景信息(r))if(x.陈述节点==信息节点){
        if(x.内容.种类==新接收场景信息种类::明确整数短答){
            for(const auto& q:读全部问题(r))
                if(明确整数短答与问题一致(q,x.内容))
                    return 新问题答案信息{信息节点,新问题答案来源::消息转换,q.定义.主体,q.定义.被问栏,
                        新值陈述值种类::准确整数,x.内容.准确整数,{},{},x.内容.单位,{},{}};
            return std::nullopt;
        }
        if(x.内容.种类==新接收场景信息种类::需求信息){
            const auto& v=x.内容;新问题答案信息 out{信息节点,新问题答案来源::消息转换,v.主体存在,v.特征类型.value_or(稳定编码{})};
            if(v.值种类)out.值种类=*v.值种类;
            out.准确整数=v.准确整数;out.区间下界=v.区间下界;out.区间上界=v.区间上界;out.单位=v.单位;out.特征概念=v.特征概念;out.方向=v.方向;
            out.需求信息=true;out.目标存在=v.目标存在;return out;
        }
        if(!是值陈述答案(x.内容))return std::nullopt;
        const auto& v=x.内容;
        return 新问题答案信息{信息节点,新问题答案来源::消息转换,v.主体存在,*v.特征类型,*v.值种类,
            v.准确整数,v.区间下界,v.区间上界,v.单位,v.特征概念,v.方向};
    }
    for(const auto& x:读全部自我写入(r))if(x.节点==信息节点){
        const auto& v=x.内容;
        return 新问题答案信息{信息节点,新问题答案来源::自我写入,v.主体存在,v.特征类型,v.值种类,
            v.准确整数,v.区间下界,v.区间上界,v.单位,v.特征概念,v.方向};
    }
    return std::nullopt;
}
bool 新_语言类::绑定问题答案就绪通知(const void* 所有者,std::function<void(稳定编码)> 通知) noexcept {
    try {
        if(!所有者||!通知)return false;
        std::lock_guard lock(问题答案通知互斥);
        if(问题答案通知所有者)return 问题答案通知所有者==所有者;
        问题答案通知=std::move(通知);问题答案通知所有者=所有者;return true;
    } catch(...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"绑定问题答案就绪通知",L"端口绑定发生工程故障。");
    }
}
void 新_语言类::解除问题答案就绪通知(const void* 所有者) noexcept {
    try {
        std::lock_guard lock(问题答案通知互斥);
        if(!所有者||问题答案通知所有者!=所有者)return;
        问题答案通知={};问题答案通知所有者=nullptr;
    } catch(...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"解除问题答案就绪通知",L"端口解除发生工程故障。");
    }
}
std::optional<新出站具体表达信息> 新_语言类::建立或取得出站具体表达(稳定编码 scene,const 新关系实例树& meaning,
    稳定编码 knowledge,const std::string& text,稳定编码 source,
    std::optional<新出站正式被询定位> 被询,std::optional<新出站整数所求规格> 规格,
    std::span<const 基础联合节点快照> 取材保护){
    组织要求(!被询||(被询->信息节点==source&&有效(被询->特征类型)));
    核验关系实例树结构(meaning);组织要求(有效(scene)&&有效(source)&&有效(knowledge)&&!text.empty());
    std::lock_guard lock(新语言互斥);组织读取现场 r;
    const auto prior=读出站(r,scene);
    if(prior){组织要求(prior->场景==scene&&prior->来源==source&&prior->所用组织知识==knowledge&&prior->关系实例树==meaning&&prior->候选话语原文==text&&prior->正式被询定位==被询&&prior->整数所求==规格);return prior;}
    (void)读组织知识(r,knowledge);
    组织写入现场 w;const auto root=w.节点(101,0),graph=w.写(meaning);
    w.引用(root,组织键::场景,scene);w.引用(root,组织键::来源,source);w.引用(root,组织键::组织知识,knowledge);
    w.子(root,组织键::关系实例树,graph);w.请求.新节点组[root].字段组.push_back({组键(组织键::原文),基础值{text}});
    if(被询)w.子(root,组织键::出站被询定位,w.写(*被询));
    if(规格) {
        const 新出站具体表达信息 待发表{{},scene,knowledge,source,meaning,text,被询,规格};
        组织要求(严格UTF8字节串有效(text));
        const auto 长度=static_cast<std::uint64_t>(std::ranges::count_if(text,
            [](unsigned char 字节){return (字节&0xc0u)!=0x80u;}));
        const auto 项=取原提问所求项(待发表,长度);
        if(!项 || 项->所求角色!=(规格->场景需求来源 ? 新正式所求项角色::场景期望值 : 新正式所求项角色::特征载荷) || 项->被询特征类型!=规格->待完善字段 || (规格->场景需求来源 && 规格->场景需求来源!=source))
            return std::nullopt;
        const auto 保护含=[&](稳定编码 id) {
            return std::ranges::any_of(取材保护,[&](const auto& 快照){return 快照.结构.节点.编码==id;});
        };
        const auto 目标证明=有效(规格->目标存在) ? 规格->目标存在 : 规格->场景需求来源.value_or(稳定编码{});
        组织要求(有效(目标证明)&&保护含(目标证明)&&保护含(规格->特征类型)&&保护含(规格->规范来源)
            &&保护含(规格->单位)&&保护含(规格->待完善字段)&&整数所求值域合法(*规格)
            &&std::ranges::all_of(规格->已知成员版本,保护含));
        for(const auto& 快照:取材保护) {
            const auto [it,新增]=r.快照.try_emplace(快照.结构.节点.编码,快照);
            if(!新增&&!同一联合(it->second,快照))return std::nullopt;
        }
        w.子(root,组织键::整数所求规格,w.写(*规格));
    }
    if(!规格 && !取材保护.empty()){
        for(const auto& 快照:取材保护) {
            const auto [it,新增]=r.快照.try_emplace(快照.结构.节点.编码,快照);
            if(!新增&&!同一联合(it->second,快照))return std::nullopt;
        }
    }
    w.请求.追加字段组.push_back({组键(组织键::登记根),组键(组织键::出站登记),基础组内节点引用{root}});
    w.保护(r);const auto p=全局基础数据集.原子追加节点组(w.请求);
    if(p.状态==基础节点组追加状态::预期不符)return std::nullopt;
    组织要求(p.状态==基础节点组追加状态::已完成&&p.新节点组.size()==w.请求.新节点组.size());
    组织读取现场 back;const auto out=读出站(back,scene);
    组织要求(out&&out->来源==source&&out->所用组织知识==knowledge&&out->关系实例树==meaning&&out->候选话语原文==text&&out->正式被询定位==被询&&out->整数所求==规格);return out;
}

std::optional<新出站具体表达信息> 新_语言类::建立或取得正式关系回答表达(
    稳定编码 场景,const 新接收认知来源键& 原来源,稳定编码 U,const 新关系实例树& 网,
    稳定编码 模式,const std::string& 正文,std::span<const 基础联合节点快照> 取材保护,
    std::string_view* 未完成环节) {
    const auto 步骤=[&](std::string_view v){if(未完成环节)*未完成环节=v;};
    步骤("回答发表输入无效");
    if (!有效(场景) || !有效(U) || !有效(模式) || 正文.empty() ||
        !严格UTF8字节串有效(正文) || 网.所属语言场景!=场景 || 取材保护.empty()) return {};
    核验关系实例树结构(网);
    步骤("回答发表未取得原请求保护");
    const auto 原=读取正式接收统一含义(原来源);
    using R=新语言含义采用状态;
    if (原.状态==R::资源失败) throw std::bad_alloc{};
    if (原.状态!=R::已采用 || !原.信息 || 原.信息->节点!=U || 原.完整保护.empty()
        || 原.信息->网.根.has_value()==false ||
        (原.信息->网.根.value().表达用途!=新表达用途::疑问 &&
            原.信息->网.根.value().表达用途!=新表达用途::祈使)) return {};
    std::lock_guard 锁(新语言互斥);
    组织读取现场 r;
    const auto 合并=[&](std::span<const 基础联合节点快照> 批) {
        for (const auto& 快照:批) {
            const auto [it,新]=r.快照.try_emplace(快照.结构.节点.编码,快照);
            if (!新 && !同一联合(it->second,快照)) return false;
        }
        return true;
    };
    步骤("原请求与回答取材的保护视图不一致");
    if (!合并(原.完整保护) || !合并(取材保护)) return {};
    步骤("回答缺所用正式句式的读据或归属不符");
    if (!r.快照.contains(模式) || !核正式出站回答句式(r,网,模式)) return {};
    步骤("已有同源回答但内容不同");
    const auto 旧=读出站(r,场景);
    if (旧) {
        if (旧->来源!=U || 旧->所用回答句式!=模式 || 旧->关系实例树!=网 || 旧->候选话语原文!=正文)
            return {};
        return 旧;
    }
    组织写入现场 w;
    const auto 根=w.节点(101,0), 语义=w.写(网);
    w.引用(根,组织键::场景,场景); w.引用(根,组织键::来源,U);
    w.引用(根,组织键::正式回答句式,模式); w.子(根,组织键::关系实例树,语义);
    w.请求.新节点组[根].字段组.push_back({组键(组织键::原文),基础值{正文}});
    w.请求.追加字段组.push_back({组键(组织键::登记根),组键(组织键::出站登记),基础组内节点引用{根}});
    步骤("回答发表时保护视图已变化");
    w.保护(r);
    const auto 写=全局基础数据集.原子追加节点组(w.请求);
    using S=基础节点组追加状态;
    if (写.状态==S::资源失败) throw std::bad_alloc{};
    if (写.状态==S::预期不符) return {};
    组织要求(写.状态==S::已完成 && 写.新节点组.size()==w.请求.新节点组.size());
    组织读取现场 读回;
    auto 结果=读出站(读回,场景);
    组织要求(结果 && 结果->来源==U && 结果->所用回答句式==模式 && 结果->关系实例树==网 && 结果->候选话语原文==正文);
    return 结果;
}

namespace {
struct 接收需求网投影 final {
    稳定编码 主体, E, C, 关系;
    std::optional<新类型化表达值> V;
    std::optional<新语言知识特征方向> 方向;
};

std::optional<新语言知识特征方向> 读取需求事件方向(const 新关系出现& 项) {
    const auto* 事件 = std::get_if<新事件含义单元>(&项.内容);
    if (!事件 || 事件->动作发生 || 事件->关联主张 || !事件->状态变化) return {};
    const auto& 变化 = *事件->状态变化;
    if (变化.前值 || 变化.时间 || !变化.后值或方向) return {};
    const auto* 方向 = std::get_if<新表达方向>(&*变化.后值或方向);
    if (!方向) return {};
    switch (*方向) {
    case 新表达方向::增加: return 新语言知识特征方向::增加;
    case 新表达方向::减少: return 新语言知识特征方向::减少;
    }
    return {};
}

std::optional<接收需求网投影> 解码接收需求网(const 新接收统一含义& 采用) {
    const auto& 网=采用.网;
    核验关系实例树结构(网);
    if (网.根.has_value()==false || 网.根.value().表达用途!=新表达用途::陈述 || 网.内容项组.size()!=2)
        return {};
    const auto 根=std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    const auto* 态度=std::get_if<新内容算子>(&根->内容);
    if(!态度 || 态度->态度种类!=新态度种类::需要 || 态度->角色组.size()!=1
        || 态度->角色组.front().名称!="持有者" || 态度->内容引用组.size()!=1) return {};
    const auto* H=std::get_if<新绑定指称>(&态度->角色组.front().指称);
    const auto 子=std::ranges::find(网.内容项组,态度->内容引用组.front(),&新关系出现::编号);
    if(!H || H->类别!=新指称类别::存在 || H->节点!=采用.说话者) return {};
    if (const auto 方向 = 读取需求事件方向(*子)) {
        const auto& 变化 = *std::get<新事件含义单元>(子->内容).状态变化;
        const auto* 对象 = std::get_if<新绑定指称>(&变化.对象);
        if (!对象 || 对象->类别 != 新指称类别::存在 || 有效(对象->范围概念)
            || !有效(对象->节点) || !有效(变化.特征类型) || 有效(H->范围概念)
            || !根->角色映射.empty() || !子->角色映射.empty()) return {};
        return 接收需求网投影{H->节点,对象->节点,变化.特征类型,{},{},方向};
    }
    const auto* 目标=std::get_if<新定义关系实例>(&子->内容);
    if (!目标) return {};
    const auto 参数=读取特征取值外参(*目标);
    if (!参数) return {};
    接收需求网投影 投影{H->节点,参数->对象->节点,参数->类型->节点,目标->定义,{}};
    if (const auto* V=std::get_if<新类型化表达值>(&参数->值->取值)) {
        if(V->类型!=参数->类型->节点 || 有效(参数->值->待求单位)) return {};
        投影.V=*V;
    } else if (!std::holds_alternative<新明确未知>(参数->值->取值)) return {};
    return 投影;
}

bool 是本人需求答网(const 新关系实例树& 网,稳定编码 说话者) {
    新接收统一含义 候选{};
    候选.说话者=说话者;
    候选.网=网;
    return 解码接收需求网(候选).has_value();
}

bool 完整双栏答网(const 新关系实例树& 网,稳定编码 说话者) {
    新接收统一含义 候选{};
    候选.说话者=说话者;
    候选.网=网;
    const auto 目标=解码接收需求网(候选);
    return 目标 && 有效(目标->E) && 有效(目标->C);
}

新语言需求目标投影 投影接收需求网(const 新接收统一含义& 采用) {
    const auto 语义=解码接收需求网(采用);
    组织要求(语义.has_value());
    新语言需求目标投影 投影{采用.节点,语义->主体,语义->E,语义->C};
    投影.需求来源=采用.来源;
    投影.方向=语义->方向;
    if(语义->V) {
        投影.准确整数=std::to_string(std::get<std::int64_t>(语义->V->准确值));
        投影.单位=语义->V->单位;
    }
    return 投影;
}

bool 是同源待决需求网(const 新接收统一含义& 采用) {
    const auto& 网=采用.网;
    核验关系实例树结构(网);
    if(网.根.value().表达用途!=新表达用途::陈述 || 网.内容项组.size()!=2) return false;
    const auto 根=std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    const auto* 态度=std::get_if<新内容算子>(&根->内容);
    if(!态度 || 态度->态度种类!=新态度种类::需要 || 态度->角色组.size()!=1
        || 态度->角色组.front().名称!="持有者" || 态度->内容引用组.size()!=1) return false;
    const auto* H=std::get_if<新绑定指称>(&态度->角色组.front().指称);
    const auto 子=std::ranges::find(网.内容项组,态度->内容引用组.front(),&新关系出现::编号);
    const auto* 目标=std::get_if<新定义关系实例>(&子->内容);
    if(!H || H->类别!=新指称类别::存在 || H->节点!=采用.说话者 || !目标
        || 目标->参数组.size()!=3) return false;
    const auto 名称待决=[](const 新表达指称& 指称) {
        const auto* 名称=std::get_if<新名称描述指称>(&指称);
        return 名称 && !名称->名称.empty() && !名称->描述内容;
    };
    const auto& E=目标->参数组[0];
    const auto& C=目标->参数组[1];
    const auto& V=目标->参数组[2];
    if (E.逻辑位置!=0 || C.逻辑位置!=1 || V.逻辑位置!=2
        || 有效(E.待求单位) || 有效(C.待求单位) || 有效(V.待求单位)) return false;
    const auto 已绑定=[](const 新表达指称& 指称, 新指称类别 类别) {
        const auto* 材料=std::get_if<新绑定指称>(&指称);
        return 材料 && 材料->类别==类别 && 有效(材料->节点) && !有效(材料->范围概念);
    };
    const bool E未决=名称待决(E.取值), C未决=名称待决(C.取值);
    if ((!E未决 && !C未决) || (!E未决 && !已绑定(E.取值, 新指称类别::存在))
        || (!C未决 && !已绑定(C.取值, 新指称类别::特征类型))) return false;
    if (const auto* 准确值=std::get_if<新类型化表达值>(&V.取值))
        return !C未决 && 准确值->类型==std::get<新绑定指称>(C.取值).节点;
    return std::holds_alternative<新明确未知>(V.取值) || (C未决 && 名称待决(V.取值));
}

struct 接收身份网投影 final {
    稳定编码 第一人称, 专名, 模式;
    新含义原文范围 第一人称范围, 专名范围;
};

std::optional<接收身份网投影> 解码接收身份网(const 新接收统一含义& 采用) {
    const auto& 网 = 采用.网;
    核验关系实例树结构(网);
    if (网.根.value().表达用途 != 新表达用途::陈述 || 网.内容项组.size() != 1)
        return {};
    const auto& 项 = 网.内容项组.front();
    const auto* 单元 = std::get_if<新静态含义单元>(&项.内容);
    if (!单元 || 单元->时间 || 单元->范围 || 项.原文范围组.size() != 2 || 项.所用知识组.size() != 1)
        return {};
    const auto* 主体 = std::get_if<新绑定指称>(&单元->主体);
    const auto* 谓项 = std::get_if<新同一指认谓项>(&单元->谓项);
    const auto* 目标 = 谓项 ? std::get_if<新绑定指称>(&谓项->另一指称) : nullptr;
    if (!主体 || !目标 || 主体->类别 != 新指称类别::存在 || 目标->类别 != 新指称类别::存在
        || 主体->节点 == 目标->节点 || 主体->节点 == 采用.说话者 || 主体->节点 == 采用.受话者
        || 目标->节点 == 采用.说话者 || 目标->节点 == 采用.受话者)
        return {};
    const auto& 主体范围 = 项.原文范围组[0];
    const auto& 目标范围 = 项.原文范围组[1];
    const auto 有效范围 = [&](const 新含义原文范围& 范围) {
        return 范围.起始 >= 0 && 范围.长度 > 0
            && static_cast<std::uint64_t>(范围.起始) <= 采用.来源.原文终点
            && static_cast<std::uint64_t>(范围.长度) <= 采用.来源.原文终点 - static_cast<std::uint64_t>(范围.起始);
    };
    if (!有效范围(主体范围) || !有效范围(目标范围) || 主体范围.起始 >= 目标范围.起始
        || 主体范围.长度 > 目标范围.起始 - 主体范围.起始)
        return {};
    return 接收身份网投影{主体->节点, 目标->节点, 项.所用知识组.front(), 主体范围, 目标范围};
}

struct 接收归类端 final {
    稳定编码 主体, 类属;
    std::array<新含义原文范围,2> 原文范围;
    新含义原文范围 本文;
    std::optional<std::int64_t> 否定所引类属;
    std::optional<稳定编码> 显式关系{};
};

const 新关系出现* 读取否定归类子项(const 新关系实例树& 网, const 新关系出现& 根) {
    const auto* 叶 = 读取单项否定所引(网,根);
    if (!叶 || !叶->角色映射.empty()) return nullptr;
    const auto* 归类 = std::get_if<新静态含义单元>(&叶->内容);
    if (!归类 || 归类->时间 || 归类->范围 || !std::holds_alternative<新概念归属谓项>(归类->谓项)) return nullptr;
    return 叶;
}

struct 接收篇章端 final {
    新篇章组合种类 种类;
    std::vector<新含义原文范围> 子项范围;
    std::vector<std::int64_t> 子项编号;
    新含义原文范围 本文;
};

struct 类属与需要条件子项 final {
    const 新关系出现* 类属;
    const 新关系出现* 需要;
    std::array<const 新表达指称*,4> 指称;
    bool 类属为前件;
};

std::optional<类属与需要条件子项> 读取类属与需要条件子项(
    const 新关系实例树& 网, const 新关系出现& 根) {
    const auto 找项 = [&](std::int64_t 编号) -> const 新关系出现& {
        return *std::ranges::find(网.内容项组,编号,&新关系出现::编号);
    };
    const auto* 条件 = std::get_if<新内容算子>(&根.内容);
    if (!条件 || 条件->种类 != 新内容算子种类::条件 || 条件->内容引用组.size() != 2
        || !条件->角色组.empty() || !条件->共享角色映射.empty() || 条件->态度种类 || 条件->确认范围
        || 条件->量化方式 || 条件->数量值域 || !根.角色映射.empty()) return {};
    const auto* 前 = &找项(条件->内容引用组[0]);
    const auto* 后 = &找项(条件->内容引用组[1]);
    const bool 类属为前件 = std::holds_alternative<新静态含义单元>(前->内容);
    const auto* 类属 = 类属为前件 ? 前 : 后;
    const auto* 需要 = 类属为前件 ? 后 : 前;
    const auto* 静态 = std::get_if<新静态含义单元>(&类属->内容);
    const auto* 概念归属 = 静态 ? std::get_if<新概念归属谓项>(&静态->谓项) : nullptr;
    const auto* 态度 = std::get_if<新内容算子>(&需要->内容);
    if (!概念归属 || 静态->时间 || 静态->范围 || !类属->角色映射.empty()
        || !态度 || 态度->种类 != 新内容算子种类::态度 || 态度->态度种类 != 新态度种类::需要
        || !态度->内容引用组.empty() || 态度->角色组.size() != 2 || 态度->确认范围
        || 态度->量化方式 || 态度->数量值域 || !需要->角色映射.empty()) return {};
    const auto 持有者 = std::ranges::find_if(态度->角色组,[](const auto& 项) { return 项.名称 == "持有者"; });
    const auto 目标 = std::ranges::find_if(态度->角色组,[](const auto& 项) { return 项.名称 == "目标存在"; });
    if (持有者 == 态度->角色组.end() || 目标 == 态度->角色组.end()) return {};
    return 类属与需要条件子项{类属,需要,
        {&静态->主体,&概念归属->概念,&持有者->指称,&目标->指称},类属为前件};
}

struct 接收条件端 final {
    std::array<新绑定指称,4> 角色材料;
    std::array<新含义原文范围,4> 原文范围;
    bool 类属为前件;
    新含义原文范围 本文;
};

struct 接收条件子句引用 final {
    std::array<std::int64_t,2> 子项;
    std::array<std::optional<std::int64_t>,2> 否定节点;
};

std::optional<接收条件子句引用> 读取接收条件子句引用(
    const 新关系实例树& 网, const 新关系出现& 根) {
    const auto 核对算子 = [](const 新关系出现& 项, 新内容算子种类 种类,
        std::size_t 引用数) -> const 新内容算子* {
        const auto* 算子 = std::get_if<新内容算子>(&项.内容);
        if (!算子 || 算子->种类 != 种类 || 算子->内容引用组.size() != 引用数
            || !算子->角色组.empty() || !算子->共享角色映射.empty() || 算子->态度种类
            || 算子->确认范围 || 算子->量化方式 || 算子->数量值域 || !项.角色映射.empty())
            return nullptr;
        return 算子;
    };
    const auto* 条件 = 核对算子(根,新内容算子种类::条件,2);
    if (!条件) return {};
    接收条件子句引用 结果{};
    for (std::size_t i=0;i<结果.子项.size();++i) {
        auto 编号 = 条件->内容引用组[i];
        const auto& 项 = *std::ranges::find(网.内容项组,编号,&新关系出现::编号);
        const auto* 算子 = std::get_if<新内容算子>(&项.内容);
        // 条件模板的否定包装没有自己的文面。子句自身的否定保留在子网内。
        if (项.所用知识组.empty() && 算子 && 算子->种类 == 新内容算子种类::否定) {
            const auto* 否定 = 核对算子(项,新内容算子种类::否定,1);
            if (!否定 || !项.原文范围组.empty()) return {};
            结果.否定节点[i] = 编号;
            编号 = 否定->内容引用组.front();
        }
        结果.子项[i] = 编号;
    }
    if (结果.子项.front() == 结果.子项.back()) return {};
    return 结果;
}

struct 接收条件子句端 final {
    接收条件子句引用 引用;
    std::vector<新含义原文范围> 子项范围;
    新含义原文范围 本文;
};

struct 接收动作端 final {
    稳定编码 动作, 主体, 作用目标;
    新动作表达方式 方式;
    std::array<新含义原文范围,3> 原文范围;
    新含义原文范围 本文;
    std::optional<std::int64_t> 否定所引动作;
};

struct 接收状态变化端 final {
    稳定编码 对象, 特征类型;
    std::array<新含义原文范围,2> 原文范围;
    新含义原文范围 本文;
};

struct 接收共享主体归类端 final {
    std::vector<稳定编码> 主体及类属;
    std::vector<新含义原文范围> 原文范围;
    std::vector<bool> 各项否定;
    新含义原文范围 本文;
};

struct 接收共享主体动作端 final {
    共享主体动作形状 形状;
    稳定编码 主体;
    std::array<稳定编码,2> 动作, 作用目标;
    std::array<新含义原文范围,5> 原文范围;
    新含义原文范围 本文;
};

struct 接收内联转折否定归类端 final {
    std::int64_t 前项;
    稳定编码 主体, 类属;
    std::array<新含义原文范围,3> 原文范围;
    新含义原文范围 本文;
};

struct 接收事实准确值端 final {
    稳定编码 模式, 主体, 类型, 关系, 单位;
    std::int64_t 值;
    std::array<新含义原文范围,3> 原文范围;
    新含义原文范围 本文;
    bool 嵌入;
};

std::optional<接收事实准确值端> 解码接收准确值叶(const 新关系出现& 根,
    const 新含义原文范围& 本文, bool 嵌入, std::optional<稳定编码> 外层模式={}) {
    const auto* 关系 = std::get_if<新定义关系实例>(&根.内容);
    if (!关系 || !有效(关系->定义)
        || (外层模式 ? (嵌入 || !有效(*外层模式) || !根.所用知识组.empty())
            : (根.所用知识组.size() != 1 || !有效(根.所用知识组.front())))
        || !根.角色映射.empty() || 根.原文范围组.size() != (嵌入 ? 4u : 3u)) return {};
    if (嵌入 && 根.原文范围组.back() != 本文) return {};
    const auto 外参 = 读取特征取值外参(*关系);
    if (!外参 || 有效(外参->值->待求单位)) return {};
    const auto* 值 = std::get_if<新类型化表达值>(&外参->值->取值);
    const auto* 整数 = 值 ? std::get_if<std::int64_t>(&值->准确值) : nullptr;
    if (!整数 || 值->类型 != 外参->类型->节点 || !有效(值->单位)) return {};
    const std::array 范围{根.原文范围组[0],根.原文范围组[1],根.原文范围组[2]};
    auto 排序 = 范围;
    std::ranges::sort(排序,{},&新含义原文范围::起始);
    const auto 本文末尾 = 本文.起始 + 本文.长度;
    auto 上段末尾 = 本文.起始;
    for (const auto& 段 : 排序) {
        if (段.起始 < 上段末尾 || 段.起始 >= 本文末尾 || 段.长度 <= 0 || 段.长度 > 本文末尾 - 段.起始) return {};
        上段末尾 = 段.起始 + 段.长度;
    }
    return 接收事实准确值端{外层模式 ? *外层模式 : 根.所用知识组.front(),外参->对象->节点,外参->类型->节点,
        关系->定义,值->单位,*整数,范围,本文,嵌入};
}

struct 接收条件内联归类端 final {
    std::int64_t 闭合项编号;
    稳定编码 主体, 类属;
    std::array<新含义原文范围,3> 原文范围;
    bool 类属为前件;
    新含义原文范围 本文;
};

struct 接收条件内联动作端 final {
    std::int64_t 闭合项编号;
    稳定编码 主体, 作用目标, 动作;
    std::array<新含义原文范围,4> 原文范围;
    bool 动作为前件;
    新含义原文范围 本文;
};

struct 接收直接组成端 final {
    稳定编码 关系;
    std::array<std::variant<稳定编码,新限域变量>,2> 参数;
    std::array<新含义原文范围,2> 原文范围;
    新含义原文范围 本文;
    bool 否定;
    std::optional<新量化方式> 量化{};
};

struct 接收语言陈述项 final {
    稳定编码 模式;
    std::variant<接收归类端,接收篇章端,接收条件端,接收条件子句端,接收条件内联归类端,接收条件内联动作端,
        接收动作端,
        接收共享主体归类端,接收共享主体动作端,接收内联转折否定归类端,接收状态变化端,接收事实准确值端,接收直接组成端> 内容;
    std::int64_t 编号;
};

bool 是中性句组(const 接收语言陈述项& 项) {
    const auto* 篇章 = std::get_if<接收篇章端>(&项.内容);
    return 篇章 && 篇章->种类 == 新篇章组合种类::文本顺序;
}

bool 是普通子句篇章(const 接收语言陈述项& 项) {
    const auto* 篇章 = std::get_if<接收篇章端>(&项.内容);
    if (!篇章 || !是普通双子句篇章种类(篇章->种类) || 篇章->子项编号.size() < 2) return false;
    if (篇章->子项编号.size() == 2) return 篇章->子项编号[0] != 篇章->子项编号[1];
    if (篇章->种类 != 新篇章组合种类::并列) return false;
    const std::set<std::int64_t> 子项(篇章->子项编号.begin(),篇章->子项编号.end());
    return 子项.size() == 篇章->子项编号.size();
}

bool 是否定陈述(const 接收语言陈述项& 项) {
    if (const auto* 端 = std::get_if<接收归类端>(&项.内容)) return 端->否定所引类属.has_value();
    if (const auto* 端 = std::get_if<接收直接组成端>(&项.内容)) return 端->否定;
    const auto* 端 = std::get_if<接收动作端>(&项.内容);
    return 端 && 端->否定所引动作.has_value();
}

bool 是条件陈述(const 接收语言陈述项& 项) {
    return std::holds_alternative<接收条件端>(项.内容) || std::holds_alternative<接收条件子句端>(项.内容)
        || std::holds_alternative<接收条件内联归类端>(项.内容) || std::holds_alternative<接收条件内联动作端>(项.内容);
}

bool 是显式关系归类陈述(const 接收语言陈述项& 项) {
    const auto* 端=std::get_if<接收归类端>(&项.内容);
    return 端 && 端->显式关系.has_value();
}

bool 需复核结构化陈述(const 接收语言陈述项& 项) {
    return 是显式关系归类陈述(项) || std::holds_alternative<接收动作端>(项.内容)
        || std::holds_alternative<接收状态变化端>(项.内容)
        || std::holds_alternative<接收事实准确值端>(项.内容)
        || std::holds_alternative<接收直接组成端>(项.内容)
        || std::holds_alternative<接收共享主体归类端>(项.内容)
        || std::holds_alternative<接收共享主体动作端>(项.内容)
        || std::holds_alternative<接收内联转折否定归类端>(项.内容) || 是中性句组(项) || 是否定陈述(项)
        || 是普通子句篇章(项) || 是条件陈述(项);
}

// 共用类别、数量和出现位置。只有外层正向存现陈述引入局部整体，假设内容不取得节点。
struct 定量描述投影 final {
    const 新关系出现& 提出;
    const 新关系出现& 约束;
    const 新关系出现& 归类;
    稳定编码 类别;
    const 新类型化表达值& 数量;
    bool 引入整体() const noexcept { return 提出.编号==约束.编号; }
};
std::optional<定量描述投影> 读取定量描述(const 新接收统一含义& input) {
    const auto& tree=input.网;
    if (!tree.根 || (tree.根->表达用途!=新表达用途::陈述 && tree.根->表达用途!=新表达用途::祈使)) return {};
    if (tree.根->表达用途==新表达用途::祈使 && !有效(input.受话者)) return {};
    const auto child=[&](std::int64_t id)->const 新关系出现* {
        const auto i=std::ranges::find(tree.内容项组,id,&新关系出现::编号);
        return i==tree.内容项组.end()?nullptr:&*i;
    };
    const auto* root=child(tree.根->内容引用);
    const auto* a=root?std::get_if<新内容算子>(&root->内容):nullptr;
    if (!a || root->所用知识组.size()!=1 || !root->角色映射.empty()) return {};
    const bool 直接=a->种类==新内容算子种类::量化;
    const 新关系出现* limit=root;
    if (直接) {
        if (tree.根->表达用途!=新表达用途::陈述 || !tree.所属语言场景) return {};
    } else {
        if (a->种类!=新内容算子种类::态度 || a->态度种类!=新态度种类::假设
            || a->内容引用组.size()!=1 || a->角色组.size()!=1 || a->角色组.front().名称!="提出者"
            || !root->原文范围组.empty()) return {};
        const auto* by=std::get_if<新绑定指称>(&a->角色组.front().指称);
        if (!by || by->类别!=新指称类别::存在 || by->节点!=input.说话者) return {};
        limit=child(a->内容引用组.front());
        if (!limit || !limit->所用知识组.empty()) return {};
    }
    const auto* q=std::get_if<新内容算子>(&limit->内容);
    if (q==nullptr || q->种类!=新内容算子种类::量化
        || q->量化方式!=(直接 ? 新量化方式::存在 : 新量化方式::全称)
        || q->内容引用组.size()!=1 || q->数量值域 || q->角色组.size()!=3
        || !limit->角色映射.empty() || limit->原文范围组.size()!=2) return {};
    const auto* leaf=child(q->内容引用组.front());
    const auto* s=leaf?std::get_if<新静态含义单元>(&leaf->内容):nullptr;
    if (!s || s->时间 || s->范围 || !leaf->所用知识组.empty() || leaf->原文范围组.size()!=1) return {};
    const auto* member=std::get_if<新限域变量>(&s->主体);
    const auto* pred=std::get_if<新概念归属谓项>(&s->谓项);
    if (!member || member->绑定算子!=limit->编号 || !pred) return {};
    const auto* c=std::get_if<新绑定指称>(&pred->概念);
    if (!c || c->类别!=新指称类别::概念 || c->节点!=member->限域概念 || !有效(c->节点)) return {};
    const 新类型化表达值* value=nullptr;
    std::size_t pos=0;
    for (const auto& r:q->角色组) {
        if (r.名称=="变量") {
            if (r.指称!=s->主体) return {};
        } else if (r.名称=="限制域") {
            if (pos!=0 || r.指称!=pred->概念 || limit->原文范围组.front()!=leaf->原文范围组.front()) return {};
            ++pos;
        } else if (r.名称=="数量") {
            if (pos!=1) return {};
            value=std::get_if<新类型化表达值>(&r.指称);
            ++pos;
        } else return {};
    }
    const auto* n=value?std::get_if<std::int64_t>(&value->准确值):nullptr;
    if (!n || *n<0 || pos!=2 || !有效(value->单位) || !有效(value->类型)) return {};
    if (直接 && (*n==0 || tree.内容项组.size()!=2 || !leaf->角色映射.empty())) return {};
    return 定量描述投影{*root,*limit,*leaf,c->节点,*value};
}

// 仅可作为有原文出处的描述。所有槽均未解析成领域节点，不据此确认现实关系。
const 新定义关系实例* 读取原文关系描述(const 新接收统一含义& in) {
    const auto& net=in.网;
    if (net.根.has_value()==false || net.内容项组.size()!=1
        || net.根.value().表达用途!=新表达用途::陈述) return nullptr;
    const auto& root=net.内容项组.front();
    const auto* R=std::get_if<新定义关系实例>(&root.内容);
    if (!R || root.编号!=net.根.value().内容引用 || root.所用知识组.size()!=1
        || !root.角色映射.empty() || R->参数组.empty() || R->参数组.size()!=root.原文范围组.size()) return nullptr;
    for (const auto& p:R->参数组) {
        const auto* n=std::get_if<新名称描述指称>(&p.取值);
        if (!n || n->名称.empty() || n->描述内容 || 有效(p.待求单位)) return nullptr;
    }
    return R;
}

std::optional<std::vector<接收语言陈述项>> 解码接收语言陈述网(const 新接收统一含义& 采用) {
    const auto& 网 = 采用.网;
    核验关系实例树结构(网);
    const auto& 顶 = 网.根.value();
    if (顶.表达用途 != 新表达用途::陈述 || 采用.来源.原文起点 >= 采用.来源.原文终点
        || 采用.来源.原文终点 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)()))
        return {};
    const 新含义原文范围 全文{static_cast<std::int64_t>(采用.来源.原文起点),
        static_cast<std::int64_t>(采用.来源.原文终点-采用.来源.原文起点)};
    const auto 合法范围 = [&](const 新含义原文范围& R) {
        return R.起始 >= 0 && R.长度 > 0
            && static_cast<std::uint64_t>(R.起始) >= 采用.来源.原文起点
            && static_cast<std::uint64_t>(R.起始) <= 采用.来源.原文终点
            && static_cast<std::uint64_t>(R.长度) <= 采用.来源.原文终点 - static_cast<std::uint64_t>(R.起始);
    };
    std::map<std::int64_t,const 新关系出现*> 内容索引;
    for (const auto& 项 : 网.内容项组) 内容索引.emplace(项.编号,&项);
    if (网.根.has_value() && 网.内容项组.size()==2 && 是限域关系陈述(网,*内容索引.at(顶.内容引用))) {
        const auto& 根=*内容索引.at(顶.内容引用);
        const auto& 算子=std::get<新内容算子>(根.内容);
        const auto& 叶=*内容索引.at(算子.内容引用组.front());
        const auto& 关系=std::get<新定义关系实例>(叶.内容);
        if (根.所用知识组.size()!=1 || !有效(根.所用知识组.front()) || !叶.所用知识组.empty()
            || !根.角色映射.empty() || !叶.角色映射.empty() || !有效(关系.定义) || 关系.参数组.size()!=2
            || 根.原文范围组.size()!=1 || 叶.原文范围组.size()!=1) return {};
        const auto A=根.原文范围组.front(), B=叶.原文范围组.front();
        if (!合法范围(A) || !合法范围(B) || !(A.起始+A.长度<=B.起始 || B.起始+B.长度<=A.起始)) return {};
        接收直接组成端 端{关系.定义,{},{},全文,false,算子.量化方式};
        bool 已限域=false;
        for (std::size_t i=0;i<端.参数.size();++i) {
            const auto& 参数=关系.参数组[i];
            if (参数.逻辑位置!=static_cast<std::int64_t>(i) || 有效(参数.待求单位)) return {};
            if (const auto* 变量=std::get_if<新限域变量>(&参数.取值)) {
                if (已限域) return {};
                已限域=true;
                端.参数[i]=*变量;
                端.原文范围[i]=A;
            } else {
                const auto* 引用=std::get_if<新绑定指称>(&参数.取值);
                if (!引用 || 引用->类别!=新指称类别::存在 || !有效(引用->节点) || 有效(引用->范围概念)) return {};
                端.参数[i]=引用->节点;
                端.原文范围[i]=B;
            }
        }
        return std::vector<接收语言陈述项>{{根.所用知识组.front(),端,根.编号}};
    }
    std::map<std::int64_t,类属与需要条件子项> 条件角色组;
    std::map<std::int64_t,接收条件子句引用> 条件子句组;
    std::map<std::int64_t,条件内联子项> 条件内联动作组;
    std::map<std::int64_t,条件内联归类子项> 条件内联归类组;
    std::map<std::int64_t,std::vector<内联归类项>> 内联归类组;
    std::map<std::int64_t,std::array<const 新关系出现*,2>> 内联动作组;
    std::map<std::int64_t,std::array<const 新关系出现*,3>> 内联转折组;
    std::set<std::int64_t> 内部项;
    std::set<std::int64_t> 因果子项;
    std::map<std::int64_t,std::size_t> 直接引用次数;
    for (const auto& 项 : 网.内容项组) {
        if (const auto* 篇章 = std::get_if<新篇章组合>(&项.内容)) {
            for (const auto 编号 : 篇章->有序子项组) ++直接引用次数[编号];
            if (篇章->种类 == 新篇章组合种类::因果 && 是普通双子句篇章(网,项))
                因果子项.insert(篇章->有序子项组.begin(),篇章->有序子项组.end());
        }
        if (const auto* 算子 = std::get_if<新内容算子>(&项.内容))
            for (const auto 编号 : 算子->内容引用组) ++直接引用次数[编号];
    }
    for (const auto& 项 : 网.内容项组) {
        if (const auto 内联 = 读取内联转折否定归类(网,项)) {
            const auto& [前项,后项,叶] = *内联;
            if (直接引用次数.at(后项->编号) != 1 || 直接引用次数.at(叶->编号) != 1
                || !内部项.insert(后项->编号).second || !内部项.insert(叶->编号).second) return {};
            内联转折组.emplace(项.编号,*内联);
        }
        if (auto 叶组 = 读取内联并列归类(网,项)) {
            for (const auto& [叶,否定] : *叶组) {
                if (直接引用次数.at(叶->编号) != 1 || !内部项.insert(叶->编号).second) return {};
                if (否定 && (直接引用次数.at(否定->编号) != 1 || !内部项.insert(否定->编号).second)) return {};
            }
            内联归类组.emplace(项.编号,std::move(*叶组));
        }
        if (const auto 叶组 = 读取内联共享主体动作(网,项)) {
            for (const auto* 叶 : *叶组)
                if (直接引用次数.at(叶->编号) != 1 || !内部项.insert(叶->编号).second) return {};
            内联动作组.emplace(项.编号,*叶组);
        }
        if (项.所用知识组.size() == 1) {
            const auto* 叶 = 读取否定归类子项(网,项);
            if (!叶) 叶 = 读取完成动作否定子项(网,项);
            if (!叶) {
                const auto* 关系叶 = 读取单叶关系陈述(网,项);
                if (关系叶 != &项) 叶 = 关系叶;
            }
            if (叶) {
                if (直接引用次数.at(叶->编号) != 1 || !叶->所用知识组.empty()
                    || !叶->角色映射.empty() || !内部项.insert(叶->编号).second) return {};
            }
        }
        const auto* 算子 = std::get_if<新内容算子>(&项.内容);
        if (!算子 || 算子->种类 != 新内容算子种类::条件) continue;
        if (const auto 子项 = 读取类属与需要条件子项(网,项)) {
            if (!子项->类属->所用知识组.empty() || !子项->需要->所用知识组.empty()
                || 直接引用次数.at(子项->类属->编号) != 1 || 直接引用次数.at(子项->需要->编号) != 1
                || !内部项.insert(子项->类属->编号).second
                || !内部项.insert(子项->需要->编号).second) return {};
            条件角色组.emplace(项.编号,*子项);
            continue;
        }
        if (const auto 内联 = 读取条件内联归类(网,项)) {
            const bool 顶层 = 项.编号 == 顶.内容引用;
            if (直接引用次数[项.编号] != (顶层 ? 0u : 1u)
                || 直接引用次数.at(内联->闭合->编号) != 1 || 直接引用次数.at(内联->类属->编号) != 1
                || !内部项.insert(内联->类属->编号).second) return {};
            条件内联归类组.emplace(项.编号,*内联);
            continue;
        }
        if (const auto 内联 = 读取条件内联动作(网,项)) {
            const bool 顶层 = 项.编号 == 顶.内容引用;
            if (直接引用次数[项.编号] != (顶层 ? 0u : 1u)
                || 直接引用次数.at(内联->闭合->编号) != 1 || 直接引用次数.at(内联->内联->编号) != 1
                || !内部项.insert(内联->内联->编号).second) return {};
            条件内联动作组.emplace(项.编号,*内联);
            continue;
        }
        const auto 子句 = 读取接收条件子句引用(网,项);
        if (!子句) return {};
        for (const auto& 编号 : 子句->否定节点)
            if (编号 && (直接引用次数.at(*编号) != 1 || !内部项.insert(*编号).second)) return {};
        条件子句组.emplace(项.编号,*子句);
    }
    const auto 在本文内 = [&](const 新含义原文范围& 区间, const 新含义原文范围& 本文) {
        return 合法范围(区间) && 区间.起始 >= 本文.起始
            && 区间.起始-本文.起始 < 本文.长度
            && 区间.长度 <= 本文.长度-(区间.起始-本文.起始);
    };
    const auto 读子项范围 = [&](std::span<const std::int64_t> 引用,
        const 新含义原文范围& 本文) -> std::optional<std::vector<新含义原文范围>> {
        std::vector<新含义原文范围> 范围;
        for (const auto 编号 : 引用) {
            const auto& 子 = *内容索引.at(编号);
            if (子.原文范围组.empty() || 子.所用知识组.size() != 1) return {};
            const auto& 区间 = 子.原文范围组.back();
            if (!在本文内(区间,本文) || 区间 == 本文) return {};
            范围.push_back(区间);
        }
        return 范围;
    };
    std::vector<接收语言陈述项> 结果;
    结果.reserve(网.内容项组.size());
    for (const auto& 项 : 网.内容项组) {
        if (内部项.contains(项.编号)) continue;
        if (!项.角色映射.empty() || 项.所用知识组.size() != 1
            || !std::ranges::all_of(项.原文范围组,合法范围)) return {};
        const auto 模式 = 项.所用知识组.front();
        const bool 顶层 = 项.编号 == 顶.内容引用;
        if (const auto 条件 = 条件角色组.find(项.编号); 条件 != 条件角色组.end()) {
            if (项.原文范围组.size() != (顶层 ? 0u : 1u)
                || (顶层 && 网.内容项组.size() != 3)) return {};
            const auto& 本文 = 顶层 ? 全文 : 项.原文范围组.front();
            const auto& 子项 = 条件->second;
            const auto& 类属范围 = 子项.类属->原文范围组;
            const auto& 需要范围 = 子项.需要->原文范围组;
            if (类属范围.size() != 2 || 需要范围.size() != 2) return {};
            接收条件端 端{{},{类属范围[0],类属范围[1],需要范围[0],需要范围[1]},子项.类属为前件,本文};
            using C = 新指称类别;
            const std::array 类别{C::存在,C::概念,C::存在,C::存在};
            for (std::size_t i=0; i<类别.size(); ++i) {
                const auto* 材料 = std::get_if<新绑定指称>(子项.指称[i]);
                if (!材料 || 材料->类别 != 类别[i] || 有效(材料->范围概念)
                    || !在本文内(端.原文范围[i],本文)) return {};
                端.角色材料[i] = *材料;
            }
            结果.push_back({模式,端,项.编号});
            continue;
        }
        if (const auto 条件 = 条件内联归类组.find(项.编号); 条件 != 条件内联归类组.end()) {
            const auto& [闭合,类属,类属为前件] = 条件->second;
            if (项.原文范围组.size() != (顶层 ? 0u : 1u) || 类属->原文范围组.size() != 2
                || 内部项.contains(闭合->编号)) return {};
            const auto& 本文 = 顶层 ? 全文 : 项.原文范围组.front();
            const auto 闭合范围 = 读子项范围(std::array{闭合->编号},本文);
            if (!闭合范围) return {};
            const std::array 范围{闭合范围->front(),类属->原文范围组[0],类属->原文范围组[1]};
            for (std::size_t i = 1; i < 范围.size(); ++i) {
                if (!在本文内(范围[i],本文) || 范围[i-1].长度 > 范围[i].起始 - 范围[i-1].起始) return {};
            }
            const auto& 归类 = std::get<新静态含义单元>(类属->内容);
            const auto* 主体 = std::get_if<新绑定指称>(&归类.主体);
            const auto* 概念 = std::get_if<新绑定指称>(&std::get<新概念归属谓项>(归类.谓项).概念);
            if (!主体 || !概念) return {};
            结果.push_back({模式,接收条件内联归类端{闭合->编号,主体->节点,概念->节点,范围,类属为前件,本文},项.编号});
            continue;
        }
        if (const auto 条件 = 条件内联动作组.find(项.编号); 条件 != 条件内联动作组.end()) {
            const auto& [闭合,动作项,动作为前件] = 条件->second;
            if (项.原文范围组.size() != (顶层 ? 0u : 1u) || 动作项->原文范围组.size() != 3
                || 内部项.contains(闭合->编号)) return {};
            const auto& 本文 = 顶层 ? 全文 : 项.原文范围组.front();
            const auto 闭合范围 = 读子项范围(std::array{闭合->编号},本文);
            if (!闭合范围) return {};
            // 动作实例保留 A/S/T 的来源顺序，父正文按闭合子句/S/T/A 核词位。
            const auto& 叶范围 = 动作项->原文范围组;
            const std::array 范围{闭合范围->front(),叶范围[1],叶范围[2],叶范围[0]};
            for (std::size_t i = 1; i < 范围.size(); ++i) {
                if (!在本文内(范围[i],本文) || 范围[i] == 本文
                    || 范围[i-1].长度 > 范围[i].起始 - 范围[i-1].起始) return {};
            }
            const auto& 动作 = *std::get<新事件含义单元>(动作项->内容).动作发生;
            const auto& 主体 = std::get<新绑定指称>(*动作.主体);
            const auto& 目标 = std::get<新绑定指称>(动作.对象角色组.front().指称);
            结果.push_back({模式,接收条件内联动作端{闭合->编号,主体.节点,目标.节点,
                动作.动作概念,范围,动作为前件,本文},项.编号});
            continue;
        }
        if (const auto 条件子句 = 条件子句组.find(项.编号); 条件子句 != 条件子句组.end()) {
            if (项.原文范围组.size() != (顶层 ? 0u : 1u)) return {};
            const auto& 本文 = 顶层 ? 全文 : 项.原文范围组.front();
            auto 范围 = 读子项范围(条件子句->second.子项,本文);
            if (!范围) return {};
            结果.push_back({模式,接收条件子句端{条件子句->second,std::move(*范围),本文},项.编号});
            continue;
        }
        if (const auto* 篇章 = std::get_if<新篇章组合>(&项.内容)) {
            if (项.原文范围组.size() != (顶层 ? 0u : 1u)) return {};
            const auto& 本文 = 顶层 ? 全文 : 项.原文范围组.front();
            if (const auto 内联 = 内联转折组.find(项.编号); 内联 != 内联转折组.end()) {
                const auto& [前项,后项,叶] = 内联->second;
                const std::array 前项引用{前项->编号};
                const auto 前段 = 读子项范围(前项引用,本文);
                if (!前段 || 内部项.contains(前项->编号) || 后项->原文范围组.size() != 1
                    || 叶->原文范围组.size() != 2) return {};
                const std::array 范围{前段->front(),叶->原文范围组[0],叶->原文范围组[1]};
                for (std::size_t i=1; i<范围.size(); ++i)
                    if (!在本文内(范围[i],本文) || 范围[i-1].长度 > 范围[i].起始-范围[i-1].起始) return {};
                const 新含义原文范围 后段{范围[1].起始,范围[2].起始-范围[1].起始+范围[2].长度};
                if (后项->原文范围组.front() != 后段) return {};
                const auto& 静态 = std::get<新静态含义单元>(叶->内容);
                const auto* 主体 = std::get_if<新绑定指称>(&静态.主体);
                const auto* 类属 = std::get_if<新绑定指称>(&std::get<新概念归属谓项>(静态.谓项).概念);
                if (!主体 || 主体->类别 != 新指称类别::存在 || 有效(主体->范围概念)
                    || !类属 || 类属->类别 != 新指称类别::概念 || 有效(类属->范围概念)
                    || 主体->节点 == 类属->节点) return {};
                结果.push_back({模式,接收内联转折否定归类端{前项->编号,主体->节点,类属->节点,范围,本文},项.编号});
                continue;
            }
            if (const auto 内联 = 内联归类组.find(项.编号); 内联 != 内联归类组.end()) {
                接收共享主体归类端 端{};
                端.本文 = 本文;
                for (const auto& [叶,否定] : 内联->second) {
                    const auto& 范围 = 叶->原文范围组;
                    if (范围.size()!=2 || !在本文内(范围.front(),本文) || !在本文内(范围.back(),本文)) return {};
                    const auto& 静态 = std::get<新静态含义单元>(叶->内容);
                    if (端.原文范围.empty()) {
                        const auto* 主体 = std::get_if<新绑定指称>(&静态.主体);
                        if (!主体 || 主体->类别 != 新指称类别::存在 || 有效(主体->范围概念)) return {};
                        端.主体及类属.push_back(主体->节点);
                        端.原文范围.push_back(范围.front());
                    }
                    const auto& 上项 = 端.原文范围.back();
                    if (范围.front()!=端.原文范围.front() || 上项.长度>范围.back().起始-上项.起始) return {};
                    const auto* 类属 = std::get_if<新绑定指称>(&std::get<新概念归属谓项>(静态.谓项).概念);
                    if (!类属 || 类属->类别 != 新指称类别::概念 || 有效(类属->范围概念)
                        || 类属->节点 == 端.主体及类属.front()) return {};
                    端.主体及类属.push_back(类属->节点);
                    端.原文范围.push_back(范围.back());
                    端.各项否定.push_back(否定 != nullptr);
                }
                结果.push_back({模式,std::move(端),项.编号});
                continue;
            }
            if (const auto 内联 = 内联动作组.find(项.编号); 内联 != 内联动作组.end()) {
                const auto& [左,右] = 内联->second;
                const auto& 左范围 = 左->原文范围组;
                const auto& 右范围 = 右->原文范围组;
                if (左范围.size() != 3 || 右范围.size() != 3 || 左范围[1] != 右范围[1]) return {};
                const std::array 范围{左范围[1],左范围[2],左范围[0],右范围[2],右范围[0]};
                if (!std::ranges::all_of(范围,[&](const auto& R) { return 在本文内(R,本文); })) return {};
                auto 词位顺序 = 范围;
                std::ranges::sort(词位顺序,{},&新含义原文范围::起始);
                for (std::size_t i = 1; i < 词位顺序.size(); ++i)
                    if (词位顺序[i-1].长度 > 词位顺序[i].起始-词位顺序[i-1].起始) return {};
                const auto& 第一动作 = *std::get<新事件含义单元>(左->内容).动作发生;
                const auto& 第二动作 = *std::get<新事件含义单元>(右->内容).动作发生;
                const auto* 主体 = std::get_if<新绑定指称>(&*第一动作.主体);
                const auto* 第一目标 = std::get_if<新绑定指称>(&第一动作.对象角色组.front().指称);
                const auto* 第二目标 = std::get_if<新绑定指称>(&第二动作.对象角色组.front().指称);
                if (!主体 || !第一目标 || !第二目标) return {};
                const 共享主体动作形状 形状{篇章->种类,{第一动作.方式,第二动作.方式}};
                结果.push_back({模式,接收共享主体动作端{形状,主体->节点,{第一动作.动作概念,第二动作.动作概念},
                    {第一目标->节点,第二目标->节点},范围,本文},项.编号});
                continue;
            }
            auto 范围 = 读子项范围(篇章->有序子项组,本文);
            if (!范围) return {};
            if (篇章->种类 == 新篇章组合种类::文本顺序
                && (顶层 ? 网.根.has_value()==false : 直接引用次数[项.编号] != 1)) return {};
            if (篇章->种类 == 新篇章组合种类::文本顺序
                && std::ranges::any_of(篇章->有序子项组,[&](auto 编号) { return 直接引用次数.at(编号) != 1; })) return {};
            结果.push_back({模式,接收篇章端{篇章->种类,std::move(*范围),篇章->有序子项组,本文},项.编号});
            continue;
        }
        if (!顶层 && 因果子项.contains(项.编号) && 直接引用次数.at(项.编号) == 1
            && 项.原文范围组.size() == 4 && std::holds_alternative<新定义关系实例>(项.内容)) {
            const auto 端 = 解码接收准确值叶(项,项.原文范围组.back(),true);
            if (!端) return {};
            结果.push_back({模式,*端,项.编号});
            continue;
        }
        if (const auto* 叶 = 读取单叶关系陈述(网,项)) {
            const bool 否定 = 叶 != &项;
            const auto& 关系 = std::get<新定义关系实例>(叶->内容);
            if (const auto 类属=读取实例归类关系外参(关系)) {
                // 本片只采用单一正陈述，不能将外层条件、否定或嵌入剥离。
                if (!顶层 || 否定 || 网.内容项组.size()!=1 || !叶->角色映射.empty()
                    || 叶->原文范围组.size()!=2) return {};
                const auto A=叶->原文范围组[0], B=叶->原文范围组[1];
                if (!在本文内(A,全文) || !在本文内(B,全文)
                    || !(A.起始+A.长度<=B.起始 || B.起始+B.长度<=A.起始))
                    return {};
                结果.push_back({模式,接收归类端{(*类属)[0]->节点,(*类属)[1]->节点,{A,B},全文,
                    std::nullopt,关系.定义},项.编号});
                continue;
            }
            const auto 外参 = 读取二元存在关系外参(关系);
            const auto& 叶范围 = 叶->原文范围组;
            if (!外参 || 叶范围.size() != (顶层 || 否定 ? 2u : 3u)
                || (否定 && 项.原文范围组.size() != (顶层 ? 0u : 1u))
                || (顶层 && 网.内容项组.size() != (否定 ? 2u : 1u))) return {};
            const auto& 本文 = 顶层 ? 全文 : 项.原文范围组.back();
            const std::array 范围{叶范围[0],叶范围[1]};
            const auto [前,后] = std::ranges::minmax(范围,{},&新含义原文范围::起始);
            if (!在本文内(前,本文) || !在本文内(后,本文)
                || 前.长度 > 后.起始 - 前.起始) return {};
            // 范围按正式关系的 W/P 参数顺序保存，词面强读沿实际正文顺序核对。
            结果.push_back({模式,接收直接组成端{关系.定义,{(*外参)[0]->节点,(*外参)[1]->节点},范围,本文,否定},项.编号});
            continue;
        }
        if (const auto* 变化 = 读取未限定状态变化(项)) {
            const auto* 对象 = std::get_if<新绑定指称>(&变化->对象);
            if (项.原文范围组.size() != (顶层 ? 2u : 3u) || !项.角色映射.empty()
                || !对象 || 对象->类别 != 新指称类别::存在 || !有效(对象->节点)
                || 有效(对象->范围概念) || !有效(变化->特征类型)) return {};
            const auto& 本文 = 顶层 ? 全文 : 项.原文范围组.back();
            // 实例化先绑定特征类型映射，再绑定状态变化的对象。
            const auto& 类型范围 = 项.原文范围组[0];
            const auto& 对象范围 = 项.原文范围组[1];
            if (!在本文内(对象范围,本文) || !在本文内(类型范围,本文)
                || 对象范围.起始 >= 类型范围.起始 || 对象范围.长度 > 类型范围.起始-对象范围.起始) return {};
            结果.push_back({模式,接收状态变化端{对象->节点,变化->特征类型,{对象范围,类型范围},本文},项.编号});
            continue;
        }
        const auto* 否定所引 = 读取完成动作否定子项(网,项);
        const auto& 动作项 = 否定所引 ? *否定所引 : 项;
        if (const auto* 事件 = std::get_if<新事件含义单元>(&动作项.内容)) {
            if (!事件->动作发生 || 事件->状态变化 || 事件->关联主张) return {};
            if (否定所引) {
                if (项.原文范围组.size() != (顶层 ? 0u : 1u) || 动作项.原文范围组.size() != 3
                    || (顶层 && (网.根.has_value()==false || 网.内容项组.size() != 2))) return {};
            } else if (项.原文范围组.size() != (顶层 ? 3u : 4u)) return {};
            const auto& 动作 = *事件->动作发生;
            if (!动作.主体 || 动作.对象角色组.size() != 1
                || 动作.对象角色组.front().名称 != "作用目标") return {};
            const auto* 主体 = std::get_if<新绑定指称>(&*动作.主体);
            const auto* 目标 = std::get_if<新绑定指称>(&动作.对象角色组.front().指称);
            const auto 是存在 = [](const 新绑定指称* 指称) {
                return 指称 && 指称->类别 == 新指称类别::存在 && !有效(指称->范围概念);
            };
            if (!是存在(主体) || !是存在(目标)) return {};
            const auto& 本文 = 顶层 ? 全文 : 项.原文范围组.back();
            const auto& 角色范围 = 动作项.原文范围组;
            const std::array 范围{角色范围[0],角色范围[1],角色范围[2]};
            if (!std::ranges::all_of(范围,[&](const auto& 项范围) { return 在本文内(项范围,本文); })) return {};
            auto 排序范围 = 范围;
            std::ranges::sort(排序范围,{},&新含义原文范围::起始);
            for (std::size_t i=1; i<排序范围.size(); ++i)
                if (排序范围[i-1].长度 > 排序范围[i].起始-排序范围[i-1].起始) return {};
            结果.push_back({模式,接收动作端{动作.动作概念,主体->节点,目标->节点,动作.方式,范围,本文,
                否定所引 ? std::optional{否定所引->编号} : std::nullopt},项.编号});
            continue;
        }
        const auto* 否定子项 = 读取否定归类子项(网,项);
        const auto& 类属项 = 否定子项 ? *否定子项 : 项;
        const auto* 静态 = std::get_if<新静态含义单元>(&类属项.内容);
        if (!静态 || 静态->时间 || 静态->范围) return {};
        if (否定子项) {
            if (项.原文范围组.size() != (顶层 ? 0u : 1u) || 类属项.原文范围组.size() != 2
                || (顶层 && (网.根.has_value()==false || 网.内容项组.size() != 2))) return {};
        } else if (项.原文范围组.size() != (顶层 ? 2u : 3u)) return {};
        const auto& 本文 = 顶层 ? 全文 : 项.原文范围组.back();
        const auto& A = 类属项.原文范围组[0];
        const auto& B = 类属项.原文范围组[1];
        // A/B 按语义角色保存，实际语序由模式的槽映射、先后约束及原文逐字核验。
        if (!在本文内(A,本文) || !在本文内(B,本文)
            || !(A.起始+A.长度<=B.起始 || B.起始+B.长度<=A.起始)) return {};
        const auto* 主体 = std::get_if<新绑定指称>(&静态->主体);
        const auto* 归属 = std::get_if<新概念归属谓项>(&静态->谓项);
        const auto* 类属 = 归属 ? std::get_if<新绑定指称>(&归属->概念) : nullptr;
        if (!主体 || !类属 || 主体->类别 != 新指称类别::存在 || 类属->类别 != 新指称类别::概念
            || 主体->节点 == 类属->节点 || 有效(主体->范围概念) || 有效(类属->范围概念)) return {};
        结果.push_back({模式,接收归类端{主体->节点,类属->节点,{A,B},本文,
            否定子项 ? std::optional{否定子项->编号} : std::nullopt},项.编号});
    }
    return 结果;
}

bool 核对接收子句文面(std::span<const 新含义原文范围> 区间, std::span<const std::int64_t> 引用,
    const 新关系实例树& 模板, const 新语言表达模式定义& 模式) {
    if (引用.size() != 区间.size()) return false;
    // 模板的语义顺序与文面顺序各自有来源，例如先说结果的因果句。
    std::vector<std::pair<std::size_t,新含义原文范围>> 文面顺序;
    for (std::size_t i=0;i<引用.size();++i) {
        const auto 子项 = std::ranges::find(模板.内容项组,引用[i],&新关系出现::编号);
        const auto* 槽 = std::get_if<新模板子含义槽>(&子项->内容);
        if (!槽) return false;
        const auto 映射 = std::ranges::find(模式.映射组,槽->局部角色,
            &新语言槽位含义映射::含义角色局部编号);
        if (映射 == 模式.映射组.end()) return false;
        const auto 组成项 = std::ranges::find(模式.组成项组,映射->槽位字母,&新语言表达组成项::槽位字母);
        if (组成项 == 模式.组成项组.end()) return false;
        文面顺序.emplace_back(static_cast<std::size_t>(组成项-模式.组成项组.begin()),区间[i]);
    }
    std::ranges::sort(文面顺序,{},[](const auto& 项){return 项.first;});
    for (std::size_t i=1;i<文面顺序.size();++i) {
        const auto& [上槽,上段] = 文面顺序[i-1];
        const auto& [本槽,本段] = 文面顺序[i];
        if (上槽 == 本槽 || 本段.起始 < 上段.起始 || 本段.起始-上段.起始 < 上段.长度) return false;
    }
    return true;
}

template<class 角色键>
bool 核验接收正式槽词面到(std::span<const 新含义原文范围> 原文范围, const 新含义原文范围& 本文,
    std::span<const 角色键> 参数, const 新语言结构概念定义& 定义,
    const 新语言表达模式定义& 模式, const std::string& 原文, std::span<std::string> 词面,
    std::optional<新语言知识参数角色> 查询角色 = {}) {
    if (原文范围.size() != 参数.size() || 词面.size() != 参数.size()) return false;
    using W = 新语言表达组成种类;
    const auto 截取 = [&](std::int64_t 起点,std::int64_t 终点) {
        return 起点 == 终点 ? std::string{} : 截取已校验UTF8标量范围(原文,
            static_cast<std::uint64_t>(起点),static_cast<std::uint64_t>(终点));
    };
    std::vector<std::string_view> 固定词;
    const auto 间隔匹配 = [&](std::string_view 文本) {
        for (const auto 词 : 固定词) {
            const auto 起点 = 文本.find_first_not_of(" \t");
            if (起点 == std::string_view::npos) return false;
            文本.remove_prefix(起点);
            if (!文本.starts_with(词)) return false;
            文本.remove_prefix(词.size());
        }
        固定词.clear();
        return 文本.find_first_not_of(" \t") == std::string_view::npos;
    };
    auto 游标 = 本文.起始;
    for (const auto& 组成 : 模式.组成项组) {
        if (组成.种类 == W::固定词面) {
            固定词.push_back(组成.词面);
            continue;
        }
        if (组成.种类 != W::模式槽位 && 组成.种类 != W::词条约束槽位) return false;
        const auto 映射 = std::ranges::find(模式.映射组,组成.槽位字母,&新语言槽位含义映射::槽位字母);
        if (映射 == 模式.映射组.end()) return false;
        const auto 角色 = std::ranges::find(定义.含义角色组,映射->含义角色局部编号,
            &新语言结构含义角色::局部编号);
        if (角色 == 定义.含义角色组.end()) return false;
        const bool 查询 = 查询角色 && 角色->参数角色 == *查询角色;
        if (查询 != (组成.种类 == W::词条约束槽位)) return false;
        const auto 键 = [&]() -> 角色键 {
            if constexpr (std::is_same_v<角色键,新语言知识参数角色>) return 角色->参数角色;
            else return 角色->局部编号;
        }();
        const auto 参数位 = std::ranges::find(参数,键);
        if (参数位 == 参数.end()) return false;
        const auto i = static_cast<std::size_t>(参数位-参数.begin());
        const auto& 范围 = 原文范围[i];
        if (!词面[i].empty() || 范围.起始 < 游标 || !间隔匹配(截取(游标,范围.起始))) return false;
        游标 = 范围.起始 + 范围.长度;
        词面[i] = 截取(范围.起始,游标);
        if (查询 && 词面[i] != 组成.词面) return false;
        if (词面[i].empty() || 词面[i].front() == ' ' || 词面[i].front() == '\t'
            || 词面[i].back() == ' ' || 词面[i].back() == '\t') return false;
    }
    if (std::ranges::any_of(词面,[](const auto& 词) { return 词.empty(); })
        || !间隔匹配(截取(游标,本文.起始+本文.长度))) return false;
    return true;
}

template<std::size_t N, class 角色键>
std::optional<std::array<std::string,N>> 读取接收正式槽词面(
    const std::array<新含义原文范围,N>& 原文范围, const 新含义原文范围& 本文,
    const std::array<角色键,N>& 参数, const 新语言结构概念定义& 定义,
    const 新语言表达模式定义& 模式, const std::string& 原文,
    std::optional<新语言知识参数角色> 查询角色 = {}) {
    std::array<std::string,N> 词面;
    if (!核验接收正式槽词面到<角色键>(原文范围,本文,参数,定义,模式,原文,词面,查询角色)) return {};
    return 词面;
}

std::optional<std::array<std::string,4>> 读取接收条件角色词面(const 接收条件端& 端,
    const 新语言结构概念定义& 定义, const 新语言表达模式信息& 模式, const std::string& 原文) {
    using K = 新语言知识角色种类;
    using P = 新语言知识参数角色;
    using C = 新语言知识角色类别;
    constexpr std::array 参数{P::主体,P::归类概念,P::主体,P::目标存在};
    if (定义.种类 != 新语言结构信息种类::需求 || 定义.细目 != 新语言结构目的细目::陈述
        || !定义.句型展开 || 定义.含义角色组.size() != 参数.size()
        || 模式.定义.映射组.size() != 参数.size() || 模式.定义.槽位表.size() != 参数.size()
        || 模式.可执行语法.size() != 模式.定义.适用语法编号组.size()) return {};
    const auto& 网 = *定义.句型展开;
    if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::陈述
        || 网.内容项组.size() != 3) return {};
    const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    if (根 == 网.内容项组.end()) return {};
    const auto 子项 = 读取类属与需要条件子项(网,*根);
    if (!子项 || 子项->类属为前件 != 端.类属为前件) return {};

    std::array<std::string,4> 局部角色;
    for (std::size_t i=0; i<参数.size(); ++i) {
        const auto* 局部 = std::get_if<新模板局部指称>(子项->指称[i]);
        if (!局部 || std::ranges::find(局部角色.begin(),局部角色.begin()+i,局部->局部角色) != 局部角色.begin()+i)
            return {};
        const auto 角色 = std::ranges::find(定义.含义角色组,局部->局部角色,&新语言结构含义角色::局部编号);
        const auto 映射 = std::ranges::find(模式.定义.映射组,局部->局部角色,&新语言槽位含义映射::含义角色局部编号);
        const bool 概念 = 参数[i] == P::归类概念;
        if (角色 == 定义.含义角色组.end() || 角色->可选 || 角色->参数角色 != 参数[i]
            || 角色->种类 != (概念 ? K::概念引用 : K::领域对象引用)
            || 角色->允许类别组 != std::vector{概念 ? C::存在概念 : C::存在}
            || 映射 == 模式.定义.映射组.end()) return {};
        const auto 槽 = std::ranges::find(模式.定义.槽位表,映射->槽位字母,&新语言表达模式槽位::字母);
        if (槽 == 模式.定义.槽位表.end() || 槽->可选) return {};
        局部角色[i] = 局部->局部角色;
    }
    std::array<bool,4> 有恰一{};
    for (const auto& 规则 : 模式.可执行语法) {
        const auto* 次数 = std::get_if<新语法角色出现数约束>(&规则);
        if (!次数) return {};
        const auto 位置 = std::ranges::find(局部角色,次数->局部角色);
        if (位置 == 局部角色.end() || 次数->最少 > 1 || 次数->最多 < 1) return {};
        if (次数->最少 == 1 && 次数->最多 == 1) 有恰一[位置-局部角色.begin()] = true;
    }
    if (!std::ranges::all_of(有恰一,[](bool 有) { return 有; })) return {};
    return 读取接收正式槽词面(端.原文范围,端.本文,局部角色,定义,模式.定义,原文);
}

std::optional<稳定编码> 读实际陈述子模式(const 新关系实例树& 网, std::int64_t 编号) {
    const auto 子 = std::ranges::find(网.内容项组,编号,&新关系出现::编号);
    if (子 == 网.内容项组.end() || 子->所用知识组.size() != 1) return {};
    return 子->所用知识组.front();
}

bool 核验接收子句槽词面(std::span<const std::int64_t> 模板子项, std::span<const std::int64_t> 实际子项,
    std::span<const 新含义原文范围> 子项范围, const 新含义原文范围& 本文, const 新语言结构概念定义& 定义,
    const 新语言表达模式信息& 模式, const 新关系实例树& 实际网, const std::string& 原文) {
    using K = 新语言知识角色种类;
    using R = 新语言知识参数角色;
    using C = 新语言知识角色类别;
    const auto 数量 = 模板子项.size();
    if (数量 < 2 || 实际子项.size() != 数量 || 子项范围.size() != 数量 || !定义.句型展开
        || 定义.含义角色组.size() != 数量 || 模式.定义.映射组.size() != 数量
        || 模式.定义.槽位表.size() != 数量 || 模式.可执行语法.size() != 模式.定义.适用语法编号组.size()) return false;
    const auto& 模板 = *定义.句型展开;

    std::vector<std::string> 局部角色(数量);
    for (std::size_t i=0; i<局部角色.size(); ++i) {
        const auto 子项 = std::ranges::find(模板.内容项组,模板子项[i],&新关系出现::编号);
        const auto* 子槽 = 子项 == 模板.内容项组.end() ? nullptr : std::get_if<新模板子含义槽>(&子项->内容);
        if (!子槽) return false;
        const auto& 编号 = 子槽->局部角色;
        if (std::find(局部角色.begin(),局部角色.begin()+i,编号) != 局部角色.begin()+i) return false;
        const auto 角色 = std::ranges::find(定义.含义角色组,编号,&新语言结构含义角色::局部编号);
        const auto 映射 = std::ranges::find(模式.定义.映射组,编号,&新语言槽位含义映射::含义角色局部编号);
        if (角色 == 定义.含义角色组.end() || 角色->可选 || 角色->种类 != K::子含义引用
            || (角色->参数角色 != R::目标内容 && !(角色->说明外参 &&
                (角色->参数角色==R::授课定义 || 角色->参数角色==R::对应示范)))
            || 角色->允许类别组 != std::vector{C::子含义}
            || 映射 == 模式.定义.映射组.end()) return false;
        const auto 槽 = std::ranges::find(模式.定义.槽位表,映射->槽位字母,&新语言表达模式槽位::字母);
        if (槽 == 模式.定义.槽位表.end() || 槽->可选) return false;
        局部角色[i] = 编号;
    }
    std::vector<bool> 有恰一(数量);
    bool 有子项条件 = false;
    for (const auto& 规则 : 模式.可执行语法) {
        const auto* 次数 = std::get_if<新语法角色出现数约束>(&规则);
        if (!次数) { 有子项条件 = true; continue; }
        const auto 位置 = std::ranges::find(局部角色,次数->局部角色);
        if (位置 == 局部角色.end() || 次数->最少 > 1 || 次数->最多 < 1) return false;
        if (次数->最少 == 1 && 次数->最多 == 1) 有恰一[位置-局部角色.begin()] = true;
    }
    std::vector<std::string> 词面(数量);
    if (!std::ranges::all_of(有恰一,[](bool 已有) { return 已有; })
        || !核验接收正式槽词面到<std::string>(子项范围,本文,局部角色,定义,模式.定义,原文,词面))
        return false;
    if (!有子项条件) return true;

    std::vector<新语法子项绑定> 子项绑定;
    子项绑定.reserve(数量);
    for (std::size_t i = 0; i < 数量; ++i) {
        子项绑定.push_back({局部角色[i],实际网,实际子项[i],读实际陈述子模式(实际网,实际子项[i])});
    }
    const auto 判定 = 判定正式语法子项条件(模式.可执行语法,子项绑定);
    if (判定 == 新语法子项条件判定::技术失败) throw std::logic_error("formal discourse syntax binding invalid");
    return 判定 == 新语法子项条件判定::成立;
}

bool 核验接收子句篇章词面(const 接收篇章端& 端, const 新语言结构概念定义& 定义,
    const 新语言表达模式信息& 模式, const 新关系实例树& 实际网, const std::string& 原文) {
    if ((定义.种类 != 新语言结构信息种类::复合含义 && 定义.种类 != 新语言结构信息种类::方法) || 定义.细目 != 新语言结构目的细目::陈述
        || !定义.句型展开) return false;
    const auto& 模板 = *定义.句型展开;
    if (模板.根.has_value()==false || 模板.根.value().表达用途 != 新表达用途::陈述) return false;
    const auto 根 = std::ranges::find(模板.内容项组,模板.根.value().内容引用,&新关系出现::编号);
    if (根 == 模板.内容项组.end() || !是普通子句篇章(模板,*根)) return false;
    const auto& 篇章 = std::get<新篇章组合>(根->内容);
    return 篇章.种类 == 端.种类 && 核验接收子句槽词面(篇章.有序子项组,端.子项编号,端.子项范围,
        端.本文,定义,模式,实际网,原文);
}

bool 核验接收条件子句词面(const 接收条件子句端& 端, const 新语言结构概念定义& 定义,
    const 新语言表达模式信息& 模式, const 新关系实例树& 实际网, const std::string& 原文) {
    if (定义.种类 != 新语言结构信息种类::复合含义 || 定义.细目 != 新语言结构目的细目::陈述
        || !定义.句型展开) return false;
    const auto& 模板 = *定义.句型展开;
    if (模板.根.has_value()==false || 模板.根.value().表达用途 != 新表达用途::陈述) return false;
    const auto 根 = std::ranges::find(模板.内容项组,模板.根.value().内容引用,&新关系出现::编号);
    if (根 == 模板.内容项组.end()) return false;
    const auto 引用 = 读取接收条件子句引用(模板,*根);
    return 引用 && 引用->否定节点[0].has_value() == 端.引用.否定节点[0].has_value()
        && 引用->否定节点[1].has_value() == 端.引用.否定节点[1].has_value()
        && 核验接收子句槽词面(引用->子项,端.引用.子项,端.子项范围,端.本文,定义,模式,实际网,原文);
}

std::optional<std::array<std::string,3>> 读取接收条件内联归类词面(
    const 接收条件内联归类端& 端, const 新语言结构概念定义& 定义,
    const 新语言表达模式信息& 模式, const std::string& 原文) {
    if (定义.种类 != 新语言结构信息种类::复合含义 || 定义.细目 != 新语言结构目的细目::陈述
        || !定义.句型展开 || 定义.含义角色组.size() != 3 || 模式.定义.槽位表.size() != 3
        || 模式.定义.映射组.size() != 3 || 模式.可执行语法.size() != 3
        || 模式.定义.适用语法编号组.size() != 模式.可执行语法.size()) return {};
    const auto& 模板 = *定义.句型展开;
    if (模板.根.has_value()==false || 模板.根.value().表达用途 != 新表达用途::陈述
        || 模板.内容项组.size() != 3) return {};
    const auto 根 = std::ranges::find(模板.内容项组,模板.根.value().内容引用,&新关系出现::编号);
    const auto 形状 = 根 == 模板.内容项组.end() ? std::nullopt : 读取条件内联归类(模板,*根);
    if (!形状 || 形状->类属为前件 != 端.类属为前件) return {};
    const auto* 子槽 = std::get_if<新模板子含义槽>(&形状->闭合->内容);
    const auto& 归类 = std::get<新静态含义单元>(形状->类属->内容);
    const auto* 主体槽 = std::get_if<新模板局部指称>(&归类.主体);
    const auto* 类属槽 = std::get_if<新模板局部指称>(&std::get<新概念归属谓项>(归类.谓项).概念);
    if (!子槽 || !主体槽 || !类属槽) return {};

    using R = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    using W = 新语言表达组成种类;
    const auto& 组成 = 模式.定义.组成项组;
    const std::array 成分种类{W::固定词面,W::模式槽位,W::固定词面,W::模式槽位,W::固定词面,W::固定词面,W::模式槽位};
    if ((组成.size() != 成分种类.size() && 组成.size() != 成分种类.size()+1)
        || !std::ranges::equal(成分种类,std::span{组成}.first(成分种类.size()),{},std::identity{},&新语言表达组成项::种类)
        || (组成.size() > 成分种类.size()
            && (组成.back().种类 != W::固定词面 || 组成.back().词面 != "。"))) return {};

    const std::array 局部角色{子槽->局部角色,主体槽->局部角色,类属槽->局部角色};
    const std::array 参数{R::目标内容,R::主体,R::归类概念};
    const std::array 种类{K::子含义引用,K::领域对象引用,K::概念引用};
    const std::array 类别{C::子含义,C::存在,C::存在概念};
    const std::array<std::size_t,3> 槽位{1,3,6};
    for (std::size_t i = 0; i < 局部角色.size(); ++i) {
        const auto 角色 = std::ranges::find(定义.含义角色组,局部角色[i],&新语言结构含义角色::局部编号);
        const auto 映射 = std::ranges::find(模式.定义.映射组,局部角色[i],&新语言槽位含义映射::含义角色局部编号);
        if (角色 == 定义.含义角色组.end() || 角色->可选 || 角色->参数角色 != 参数[i]
            || 角色->种类 != 种类[i] || 角色->允许类别组 != std::vector{类别[i]}
            || 映射 == 模式.定义.映射组.end() || 映射->槽位字母 != 组成[槽位[i]].槽位字母) return {};
        const auto 槽 = std::ranges::find(模式.定义.槽位表,映射->槽位字母,&新语言表达模式槽位::字母);
        if (槽 == 模式.定义.槽位表.end() || 槽->可选
            || !std::ranges::any_of(模式.可执行语法,[&](const auto& 规则) {
                const auto* 次数 = std::get_if<新语法角色出现数约束>(&规则);
                return 次数 && 次数->局部角色 == 局部角色[i] && 次数->最少 == 1 && 次数->最多 == 1;
            })) return {};
    }
    return 读取接收正式槽词面(端.原文范围,端.本文,局部角色,定义,模式.定义,原文);
}

std::optional<std::array<std::string,4>> 读取接收条件内联动作词面(
    const 接收条件内联动作端& 端, const 新语言结构概念定义& 定义,
    const 新语言表达模式信息& 模式, const std::string& 原文) {
    using W = 新语言表达组成种类;
    const auto 角色组 = 读取条件内联动作模板角色(定义,端.动作为前件);
    const auto& 模式定义 = 模式.定义;
    if (!角色组 || 模式定义.槽位表.size() != 4 || 模式定义.映射组.size() != 4
        || 模式.可执行语法.size() != 4 || 模式定义.适用语法编号组.size() != 4) return {};

    const auto& 组成 = 模式定义.组成项组;
    const auto 逗号 = std::ranges::find_if(组成,[](const auto& 项) {
        return 项.种类 == W::固定词面 && 项.词面 == "，";
    });
    if (逗号 == 组成.end()) return {};
    const auto 闭合部分 = std::span{组成.begin(),逗号};
    const auto 闭合槽 = std::ranges::find(闭合部分,W::模式槽位,&新语言表达组成项::种类);
    if (闭合槽 == 闭合部分.end() || 闭合槽-闭合部分.begin() > 1 || 闭合部分.end()-闭合槽 > 2
        || !std::ranges::all_of(闭合部分,[&](const auto& 项) { return &项 == &*闭合槽 || 项.种类 == W::固定词面; }))
        return {};

    const auto 动作部分 = std::span{逗号+1,组成.end()};
    const std::array 动作成分{W::模式槽位,W::固定词面,W::固定词面,W::模式槽位,W::固定词面,W::模式槽位};
    if ((动作部分.size() != 动作成分.size() && 动作部分.size() != 动作成分.size()+1)
        || !std::ranges::equal(动作成分,动作部分.first(动作成分.size()),{},std::identity{},&新语言表达组成项::种类)
        || (动作部分.size() > 动作成分.size()
            && (动作部分.back().种类 != W::固定词面 || 动作部分.back().词面 != "。"))) return {};

    const std::array 槽位{闭合槽->槽位字母,动作部分[0].槽位字母,动作部分[3].槽位字母,动作部分[5].槽位字母};
    for (std::size_t i = 0; i < 角色组->size(); ++i) {
        const auto& 字母 = 槽位[i];
        const auto 角色 = (*角色组)[i];
        const auto 槽 = std::ranges::find(模式定义.槽位表,字母,&新语言表达模式槽位::字母);
        const auto 映射 = std::ranges::find(模式定义.映射组,字母,&新语言槽位含义映射::槽位字母);
        if (槽 == 模式定义.槽位表.end() || 槽->可选
            || 映射 == 模式定义.映射组.end() || 映射->含义角色局部编号 != 角色
            || !std::ranges::any_of(模式.可执行语法,[&](const auto& 规则) {
                const auto* 次数 = std::get_if<新语法角色出现数约束>(&规则);
                return 次数 && 次数->局部角色 == 角色 && 次数->最少 == 1 && 次数->最多 == 1;
            })) return {};
    }
    return 读取接收正式槽词面(端.原文范围,端.本文,*角色组,定义,模式定义,原文);
}

std::optional<std::vector<std::string>> 读取接收共享主体归类词面(
    const 接收共享主体归类端& 端, const 新语言结构概念定义& 定义,
    const 新语言表达模式信息& 模式, const std::string& 原文) {
    const auto 数 = 端.主体及类属.size();
    if (定义.种类 != 新语言结构信息种类::复合含义 || 定义.细目 != 新语言结构目的细目::陈述
        || !定义.句型展开 || 定义.含义角色组.size()!=数 || 模式.可执行语法.size()!=数
        || 模式.定义.适用语法编号组.size()!=数 || 端.各项否定.size()+1!=数) return {};
    const auto& 模板 = *定义.句型展开;
    if (模板.根.has_value()==false || 模板.根.value().表达用途 != 新表达用途::陈述
        || 模板.内容项组.size()!=数+static_cast<std::size_t>(std::ranges::count(端.各项否定,true))) return {};
    const auto 根 = std::ranges::find(模板.内容项组,模板.根.value().内容引用,&新关系出现::编号);
    if (根 == 模板.内容项组.end()) return {};
    const auto 叶组 = 读取内联并列归类(模板,*根);
    if (!叶组 || 叶组->size()!=端.各项否定.size()) return {};
    std::vector<const 新表达指称*> 指称;
    for (std::size_t i=0;i<叶组->size();++i) {
        const auto& [叶,否定]=叶组->at(i);
        if ((否定!=nullptr)!=端.各项否定[i]) return {};
        const auto& 静态=std::get<新静态含义单元>(叶->内容);
        if (!i) 指称.push_back(&静态.主体);
        指称.push_back(&std::get<新概念归属谓项>(静态.谓项).概念);
    }
    using P = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    std::vector<std::string> 局部角色;
    for (std::size_t i=0; i<指称.size(); ++i) {
        const auto* 局部 = std::get_if<新模板局部指称>(指称[i]);
        if (!局部) return {};
        const auto 角色 = std::ranges::find(定义.含义角色组,局部->局部角色,&新语言结构含义角色::局部编号);
        const bool 是主体 = i == 0;
        if (角色 == 定义.含义角色组.end() || 角色->可选
            || 角色->参数角色 != (是主体 ? P::主体 : P::归类概念)
            || 角色->种类 != (是主体 ? K::领域对象引用 : K::概念引用)
            || 角色->允许类别组 != std::vector{是主体 ? C::存在 : C::存在概念}
            || !std::ranges::any_of(模式.可执行语法,[&](const auto& 规则) {
                const auto* 次数 = std::get_if<新语法角色出现数约束>(&规则);
                return 次数 && 次数->局部角色 == 局部->局部角色 && 次数->最少 == 1 && 次数->最多 == 1;
            })) return {};
        if (std::ranges::find(局部角色,局部->局部角色)!=局部角色.end()) return {};
        局部角色.push_back(局部->局部角色);
    }
    std::vector<std::string> 词面(数);
    if (!核验接收正式槽词面到<std::string>(端.原文范围,端.本文,局部角色,定义,模式.定义,原文,词面)) return {};
    return 词面;
}

std::optional<std::array<std::string,5>> 读取接收共享主体动作词面(const 接收共享主体动作端& 端,
    const 新语言结构概念定义& 定义, const 新语言表达模式信息& 模式, const std::string& 原文, bool 全文) {
    using W = 新语言表达组成种类;
    const auto 局部角色 = 读取共享主体动作模板角色(定义,端.形状);
    // 两动作共享主体由模板证明。额外的语序约束不替代五个角色各自的次数核验。
    if (!局部角色 || 模式.可执行语法.size() != 模式.定义.适用语法编号组.size()
        || 模式.定义.组成项组.empty()
        || std::ranges::count_if(模式.可执行语法,[](const auto& 项) {
            return !std::holds_alternative<新语法角色先后约束>(项);
        }) != 5) return {};
    const auto& 末项 = 模式.定义.组成项组.back();
    if (全文 ? (末项.种类 != W::固定词面 || 末项.词面 != "。") : 末项.种类 != W::模式槽位) return {};
    for (const auto 角色 : *局部角色) {
        if (!std::ranges::any_of(模式.可执行语法,[&](const auto& 规则) {
            const auto* 次数 = std::get_if<新语法角色出现数约束>(&规则);
            return 次数 && 次数->局部角色 == 角色 && 次数->最少 == 1 && 次数->最多 == 1;
        })) return {};
    }
    return 读取接收正式槽词面(端.原文范围,端.本文,*局部角色,定义,模式.定义,原文);
}

std::optional<std::array<std::string,3>> 读取接收动作词面(const 接收动作端& 端,
    const 新语言结构概念定义& 定义, const 新语言表达模式定义& 模式,
    const std::string& 原文, bool 全文) {
    using W = 新语言表达组成种类;
    using R = 新语言知识参数角色;
    if (定义.种类 != 新语言结构信息种类::动作陈述 || 定义.细目 != 新语言结构目的细目::陈述
        || !定义.句型展开 || 模式.组成项组.empty()
        || (模式.组成项组.back().种类 == W::模式槽位) == 全文) return {};
    const auto& 网 = *定义.句型展开;
    const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    if (根 == 网.内容项组.end()) return {};
    const auto* 否定所引 = 读取完成动作否定子项(网,*根);
    if (端.否定所引动作.has_value() != (否定所引 != nullptr)) return {};
    const auto* 事件 = std::get_if<新事件含义单元>(&(否定所引 ? 否定所引->内容 : 根->内容));
    if (!事件 || !事件->动作发生 || 事件->动作发生->方式 != 端.方式) return {};
    return 读取接收正式槽词面(端.原文范围,端.本文,std::array{R::动作概念,R::主体,R::目标存在},定义,模式,原文);
}

std::optional<std::array<std::string,3>> 读取接收内联转折词面(
    const 接收内联转折否定归类端& 端, const 新语言结构概念定义& 定义,
    const 新语言表达模式信息& 模式, const std::string& 原文, bool 全文) {
    using W = 新语言表达组成种类;
    const auto& 组成 = 模式.定义.组成项组;
    if (定义.种类 != 新语言结构信息种类::复合含义 || 定义.细目 != 新语言结构目的细目::陈述
        || !定义.句型展开 || 定义.含义角色组.size() != 3 || 模式.可执行语法.size() != 3
        || 模式.定义.适用语法编号组.size() != 模式.可执行语法.size() || 组成.size() != (全文 ? 7u : 6u)) return {};
    const auto& 网 = *定义.句型展开;
    if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::陈述
        || 网.内容项组.size() != 4) return {};
    const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    if (根 == 网.内容项组.end()) return {};
    const auto 内联 = 读取内联转折否定归类(网,*根);
    if (!内联) return {};
    const auto* 前槽 = std::get_if<新模板子含义槽>(&(*内联)[0]->内容);
    const auto& 归类 = std::get<新静态含义单元>((*内联)[2]->内容);
    const auto* 主体槽 = std::get_if<新模板局部指称>(&归类.主体);
    const auto* 类属槽 = std::get_if<新模板局部指称>(&std::get<新概念归属谓项>(归类.谓项).概念);
    if (!前槽 || !主体槽 || !类属槽) return {};
    const std::array 局部角色{前槽->局部角色,主体槽->局部角色,类属槽->局部角色};
    if (局部角色[0] == 局部角色[1] || 局部角色[0] == 局部角色[2] || 局部角色[1] == 局部角色[2]) return {};
    using R = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    const std::array 参数{R::目标内容,R::主体,R::归类概念};
    const std::array 种类{K::子含义引用,K::领域对象引用,K::概念引用};
    const std::array 类别{C::子含义,C::存在,C::存在概念};
    const std::array<std::size_t,3> 槽位{0,2,5};
    for (std::size_t i=0; i<局部角色.size(); ++i) {
        const auto 角色 = std::ranges::find(定义.含义角色组,局部角色[i],&新语言结构含义角色::局部编号);
        const auto& 槽 = 组成[槽位[i]];
        const auto 映射 = std::ranges::find(模式.定义.映射组,槽.槽位字母,&新语言槽位含义映射::槽位字母);
        if (角色 == 定义.含义角色组.end() || 角色->可选 || 角色->参数角色 != 参数[i]
            || 角色->种类 != 种类[i] || 角色->允许类别组 != std::vector{类别[i]}
            || 槽.种类 != W::模式槽位 || 映射 == 模式.定义.映射组.end() || 映射->含义角色局部编号 != 局部角色[i]
            || !std::ranges::any_of(模式.可执行语法,[&](const auto& 规则) {
                const auto* 次数 = std::get_if<新语法角色出现数约束>(&规则);
                return 次数 && 次数->局部角色 == 局部角色[i] && 次数->最少 == 1 && 次数->最多 == 1;
            })) return {};
    }
    return 读取接收正式槽词面(端.原文范围,端.本文,局部角色,定义,模式.定义,原文);
}

bool 接收概念符合类属限制(const 概念_存在类& 服务, 稳定编码 起点, 稳定编码 约束,
    std::vector<基础联合节点快照>& 保护) {
    std::vector<稳定编码> 待访问{起点};
    std::set<稳定编码> 已访问;
    for (std::size_t i=0; i<待访问.size(); ++i) {
        const auto 节点 = 待访问[i];
        if (节点 == 约束) return true;
        if (!已访问.insert(节点).second) continue;
        const auto 上位 = 服务.读取存在概念上位保护(节点);
        using S = 基础结构操作状态;
        if (上位.状态 == S::资源失败) throw 采用状态::资源失败;
        if (上位.前提已变化 || 上位.状态 == S::节点不存在) throw 采用状态::前提已变化;
        if (上位.状态 != S::已完成 || !上位.信息 || 上位.信息->概念节点 != 节点
            || 上位.预期节点组.empty()) throw std::logic_error("statement action hierarchy evidence invalid");
        合并采用保护(保护,上位.预期节点组);
        待访问.insert(待访问.end(),上位.信息->上位概念组.begin(),上位.信息->上位概念组.end());
    }
    return false;
}

void 复核接收正式语言保护(const std::vector<基础联合节点快照>& 保护, const 基础只读预期& 角色预期) {
    using S = 基础节点组追加状态;
    const auto 核验 = [](S 状态) {
        if (状态 == S::资源失败) throw 采用状态::资源失败;
        if (状态 == S::预期不符 || 状态 == S::节点不存在 || 状态 == S::引用不存在)
            throw 采用状态::前提已变化;
        if (状态 != S::已完成) throw std::logic_error("statement action protection invalid");
    };
    核验(全局基础数据集.核验联合节点预期(保护));
    核验(全局基础数据集.核验只读预期(角色预期));
}

std::optional<稳定编码> 读取接收查询槽词条(const 新语言表达模式信息& 模式,std::string_view 局部角色) {
    const auto& 文面 = 模式.定义;
    const auto 映射 = std::ranges::find(文面.映射组,局部角色,&新语言槽位含义映射::含义角色局部编号);
    if (映射 == 文面.映射组.end()) return {};
    using W = 新语言表达组成种类;
    std::size_t 词次序 = 0;
    std::optional<稳定编码> 查询词条;
    for (const auto& 组成 : 文面.组成项组) {
        if (组成.种类 == W::模式槽位) continue;
        const auto 词条 = 模式.固定词条节点组.at(词次序++);
        if (组成.种类 != W::词条约束槽位 || 组成.槽位字母 != 映射->槽位字母) continue;
        if (查询词条) return {};
        查询词条 = 词条;
    }
    return 查询词条;
}

struct 接收类属真值端 final {
    稳定编码 模式, 主体, 类属;
    std::array<新含义原文范围,2> 原文范围;
    新含义原文范围 本文;
};

const 新关系出现* 读取单项疑问内容(const 新关系实例树& 网, 新确认范围 确认,
    const 新关系出现*& 根, bool 允许只读祈使=false, bool 模板=false) {
    if (允许只读祈使 && 确认==新确认范围::填项内容) {
        if (const auto 形状=读取直接只读祈使取值形状(网,模板)) {
            根=形状->根;
            return 形状->取值;
        }
    }
    if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::疑问
        || 网.内容项组.size() != 2) return nullptr;
    const auto 根项 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
    if (根项 == 网.内容项组.end() || !根项->角色映射.empty()) return nullptr;
    const auto* 算子 = std::get_if<新内容算子>(&根项->内容);
    if (!算子 || 算子->种类 != 新内容算子种类::态度 || 算子->态度种类 != 新态度种类::询问
        || 算子->确认范围 != 确认 || 算子->角色组.size() != 2 || 算子->内容引用组.size() != 1
        || !算子->共享角色映射.empty() || 算子->量化方式 || 算子->数量值域) return nullptr;
    const auto 被询项 = std::ranges::find(网.内容项组,算子->内容引用组.front(),&新关系出现::编号);
    if (被询项 == 网.内容项组.end() || !被询项->角色映射.empty()) return nullptr;
    根 = &*根项;
    return &*被询项;
}

const 新静态含义单元* 读取类属真值内容(const 新关系实例树& 网, const 新关系出现*& 根,
    const 新关系出现*& 子项) {
    if (const auto 义=读取真值问内知态(网)) {
        根=读取认知内容项(网,网.根.value().内容引用);
        子项=义->类属项;
        for (const auto& 项:网.内容项组)
            if (&项!=根 && &项!=子项 && (!项.所用知识组.empty() || !项.原文范围组.empty())) return nullptr;
    } else {
        子项 = 读取单项疑问内容(网,新确认范围::真值,根);
    }
    const auto* 静态 = 子项 ? std::get_if<新静态含义单元>(&子项->内容) : nullptr;
    if (!静态 || 静态->时间 || 静态->范围 || !std::holds_alternative<新概念归属谓项>(静态->谓项))
        return nullptr;
    return 静态;
}

bool 接收疑问双方一致(const 新关系出现& 根, const 新接收统一含义& 采用) {
    const auto& 双方 = std::get<新内容算子>(根.内容).角色组;
    const auto 一致 = [&](std::string_view 名称, 稳定编码 E) {
        const auto 项 = std::ranges::find(双方,名称,&新含义具名角色::名称);
        const auto* 指称 = 项 == 双方.end() ? nullptr : std::get_if<新绑定指称>(&项->指称);
        return 指称 && 指称->类别 == 新指称类别::存在 && 指称->节点 == E && !有效(指称->范围概念);
    };
    return 一致("询问者",采用.说话者) && 一致("受询者",采用.受话者);
}

std::optional<接收类属真值端> 解码接收语言疑问网(const 新接收统一含义& 采用) {
    const 新关系出现 *根{}, *子项{};
    const auto* 类属 = 读取类属真值内容(采用.网,根,子项);
    if (!类属 || 采用.来源.原文起点 != 0 || !采用.来源.原文终点
        || 采用.来源.原文终点 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)())
        || 根->所用知识组.size() != 1 || !根->原文范围组.empty()
        || !子项->所用知识组.empty() || 子项->原文范围组.size() != 2) return {};
    核验关系实例树结构(采用.网);
    const auto 全长 = static_cast<std::int64_t>(采用.来源.原文终点);
    const std::array 范围{子项->原文范围组[0],子项->原文范围组[1]};
    if (!std::ranges::all_of(范围,[&](const auto& R) {
        return R.起始 >= 0 && R.起始 < 全长 && R.长度 > 0 && R.长度 <= 全长 - R.起始;
    })) return {};
    if (std::max(范围[0].起始,范围[1].起始) < std::min(范围[0].起始+范围[0].长度,范围[1].起始+范围[1].长度))
        return {};
    using D = 新指称类别;
    if (!接收疑问双方一致(*根,采用)) return {};
    const auto* E = std::get_if<新绑定指称>(&类属->主体);
    const auto* C = std::get_if<新绑定指称>(&std::get<新概念归属谓项>(类属->谓项).概念);
    if (!E || !C || E->类别 != D::存在 || C->类别 != D::概念
        || 有效(E->范围概念) || 有效(C->范围概念)) return {};
    return 接收类属真值端{根->所用知识组.front(),E->节点,C->节点,范围,{0,全长}};
}

struct 接收类属单选端 final {
    稳定编码 模式, 主体;
    std::array<稳定编码,2> 类属;
    std::array<新含义原文范围,3> 原文范围;
    新含义原文范围 本文;
};

std::optional<接收类属单选端> 解码接收类属单选问(const 新接收统一含义& 采用) {
    const auto& 网 = 采用.网;
    if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::疑问
        || 网.内容项组.size() != 3 || 采用.来源.原文起点 != 0 || !采用.来源.原文终点
        || 采用.来源.原文终点 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)()))
        return {};
    const auto* 根 = 读取认知内容项(网,网.根.value().内容引用);
    if (!根 || 根->所用知识组.size() != 1 || !根->原文范围组.empty()) return {};
    const auto 叶 = 读取内联类属单选(网,*根);
    if (!叶 || !接收疑问双方一致(*根,采用)) return {};

    const auto& 第一 = std::get<新静态含义单元>((*叶)[0]->内容);
    const auto* 主体 = std::get_if<新绑定指称>(&第一.主体);
    if (!主体 || 主体->类别 != 新指称类别::存在 || 有效(主体->范围概念)) return {};
    const auto& 首范围 = (*叶)[0]->原文范围组;
    const auto& 次范围 = (*叶)[1]->原文范围组;
    if (首范围.size() != 2 || 次范围.size() != 2 || 首范围.front() != 次范围.front()) return {};

    const auto 全长 = static_cast<std::int64_t>(采用.来源.原文终点);
    接收类属单选端 端{根->所用知识组.front(),主体->节点,{},
        {首范围.front(),首范围.back(),次范围.back()},{0,全长}};
    for (std::size_t i=0; i<端.类属.size(); ++i) {
        const auto& 类属 = std::get<新静态含义单元>((*叶)[i]->内容);
        const auto* 概念 = std::get_if<新绑定指称>(&std::get<新概念归属谓项>(类属.谓项).概念);
        if (!概念 || 概念->类别 != 新指称类别::概念 || 有效(概念->范围概念)) return {};
        端.类属[i] = 概念->节点;
    }
    std::int64_t 游标 = 0;
    for (const auto& 范围 : 端.原文范围) {
        if (范围.起始 < 游标 || 范围.起始 >= 全长 || 范围.长度 <= 0 || 范围.长度 > 全长-范围.起始)
            return {};
        游标 = 范围.起始+范围.长度;
    }
    核验关系实例树结构(网);
    return 端;
}

struct 接收类属主体填项端 final {
    稳定编码 模式, 类属, 指代定义;
    std::array<新含义原文范围,2> 原文范围;
    新含义原文范围 本文;
};

std::optional<接收类属主体填项端> 解码接收类属主体填项问(const 新接收统一含义& 采用) {
    const 新关系出现* 根{};
    const auto* 子项 = 读取单项疑问内容(采用.网,新确认范围::填项内容,根);
    const auto* 静态 = 子项 ? std::get_if<新静态含义单元>(&子项->内容) : nullptr;
    const auto* 类属 = 静态 ? std::get_if<新概念归属谓项>(&静态->谓项) : nullptr;
    if (!类属 || 静态->时间 || 静态->范围 || 采用.来源.原文起点 != 0 || !采用.来源.原文终点
        || 采用.来源.原文终点 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)())
        || 根->所用知识组.size() != 1 || !根->原文范围组.empty()
        || 子项->所用知识组.size() != 1 || 子项->原文范围组.size() != 2
        || !接收疑问双方一致(*根,采用)) return {};
    const auto* X = std::get_if<新疑问代词实例>(&静态->主体);
    const auto* C = std::get_if<新绑定指称>(&类属->概念);
    if (!X || !C || C->类别 != 新指称类别::概念 || 有效(C->范围概念)
        || X->待求类型概念 != C->节点 || X->询问内容 != 根->编号 || X->类型取材步骤) return {};
    核验关系实例树结构(采用.网);
    const auto 全长 = static_cast<std::int64_t>(采用.来源.原文终点);
    const std::array 范围{子项->原文范围组[0],子项->原文范围组[1]};
    if (!std::ranges::all_of(范围,[&](const auto& 项) {
        return 项.起始 >= 0 && 项.起始 < 全长 && 项.长度 > 0 && 项.长度 <= 全长 - 项.起始;
    })) return {};
    if (std::max(范围[0].起始,范围[1].起始) < std::min(范围[0].起始+范围[0].长度,范围[1].起始+范围[1].长度))
        return {};
    return 接收类属主体填项端{根->所用知识组.front(),C->节点,子项->所用知识组.front(),范围,{0,全长}};
}

// 只解码本次问网。内部共享位置不展开成另一个问题或虚构的现实端点。
const 新定义关系实例* 读取组合关系填问(const 新接收统一含义& u) {
    const 新关系出现* 根{};
    const auto* 叶=读取单项疑问内容(u.网,新确认范围::填项内容,根);
    const auto* r=叶 ? std::get_if<新定义关系实例>(&叶->内容) : nullptr;
    if(!r || r->参数组.size()!=2 || !接收疑问双方一致(*根,u)
        || 根->所用知识组.size()!=1 || 叶->所用知识组.size()!=1 || 根->所用知识组==叶->所用知识组
        || !根->角色映射.empty() || !根->原文范围组.empty() || 叶->原文范围组.size()!=2
        || u.来源.原文起点 || !u.来源.原文终点 || !u.来源.根出现路径.empty())return nullptr;
    const auto* e=std::get_if<新绑定指称>(&r->参数组.front().取值);
    const auto* q=std::get_if<新疑问代词实例>(&r->参数组.back().取值);
    if(!e || e->类别!=新指称类别::存在 || !有效(e->节点) || 有效(e->范围概念)
        || !q || q->询问内容!=根->编号 || q->类型取材步骤 || !有效(q->待求类型概念)
        || 有效(r->参数组.front().待求单位) || 有效(r->参数组.back().待求单位))return nullptr;
    核验关系实例树结构(u.网);
    return r;
}

struct 接收认知取值持有者 final {
    稳定编码 节点;
    新含义原文范围 范围;
    bool 外层否定;
};

struct 接收事实取值端 final {
    稳定编码 模式, 主体, 类型, 关系, 单位, 查询词条;
    std::array<新含义原文范围,3> 原文范围;
    新含义原文范围 本文;
    std::optional<接收认知取值持有者> 知态持有者;
};

std::optional<接收事实取值端> 解码接收事实取值待求(const 新接收统一含义& 采用,
    const 新关系出现& 根,const 新关系出现& 子项,std::int64_t 作用域,
    std::optional<接收认知取值持有者> 持有者 = {}) {
    const auto* 关系 = std::get_if<新定义关系实例>(&子项.内容);
    if (!关系 || 采用.来源.原文起点 != 0 || !采用.来源.原文终点
        || 采用.来源.原文终点 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)())
        || 根.所用知识组.size() != 1 || 子项.所用知识组.size() != 1 || 子项.原文范围组.size() != 3) return {};
    核验关系实例树结构(采用.网);
    const auto 参数 = 读取特征取值外参(*关系);
    if (!参数 || !有效(参数->值->待求单位)) return {};
    const auto* 待求 = std::get_if<新疑问代词实例>(&参数->值->取值);
    if (!待求 || 待求->询问内容 != 作用域 || 待求->待求类型概念 != 参数->类型->节点
        || 待求->类型取材步骤) return {};
    const auto 全长 = static_cast<std::int64_t>(采用.来源.原文终点);
    const std::array 范围{子项.原文范围组[0],子项.原文范围组[1],子项.原文范围组[2]};
    std::vector<新含义原文范围> 排序(范围.begin(),范围.end());
    if (持有者) 排序.push_back(持有者->范围);
    if (!std::ranges::all_of(排序,[&](const auto& R) {
        return R.起始 >= 0 && R.起始 < 全长 && R.长度 > 0 && R.长度 <= 全长 - R.起始;
    })) return {};
    std::ranges::sort(排序,{},&新含义原文范围::起始);
    for (std::size_t i = 1; i < 排序.size(); ++i)
        if (排序[i-1].长度 > 排序[i].起始 - 排序[i-1].起始) return {};
    return 接收事实取值端{根.所用知识组.front(),参数->对象->节点,参数->类型->节点,
        关系->定义,参数->值->待求单位,子项.所用知识组.front(),范围,{0,全长},持有者};
}

std::optional<接收事实取值端> 解码接收事实填项问(const 新接收统一含义& 采用) {
    const 新关系出现* 根{};
    const auto* 子项 = 读取单项疑问内容(采用.网,新确认范围::填项内容,根,true);
    if (!子项 || !根->原文范围组.empty() || !接收疑问双方一致(*根,采用)) return {};
    return 解码接收事实取值待求(采用,*根,*子项,根->编号);
}

// 固定形状：真值询问直接引用一条全绑定关系，不穿过条件、期望、否定或其它算子。
std::optional<接收事实准确值端> 解码接收绑定关系真值问(const 新接收统一含义& 采用) {
    const auto& 来源=采用.来源;
    if (来源.原文起点!=0 || !来源.原文终点 || !来源.根出现路径.empty()
        || 来源.原文终点>static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)())) return {};
    const 新关系出现* 根{};
    const auto* 子项=读取单项疑问内容(采用.网,新确认范围::真值,根);
    if (!子项 || 子项==根 || !根->原文范围组.empty() || 根->所用知识组.size()!=1
        || !接收疑问双方一致(*根,采用)) return {};
    const auto 叶=解码接收准确值叶(*子项,{0,static_cast<std::int64_t>(来源.原文终点)},false,根->所用知识组.front());
    if (叶) 核验关系实例树结构(采用.网);
    return 叶;
}

std::optional<接收事实取值端> 解码接收认知内嵌取值(const 新接收统一含义& 采用) {
    const auto 知态 = 读取认知内嵌关系(采用.网);
    if (!知态 || 知态->知道项->原文范围组.size() != 1) return {};
    if (知态->外层否定 && (!知态->根->原文范围组.empty() || !知态->知道项->所用知识组.empty())) return {};
    const auto* 持有者 = std::get_if<新绑定指称>(知态->持有者);
    if (!持有者 || 持有者->类别 != 新指称类别::存在 || 有效(持有者->范围概念)) return {};
    return 解码接收事实取值待求(采用,*知态->根,*知态->内容项,知态->内容项->编号,
        接收认知取值持有者{持有者->节点,知态->知道项->原文范围组.front(),知态->外层否定});
}

std::optional<接收事实准确值端> 解码接收事实准确值陈述网(const 新接收统一含义& 采用) {
    const auto& 网 = 采用.网;
    if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::陈述
        || 网.内容项组.size() != 1 || 采用.来源.原文起点 != 0 || !采用.来源.原文终点
        || 采用.来源.原文终点 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)())) return {};
    const auto& 根 = 网.内容项组.front();
    if (根.编号 != 网.根.value().内容引用) return {};
    auto 叶 = 解码接收准确值叶(根,{0,static_cast<std::int64_t>(采用.来源.原文终点)},false);
    if (叶) 核验关系实例树结构(网);
    return 叶;
}

struct 接收认知内嵌类属端 final {
    稳定编码 模式;
    std::vector<稳定编码> 绑定;
    std::vector<新含义原文范围> 范围;
    新含义原文范围 全文;
    新认知类属内容种类 内层形状;
    bool 外层否定;
    bool 引述;
    std::optional<新态度种类> 态度;
};

std::optional<接收认知内嵌类属端> 解码接收认知内嵌类属(const 新接收统一含义& 采用) {
    const auto 内容 = 读取认知内嵌类属(采用.网);
    if (!内容 || 采用.来源.原文起点 != 0 || !采用.来源.原文终点
        || 采用.来源.原文终点 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)())
        || 内容->根->所用知识组.size() != 1 || !有效(内容->根->所用知识组.front())
        || (内容->态度项 && 内容->态度项->原文范围组.size()!=1)
        || (内容->引述项 && 内容->引述项->原文范围组.size()!=1) || 内容->类属项->原文范围组.size() != 2) return {};
    if (std::ranges::any_of(采用.网.内容项组,[&](const auto& 项) {
        return (&项 != 内容->根 && !项.所用知识组.empty())
            || (&项 != 内容->态度项 && &项 != 内容->引述项 && &项 != 内容->类属项 && !项.原文范围组.empty());
    })) return {};
    using D = 新指称类别;
    std::vector<稳定编码> 绑定;
    std::vector<新含义原文范围> 范围;
    const auto 加入=[&](const 新表达指称* 指称, D 类, const 新含义原文范围& 段) {
        const auto* 值=std::get_if<新绑定指称>(指称);
        if (!值 || 值->类别!=类 || !有效(值->节点) || 有效(值->范围概念)) return false;
        绑定.push_back(值->节点);
        范围.push_back(段);
        return true;
    };
    if ((内容->引述项 && !加入(内容->原说话者,D::存在,内容->引述项->原文范围组.front()))
        || (内容->态度项 && !加入(内容->持有者,D::存在,内容->态度项->原文范围组.front()))
        || !加入(内容->内层主体,D::存在,内容->类属项->原文范围组[0])
        || !加入(内容->类属,D::概念,内容->类属项->原文范围组[1])) return {};
    const auto 全长 = static_cast<std::int64_t>(采用.来源.原文终点);
    auto 排序 = 范围;
    std::ranges::sort(排序,{},&新含义原文范围::起始);
    std::int64_t 上段末尾{};
    for (const auto& 段 : 排序) {
        if (段.起始 < 上段末尾 || 段.起始 >= 全长 || 段.长度 <= 0 || 段.长度 > 全长 - 段.起始) return {};
        上段末尾 = 段.起始 + 段.长度;
    }
    核验关系实例树结构(采用.网);
    return 接收认知内嵌类属端{内容->根->所用知识组.front(),std::move(绑定),
        std::move(范围),{0,全长},内容->内层形状,内容->外层否定,内容->引述项!=nullptr,内容->态度};
}

struct 接收场景调整网投影 final {
    const 新关系出现* 篇章;
    const 新关系出现* 自述;
    const 新关系出现* 需求;
    const 新关系出现* 目标;
    std::string_view 专名, 容器;
    稳定编码 特征概念;
};

std::optional<接收场景调整网投影> 解码接收场景调整需求网(const 新接收统一含义& 采用) {
    const auto& 网 = 采用.网;
    if (网.根.has_value()==false || 网.内容项组.size() != 4
        || 网.根.value().语言出现编号 || 网.根.value().表达用途 != 新表达用途::陈述) return {};
    const auto 取 = [&](std::int64_t 编号) -> const 新关系出现* {
        const auto 位置 = std::ranges::find(网.内容项组,编号,&新关系出现::编号);
        return 位置 == 网.内容项组.end() ? nullptr : &*位置;
    };
    const auto* 篇章 = 取(网.根.value().内容引用);
    const auto* 顺序 = 篇章 ? std::get_if<新篇章组合>(&篇章->内容) : nullptr;
    if (!顺序 || 顺序->种类 != 新篇章组合种类::文本顺序 || 顺序->有序子项组.size() != 2
        || !篇章->原文范围组.empty()) return {};
    const auto* 自述 = 取(顺序->有序子项组[0]);
    const auto* 需求 = 取(顺序->有序子项组[1]);
    const auto* 主张 = 自述 ? std::get_if<新静态含义单元>(&自述->内容) : nullptr;
    const auto* 需要 = 需求 ? std::get_if<新内容算子>(&需求->内容) : nullptr;
    if (!主张 || 主张->时间 || 主张->范围 || !需要 || 需要->种类 != 新内容算子种类::态度
        || 需要->态度种类 != 新态度种类::需要 || 需要->内容引用组.size() != 1
        || 需要->角色组.size() != 1 || 需要->角色组.front().名称 != "持有者"
        || !需要->共享角色映射.empty() || 需要->确认范围 || 需要->量化方式 || 需要->数量值域) return {};
    const auto* 目标 = 取(需要->内容引用组.front());
    const auto* 静态 = 目标 ? std::get_if<新静态含义单元>(&目标->内容) : nullptr;
    if (!静态 || 目标 == 自述 || 静态->时间 || 静态->范围 || !目标->所用知识组.empty()) return {};
    for (const auto* 项 : {篇章,自述,需求,目标})
        if (!项->角色映射.empty()) return {};
    const auto* 指认 = std::get_if<新同一指认谓项>(&主张->谓项);
    const auto* 专名 = 指认 ? std::get_if<新名称描述指称>(&指认->另一指称) : nullptr;
    const auto* 容器 = std::get_if<新名称描述指称>(&静态->主体);
    const auto* 特征 = std::get_if<新特征值谓项>(&静态->谓项);
    const auto* 概念 = 特征 ? std::get_if<新绑定指称>(&特征->特征类型) : nullptr;
    const auto* 期望 = 特征 ? std::get_if<新表达指称>(&特征->值) : nullptr;
    const auto 说话者 = 新表达指称{新绑定指称{新指称类别::存在,采用.说话者,{}}};
    if (!有效(采用.说话者) || 主张->主体 != 说话者 || 需要->角色组.front().指称 != 说话者
        || !专名 || 专名->名称.empty() || 专名->描述内容
        || !容器 || 容器->名称.empty() || 容器->描述内容
        || !概念 || 概念->类别 != 新指称类别::概念 || !有效(概念->节点) || 有效(概念->范围概念)
        || !期望 || !std::holds_alternative<新明确未知>(*期望) || 特征->统一关系) return {};
    return 接收场景调整网投影{篇章,自述,需求,目标,专名->名称,容器->名称,概念->节点};
}

template<std::size_t N>
std::optional<std::array<新含义原文范围,N>> 取接收场景槽范围(
    std::span<const 新含义原文范围> 出现组,const 新含义原文范围& 子句,bool 包含子句) {
    if (子句.起始 < 0 || 子句.长度 <= 0
        || 子句.起始 > (std::numeric_limits<std::int64_t>::max)() - 子句.长度) return {};
    if (出现组.size() != N + (包含子句 ? 1 : 0)) return {};
    const auto 结束 = 子句.起始 + 子句.长度;
    std::array<新含义原文范围,N> 结果;
    std::size_t 已取 = 0;
    for (const auto& 范围 : 出现组) {
        if (范围 == 子句 && 包含子句) continue;
        if (已取 == N || 范围.起始 < 子句.起始 || 范围.长度 <= 0
            || 范围.起始 >= 结束 || 范围.长度 > 结束 - 范围.起始) return {};
        结果[已取++] = 范围;
    }
    if (已取 != N) return {};
    std::ranges::sort(结果,{},&新含义原文范围::起始);
    for (std::size_t i = 1; i < 结果.size(); ++i)
        if (结果[i].起始 < 结果[i - 1].起始 + 结果[i - 1].长度) return {};
    return 结果;
}

std::optional<新含义原文范围> 取接收场景子句范围(const 新关系出现& 项) {
    if (项.原文范围组.empty()) return {};
    return *std::ranges::max_element(项.原文范围组,{},&新含义原文范围::长度);
}

enum class 入站统一种类 { 需求, 身份自述, 认知主张, 语言陈述, 语言疑问, 场景调整, 全部 };

const 新关系出现* 接收认知引文项(const 新接收统一含义& 采用) {
    const auto& 网 = 采用.网;
    核验关系实例树结构(网);
    const auto& 顶 = 网.根.value();
    if (顶.表达用途 != 新表达用途::陈述) return nullptr;
    const auto 读项 = [&](auto 编号) -> const 新关系出现& {
        return *std::ranges::find(网.内容项组, 编号, &新关系出现::编号);
    };
    auto* 态度 = std::get_if<新内容算子>(&读项(顶.内容引用).内容);
    if (态度 && 态度->种类 == 新内容算子种类::否定)
        态度 = std::get_if<新内容算子>(&读项(态度->内容引用组.front()).内容);
    if (!态度 || 态度->种类 != 新内容算子种类::态度
        || (态度->态度种类 != 新态度种类::理解 && 态度->态度种类 != 新态度种类::知道))
        return nullptr;
    const auto* 持有者 = std::get_if<新绑定指称>(&态度->角色组.front().指称);
    if (!持有者 || 持有者->节点 != 采用.说话者) return nullptr;
    const auto& 引文 = 读项(态度->内容引用组.front());
    if (!std::holds_alternative<新原始语言材料引用>(引文.内容) || 引文.原文范围组.size() != 1)
        return nullptr;
    const auto& 范围 = 引文.原文范围组.front();
    if (范围.起始 < 0 || 范围.长度 <= 0) return nullptr;
    const auto 起点 = static_cast<std::uint64_t>(范围.起始);
    const auto 长度 = static_cast<std::uint64_t>(范围.长度);
    if (起点 > 采用.来源.原文终点 || 长度 > 采用.来源.原文终点 - 起点) return nullptr;
    return &引文;
}

// 原文定位通过同一语言所有者闭包核验；稳定 ID 本身无法证明来源或范围。
bool 接收认知引文同源(组织读取现场& 读, const 新接收统一含义& 采用, const 新关系出现& 项) {
    const auto id = std::get<新原始语言材料引用>(项.内容).范围节点;
    const auto& 根 = 读.读(语言组织根节点).结构;
    const 基础字段内容 引用{id};
    if (std::ranges::count_if(根.字段组, [&](const auto& 字段) {
            return 字段.字段节点 == 分界键(语言分界键::范围登记) && 字段.内容 == 引用;
        }) != 1) return false;
    const auto 范围 = 解码语言范围(读.读(id).结构).定位;
    const auto& 对齐 = 项.原文范围组.front();
    const auto 起点 = static_cast<std::uint64_t>(对齐.起始);
    if (范围.所属语言场景 != 采用.网.所属语言场景 || 范围.语言节点 != 采用.语言
        || 范围.规范化合同节点 != 严格UTF8字节精确规范化合同节点
        || 范围.起始标量 != 起点 || 范围.结束标量 != 起点 + static_cast<std::uint64_t>(对齐.长度))
        return false;
    const auto 登记 = 读取分界登记(根);
    if (!std::binary_search(登记.begin(), 登记.end(), 范围.前置来源节点)) return false;
    const auto 来源 = 解析分界来源(读.读(范围.前置来源节点).结构);
    return 来源.来源 == 采用.来源 && 来源.正文材料 == 采用.原文材料;
}

// 解析与待决网共用原文、语境和来源。内容角色只对齐已经确认的词出现。
bool 同源待决词序(组织读取现场& 现场,const 新接收词序& 序,const 新接收统一含义& 原,
    const std::string* 正文=nullptr) {
    if (!有效(序.前置来源) || !有效(序.模式) || 序.角色组.empty() || 序.角色组.size()>2) return false;
    const 新定义关系实例* 目标=nullptr;
    for (const auto& 项 : 原.网.内容项组) {
        if (std::ranges::find(项.所用知识组,序.模式)==项.所用知识组.end()) return false;
        if (const auto* 关系=std::get_if<新定义关系实例>(&项.内容)) 目标=关系;
    }
    if (!目标 || 目标->参数组.size()!=3) return false;
    const auto 前置=解析分界来源(现场.读(序.前置来源).结构);
    if (前置.来源!=原.来源 || 前置.正文材料!=原.原文材料) return false;
    if (正文 && !现场.快照.contains(序.模式)) return false;
    auto 游标=原.来源.原文起点;
    std::size_t i=0;
    std::set<新语言知识参数角色> 已有;
    for (const auto& 段 : 序.词段组) {
        if (段.起始标量!=游标 || 段.结束标量<=游标 || 段.结束标量>原.来源.原文终点
            || 段.用途!=新语言分界段用途::词面) return false;
        游标=段.结束标量;
        if (!段.词条) continue;
        if (!有效(*段.词条) || i>=序.角色组.size()) return false;
        const auto& 角色=序.角色组[i++];
        using P=新语言知识参数角色;
        if (角色.角色编号<0 || 角色.值 || !已有.insert(角色.参数).second
            || (角色.参数!=P::目标存在 && 角色.参数!=P::特征类型)
            || 角色.起始标量!=段.起始标量 || 角色.结束标量!=游标
            || !std::holds_alternative<新名称描述指称>(目标->参数组[角色.参数==P::目标存在 ? 0 : 1].取值)) return false;
        if (正文) {
            const auto& 名称=std::get<新名称描述指称>(目标->参数组[角色.参数==P::目标存在 ? 0 : 1].取值);
            if (!现场.快照.contains(*段.词条)
                || 名称.名称!=截取已校验UTF8标量范围(*正文,段.起始标量,游标)) return false;
        }
    }
    return 游标==原.来源.原文终点 && i==序.角色组.size();
}

新接收统一含义结果 读取接收统一含义已加锁(
    const 新接收认知来源键& 来源, bool 待决=false, 入站统一种类 请求=入站统一种类::需求) {
    const auto U=查采用源已加锁(来源,待决 ? U键::待决来源消息 : U键::来源消息);
    if(!U) return {采用状态::未找到};
    组织读取现场 现场;
    const auto 类型=std::ranges::find(现场.读(*U).结构.字段组,节点类型字段,&基础字段关系::字段节点);
    const auto& 字段=现场.读(*U).结构.字段组;
    if(类型==字段.end() || 类型->内容!=基础字段内容{采用键(待决 ? U键::关系根待决类型 : U键::关系根采用类型)})
        return {采用状态::未找到};
    const auto 读引用=[&](U键 键) {
        const auto it=std::ranges::find(字段,采用键(键),&基础字段关系::字段节点);
        组织要求(it!=字段.end() && std::ranges::count(字段,采用键(键),&基础字段关系::字段节点)==1);
        return std::get<稳定编码>(it->内容);
    };
    std::set<稳定编码> 路径;
    auto 网=组织读值<新关系实例树>(现场,读引用(U键::关系根),路径);
    组织要求(!网.身份 && 网.所属语言场景==读引用(U键::场景));
    网.身份=*U;
    // 消息角色单独读回。需求主体仍从网中的态度持有者取得。
    新接收统一含义 信息{*U,读引用(U键::语言),读引用(U键::原文材料),
        读引用(U键::说话者),读引用(U键::受话者),来源,std::move(网)};
    if (待决) {
        组织要求(是同源待决需求网(信息));
    } else {
        auto 种类 = 入站统一种类::需求;
        if (const auto* 引文 = 接收认知引文项(信息)) {
            组织要求(接收认知引文同源(现场, 信息, *引文));
            种类 = 入站统一种类::认知主张;
        } else if (解码接收身份网(信息)) {
            种类 = 入站统一种类::身份自述;
        } else if (const auto 场景调整 = 解码接收场景调整需求网(信息)) {
            for (const auto* 项 : {场景调整->篇章,场景调整->自述,场景调整->需求})
                for (const auto 模式 : 项->所用知识组) (void)现场.读(模式);
            (void)现场.读(场景调整->特征概念);
            种类 = 入站统一种类::场景调整;
        } else if (const auto h=读取定量描述(信息)) {
            for (const auto id:{h->提出.所用知识组.front(),h->类别,h->数量.类型,h->数量.单位}) (void)现场.读(id);
            种类=入站统一种类::语言陈述;
        } else if (const auto* 描述=读取原文关系描述(信息)) {
            (void)现场.读(信息.网.内容项组.front().所用知识组.front());
            (void)现场.读(描述->定义);
            种类=入站统一种类::语言陈述;
        } else if (const auto 陈述 = 解码接收语言陈述网(信息)) {
            for (const auto& 项 : *陈述) {
                (void)现场.读(项.模式);
                if (const auto* 端 = std::get_if<接收归类端>(&项.内容)) {
                    (void)现场.读(端->主体);
                    (void)现场.读(端->类属);
                    if (端->显式关系) (void)现场.读(*端->显式关系);
                } else if (const auto* 端 = std::get_if<接收动作端>(&项.内容)) {
                    (void)现场.读(端->动作);
                    (void)现场.读(端->主体);
                    (void)现场.读(端->作用目标);
                } else if (const auto* 端 = std::get_if<接收状态变化端>(&项.内容)) {
                    (void)现场.读(端->对象);
                    (void)现场.读(端->特征类型);
                } else if (const auto* 端 = std::get_if<接收直接组成端>(&项.内容)) {
                    (void)现场.读(端->关系);
                    for (const auto& 参数 : 端->参数) {
                        const auto* 变量=std::get_if<新限域变量>(&参数);
                        (void)现场.读(变量 ? 变量->限域概念 : std::get<稳定编码>(参数));
                    }
                } else if (const auto* 端 = std::get_if<接收事实准确值端>(&项.内容)) {
                    (void)现场.读(端->主体);
                    (void)现场.读(端->类型);
                    (void)现场.读(端->关系);
                    (void)现场.读(端->单位);
                } else if (const auto* 端 = std::get_if<接收共享主体归类端>(&项.内容)) {
                    for (const auto 节点 : 端->主体及类属) (void)现场.读(节点);
                } else if (const auto* 端 = std::get_if<接收共享主体动作端>(&项.内容)) {
                    (void)现场.读(端->主体);
                    for (const auto 节点 : 端->动作) (void)现场.读(节点);
                    for (const auto 节点 : 端->作用目标) (void)现场.读(节点);
                } else if (const auto* 端 = std::get_if<接收条件内联归类端>(&项.内容)) {
                    (void)现场.读(端->主体);
                    (void)现场.读(端->类属);
                } else if (const auto* 端 = std::get_if<接收条件内联动作端>(&项.内容)) {
                    (void)现场.读(端->主体);
                    (void)现场.读(端->作用目标);
                    (void)现场.读(端->动作);
                } else if (const auto* 端 = std::get_if<接收内联转折否定归类端>(&项.内容)) {
                    (void)现场.读(端->主体);
                    (void)现场.读(端->类属);
                }
            }
            种类 = 入站统一种类::语言陈述;
        } else if (const auto 称名 = 解码方向称名(信息)) {
            for (const auto 节点 : {称名->模式,称名->挂接类型,称名->名称.节点,称名->名称.范围概念,称名->比较.节点})
                (void)现场.读(节点);
            if (称名->明示方向) (void)现场.读(称名->明示方向->类型);
            if (称名->例证) {
                const auto& 例=*称名->例证;
                for (const auto id:{例.类型,例.关系,例.单位,例.主体[0],例.主体[1],例.模式[0],例.模式[1]})
                    (void)现场.读(id);
            }
            种类 = 入站统一种类::语言陈述;
        } else if (const auto 准确值 = 解码接收事实准确值陈述网(信息)) {
            for (const auto 节点 : {准确值->模式,准确值->主体,准确值->类型,准确值->关系,准确值->单位})
                (void)现场.读(节点);
            种类 = 入站统一种类::语言陈述;
        } else if (const auto 认知 = 解码接收认知内嵌类属(信息)) {
            (void)现场.读(认知->模式);
            for (const auto 节点 : 认知->绑定) (void)现场.读(节点);
            种类 = 入站统一种类::语言陈述;
        } else if (const auto 认知取值 = 解码接收认知内嵌取值(信息)) {
            for (const auto 节点 : {认知取值->模式,认知取值->知态持有者->节点,认知取值->主体,
                认知取值->类型,认知取值->关系,认知取值->单位,认知取值->查询词条}) (void)现场.读(节点);
            种类 = 入站统一种类::语言陈述;
        } else if (const auto 疑问 = 解码接收语言疑问网(信息)) {
            (void)现场.读(疑问->模式);
            (void)现场.读(疑问->主体);
            (void)现场.读(疑问->类属);
            种类 = 入站统一种类::语言疑问;
        } else if (const auto 真值 = 解码接收绑定关系真值问(信息)) {
            for (const auto 节点 : {真值->模式,真值->主体,真值->类型,真值->关系,真值->单位})
                (void)现场.读(节点);
            种类 = 入站统一种类::语言疑问;
        } else if (const auto 单选 = 解码接收类属单选问(信息)) {
            for (const auto 节点 : {单选->模式,单选->主体,单选->类属[0],单选->类属[1]})
                (void)现场.读(节点);
            种类 = 入站统一种类::语言疑问;
        } else if (const auto* 组合=读取组合关系填问(信息)) {
            for(const auto& 项:信息.网.内容项组)(void)现场.读(项.所用知识组.front());
            (void)现场.读(组合->定义);
            (void)现场.读(std::get<新绑定指称>(组合->参数组.front().取值).节点);
            (void)现场.读(std::get<新疑问代词实例>(组合->参数组.back().取值).待求类型概念);
            种类=入站统一种类::语言疑问;
        } else if (const auto 人项 = 解码接收类属主体填项问(信息)) {
            for (const auto 节点 : {人项->模式,人项->类属,人项->指代定义}) (void)现场.读(节点);
            种类 = 入站统一种类::语言疑问;
        } else if (const auto 事实 = 解码接收事实填项问(信息)) {
            for (const auto 节点 : {事实->模式,事实->主体,事实->类型,事实->关系,事实->单位,事实->查询词条})
                (void)现场.读(节点);
            种类 = 入站统一种类::语言疑问;
        } else {
            组织要求(解码接收需求网(信息).has_value());
        }
        if (请求 != 入站统一种类::全部 && 请求 != 种类) return {采用状态::未找到};
    }
    if(待决) {
        新接收统一含义结果 读{采用状态::未找到,{}, {},std::move(信息)};
        const auto 词序=现场.字段(*U,组织键::待决词序);
        if (!词序.empty()) {
            组织要求(词序.size()==1);
            读.词序节点=std::get<稳定编码>(词序.front());
            读.词序=组织读值<新接收词序>(现场,*读.词序节点,路径);
            组织要求(同源待决词序(现场,*读.词序,*读.待决材料));
        }
        读.完整保护=现场.保护();
        复核采用保护(读.完整保护);
        return 读;
    }
    auto 保护=现场.保护();
    复核采用保护(保护);
    return {采用状态::已采用,std::move(信息),std::move(保护)};
}
}

新接收统一含义结果 新_语言类::读取接收需求含义(
    const 新接收认知来源键& 来源, bool 包含待决材料) const {
    try {
        if(!有效(来源.接收消息节点)||来源.原文起点!=0||来源.原文终点==0||!来源.根出现路径.empty())
            return {采用状态::输入拒绝};
        auto 读 = [&] {
            std::lock_guard 锁(新语言互斥);
            auto 结果 = 读取接收统一含义已加锁(来源);
            if (结果.状态 == 采用状态::未找到 && 包含待决材料)
                return 读取接收统一含义已加锁(来源,true);
            return 结果;
        }();
        if (读.信息) {
            const auto 目标 = 解码接收需求网(*读.信息);
            if (目标 && 目标->方向) {
                auto 正式 = 读取正式接收统一含义(来源);
                if (正式.信息 && 正式.信息->节点 != 读.信息->节点) return {采用状态::前提已变化};
                return 正式;
            }
        }
        return 读;
    } catch(采用状态 状态) { return {状态}; }
    catch(const std::bad_alloc&) { return {采用状态::资源失败}; }
    catch(const std::length_error&) { return {采用状态::资源失败}; }
}

新接收统一含义结果 新_语言类::读取接收身份含义(const 新接收认知来源键& 来源) const {
    try {
        if (!有效(来源.接收消息节点) || 来源.原文起点 != 0 || 来源.原文终点 == 0 || !来源.根出现路径.empty())
            return {采用状态::输入拒绝};
        std::lock_guard 锁(新语言互斥);
        return 读取接收统一含义已加锁(来源, false, 入站统一种类::身份自述);
    } catch (采用状态 状态) { return {状态}; }
    catch (const std::bad_alloc&) { return {采用状态::资源失败}; }
    catch (const std::length_error&) { return {采用状态::资源失败}; }
}

namespace {
采用状态 核验接收正式语言来源(const 新接收统一含义& 采用, const 新正式消息角色材料& 角色,
    const 新_自然语言世界树类& 世界, std::vector<基础联合节点快照>& 保护) {
    const auto& 来源 = 采用.来源;
    const auto& 原文 = 角色.消息.UTF8正文;
    if (!角色.事实 || 角色.消息.消息节点 != 来源.接收消息节点
        || 角色.消息.正文材料节点 != 采用.原文材料 || 角色.说话者 != 采用.说话者
        || 角色.受话者 != 采用.受话者 || !新_语言类::严格UTF8字节串有效(原文)
        || static_cast<std::uint64_t>(std::ranges::count_if(原文,
            [](unsigned char b) { return (b&0xc0u)!=0x80u; })) != 来源.原文终点)
        return 采用状态::输入拒绝;
    const auto 场景 = 世界.读取接收来源场景(来源.接收消息节点);
    if (场景.状态 == 新来源子场景状态::资源失败) return 采用状态::资源失败;
    if (场景.状态 == 新来源子场景状态::前提已变化) return 采用状态::前提已变化;
    if (场景.状态 != 新来源子场景状态::已存在 || !场景.信息
        || 场景.信息->场景节点 != 采用.网.所属语言场景 || 场景.完整保护.empty())
        return 采用状态::输入拒绝;
    合并采用保护(保护,场景.完整保护);
    return 采用状态::已采用;
}

std::vector<概念名称候选正式信息> 读取接收词面名称(稳定编码 语言, const std::string& 词面,
    const 新_词类& 词服务, const 概念_名称关系类& 名称服务, std::vector<基础联合节点快照>& 保护,
    bool 保护未命中 = false) {
    const auto 词 = 词服务.按规范化词面查询保护(语言,严格UTF8字节精确规范化合同节点,词面);
    using W = 新词条保护状态;
    using N = 概念名称关系查询状态;
    if (词.状态 == W::资源失败) throw 采用状态::资源失败;
    if (词.状态 == W::前提已变化) throw 采用状态::前提已变化;
    if (词.状态 == W::未找到) {
        if (保护未命中) 合并采用保护(保护,词.完整保护);
        return {};
    }
    if (词.状态 != W::已读取 || !词.信息 || 词.完整保护.empty())
        throw std::logic_error("formal language word evidence invalid");
    合并采用保护(保护,词.完整保护);
    auto 名称 = 名称服务.读取词条名称候选保护(词.信息->节点);
    if (名称.状态 == N::资源失败) throw 采用状态::资源失败;
    if (名称.状态 == N::依赖已变化 || 名称.状态 == N::读取漂移) throw 采用状态::前提已变化;
    if (名称.状态 == N::未找到) {
        if (保护未命中) 合并采用保护(保护,名称.完整保护);
        return {};
    }
    if (名称.状态 != N::已找到 || 名称.完整保护.empty())
        throw std::logic_error("formal language name evidence invalid");
    合并采用保护(保护,名称.完整保护);
    return std::move(名称.候选组);
}

std::optional<稳定编码> 核验接收存在词面(稳定编码 E, const 新正式消息角色材料& 角色,
    const std::vector<概念名称候选正式信息>& 名称, const 新_存在类& 存在服务,
    const 概念_存在类& 概念服务, std::vector<基础联合节点快照>& 保护) {
    using S = 基础结构操作状态;
    const auto 身份 = 存在服务.读取存在身份保护(E);
    if (身份.状态 == S::资源失败) throw 采用状态::资源失败;
    if (身份.前提已变化 || 身份.状态 == S::节点不存在) throw 采用状态::前提已变化;
    if (!身份.信息) return {};
    if (身份.状态 != S::已完成 || 身份.信息->存在节点 != E || 身份.预期节点组.empty())
        throw std::logic_error("formal language existence evidence invalid");
    合并采用保护(保护,身份.预期节点组);
    const auto C = 身份.信息->专属存在概念节点;
    const auto 绑定专名 = std::ranges::any_of(名称,[&](const auto& 项) {
        const auto* 普通 = std::get_if<概念名称关系信息>(&项);
        return 普通 && 普通->概念节点 == C;
    });
    const auto 绑定指代 = std::ranges::any_of(名称,[&](const auto& 项) {
        const auto* 指代 = std::get_if<指代名称关系信息>(&项);
        if (!指代) return false;
        const auto 规则 = 指代->概念.定义.规则;
        return (规则 == 指代声明规则::作用域说话者 && 角色.说话者 == E)
            || (规则 == 指代声明规则::作用域受话者 && 角色.受话者 == E);
    });
    if (!绑定专名 && !绑定指代) return {};
    if (绑定专名) {
        const auto E读据 = std::ranges::find_if(身份.预期节点组,[&](const auto& 项) {
            return 项.结构.节点.编码 == E;
        });
        if (E读据 == 身份.预期节点组.end()) throw std::logic_error("formal language endpoint snapshot missing");
        const auto 核同 = 概念服务.读取专属存在概念身份保护(C,E,*E读据);
        using K = 专属存在概念身份读取状态;
        if (核同.状态 == K::资源失败) throw 采用状态::资源失败;
        if (核同.状态 == K::前提已变化) throw 采用状态::前提已变化;
        if (核同.状态 != K::已完成 || 核同.身份保护.empty())
            throw std::logic_error("formal language proper name owner differs");
        合并采用保护(保护,核同.身份保护);
    }
    return C;
}

采用状态 核验接收抽象类属(稳定编码 C, const 概念_存在类& 概念服务, std::vector<基础联合节点快照>& 保护) {
    const auto 概念 = 概念服务.读取普通存在概念定义保护(C);
    using S = 正式概念读取状态;
    if (概念.状态 == S::依赖未就绪) return 采用状态::资源失败;
    if (概念.状态 == S::前提已变化) return 采用状态::前提已变化;
    if (概念.状态 == S::非本提供者概念) return 采用状态::输入拒绝;
    if (概念.状态 != S::已读取 || !概念.信息 || 概念.完整保护组.empty())
        throw std::logic_error("formal language class concept protection unavailable");
    合并采用保护(保护,概念.完整保护组);
    return 概念.信息->种类 == 存在概念种类::抽象 ? 采用状态::已采用 : 采用状态::输入拒绝;
}

采用状态 核验接收抽象类属词面(稳定编码 C, const std::vector<概念名称候选正式信息>& 名称,
    const 概念_存在类& 概念服务, std::vector<基础联合节点快照>& 保护) {
    if (!std::ranges::any_of(名称,[C](const auto& 项) {
        const auto* 关系 = std::get_if<概念名称关系信息>(&项);
        return 关系 && 关系->概念节点 == C;
    })) return 采用状态::输入拒绝;
    return 核验接收抽象类属(C,概念服务,保护);
}

 // 仅核对普通陈述引用的词义身份。构造、事实和量化限制域仍要求完整概念。
采用状态 核验词典归类身份(稳定编码 C,const 概念_存在类& 服务,std::vector<基础联合节点快照>& 保护,
    const std::vector<概念名称候选正式信息>* 名称=nullptr) {
    using P=待完善存在概念状态;
    const auto p=服务.读取待完善存在概念(C);
    if (p.状态==P::前提已变化) return 采用状态::前提已变化;
    if (p.状态==P::资源失败 || p.状态==P::依赖未就绪) return 采用状态::资源失败;
    if (p.状态!=P::已读取 || !p.信息 || p.完整保护组.empty() || !p.信息->归属父端
        || !p.信息->来源.词典依据 || p.信息->节点!=C) return 采用状态::输入拒绝;
    if (名称) {
        if (名称->size()!=1) return 采用状态::输入拒绝;
        const auto* r=std::get_if<概念名称关系信息>(&名称->front());
        if (!r || r->概念节点!=C || p.信息->来源.词条!=r->词条节点
            || std::ranges::find(p.信息->名称关系,r->节点)==p.信息->名称关系.end()) return 采用状态::输入拒绝;
    }
    合并采用保护(保护,p.完整保护组);
    return 采用状态::已采用;
}
}

namespace {
新词条保护结果 读特征短语词义词条(稳定编码 词条, const 新_词类& 服务) {
    using W = 新词条保护状态;
    auto 读 = 服务.读取词条保护(词条);
    if (读.状态 == W::资源失败) throw 知识状态::工程未完成;
    if (读.状态 == W::前提已变化) throw 知识状态::读取漂移;
    if (读.状态 == W::未找到) throw 知识状态::引用不可读;
    if (读.状态 == W::输入拒绝) throw 知识状态::输入拒绝;
    if (读.状态 != W::已读取 || !读.信息 || 读.完整保护.empty())
        throw 知识状态::内部不一致;
    if (读.信息->规范化合同节点 != 严格UTF8字节精确规范化合同节点) throw 知识状态::输入拒绝;
    return 读;
}

std::optional<std::string> 取定义范围(const std::string& 正文, 新含义原文范围 范围) {
    const auto 标量数 = std::ranges::count_if(正文, [](unsigned char 字节) { return (字节 & 0xc0u) != 0x80u; });
    if (范围.起始 < 0 || 范围.长度 <= 0 || 范围.起始 >= 标量数 || 范围.长度 > 标量数 - 范围.起始)
        return {};
    return 截取已校验UTF8标量范围(正文,范围.起始,范围.起始+范围.长度);
}

std::string 核特征短语词义(const 新特征短语词义声明& 声明, const 新词条信息& 词,
    const 新_语言类& 语言, const 新_词类& 词服务, std::vector<基础联合节点快照>& 保护) {
    using S = 新语言知识来源保护状态;
    const auto 来源 = 语言.读取知识先天来源保护(声明.定义来源);
    if (来源.状态 == S::资源失败) throw 知识状态::工程未完成;
    if (来源.状态 == S::前提已变化) throw 知识状态::读取漂移;
    if (来源.状态 == S::来源不存在) throw 知识状态::引用不可读;
    if (来源.状态 == S::尚未初始化) throw 知识状态::尚未初始化;
    if (来源.状态 != S::已读取 || !来源.信息 || 来源.完整保护.empty())
        throw 知识状态::内部不一致;
    const auto 模式 = 语言.获取表达模式(声明.描述模式,词服务);
    if (模式.状态 != 知识状态::已完成) throw 模式.状态;
    if (!模式.信息 || 模式.完整保护.empty()) throw 知识状态::内部不一致;
    const auto 结构 = 语言.获取结构概念(模式.信息->结构概念节点);
    if (结构.状态 != 知识状态::已完成) throw 结构.状态;
    if (!结构.信息 || 结构.完整保护.empty()) throw 知识状态::内部不一致;
    if (来源.信息->种类 != 新语言知识来源种类::经确认先天定义 || 来源.信息->语言节点 != 词.语言节点
        || 模式.信息->语言节点 != 词.语言节点 || 结构.信息->定义.种类 != 新语言结构信息种类::局部特征短语)
        throw 知识状态::输入拒绝;

    const auto& 原文 = 来源.信息->固定原文;
    const auto& 被释范围 = 声明.被释词范围;
    const auto& 定义范围 = 声明.定义短语范围;
    const auto 被释词 = 取定义范围(原文,被释范围);
    const auto 短语 = 取定义范围(原文,定义范围);
    if (!被释词 || *被释词 != 词.规范化词面 || !短语
        || !(被释范围.起始+被释范围.长度 <= 定义范围.起始
            || 定义范围.起始+定义范围.长度 <= 被释范围.起始)) throw 知识状态::输入拒绝;
    const auto 匹配 = 匹配正式表达模式(*短语,*模式.信息);
    using M = 表达模式匹配状态;
    if (匹配.状态 == M::额度不足) throw 知识状态::额度不足;
    if (匹配.状态 != M::已完成) throw 知识状态::内部不一致;
    if (匹配.候选组.size() != 1) throw 知识状态::输入拒绝;
    合并采用保护(保护,来源.完整保护);
    合并采用保护(保护,模式.完整保护);
    合并采用保护(保护,结构.完整保护);
    return 原文;
}

bool 特征短语词义同键(const 新特征短语词义声明& 左, const 新特征短语词义声明& 右) {
    return 左.词条 == 右.词条 && 左.定义来源 == 右.定义来源 && 左.被释词范围 == 右.被释词范围;
}

void 核词义联合读据(const std::vector<基础联合节点快照>& 保护) {
    const auto 状态 = 结构追加状态(全局基础数据集.核验联合节点预期(保护));
    if (状态 != 知识状态::已完成) throw 状态;
}
}

新特征短语词义结果 新_语言类::读取特征短语词义(稳定编码 词条, const 新_词类& 服务) const try {
    if (!有效(词条)) return {};
    auto 词 = 读特征短语词义词条(词条,服务);
    const auto 快照 = std::ranges::find_if(词.完整保护,[&](const auto& 项) {
        return 项.结构.节点.编码 == 词条;
    });
    if (快照 == 词.完整保护.end()) return {知识状态::内部不一致};
    新特征短语词义结果 结果{知识状态::已完成};
    std::vector<基础联合节点快照> 声明保护;
    {
        std::lock_guard 锁(新语言互斥);
        if (const auto 状态 = 知识模式状态已加锁(); 状态 != 知识状态::已完成) return {状态};
        知识读取现场 读;
        std::set<std::tuple<稳定编码,std::int64_t,std::int64_t>> 词义键;
        const auto 读范围 = [&](稳定编码 节点, 结构键 键) {
            const auto 值 = 读.原始值<std::vector<std::int64_t>>(节点,键);
            if (值.size() == 2) return 新含义原文范围{值[0],值[1]};
            读.拒绝("formal feature word definition range is malformed");
            return 新含义原文范围{};
        };
        for (const auto& 引用 : 快照->入向字段组) {
            if (引用.字段节点 != 知识键(结构键::特征短语词义词条)) continue;
            const auto 节点 = 引用.所属节点;
            if (!读.类型(节点,结构键::特征短语词义类型,{结构键::特征短语词义词条,
                结构键::特征短语词义来源,结构键::特征短语词义模式,结构键::特征短语词义被释词范围,
                结构键::特征短语词义定义范围})) return {读.状态};
            if (读.引用(节点,结构键::特征短语词义词条) != 词条) return {知识状态::内部不一致};
            const 新特征短语词义声明 声明{词条,读.引用(节点,结构键::特征短语词义来源),
                读.引用(节点,结构键::特征短语词义模式),读范围(节点,结构键::特征短语词义被释词范围),
                读范围(节点,结构键::特征短语词义定义范围)};
            if (读.状态 != 知识状态::已完成) return {读.状态};
            if (!词义键.emplace(声明.定义来源,声明.被释词范围.起始,声明.被释词范围.长度).second)
                return {知识状态::内部不一致};
            结果.信息组.push_back({节点,声明,{}});
        }
        const auto 状态 = 核结构闭包(读.结构组,&声明保护);
        if (状态 != 知识状态::已完成) return {状态};
    }
    结果.完整保护 = std::move(词.完整保护);
    合并采用保护(结果.完整保护,声明保护);
    for (auto& 词义 : 结果.信息组) {
        try {
            词义.定义原文 = 核特征短语词义(词义.声明,*词.信息,*this,服务,结果.完整保护);
        } catch (知识状态 状态) {
            if (状态 == 知识状态::输入拒绝) return {知识状态::内部不一致};
            return {状态};
        }
    }
    核词义联合读据(结果.完整保护);
    return 结果;
} catch (知识状态 状态) {
    return {状态};
} catch (采用状态 状态) {
    if (状态 == 采用状态::前提已变化) return {知识状态::读取漂移};
    throw;
} catch (const std::bad_alloc&) {
    return {知识状态::工程未完成};
} catch (const std::length_error&) {
    return {知识状态::额度不足};
}

新特征短语词义结果 新_语言类::建立或取得特征短语词义(
    const 新特征短语词义声明& 声明, const 新_词类& 服务) try {
    if (!有效(声明.词条) || !有效(声明.定义来源) || !有效(声明.描述模式)) return {};
    auto 现有 = 读取特征短语词义(声明.词条,服务);
    if (现有.状态 != 知识状态::已完成) return 现有;
    const auto 同键 = [&](const auto& 项) { return 特征短语词义同键(项.声明,声明); };
    if (const auto 项 = std::ranges::find_if(现有.信息组,同键); 项 != 现有.信息组.end()) {
        if (项->声明 != 声明) return {};
        return 现有;
    }
    const auto 词 = 读特征短语词义词条(声明.词条,服务);
    合并采用保护(现有.完整保护,词.完整保护);
    (void)核特征短语词义(声明,*词.信息,*this,服务,现有.完整保护);
    稳定编码 已发表;
    {
        std::lock_guard 锁(新语言互斥);
        if (const auto 状态 = 知识模式状态已加锁(); 状态 != 知识状态::已完成) return {状态};
        auto n = 新结构节点(结构键::特征短语词义类型);
        加结构字段(n,结构键::特征短语词义词条,声明.词条);
        加结构字段(n,结构键::特征短语词义来源,声明.定义来源);
        加结构字段(n,结构键::特征短语词义模式,声明.描述模式);
        加结构字段(n,结构键::特征短语词义被释词范围,
            基础值{std::vector<std::int64_t>{声明.被释词范围.起始,声明.被释词范围.长度}});
        加结构字段(n,结构键::特征短语词义定义范围,
            基础值{std::vector<std::int64_t>{声明.定义短语范围.起始,声明.定义短语范围.长度}});
        基础节点组追加请求 请求;
        请求.预期联合节点组 = std::move(现有.完整保护);
        请求.新节点组.push_back(std::move(n));
        const auto 发布 = 全局基础数据集.原子追加节点组(请求);
        const auto 状态 = 结构追加状态(发布.状态);
        if (状态 != 知识状态::已完成) return {状态};
        if (发布.新节点组.size() != 1) return {知识状态::内部不一致};
        已发表 = 发布.新节点组.front();
    }
    auto 独读 = 读取特征短语词义(声明.词条,服务);
    if (独读.状态 == 知识状态::已完成) {
        const auto 项 = std::ranges::find_if(独读.信息组,同键);
        if (项 == 独读.信息组.end() || 项->节点 != 已发表 || 项->声明 != 声明)
            return {知识状态::读取漂移};
    }
    return 独读;
} catch (知识状态 状态) {
    return {状态};
} catch (采用状态 状态) {
    if (状态 == 采用状态::前提已变化) return {知识状态::读取漂移};
    throw;
} catch (const std::bad_alloc&) {
    return {知识状态::工程未完成};
} catch (const std::length_error&) {
    return {知识状态::额度不足};
}

新正式特征短语结果 新_语言类::读取正式特征短语(稳定编码 宿主模式, std::string_view 局部角色,
    std::string_view 正文, 新含义原文范围 特征槽, std::stop_token 停止) const try {
    using S = 新特征短语取材状态;
    using M = 表达模式匹配状态;
    if (停止.stop_requested()) return {S::停止};
    if (!有效(宿主模式) || 局部角色.empty() || 特征槽.起始 < 0 || 特征槽.长度 <= 0) return {};
    const std::string 原文(正文);
    if (!严格UTF8字节串有效(原文)
        || 原文.size() > static_cast<std::size_t>((std::numeric_limits<std::int64_t>::max)())) return {};
    const auto 标量数 = [](std::string_view 文面) {
        return static_cast<std::int64_t>(std::ranges::count_if(文面,
            [](unsigned char 字节) { return (字节 & 0xc0u) != 0x80u; }));
    };
    const auto 长度 = 标量数(原文);
    if (特征槽.起始 >= 长度 || 特征槽.长度 > 长度 - 特征槽.起始) return {};
    const auto 依赖 = [&] {
        std::lock_guard 锁(新语言互斥);
        if (!接收正式语言依赖_) throw std::logic_error("formal language providers unavailable");
        return *接收正式语言依赖_;
    }();
    const auto 核模式 = [](const 新语言表达模式结果& 读) {
        if (读.状态 == 知识状态::工程未完成 || 读.状态 == 知识状态::额度不足) throw 采用状态::资源失败;
        if (读.状态 == 知识状态::读取漂移 || 读.状态 == 知识状态::引用不可读
            || 读.状态 == 知识状态::未找到) throw 采用状态::前提已变化;
        if (读.状态 != 知识状态::已完成 || !读.信息 || 读.完整保护.empty())
            throw std::logic_error("formal feature phrase pattern evidence unavailable");
    };
    const auto 宿主 = 获取表达模式(宿主模式,*依赖.词);
    核模式(宿主);
    const auto& 约束组 = 宿主.信息->定义.短语约束组;
    const auto 约束 = std::ranges::find(约束组,局部角色,&新特征短语槽约束::局部角色);
    if (约束 == 约束组.end()) return {};
    const auto 短语 = 获取表达模式(约束->描述模式,*依赖.词);
    核模式(短语);
    auto 槽词 = 截取已校验UTF8标量范围(原文,特征槽.起始,特征槽.起始+特征槽.长度);
    auto 来源起始 = 特征槽.起始;
    auto 匹配 = 匹配正式表达模式(槽词,*短语.信息,false,停止);

    新正式特征短语结果 结果{S::未匹配,{约束->描述模式}};
    合并采用保护(结果.完整保护,宿主.完整保护);
    合并采用保护(结果.完整保护,短语.完整保护);
    if (匹配.状态 == M::已完成 && 匹配.候选组.empty()) {
        using W = 新词条保护状态;
        const auto 词 = 依赖.词->按规范化词面查询保护(宿主.信息->语言节点,
            严格UTF8字节精确规范化合同节点,槽词);
        if (词.状态 == W::资源失败) return {S::资源失败};
        if (词.状态 == W::前提已变化) return {S::前提已变化};
        if (词.完整保护.empty()) throw std::logic_error("formal compound word evidence unavailable");
        合并采用保护(结果.完整保护,词.完整保护);
        if (词.状态 != W::未找到) {
            if (词.状态 != W::已读取 || !词.信息)
                throw std::logic_error("formal compound word identity unavailable");
            const auto 词义 = 读取特征短语词义(词.信息->节点,*依赖.词);
            if (词义.状态 == 知识状态::工程未完成 || 词义.状态 == 知识状态::额度不足) return {S::资源失败};
            if (词义.状态 == 知识状态::读取漂移 || 词义.状态 == 知识状态::引用不可读) return {S::前提已变化};
            if (词义.状态 != 知识状态::已完成 || 词义.完整保护.empty())
                throw std::logic_error("formal feature word definition evidence unavailable");
            合并采用保护(结果.完整保护,词义.完整保护);
            const auto 同描述 = [&](const auto& 项) { return 项.声明.描述模式 == 约束->描述模式; };
            const auto 候选数 = std::ranges::count_if(词义.信息组,同描述);
            if (候选数 > 1) 结果.状态 = S::多义;
            if (候选数 == 1) {
                const auto& 项 = *std::ranges::find_if(词义.信息组,同描述);
                const auto& 范围 = 项.声明.定义短语范围;
                槽词 = 截取已校验UTF8标量范围(项.定义原文,范围.起始,范围.起始+范围.长度);
                来源起始 = 范围.起始;
                匹配 = 匹配正式表达模式(槽词,*短语.信息,false,停止);
                if (匹配.状态 == M::已完成 && 匹配.候选组.size() != 1)
                    throw std::logic_error("adopted feature word definition no longer matches its formal description");
                结果.角色.词义定义 = 项.节点;
                结果.整词原文范围 = 特征槽;
                结果.定义来源 = 项.声明.定义来源;
            }
        }
    }
    if (匹配.状态 == M::停止) return {S::停止};
    if (匹配.状态 == M::额度不足) return {S::资源失败};
    if (匹配.状态 != M::已完成) throw std::logic_error("formal feature phrase matching failed");
    if (匹配.候选组.size() > 1) 结果.状态 = S::多义;
    if (匹配.候选组.size() == 1) {
        const auto& 出现 = 匹配.候选组.front().出现组;
        if (出现.size() != 2 || 出现.front().模式项 != 0 || 出现.back().模式项 != 2
            || 出现.front().字节起点 != 0 || 出现.front().字节长度 >= 出现.back().字节起点
            || 出现.back().字节起点 + 出现.back().字节长度 != 槽词.size())
            throw std::logic_error("formal feature phrase ranges do not cover the feature slot");
        const auto 限定词 = 槽词.substr(0,出现.front().字节长度);
        const auto 连接词 = 槽词.substr(出现.front().字节长度,出现.back().字节起点-出现.front().字节长度);
        const auto 中心词 = 槽词.substr(出现.back().字节起点);
        if (连接词 != 短语.信息->定义.组成项组.at(1).词面)
            throw std::logic_error("formal feature phrase connector differs");
        const auto 限定长度 = 标量数(限定词);
        const auto 连接长度 = 标量数(连接词);
        const std::array 范围组{
            新含义原文范围{来源起始,限定长度},
            新含义原文范围{来源起始+限定长度,连接长度},
            新含义原文范围{来源起始+限定长度+连接长度,标量数(中心词)}
        };
        if (结果.角色.词义定义) 结果.定义范围组 = 范围组;
        else 结果.原文范围组 = 范围组;

        std::set<稳定编码> 限定组, 中心组;
        const auto 读名称 = [&](const std::string& 词) {
            return 读取接收词面名称(宿主.信息->语言节点,词,*依赖.词,*依赖.名称,结果.完整保护,true);
        };
        for (const auto& 项 : 读名称(限定词)) {
            const auto* 名称 = std::get_if<概念名称关系信息>(&项);
            if (!名称) continue;
            const auto 状态 = 核验接收抽象类属(名称->概念节点,*依赖.存在概念,结果.完整保护);
            if (状态 == 采用状态::资源失败 || 状态 == 采用状态::前提已变化) throw 状态;
            if (状态 == 采用状态::已采用) 限定组.insert(名称->概念节点);
        }
        using T = 特征概念规则状态;
        for (const auto& 项 : 读名称(中心词)) {
            const auto* 名称 = std::get_if<概念名称关系信息>(&项);
            if (!名称) continue;
            const auto 类型 = 依赖.特征->读取正式特征类型保护(名称->概念节点);
            if (类型.状态 == T::资源失败) return {S::资源失败};
            if (类型.状态 == T::前提已变化) return {S::前提已变化};
            if (类型.状态 == T::规则不支持 || 类型.状态 == T::值不存在 || 类型.状态 == T::材料类型不相容) continue;
            if (类型.状态 != T::已完成 || !类型.信息 || 类型.保护.empty())
                throw std::logic_error("formal feature phrase type evidence unavailable");
            合并采用保护(结果.完整保护,类型.保护);
            中心组.insert(名称->概念节点);
        }
        if (限定组.size() == 1) 结果.角色.限定存在概念 = *限定组.begin();
        if (中心组.size() == 1) 结果.角色.中心特征类型 = *中心组.begin();
        if (限定组.size() > 1 || 中心组.size() > 1) 结果.状态 = S::多义;
        else if (结果.角色.限定存在概念 && 结果.角色.中心特征类型) 结果.状态 = S::已读取;
        else 结果.状态 = S::材料未决;
    }
    if (停止.stop_requested()) return {S::停止};
    using B = 基础节点组追加状态;
    const auto 复核 = 全局基础数据集.核验联合节点预期(结果.完整保护);
    if (复核 == B::资源失败) return {S::资源失败};
    if (复核 == B::预期不符 || 复核 == B::节点不存在 || 复核 == B::引用不存在) return {S::前提已变化};
    if (复核 != B::已完成) throw std::logic_error("formal feature phrase combined evidence invalid");
    return 结果;
} catch (采用状态 状态) {
    if (状态 == 采用状态::资源失败) return {新特征短语取材状态::资源失败};
    if (状态 == 采用状态::前提已变化) return {新特征短语取材状态::前提已变化};
    throw;
} catch (const std::bad_alloc&) {
    return {新特征短语取材状态::资源失败};
} catch (const std::length_error&) {
    return {新特征短语取材状态::资源失败};
}

namespace {
采用状态 核场景特征短语读据(const 新正式特征短语结果& 取材, 稳定编码 所求类型,
    std::vector<基础联合节点快照>& 保护) {
    using S = 新特征短语取材状态;
    switch (取材.状态) {
    case S::已读取: case S::材料未决: case S::未匹配:
        if (取材.状态 != S::未匹配 && 取材.角色.中心特征类型 != 所求类型) return 采用状态::输入拒绝;
        合并采用保护(保护,取材.完整保护);
        return 采用状态::已采用;
    case S::多义: case S::输入拒绝: return 采用状态::输入拒绝;
    case S::前提已变化: return 采用状态::前提已变化;
    case S::资源失败: return 采用状态::资源失败;
    case S::停止: break;
    }
    throw std::logic_error("unexpected stop in scene feature phrase read");
}
}

新接收指代调用结果<新接收人项填问材料> 新_语言类::读取接收人项填问材料(
    稳定编码 语言, 稳定编码 查询词条, std::string_view 类属词面) const {
    using S = 新接收指代调用状态;
    using N = 概念名称关系查询状态;
    try {
        if (!有效(语言) || !有效(查询词条) || 类属词面.empty()) return {S::输入拒绝};
        const auto 依赖 = [&] {
            std::lock_guard 锁(新语言互斥);
            return 接收正式语言依赖_;
        }();
        if (!依赖 || !有效(依赖->人类存在概念)) return {S::目标保护未装配};
        auto 指代名称 = 依赖->名称->读取词条名称候选保护(查询词条);
        if (指代名称.状态 == N::资源失败 || 指代名称.状态 == N::读取未完成 || 指代名称.状态 == N::工程未完成)
            return {S::资源失败};
        if (指代名称.状态 == N::依赖已变化 || 指代名称.状态 == N::读取漂移) return {S::前提已变化};
        if (指代名称.状态 == N::未找到) return {S::未找到};
        if (指代名称.状态 != N::已找到 || 指代名称.完整保护.empty())
            throw std::logic_error("restricted identity word evidence invalid");

        std::set<稳定编码> 指代定义;
        for (const auto& 名称 : 指代名称.候选组) {
            const auto* 指代 = std::get_if<指代名称关系信息>(&名称);
            if (指代 && 指代->词条.节点 == 查询词条 && 指代->语言.节点 == 语言
                && 指代->概念.定义.规则 == 指代声明规则::受限身份变量)
                指代定义.insert(指代->概念.节点);
        }
        if (指代定义.size() != 1) return {S::材料未就绪};
        auto 保护 = std::move(指代名称.完整保护);
        const auto 人类 = 依赖->人类存在概念;
        const auto 根状态 = 核验接收抽象类属(人类,*依赖->存在概念,保护);
        if (根状态 == 采用状态::资源失败) return {S::资源失败};
        if (根状态 == 采用状态::前提已变化) return {S::前提已变化};
        if (根状态 != 采用状态::已采用)
            throw std::logic_error("restricted identity human concept evidence invalid");

        const auto 类属名称 = 读取接收词面名称(语言,std::string(类属词面),*依赖->词,*依赖->名称,保护);
        std::set<稳定编码> 已看, 可采用;
        for (const auto& 名称 : 类属名称) {
            const auto* 关系 = std::get_if<概念名称关系信息>(&名称);
            if (!关系 || !已看.insert(关系->概念节点).second) continue;
            const auto C = 关系->概念节点;
            const auto 状态 = C == 人类 ? 根状态 : 核验接收抽象类属(C,*依赖->存在概念,保护);
            if (状态 == 采用状态::资源失败) return {S::资源失败};
            if (状态 == 采用状态::前提已变化) return {S::前提已变化};
            if (状态 == 采用状态::已采用 && 接收概念符合类属限制(*依赖->存在概念,C,人类,保护))
                可采用.insert(C);
        }
        if (可采用.size() != 1) return {S::材料未就绪};
        return {S::已完成,新接收人项填问材料{*可采用.begin(),*指代定义.begin(),std::move(保护)}};
    } catch (采用状态 状态) {
        if (状态 == 采用状态::资源失败) return {S::资源失败};
        if (状态 == 采用状态::前提已变化) return {S::前提已变化};
        throw;
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
}

新语言含义采用状态 新_语言类::核验接收场景调整复合含义(const 新接收统一含义& 采用,
    const 新正式消息角色材料& 角色, std::vector<基础联合节点快照>& 保护, bool 首次采用) const {
    const auto 依赖 = [&] {
        std::lock_guard 锁(新语言互斥);
        if (!接收正式语言依赖_) throw std::logic_error("formal language providers unavailable");
        return *接收正式语言依赖_;
    }();
    const auto 来源状态 = 核验接收正式语言来源(采用,角色,*依赖.世界,保护);
    if (来源状态 != 采用状态::已采用) return 来源状态;
    const auto 端 = 解码接收场景调整需求网(采用);
    if (!端 || !角色.内部交互场景 || 采用.说话者 == 采用.受话者
        || 采用.来源.原文终点 > static_cast<std::uint64_t>((std::numeric_limits<std::int64_t>::max)()))
        return 采用状态::输入拒绝;
    const 新含义原文范围 全文{0,static_cast<std::int64_t>(采用.来源.原文终点)};
    const auto 前段 = 取接收场景子句范围(*端->自述);
    const auto 后段 = 取接收场景子句范围(*端->需求);
    if (!前段 || !后段 || 前段->起始 < 全文.起始 || 前段->起始 >= 全文.长度
        || 前段->长度 <= 0 || 前段->长度 > 全文.长度 - 前段->起始
        || 后段->起始 <= 前段->起始 + 前段->长度 || 后段->起始 >= 全文.长度
        || 后段->长度 <= 0 || 后段->长度 > 全文.长度 - 后段->起始) return 采用状态::输入拒绝;
    const auto 前槽 = 取接收场景槽范围<2>(端->自述->原文范围组,*前段,true);
    const auto 后主 = 取接收场景槽范围<1>(端->需求->原文范围组,*后段,true);
    const auto 后槽 = 取接收场景槽范围<2>(端->目标->原文范围组,*后段,false);
    if (!前槽 || !后主 || !后槽) return 采用状态::输入拒绝;

    const auto 读模式 = [&](const 新关系出现& 项, std::string_view 模式名, std::string_view 结构名,
        新语言结构信息种类 种类) -> std::optional<std::pair<新语言表达模式定义,新语言结构概念定义>> {
        if (项.所用知识组.size() != 1) return {};
        const auto 模式 = 获取表达模式(项.所用知识组.front(),*依赖.词);
        if (模式.状态 == 知识状态::工程未完成 || 模式.状态 == 知识状态::额度不足)
            throw 采用状态::资源失败;
        if (模式.状态 == 知识状态::读取漂移) throw 采用状态::前提已变化;
        if (!模式.信息 || 模式.信息->语言节点 != 采用.语言
            || 模式.信息->定义.模式标识 != 模式名 || 模式.信息->定义.实现知识节点) return {};
        const auto 结构 = 获取结构概念(模式.信息->结构概念节点);
        if (结构.状态 == 知识状态::工程未完成 || 结构.状态 == 知识状态::额度不足)
            throw 采用状态::资源失败;
        if (结构.状态 == 知识状态::读取漂移) throw 采用状态::前提已变化;
        if (!结构.信息 || 结构.信息->定义.种子标识 != 结构名 || 结构.信息->定义.种类 != 种类
            || 结构.信息->定义.细目 != 新语言结构目的细目::陈述 || !结构.信息->定义.句型展开) return {};
        if (模式.完整保护.empty() || 结构.完整保护.empty())
            throw std::logic_error("formal scene expression mode protection unavailable");
        合并采用保护(保护,模式.完整保护);
        合并采用保护(保护,结构.完整保护);
        return std::pair{模式.信息->定义,结构.信息->定义};
    };
    using K = 新语言结构信息种类;
    const auto 外 = 读模式(*端->篇章,"篇章文本顺序.半角逗号双子句","SC-篇章-文本顺序",K::复合含义);
    const auto 身份 = 读模式(*端->自述,"身份自述.无句号","SC-入站-第一人称同一指认",K::同一指认);
    const auto 需求 = 读模式(*端->需求,"场景需求.改变容器特征","SC-场景需求-容器缺期望值",K::特征值);
    if (!外 || !身份 || !需求) return 采用状态::输入拒绝;

    const auto& 原文 = 角色.消息.UTF8正文;
    using P = 新语言知识参数角色;
    const auto 外词 = 读取接收正式槽词面(std::array{*前段,*后段},全文,
        std::array{std::string{"P"},std::string{"Q"}},外->second,外->first,原文);
    const auto 前词 = 读取接收正式槽词面(*前槽,*前段,std::array{P::主体,P::目标存在},
        身份->second,身份->first,原文);
    const auto 后词 = 读取接收正式槽词面(std::array{后主->front(),后槽->front(),后槽->back()},*后段,
        std::array{P::主体,P::目标存在,P::特征类型},需求->second,需求->first,原文);
    if (!外词 || !前词 || !后词 || (*前词)[1] != 端->专名 || (*后词)[1] != 端->容器)
        return 采用状态::输入拒绝;
    const auto 是单一描述 = [](std::string_view 词) {
        constexpr std::string_view 分界[]{"。","，","、","；","：","！","？",".",",",";",":","!","?","\r","\n"};
        return !词.empty() && std::ranges::none_of(分界,[&](auto 字) {
            return 词.find(字) != std::string_view::npos;
        });
    };
    constexpr std::string_view 问句词尾[]{"吗","么","呢","吧","嘛"};
    if (!是单一描述(端->专名) || !是单一描述(端->容器) || !是单一描述((*后词)[2])
        || std::ranges::any_of(问句词尾,[&](auto 字){return 端->专名.ends_with(字);}))
        return 采用状态::输入拒绝;

    if (!首次采用) return 采用状态::已采用;
    const auto 名称材料 = [&](const std::string& 词) {
        return 读取接收词面名称(采用.语言,词,*依赖.词,*依赖.名称,保护);
    };
    const auto 是说话者词 = [&](const std::string& 词) {
        const auto 名称 = 名称材料(词);
        const auto* 指代 = 名称.size() == 1 ? std::get_if<指代名称关系信息>(&名称.front()) : nullptr;
        return 指代 && 指代->概念.定义.规则 == 指代声明规则::作用域说话者;
    };
    if (!是说话者词(前词->front()) || !是说话者词(后词->front()))
        return 采用状态::输入拒绝;

    using C = 特征概念规则状态;
    std::optional<待完善特征概念结果> 选中;
    for (const auto& 项 : 名称材料(后词->back())) {
        const auto* 名称 = std::get_if<概念名称关系信息>(&项);
        if (!名称) continue;
        auto 候选 = 依赖.特征概念->按节点读取待完善特征概念(名称->概念节点);
        if (候选.状态 == C::资源失败) return 采用状态::资源失败;
        if (候选.状态 == C::前提已变化) return 采用状态::前提已变化;
        if (候选.状态 == C::值不存在) continue;
        if (候选.状态 != C::已完成 || !候选.信息 || !候选.节点快照)
            throw std::logic_error("scene demand pending feature evidence invalid");
        if (候选.信息->已完善 || !候选.信息->I64声明上位
            || std::ranges::find(候选.信息->名称关系,名称->节点) == 候选.信息->名称关系.end()) continue;
        if (选中) return 采用状态::输入拒绝;
        选中 = std::move(候选);
    }
    if (!选中 || 选中->信息->节点 != 端->特征概念) return 采用状态::输入拒绝;
    合并采用保护(保护,{*选中->节点快照});
    const auto 上位 = 依赖.特征概念->读取特征概念定义保护(*选中->信息->I64声明上位);
    if (上位.状态 == 基础结构操作状态::资源失败) return 采用状态::资源失败;
    if (上位.前提已变化 || 上位.状态 == 基础结构操作状态::节点不存在) return 采用状态::前提已变化;
    if (上位.状态 != 基础结构操作状态::已完成 || !上位.信息 || 上位.预期节点组.empty())
        throw std::logic_error("scene demand parent feature evidence invalid");
    if (上位.信息->定义.材料类型 != 特征概念材料物理类型::I64标量
        || !上位.信息->定义.单位 || !有效(*上位.信息->定义.单位)) return 采用状态::输入拒绝;
    合并采用保护(保护,上位.预期节点组);
    const auto 短语 = 读取正式特征短语(端->需求->所用知识组.front(),"C",原文,后槽->back());
    return 核场景特征短语读据(短语,*选中->信息->I64声明上位,保护);
}

新语言含义采用状态 新_语言类::核验正式场景期望问留档(const 新出站具体表达信息& 记录, bool 首次发表,
    std::vector<基础联合节点快照>& 保护, 基础只读预期& 预期,
    std::optional<新场景期望需求出现>* 需求出现) const {
    if (需求出现) 需求出现->reset();
    const auto 问 = 解码正式场景期望问(记录);
    if (!问) return 采用状态::输入拒绝;
    const auto& 规格 = *记录.整数所求;
    const auto 材料 = [&]() -> std::optional<std::pair<接收正式语言读取依赖,新值陈述信息>> {
        std::lock_guard 锁(新语言互斥);
        if (!接收正式语言依赖_) throw std::logic_error("formal language providers unavailable");
        组织读取现场 读;
        const auto 登记 = 读.字段(组键(组织键::登记根),组织键::场景信息登记);
        const auto 次数 = std::ranges::count(登记,基础字段内容{记录.来源});
        if (次数 == 0) return {};
        组织要求(次数 == 1);
        auto 条目 = 读场景信息(读,记录.来源);
        合并采用保护(保护,读.保护());
        return std::pair{*接收正式语言依赖_,std::move(条目)};
    }();
    if (!材料) return 采用状态::前提已变化;
    const auto& [依赖,条目] = *材料;
    if (!条目.说话者调整需求 || 条目.内容.目标存在 || 条目.内容.特征类型)
        return 采用状态::输入拒绝;
    if (首次发表 && (条目.期望值答复 || 条目.内容.值种类)) return 采用状态::前提已变化;
    const auto& 来源依据 = *条目.说话者调整需求;

    using R = 新接收指代调用状态;
    const auto 角色 = 读取正式消息角色(条目.内容.来源消息,新外设消息方向::接收);
    if (角色.状态 == R::资源失败) return 采用状态::资源失败;
    if (角色.状态 == R::前提已变化 || 角色.状态 == R::未找到 || 角色.状态 == R::材料未就绪
        || 角色.状态 == R::引用失效) return 采用状态::前提已变化;
    组织要求(角色.状态 == R::已完成 && 角色.信息);
    const auto& 原角色 = *角色.信息;
    if (原角色.事实 != 来源依据.原消息角色事实 || 原角色.内部交互场景 != 来源依据.内部交互场景
        || 原角色.消息.场景节点 != 条目.内容.交互场景 || 原角色.说话者 != 条目.内容.说话者
        || 原角色.消息.消息节点 != 条目.内容.来源消息) return 采用状态::前提已变化;
    if (问->所求项.询问者 != 原角色.受话者 || 问->所求项.受询者 != 原角色.说话者
        || 规格.待完善字段 != 来源依据.目标特征概念) return 采用状态::输入拒绝;

    const auto& 原文 = 原角色.消息.UTF8正文;
    const auto 长度 = static_cast<std::uint64_t>(std::ranges::count_if(原文,
        [](unsigned char 字节) { return (字节 & 0xc0u) != 0x80u; }));
    const 新接收认知来源键 原消息键{条目.内容.来源消息,0,长度,{}};
    const auto 原含义 = 读取正式接收统一含义(原消息键);
    if (原含义.状态 == 采用状态::资源失败) return 采用状态::资源失败;
    if (原含义.状态 == 采用状态::前提已变化 || 原含义.状态 == 采用状态::未找到)
        return 采用状态::前提已变化;
    组织要求(原含义.状态 == 采用状态::已采用 && 原含义.信息 && !原含义.完整保护.empty());
    const auto& U = *原含义.信息;
    if (U.节点 != 来源依据.解释定义 || U.来源 != 原消息键 || U.说话者 != 原角色.说话者
        || U.受话者 != 原角色.受话者 || U.原文材料 != 原角色.消息.正文材料节点
        || U.网.所属语言场景 != 条目.内容.来源场景) return 采用状态::前提已变化;
    const auto 原网 = 解码接收场景调整需求网(U);
    if (!原网) return 采用状态::输入拒绝;
    const auto 原需求范围 = 取接收场景子句范围(*原网->需求);
    if (!原需求范围 || 原需求范围->起始 != 条目.内容.原文起点
        || 原需求范围->起始 + 原需求范围->长度 != 条目.内容.原文终点
        || 原网->特征概念 != 来源依据.目标特征概念) return 采用状态::前提已变化;
    const auto 原词槽 = 取接收场景槽范围<2>(原网->目标->原文范围组,*原需求范围,false);
    组织要求(原词槽.has_value());
    const auto& 原特征范围 = 原词槽->back();
    const auto 原特征词 = 截取已校验UTF8标量范围(原文,static_cast<std::uint64_t>(原特征范围.起始),
        static_cast<std::uint64_t>(原特征范围.起始 + 原特征范围.长度));

    const auto 场景 = 依赖.世界->读取出站表达解释场景(记录.来源);
    using S = 新来源子场景状态;
    if (场景.状态 == S::资源失败) return 采用状态::资源失败;
    if (场景.状态 == S::前提已变化 || 场景.状态 == S::未建立) return 采用状态::前提已变化;
    组织要求(场景.状态 == S::已存在 && 场景.绑定);
    if (场景.绑定->场景() != 记录.场景) return 采用状态::输入拒绝;

    const auto 模式节点 = 全局基础数据集.查询节点组完整结构({问->模式});
    using B = 基础结构操作状态;
    if (模式节点.状态 == B::资源失败) return 采用状态::资源失败;
    组织要求(模式节点.状态 == B::已完成 && 模式节点.节点组.size() == 1
        && 模式节点.节点组.front().查询节点 == 问->模式);
    if (!模式节点.节点组.front().快照)
        return 首次发表 ? 采用状态::输入拒绝 : 采用状态::前提已变化;
    组织读取现场 读模式;
    读模式.快照.emplace(问->模式,*模式节点.节点组.front().快照);
    if (!是正式场景期望问模式(读模式,问->模式,true)) return 采用状态::输入拒绝;
    const auto 模式 = 获取表达模式(问->模式,*依赖.词);
    const auto 核知识状态 = [](知识状态 状态, bool 有信息) {
        if (状态 == 知识状态::工程未完成 || 状态 == 知识状态::额度不足) throw 采用状态::资源失败;
        if (状态 == 知识状态::读取漂移 || 状态 == 知识状态::未找到 || 状态 == 知识状态::引用不可读)
            throw 采用状态::前提已变化;
        组织要求(状态 == 知识状态::已完成 && 有信息);
    };
    核知识状态(模式.状态,模式.信息.has_value());
    if (模式.信息->语言节点 != U.语言
        || 模式.信息->定义.模式标识 != 容器特征问模式 || 模式.信息->定义.实现知识节点)
        return 采用状态::输入拒绝;
    const auto 结构 = 获取结构概念(模式.信息->结构概念节点);
    核知识状态(结构.状态,结构.信息.has_value());
    constexpr std::string_view 结构标识 = "SC-场景期望静态取值填项";
    if (结构.信息->定义.种子标识 != 结构标识
        || 结构.信息->定义.种类 != 新语言结构信息种类::特征值
        || 结构.信息->定义.细目 != 新语言结构目的细目::填项问 || !结构.信息->定义.句型展开)
        return 采用状态::输入拒绝;
    组织要求(!模式.完整保护.empty() && !结构.完整保护.empty());
    const 新含义原文范围 全文{0,问->正文标量数};
    const auto 词槽 = 取接收场景槽范围<3>(问->静态叶->原文范围组,全文,false);
    if (!词槽) return 采用状态::输入拒绝;
    using P = 新语言知识参数角色;
    const auto 词面 = 读取接收正式槽词面(*词槽,全文,std::array{P::主体,P::特征类型,P::特征值},
        结构.信息->定义,模式.信息->定义,记录.候选话语原文,P::特征值);
    if (!词面 || 词面->front() != 原网->容器 || 问->目标描述->名称 != 原网->容器
        || (*词面)[1] != 原特征词 || 词面->back() != "多少") return 采用状态::输入拒绝;

    using C = 特征概念规则状态;
    const auto 特征 = 依赖.特征概念->按节点读取待完善特征概念(规格.待完善字段);
    if (特征.状态 == C::资源失败) return 采用状态::资源失败;
    if (特征.状态 == C::前提已变化 || 特征.状态 == C::值不存在) return 采用状态::前提已变化;
    组织要求(特征.状态 == C::已完成 && 特征.信息 && 特征.节点快照);
    if (!特征.信息->I64声明上位 || (首次发表 && 特征.信息->已完善)) return 采用状态::前提已变化;
    if (特征.信息->采用来源 != 规格.规范来源 || 特征.信息->I64声明上位 != 规格.特征类型)
        return 首次发表 ? 采用状态::输入拒绝 : 采用状态::前提已变化;
    const auto 上位 = 依赖.特征概念->读取特征概念定义保护(规格.特征类型);
    if (上位.状态 == B::资源失败) return 采用状态::资源失败;
    if (上位.前提已变化 || 上位.状态 == B::节点不存在) return 采用状态::前提已变化;
    组织要求(上位.状态 == B::已完成 && 上位.信息 && !上位.预期节点组.empty());
    if (上位.信息->定义.材料类型 != 特征概念材料物理类型::I64标量
        || 上位.信息->定义.单位 != 规格.单位)
        return 首次发表 ? 采用状态::输入拒绝 : 采用状态::前提已变化;

    if (首次发表) {
        if (原网->需求->所用知识组.size() != 1) return 采用状态::输入拒绝;
        const auto 原短语 = 读取正式特征短语(原网->需求->所用知识组.front(),"C",原文,原特征范围);
        const auto 原状态 = 核场景特征短语读据(原短语,规格.特征类型,保护);
        if (原状态 != 采用状态::已采用) return 原状态;
        const auto 正文短语 = 读取正式特征短语(问->模式,"C",记录.候选话语原文,(*词槽)[1]);
        const auto 正文状态 = 核场景特征短语读据(正文短语,规格.特征类型,保护);
        if (正文状态 != 采用状态::已采用) return 正文状态;
        if (原短语.状态 != 正文短语.状态 || 原短语.角色 != 正文短语.角色)
            return 采用状态::输入拒绝;

        std::optional<稳定编码> 唯一概念;
        const auto 名称材料 = 读取接收词面名称(U.语言,原特征词,*依赖.词,*依赖.名称,保护);
        for (const auto& 项 : 名称材料) {
            const auto* 名称 = std::get_if<概念名称关系信息>(&项);
            if (!名称) continue;
            const auto 候选 = 依赖.特征概念->按节点读取待完善特征概念(名称->概念节点);
            if (候选.状态 == C::资源失败) return 采用状态::资源失败;
            if (候选.状态 == C::前提已变化) return 采用状态::前提已变化;
            if (候选.状态 == C::值不存在) continue;
            组织要求(候选.状态 == C::已完成 && 候选.信息 && 候选.节点快照);
            合并采用保护(保护,{*候选.节点快照});
            if (候选.信息->已完善 || !候选.信息->I64声明上位
                || std::ranges::find(候选.信息->名称关系,名称->节点) == 候选.信息->名称关系.end()) continue;
            if (唯一概念) return 采用状态::前提已变化;
            唯一概念 = 候选.信息->节点;
        }
        if (唯一概念 != 规格.待完善字段) return 采用状态::前提已变化;
    }

    const auto 附属 = 全局基础数据集.查询节点组完整结构({规格.单位,规格.规范来源});
    if (附属.状态 == B::资源失败) return 采用状态::资源失败;
    if (附属.状态 == B::节点不存在) return 采用状态::前提已变化;
    组织要求(附属.状态 == B::已完成);
    for (const auto 节点 : {规格.单位,规格.规范来源}) {
        const auto 项 = std::ranges::find(附属.节点组,节点,&基础联合节点读取项::查询节点);
        组织要求(项 != 附属.节点组.end()
            && std::ranges::count(附属.节点组,节点,&基础联合节点读取项::查询节点) == 1);
        if (!项->快照) return 采用状态::前提已变化;
        合并采用保护(保护,{*项->快照});
    }
    合并采用保护(保护,原含义.完整保护);
    合并采用保护(保护,读模式.保护());
    合并采用保护(保护,模式.完整保护);
    合并采用保护(保护,结构.完整保护);
    合并采用保护(保护,{*特征.节点快照});
    合并采用保护(保护,上位.预期节点组);
    合入指代只读字段(预期,原角色.证据预期);
    合入指代只读字段(预期,场景.绑定->绑定预期());
    if (需求出现) {
        const auto& 子项 = std::get<新篇章组合>(原网->篇章->内容).有序子项组;
        const auto 位置 = std::ranges::find(子项,原网->需求->编号);
        组织要求(位置 != 子项.end() && std::ranges::count(子项,原网->需求->编号) == 1);
        需求出现->emplace(新场景期望需求出现{
            U.来源,U.节点,*原需求范围,static_cast<std::uint64_t>(位置-子项.begin()),
            原词槽->front(),原词槽->back()});
    }
    return 采用状态::已采用;
}

新场景期望问留档结果 新_语言类::读取正式场景期望问留档(稳定编码 场景或原条目) const {
    using S = 新语言含义采用状态;
    try {
        if (!有效(场景或原条目)) return {S::输入拒绝};
        auto 结果 = [&]() -> 新场景期望问留档结果 {
            std::lock_guard 锁(新语言互斥);
            组织读取现场 读;
            auto 记录 = 读出站(读,场景或原条目);
            if (!记录 || 有效(记录->所用组织知识)) return {S::未找到};
            const auto 另键 = 场景或原条目 == 记录->场景 ? 记录->来源 : 记录->场景;
            const auto 同一记录 = 读出站(读,另键);
            组织要求(同一记录 && 同一记录->节点 == 记录->节点);
            return {S::已采用,std::move(记录),{},读.保护()};
        }();
        if (!结果.信息) return 结果;
        const auto 状态 = 核验正式场景期望问留档(*结果.信息,false,结果.完整保护,结果.只读预期,&结果.需求出现);
        if (状态 != S::已采用) return {状态 == S::输入拒绝 ? S::前提已变化 : 状态};
        组织要求(结果.需求出现.has_value());
        复核接收正式语言保护(结果.完整保护,结果.只读预期);
        return 结果;
    } catch (S 状态) { return {状态}; }
    catch (const std::bad_alloc&) { return {S::资源失败}; }
    catch (const std::length_error&) { return {S::资源失败}; }
}

新正式整数补问答复结果 新_语言类::读取场景期望值答复来源(稳定编码 原条目, 稳定编码 指定答复,
    std::optional<新场景期望值答复来源读据>* 来源读据) const {
    using S = 新正式整数补问答复状态;
    if (来源读据) 来源读据->reset();
    if (!有效(原条目) || !有效(指定答复)) return {S::非本类};

    try {
        const auto 关系 = 关系概念类{}.读取语言问题实际答复关系定义();
        if (关系.状态 == 统一关系状态::资源失败) return {S::资源失败};
        if (关系.状态 == 统一关系状态::前提已变化) return {S::前提已变化};
        if (关系.状态 == 统一关系状态::定义未登记 || 关系.状态 == 统一关系状态::依赖未就绪)
            return {S::正式材料暂不可用};
        组织要求(关系.状态 == 统一关系状态::已读取 && 关系.闭包.size() == 1
            && 有效(关系.闭包.front().身份) && !关系.读据.empty());

        新值陈述信息 条目;
        新正式整数补问答复结果 结果;
        std::vector<基础联合节点快照> 保护;
        {
            std::lock_guard 锁(新语言互斥);
            const auto 根 = 组键(组织键::登记根);
            if (!有效(根)) return {S::正式材料暂不可用};

            组织读取现场 读;
            读.展开值引用 = false;
            const auto 条目数 = std::ranges::count(读.字段(根,组织键::场景信息登记),基础字段内容{原条目});
            const auto 答复数 = std::ranges::count(读.字段(根,组织键::整数答复登记),基础字段内容{指定答复});
            组织要求(条目数 <= 1 && 答复数 <= 1);
            if (条目数 == 0 || 答复数 == 0 || 读.整数(指定答复,组织键::类型) != 0)
                return {S::非本类};

            条目 = 读场景信息(读,原条目);
            if (!条目.说话者调整需求) return {S::非本类};
            const auto 原提问 = 读.引用(指定答复,组织键::答复原提问);
            const auto 出站 = 读出站(读,读.引用(原提问,组织键::场景));
            组织要求(出站 && 出站->节点 == 原提问 && 出站->整数所求);
            if (出站->来源 != 原条目 || 出站->整数所求->场景需求来源 != 原条目)
                return {S::非本类};

            结果 = 读正式整数补问答复(读,*出站,{}, {},关系.闭包.front().身份,指定答复);
            if (结果.状态 != S::已读取) return 结果;
            组织要求(结果.信息 && 结果.信息->答复.答复 == 指定答复
                && 结果.信息->被问信息 == 原条目 && 结果.信息->受询者 == 条目.内容.说话者
                && 结果.信息->内部交互场景 == 条目.说话者调整需求->内部交互场景
                && 结果.信息->规格.待完善字段 == 条目.说话者调整需求->目标特征概念
                && 结果.信息->规格.目标存在 == 条目.内容.目标存在.value_or(稳定编码{}));
            保护 = 读.保护();
        }

        auto 留档 = 读取正式场景期望问留档(原条目);
        if (留档.状态 == 采用状态::资源失败) return {S::资源失败};
        if (留档.状态 == 采用状态::未找到 || 留档.状态 == 采用状态::前提已变化)
            return {S::前提已变化};
        组织要求(留档.状态 == 采用状态::已采用 && 留档.信息 && 留档.需求出现 && !留档.完整保护.empty());

        auto& 材料 = *结果.信息;
        std::optional<新正式发送原提问答复读据> 发送读据;
        const auto 发送 = 读取正式发送原提问(材料.发送,&发送读据);
        using F = 新正式发送原提问状态;
        if (发送.状态 == F::资源失败) return {S::资源失败};
        if (发送.状态 == F::未找到 || 发送.状态 == F::前提已变化)
            return {S::前提已变化};
        组织要求(发送.状态 == F::已完成 && 发送.信息 && 发送读据
            && !发送读据->完整保护.empty() && 有效(发送读据->原问题));

        合并采用保护(保护,关系.读据);
        合并采用保护(保护,留档.完整保护);
        合并采用保护(保护,发送读据->完整保护);
        const auto& 出现 = *留档.需求出现;
        组织要求(出现.全文来源.接收消息节点 == 条目.内容.来源消息
            && 出现.采用含义 == 条目.说话者调整需求->解释定义
            && static_cast<std::uint64_t>(出现.需求范围.起始) == 条目.内容.原文起点
            && static_cast<std::uint64_t>(出现.需求范围.起始+出现.需求范围.长度) == 条目.内容.原文终点);
        组织要求(留档.信息->节点 == 材料.原提问 && 发送.信息->发送M == 材料.发送
            && 发送.信息->原提问.节点 == 材料.原提问 && 发送.信息->原提问.来源 == 原条目
            && 发送.信息->所求项.所求角色 == 新正式所求项角色::场景期望值
            && 发送.信息->所求项.询问者 == 材料.询问者 && 发送.信息->所求项.受询者 == 材料.受询者
            && 发送读据->所求项节点 == 材料.所求项 && 发送读据->内部交互场景 == 材料.内部交互场景);
        using R = 新接收指代调用状态;
        const auto 发方 = 读取正式消息角色(材料.发送,新外设消息方向::发送);
        const auto 收方 = 读取正式消息角色(材料.答复.原消息,新外设消息方向::接收);
        for (const auto 状态 : {发方.状态,收方.状态}) {
            switch (状态) {
            case R::已完成: break;
            case R::资源失败: return {S::资源失败};
            case R::材料未就绪:
            case R::目标保护未装配: return {S::正式材料暂不可用};
            case R::未找到:
            case R::引用失效:
            case R::前提已变化: return {S::前提已变化};
            default: return {S::结构不一致};
            }
        }
        组织要求(发方.信息 && 收方.信息);
        组织要求(核同场景整数答复传输(*发送.信息,*发送读据,*发方.信息,*收方.信息)
            && 收方.信息->消息.UTF8正文 == 材料.答复.原文
            && 收方.信息->消息.正式记录时间.纳秒 == 材料.答复.UTC纳秒);
        合入指代只读字段(材料.有效预期,发方.信息->证据预期);
        合入指代只读字段(材料.有效预期,收方.信息->证据预期);
        合入指代只读字段(材料.有效预期,留档.只读预期);
        复核接收正式语言保护(保护,材料.有效预期);

        if (来源读据) 来源读据->emplace(新场景期望值答复来源读据{
            std::move(条目),std::move(*留档.需求出现),发送读据->原问题,
            发送读据->当前整数答复,std::move(保护)});
        return 结果;
    } catch (const 采用状态& 状态) {
        if (状态 == 采用状态::资源失败) return {S::资源失败};
        if (状态 == 采用状态::前提已变化) return {S::前提已变化};
        return {S::结构不一致};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (const std::logic_error&) { return {S::结构不一致}; }
      catch (const std::bad_variant_access&) { return {S::结构不一致}; }
}

新场景期望问留档结果 新_语言类::建立或取得正式场景期望问留档(稳定编码 场景, 稳定编码 来源,
    const 新关系实例树& 独立读回网, const std::string& 正文, const 新出站整数所求规格& 规格,
    std::span<const 基础联合节点快照> 成文读据) {
    using S = 新语言含义采用状态;
    using B = 基础节点组追加状态;
    std::optional<稳定编码> 本次发表;
    try {
        if (!有效(场景) || !有效(来源) || 场景 == 来源) return {S::输入拒绝};
        try { 核验关系实例树结构(独立读回网); }
        catch (const std::length_error&) { throw; }
        catch (const std::logic_error&) { return {S::输入拒绝}; }
        const 新出站具体表达信息 候选{{},场景,{},来源,独立读回网,正文,{},规格};
        const auto 端 = 解码正式场景期望问(候选);
        if (!端) return {S::输入拒绝};

        const auto 查占用 = [&](组织读取现场& 读) -> std::optional<稳定编码> {
            const auto 从场景 = 读出站(读,场景);
            const auto 从来源 = 读出站(读,来源);
            if (!从场景 && !从来源) return {};
            if (!从场景 || !从来源 || 从场景->节点 != 从来源->节点 || 从场景->场景 != 场景
                || 从场景->来源 != 来源 || 有效(从场景->所用组织知识)) throw S::来源冲突;
            return 从场景->节点;
        };
        const auto 核已有 = [&](稳定编码 原节点) -> 新场景期望问留档结果 {
            auto 已有 = 读取正式场景期望问留档(来源);
            if (已有.状态 == S::未找到) return {S::前提已变化};
            if (已有.状态 != S::已采用) return 已有;
            组织要求(已有.信息 && 已有.信息->节点 == 原节点);
            if (已有.信息->场景 != 场景 || 已有.信息->来源 != 来源 || 已有.信息->关系实例树 != 独立读回网
                || 已有.信息->候选话语原文 != 正文 || 已有.信息->整数所求 != 规格) return {S::来源冲突};
            已有.状态 = S::精确重复;
            return 已有;
        };
        const auto 查当前占用 = [&] {
            std::lock_guard 锁(新语言互斥);
            组织读取现场 读;
            return 查占用(读);
        };
        if (const auto 已有 = 查当前占用()) return 核已有(*已有);

        std::vector<基础联合节点快照> 保护;
        基础只读预期 预期;
        const auto 核首发 = [&] {
            try { return 核验正式场景期望问留档(候选,true,保护,预期); }
            catch (S 状态) { return 状态; }
        };
        const auto 首发状态 = 核首发();
        if (首发状态 != S::已采用) {
            if (首发状态 == S::前提已变化)
                if (const auto 已有 = 查当前占用()) return 核已有(*已有);
            return {首发状态};
        }
        std::optional<稳定编码> 已有节点;
        {
            std::lock_guard 锁(新语言互斥);
            组织读取现场 读;
            已有节点 = 查占用(读);
            if (!已有节点) {
                合并采用保护(保护,{成文读据.begin(),成文读据.end()});
                for (const auto& 快照 : 保护) {
                    const auto [项,新增] = 读.快照.try_emplace(快照.结构.节点.编码,快照);
                    if (!新增 && !同一联合(项->second,快照)) return {S::前提已变化};
                }
                组织写入现场 写;
                const auto 根 = 写.节点(101,0);
                const auto 网 = 写.写(独立读回网);
                写.引用(根,组织键::场景,场景);
                写.引用(根,组织键::来源,来源);
                写.子(根,组织键::关系实例树,网);
                写.请求.新节点组[根].字段组.push_back({组键(组织键::原文),基础值{正文}});
                写.子(根,组织键::整数所求规格,写.写(规格));
                写.请求.追加字段组.push_back({组键(组织键::登记根),组键(组织键::出站登记),基础组内节点引用{根}});
                写.保护(读);
                写.请求.只读预期 = std::move(预期);
                const auto 已写 = 全局基础数据集.原子追加节点组(写.请求);
                if (已写.状态 == B::资源失败) return {S::资源失败};
                if (已写.状态 == B::预期不符 || 已写.状态 == B::节点不存在 || 已写.状态 == B::引用不存在)
                    return {S::前提已变化};
                组织要求(已写.状态 == B::已完成 && 已写.新节点组.size() == 写.请求.新节点组.size());
                本次发表 = 已写.新节点组[根];
            }
        }
        if (已有节点) return 核已有(*已有节点);

        auto 结果 = 读取正式场景期望问留档(来源);
        结果.本次已发表节点 = 本次发表;
        if (结果.状态 == S::未找到) 结果.状态 = S::前提已变化;
        if (结果.状态 == S::已采用) {
            组织要求(结果.信息 && 结果.信息->节点 == 本次发表 && 结果.信息->场景 == 场景
                && 结果.信息->来源 == 来源 && 结果.信息->关系实例树 == 独立读回网
                && 结果.信息->候选话语原文 == 正文 && 结果.信息->整数所求 == 规格);
        }
        return 结果;
    } catch (S 状态) { return {状态,{},本次发表}; }
    catch (const std::bad_alloc&) { return {S::资源失败,{},本次发表}; }
    catch (const std::length_error&) { return {S::资源失败,{},本次发表}; }
}

bool 新_语言类::是场景调整需求复合含义(const 新接收统一含义& 采用) {
    return 解码接收场景调整需求网(采用).has_value();
}

bool 新_语言类::是正式接收统一含义节点(稳定编码 U) const {
    if (!有效(U)) return false;
    std::lock_guard 锁(新语言互斥);
    组织要求(有效(采用键(U键::关系根采用类型)));
    const auto 结果 = 全局基础数据集.查询节点组完整结构({U});
    using S = 基础结构操作状态;
    if (结果.状态 == S::资源失败) throw std::bad_alloc{};
    组织要求(结果.状态 == S::已完成 && 结果.节点组.size() == 1
        && 结果.节点组.front().查询节点 == U && 结果.节点组.front().快照);
    const auto& 字段 = 结果.节点组.front().快照->结构.字段组;
    const auto 类型 = std::ranges::find(字段,节点类型字段,&基础字段关系::字段节点);
    组织要求(std::ranges::count(字段,节点类型字段,&基础字段关系::字段节点) <= 1);
    return 类型 != 字段.end() && 类型->内容 == 基础字段内容{采用键(U键::关系根采用类型)};
}

新接收场景信息保存结果 新_语言类::建立或取得说话者调整需求(
    const 新接收认知来源键& 来源, 稳定编码 U) {
    using S = 新接收场景信息保存状态;
    using R = 新接收指代调用状态;
    try {
        if (!有效(U)) return {S::输入拒绝};
        const auto 采用 = 读取正式接收统一含义(来源);
        if (采用.状态 == 采用状态::资源失败) return {S::资源失败};
        if (采用.状态 == 采用状态::前提已变化) return {S::前提已变化};
        if (采用.状态 != 采用状态::已采用 || !采用.信息 || 采用.信息->节点 != U)
            return {S::输入拒绝};
        const auto& 信息 = *采用.信息;
        const auto 端 = 解码接收场景调整需求网(信息);
        if (!端) return {S::输入拒绝};
        const auto 后段 = 取接收场景子句范围(*端->需求);
        组织要求(后段 && 信息.网.所属语言场景);
        const auto 角色 = 读取正式消息角色(来源.接收消息节点,新外设消息方向::接收);
        if (角色.状态 == R::资源失败) return {S::资源失败};
        if (角色.状态 == R::前提已变化 || 角色.状态 == R::未找到 || 角色.状态 == R::引用失效)
            return {S::前提已变化};
        组织要求(角色.状态 == R::已完成 && 角色.信息);
        const auto& 原 = *角色.信息;
        if (!原.事实 || !原.内部交互场景 || 原.说话者 != 信息.说话者 || 原.受话者 != 信息.受话者
            || 原.消息.正文材料节点 != 信息.原文材料) return {S::前提已变化};

        新接收场景信息 条目;
        条目.种类 = 新接收场景信息种类::需求信息;
        条目.来源消息 = 来源.接收消息节点;
        条目.来源场景 = *信息.网.所属语言场景;
        条目.交互场景 = 原.消息.场景节点;
        条目.说话者 = 信息.说话者;
        条目.主体存在 = 信息.说话者;
        条目.原文起点 = 后段->起始;
        条目.原文终点 = 后段->起始 + 后段->长度;
        条目.时刻 = 原.消息.正式记录时间.纳秒;
        const 新说话者调整需求依据 依据{*原.内部交互场景,*原.事实,U,端->特征概念};
        return 保存接收场景信息(条目,采用.完整保护,&依据,&原.证据预期,true);
    } catch (采用状态 状态) {
        if (状态 == 采用状态::资源失败) return {S::资源失败};
        if (状态 == 采用状态::前提已变化) return {S::前提已变化};
        throw;
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
}

namespace {
采用状态 核验接收准确值叶(const 新_语言类& 语言, 稳定编码 语种, const 接收事实准确值端& 事实,
    const 新正式消息角色材料& 角色, const 新_词类& 词, const 概念_名称关系类& 名称关系,
    const 新_存在类& 存在, const 概念_存在类& 存在概念, const 新_特征类& 特征,
    std::vector<基础联合节点快照>& 保护, bool 真值问=false);
采用状态 核验接收直接组成叶(const 接收直接组成端& 端, const 新语言结构概念定义& 定义,
    const 新语言表达模式信息& 模式, const std::string& 原文, bool 全文,
    const 新正式消息角色材料& 角色, 稳定编码 语种,
    const 新_词类& 词, const 概念_名称关系类& 名称关系, const 新_存在类& 存在,
    const 概念_存在类& 存在概念, const 新_特征类& 特征, std::vector<基础联合节点快照>& 保护,
    bool 首次登记句型) {
    using S = 采用状态;
    using R = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    using W = 新语言表达组成种类;
    const auto& 组成 = 模式.定义.组成项组;
    const auto 仅子句 = 读取双槽陈述是否嵌入(模式.定义);
    if (定义.种类 != (端.量化 ? 新语言结构信息种类::复合含义 : 新语言结构信息种类::特征值) || 定义.细目 != 新语言结构目的细目::陈述
        || !定义.句型展开 || 定义.含义角色组.size() != 2 || 模式.定义.槽位表.size() != 2
        || 模式.定义.映射组.size() != 2 || 模式.可执行语法.size() != 2
        || 模式.定义.适用语法编号组.size() != 模式.可执行语法.size()
        || !仅子句 || *仅子句 == 全文) return S::输入拒绝;

    const auto& 模板 = *定义.句型展开;
    if (模板.根.has_value()==false || 模板.根.value().表达用途 != 新表达用途::陈述
        || 模板.内容项组.size() != (端.否定 || 端.量化 ? 2u : 1u)) return S::输入拒绝;
    const auto 根 = std::ranges::find(模板.内容项组,模板.根.value().内容引用,&新关系出现::编号);
    if (根 == 模板.内容项组.end()) return S::输入拒绝;
    const auto* 叶 = 读取单叶关系陈述(模板,*根);
    const 新模板局部指称* 域槽=nullptr;
    const 新限域变量* 声明变量=nullptr;
    if (端.量化) {
        const auto* 算子=std::get_if<新内容算子>(&根->内容);
        if (!算子 || 算子->种类!=新内容算子种类::量化 || 算子->量化方式!=端.量化 || 端.否定
            || 算子->内容引用组.size()!=1 || 算子->角色组.size()!=2 || !根->角色映射.empty()
            || !算子->共享角色映射.empty() || 算子->态度种类 || 算子->确认范围) return S::输入拒绝;
        for (const auto& 声明 : 算子->角色组) {
            if (声明.名称=="限制域") 域槽=std::get_if<新模板局部指称>(&声明.指称);
            if (声明.名称=="变量") 声明变量=std::get_if<新限域变量>(&声明.指称);
        }
        const auto 子=std::ranges::find(模板.内容项组,算子->内容引用组.front(),&新关系出现::编号);
        if (!域槽 || !声明变量 || 声明变量->绑定算子!=根->编号 || 子==模板.内容项组.end()
            || !std::holds_alternative<新定义关系实例>(子->内容)) return S::输入拒绝;
        叶=&*子;
    }
    if (!叶 || (叶 != &*根) != (端.否定 || 端.量化) || !叶->角色映射.empty()) return S::输入拒绝;
    const auto& 关系 = std::get<新定义关系实例>(叶->内容);
    if (关系.定义 != 端.关系 || 关系.参数组.size() != 2) return S::输入拒绝;
    const std::array 角色类别{R::整体,R::部分};
    std::array<std::string,2> 局部角色;
    for (std::size_t i = 0; i < 局部角色.size(); ++i) {
        const auto& 参数 = 关系.参数组[i];
        const auto* 变量=std::get_if<新限域变量>(&端.参数[i]);
        if (变量) {
            const auto* 引用=std::get_if<新限域变量>(&参数.取值);
            if (!声明变量 || !引用 || *引用!=*声明变量 || 变量->局部编号!=引用->局部编号
                || (有效(引用->限域概念) && 变量->限域概念!=引用->限域概念)) return S::输入拒绝;
        }
        const auto* 局部 = 变量 ? 域槽 : std::get_if<新模板局部指称>(&参数.取值);
        if (!局部 || 参数.逻辑位置 != static_cast<std::int64_t>(i) || 有效(参数.待求单位)) return S::输入拒绝;
        局部角色[i] = 局部->局部角色;
        const auto 声明 = std::ranges::find(定义.含义角色组,局部角色[i],&新语言结构含义角色::局部编号);
        const auto 映射 = std::ranges::find(模式.定义.映射组,局部角色[i],&新语言槽位含义映射::含义角色局部编号);
        if (声明 == 定义.含义角色组.end() || 声明->可选 || 声明->种类 != (变量 ? K::概念引用 : K::领域对象引用)
            || 声明->参数角色 != (变量 ? R::归类概念 : 角色类别[i])
            || 声明->允许类别组 != std::vector{变量 ? C::存在概念 : C::存在}
            || 映射 == 模式.定义.映射组.end()
            || std::ranges::count(模式.定义.映射组,映射->槽位字母,&新语言槽位含义映射::槽位字母) != 1
            || std::ranges::count_if(组成,[&](const auto& 项) {
                return 项.种类 == W::模式槽位 && 项.槽位字母 == 映射->槽位字母;
            }) != 1) return S::输入拒绝;
        const auto 槽 = std::ranges::find(模式.定义.槽位表,映射->槽位字母,&新语言表达模式槽位::字母);
        if (槽 == 模式.定义.槽位表.end() || 槽->可选
            || !std::ranges::any_of(模式.可执行语法,[&](const auto& 规则) {
                const auto* 次数 = std::get_if<新语法角色出现数约束>(&规则);
                return 次数 && 次数->局部角色 == 局部角色[i] && 次数->最少 == 1 && 次数->最多 == 1;
            })) return S::输入拒绝;
    }
    const auto 字面 = 读取接收正式槽词面(端.原文范围,端.本文,局部角色,定义,模式.定义,原文);
    if (!字面) return S::输入拒绝;
    std::vector<统一关系绑定> 已知;
    for (std::size_t i = 0; i < 端.参数.size(); ++i) {
        auto 名称 = 读取接收词面名称(语种,(*字面)[i],词,名称关系,保护);
        std::erase_if(名称,[](const auto& 项) { return !std::holds_alternative<概念名称关系信息>(项); });
        if (const auto* 变量=std::get_if<新限域变量>(&端.参数[i])) {
            const auto 状态=核验接收抽象类属词面(变量->限域概念,名称,存在概念,保护);
            if (状态!=S::已采用) return 状态;
        } else {
            const auto E=std::get<稳定编码>(端.参数[i]);
            if (!核验接收存在词面(E,角色,名称,存在,存在概念,保护)) return S::输入拒绝;
            已知.push_back({static_cast<std::int64_t>(i),E});
        }
    }

    using RS = 统一关系状态;
    using T = 统一关系信息类型;
    using V = 统一关系可见性;
    const 关系概念类 登记;
    const auto 正式 = 登记.读取关系定义(端.关系);
    if (正式.状态 == RS::资源失败) return S::资源失败;
    if (正式.状态 == RS::前提已变化) return S::前提已变化;
    if (正式.状态 == RS::定义未登记) return S::输入拒绝;
    if (正式.状态 != RS::已读取 || 正式.读据.empty())
        throw std::logic_error("formal binary relation definition evidence unavailable");
    if (正式.闭包.size() != 1) return S::输入拒绝;
    const auto& 项 = 正式.闭包.front();
    const auto* 基础 = std::get_if<统一关系基础体>(&项.定义.体);
    if (项.身份 != 端.关系 || 项.输入位 != 0 || 项.输出位 != 1 || !基础
        || *基础 != 统一关系基础体{统一关系选择器::存在直接组成,0,1}
        || 项.定义.角色 != std::vector<统一关系角色规格>{{0,T::存在,V::对外,1,1},{1,T::存在,V::对外,0,-1}}) return S::输入拒绝;
    合并采用保护(保护,正式.读据);
    const 关系处理服务 服务(登记,存在,特征);
    const auto 用 = [&]() -> 统一关系使用结果 {
        if (!首次登记句型 && !端.量化) return 服务.核验含义已知外参(端.关系,已知);
        const auto 句型 = 登记.读取先天句型组(端.关系);
        if (句型.状态 != RS::已读取) return {句型.状态};
        const auto 是陈述 = [](const auto& q) {
            return q.用途 == 新表达用途::陈述 && q.待求角色位.empty() && q.输入角色位 == std::vector<std::int64_t>{0,1};
        };
        if (std::ranges::count_if(句型.句型组,是陈述) != 1) return {RS::结构不一致};
        const auto q = std::ranges::find_if(句型.句型组,是陈述);
        if (端.量化) {
            if (句型.读据.empty() || 已知.size()!=1 || q->关系!=端.关系) return {RS::结构不一致};
            合并采用保护(保护,句型.读据);
            return 服务.核验含义已知外参(端.关系,已知);
        }
        return 服务.核验已登记陈述外参(端.关系,q->身份,已知);
    }();
    if (用.状态 == RS::资源失败) return S::资源失败;
    if (用.状态 == RS::前提已变化) return S::前提已变化;
    if (用.状态 == RS::结构不一致 || 用.状态 == RS::定义冲突)
        throw std::logic_error("formal binary relation endpoint evidence invalid");
    if (用.状态 != RS::已读取) return S::输入拒绝;
    if (!用.使用 || 用.正式读据.empty())
        throw std::logic_error("formal binary relation endpoint protection missing");
    合并采用保护(保护,用.正式读据);
    return S::已采用;
}

// 建立与独读共用同一结构关系及陈述方向。保护定义和句型后才可提交新角色。
采用状态 读取内部场景归属句型(const 关系概念类& 登记,稳定编码& 关系身份,稳定编码& 句型身份,
    std::vector<基础联合节点快照>& 保护) {
    using R=统一关系状态;
    const auto 定义=登记.按底册编号读取关系定义("B014-1");
    if (定义.状态==R::资源失败) return 采用状态::资源失败;
    if (定义.状态==R::前提已变化) return 采用状态::前提已变化;
    if (定义.状态!=R::已读取 || 定义.闭包.size()!=1 || 定义.读据.empty()) return 采用状态::输入拒绝;
    const auto 归属=定义.闭包.front().身份;
    const auto 型=登记.读取先天句型组(归属);
    if (型.状态==R::资源失败) return 采用状态::资源失败;
    if (型.状态==R::前提已变化) return 采用状态::前提已变化;
    if (型.状态!=R::已读取 || 型.读据.empty()) return 采用状态::输入拒绝;
    const 先天关系句型项* 陈述=nullptr;
    for (const auto& t:型.句型组) {
        if (t.用途!=新表达用途::陈述) continue;
        if (陈述 || t.关系!=归属 || t.输入角色位!=std::vector<std::int64_t>{0,1}
            || !t.待求角色位.empty()) return 采用状态::输入拒绝;
        陈述=&t;
    }
    if (!陈述) return 采用状态::输入拒绝;
    合并采用保护(保护,定义.读据);
    合并采用保护(保护,型.读据);
    关系身份=归属;
    句型身份=陈述->身份;
    return 采用状态::已采用;
}
} // namespace

新语言含义采用状态 新_语言类::核验接收结构化陈述(const 新接收统一含义& 采用,
    const 新正式消息角色材料& 角色, std::vector<基础联合节点快照>& 保护,bool 首次登记句型) const {
    const auto 依赖 = [&] {
        std::lock_guard 锁(新语言互斥);
        if (!接收正式语言依赖_) throw std::logic_error("formal language providers unavailable");
        return *接收正式语言依赖_;
    }();
    const auto 来源状态 = 核验接收正式语言来源(采用,角色,*依赖.世界,保护);
    if (来源状态 != 采用状态::已采用) return 来源状态;
    const auto& 来源 = 采用.来源;
    const auto& 原文 = 角色.消息.UTF8正文;
    if (const auto h=读取定量描述(采用)) {
        if (首次登记句型 && h->引入整体()) {
            稳定编码 归属{},句型{};
            const auto 资格=读取内部场景归属句型(关系概念类{},归属,句型,保护);
            if (资格!=采用状态::已采用) return 资格;
        }
        const auto mode=获取表达模式(h->提出.所用知识组.front(),*依赖.词);
        const auto check=[](新语言知识状态 s) {
            using K=新语言知识状态;
            if (s==K::工程未完成 || s==K::额度不足) throw 采用状态::资源失败;
            if (s==K::读取漂移) throw 采用状态::前提已变化;
            if (s!=K::已完成) throw 采用状态::输入拒绝;
        };
        check(mode.状态);
        if (!mode.信息 || mode.信息->语言节点!=采用.语言 || mode.信息->定义.实现知识节点)
            return 采用状态::输入拒绝;
        const auto sc=获取结构概念(mode.信息->结构概念节点);
        check(sc.状态);
        if (!sc.信息 || !sc.信息->定义.有句型子项() || !sc.信息->定义.句型展开) return 采用状态::输入拒绝;
        const auto& def=sc.信息->定义;
        const auto& g=def;
        if (!def.句型展开->根 || def.句型展开->根->表达用途!=采用.网.根->表达用途
            || (h->引入整体() ? !g.作用域.empty() :
                g.作用域.size()!=1 || g.作用域.front().态度种类!=新态度种类::假设)
            || g.量化!=(h->引入整体() ? 新量化方式::存在 : 新量化方式::全称) || g.根角色.size()!=2
            || g.子项组.size()!=1 || g.子项组.front().基元!="类属"
            || g.子项组.front().局部组!=std::vector<std::string>{"$",g.根角色.front()}
            || 来源.原文起点!=0 || 来源.原文终点>INT64_MAX) return 采用状态::输入拒绝;
        std::array<std::string,2> words;
        if (!核验接收正式槽词面到<std::string>(h->约束.原文范围组,
            {0,static_cast<std::int64_t>(来源.原文终点)},g.根角色,def,mode.信息->定义,原文,words))
            return 采用状态::输入拒绝;
        const auto n=读取显式带单位I64(采用.语言,words.back(),*依赖.词);
        using S=新语言分界工程状态;
        if (n.状态==S::资源失败) return 采用状态::资源失败;
        if (n.状态==S::前提已变化) return 采用状态::前提已变化;
        if (n.状态!=S::已完成 || !n.信息 || n.信息->单位!=h->数量.单位
            || n.信息->值!=std::get<std::int64_t>(h->数量.准确值)
            || 读取离散数量类型(n.信息->单位)!=h->数量.类型) return 采用状态::输入拒绝;
        合并采用保护(保护,n.信息->保护);
        合并采用保护(保护,mode.完整保护);
        合并采用保护(保护,sc.完整保护);
        auto names=读取接收词面名称(采用.语言,words.front(),*依赖.词,*依赖.名称,保护);
        std::erase_if(names,[](const auto& item){return !std::holds_alternative<概念名称关系信息>(item);});
        const auto selection=读取单次词义(来源.接收消息节点,采用.原文材料);
        if (selection.状态==S::资源失败) return 采用状态::资源失败;
        if (selection.状态==S::前提已变化) return 采用状态::前提已变化;
        if (selection.信息) {
            const auto& sel=*selection.信息;
            const auto& pos=h->归类.原文范围组.front();
            if (sel.概念!=h->类别 || sel.模式!=mode.信息->节点 || pos.起始<0 || pos.长度<=0
                || sel.位置.起始标量!=static_cast<std::uint64_t>(pos.起始)
                || sel.位置.结束标量!=static_cast<std::uint64_t>(pos.起始+pos.长度)
                || !std::ranges::any_of(names,[&](const auto& row){
                    const auto& n=std::get<概念名称关系信息>(row);
                    return n.概念节点==sel.概念 && n.词条节点==sel.词条;
                })) return 采用状态::输入拒绝;
            合并采用保护(保护,sel.保护);
            // 只确认假设的所指。构造所需概念定义仍由抽象实例化另核。
            return 采用状态::已采用;
        }
        if (selection.状态!=S::未找到) return 采用状态::输入拒绝;
        return 核验接收抽象类属词面(h->类别,names,*依赖.存在概念,保护);
    }
    if (const auto* R=读取原文关系描述(采用)) {
        const auto& root=采用.网.内容项组.front();
        const auto mode=获取表达模式(root.所用知识组.front(),*依赖.词);
        const auto 核知识=[](新语言知识状态 s) {
            using K=新语言知识状态;
            if (s==K::工程未完成 || s==K::额度不足) throw 采用状态::资源失败;
            if (s==K::读取漂移) throw 采用状态::前提已变化;
            if (s!=K::已完成) throw 采用状态::输入拒绝;
        };
        核知识(mode.状态);
        if (!mode.信息 || mode.信息->语言节点!=采用.语言 || mode.信息->定义.实现知识节点) return 采用状态::输入拒绝;
        const auto sc=获取结构概念(mode.信息->结构概念节点);
        核知识(sc.状态);
        if (!sc.信息 || !sc.信息->定义.句型展开) return 采用状态::输入拒绝;
        const auto& def=sc.信息->定义;
        const auto& t=*def.句型展开;
        if (t.内容项组.size()!=1 || t.根!=采用.网.根 || def.细目!=新语言结构目的细目::陈述
            || def.含义角色组.size()!=R->参数组.size()) return 采用状态::输入拒绝;
        const auto* leaf=std::get_if<新定义关系实例>(&t.内容项组.front().内容);
        if (!leaf || leaf->定义!=R->定义 || leaf->参数组.size()!=R->参数组.size()) return 采用状态::输入拒绝;
        std::vector<std::string> slots,words(R->参数组.size());
        std::vector<std::int64_t> input;
        for (std::size_t i=0;i<words.size();++i) {
            const auto& p=leaf->参数组[i];
            const auto* local=std::get_if<新模板局部指称>(&p.取值);
            if (!local || p.逻辑位置!=R->参数组[i].逻辑位置) return 采用状态::输入拒绝;
            const auto slot=std::ranges::find(def.含义角色组,local->局部角色,&新语言结构含义角色::局部编号);
            if (slot==def.含义角色组.end() || slot->可选 || slot->种类!=新语言知识角色种类::领域对象引用
                || slot->允许类别组!=std::vector{新语言知识角色类别::正式信息节点}) return 采用状态::输入拒绝;
            slots.push_back(local->局部角色);
            input.push_back(p.逻辑位置);
        }
        if (来源.原文起点!=0 || 来源.原文终点>INT64_MAX || !核验接收正式槽词面到<std::string>(
            root.原文范围组,{0,static_cast<std::int64_t>(来源.原文终点)},slots,def,mode.信息->定义,原文,words))
            return 采用状态::输入拒绝;
        for (std::size_t i=0;i<words.size();++i)
            if (words[i]!=std::get<新名称描述指称>(R->参数组[i].取值).名称) return 采用状态::输入拒绝;
        const auto definition=关系概念类{}.读取关系定义(R->定义);
        if (definition.状态==统一关系状态::资源失败) return 采用状态::资源失败;
        if (definition.状态==统一关系状态::前提已变化) return 采用状态::前提已变化;
        const auto desc=std::ranges::find(definition.闭包,R->定义,&统一关系定义项::身份);
        if (definition.状态!=统一关系状态::已读取 || definition.读据.empty() || desc==definition.闭包.end()
            || !std::holds_alternative<统一关系声明体>(desc->定义.体)
            || !std::ranges::all_of(desc->定义.角色,[](const auto& r) {
                return r.类型==统一关系信息类型::声明材料 && !r.声明类型.empty();
            })) return 采用状态::输入拒绝;
        合并采用保护(保护,definition.读据);
        const auto schema=关系概念类{}.读取先天句型组(R->定义);
        if (schema.状态==统一关系状态::资源失败) return 采用状态::资源失败;
        if (schema.状态==统一关系状态::前提已变化) return 采用状态::前提已变化;
        if (schema.状态!=统一关系状态::已读取 || schema.读据.empty() || std::ranges::count_if(schema.句型组,
            [&](const auto& s){return s.用途==新表达用途::陈述 && s.输入角色位==input && s.待求角色位.empty();})!=1)
            return 采用状态::输入拒绝;
        合并采用保护(保护,mode.完整保护);
        合并采用保护(保护,sc.完整保护);
        合并采用保护(保护,schema.读据);
        return 采用状态::已采用;
    }
    if (const auto 称名 = 解码方向称名(采用)) {
        if (依赖.词->读取已装配名称挂接类型() != 称名->挂接类型) return 采用状态::输入拒绝;
        const auto 核知识 = [](新语言知识状态 状态) {
            using K = 新语言知识状态;
            if (状态 == K::工程未完成 || 状态 == K::额度不足) throw 采用状态::资源失败;
            if (状态 == K::读取漂移) throw 采用状态::前提已变化;
            if (状态 == K::内部不一致 || 状态 == K::尚未初始化)
                throw std::logic_error("direction naming knowledge invalid");
            return 状态 == K::已完成;
        };
        const auto 模式 = 获取表达模式(称名->模式,*依赖.词);
        if (!核知识(模式.状态) || !模式.信息 || 模式.信息->语言节点 != 采用.语言
            || 模式.信息->定义.实现知识节点) return 采用状态::输入拒绝;
        const auto 结构 = 获取结构概念(模式.信息->结构概念节点);
        if (!核知识(结构.状态) || !结构.信息) return 采用状态::输入拒绝;
        const auto 槽 = 取方向称名模板角色(结构.信息->定义,称名->挂接类型);
        // 方向来自陈述本身的正式模式。普通称名和比较例证均不隐含名称方向。
        if (槽 && !称名->例证) {
            const auto& g=结构.信息->定义;
            if (有效(g.常量类型)!=称名->明示方向.has_value()) return 采用状态::输入拒绝;
            if (const auto& 值=称名->明示方向) {
                if (g.常量组.size()!=1 || *值!=新类型化表达值{g.常量类型,{},g.常量组.front()})
                    return 采用状态::输入拒绝;
                const auto 参数=依赖.存在概念->读取方向名称参数概念保护();
                using P=正式结构操作状态;
                if (参数.状态==P::前提已变化) return 采用状态::前提已变化;
                if (参数.状态!=P::已读取 || !参数.信息 || 参数.完整保护组.empty())
                    throw std::logic_error("direction statement parameter unavailable");
                const auto* 定义=std::get_if<信息结构概念定义>(&参数.信息->定义);
                if (!定义 || 定义->新增项组.size()!=1 || 定义->新增项组.front().特征类型!=值->类型)
                    return 采用状态::输入拒绝;
                合并采用保护(保护,参数.完整保护组);
            }
        }
        const auto 数=称名->例证 ? 4u : 2u;
        if (!槽 || 结构.信息->定义.含义角色组.size()!=数
            || 模式.信息->定义.槽位表.size()!=数 || 模式.信息->定义.映射组.size()!=数
            || std::ranges::any_of(模式.信息->定义.槽位表,&新语言表达模式槽位::可选))
            return 采用状态::输入拒绝;
        std::optional<std::array<std::string,2>> 词面;
        if (称名->例证) {
            const auto& 例=*称名->例证;
            const auto* g=结构.信息->定义.有句型子项() ? &结构.信息->定义 : nullptr;
            if (!g || g->子项组.size()!=2 || g->子项组.back().基元!="并列"
                || g->子项组.back().局部组.size()!=2) return 采用状态::输入拒绝;
            const auto& 例槽=g->子项组.back().局部组;
            const auto 全=读取接收正式槽词面(
                std::array{称名->范围[0],称名->范围[1],例.子句[0],例.子句[1]},称名->全文,
                std::array{槽->front(),槽->back(),例槽.front(),例槽.back()},
                结构.信息->定义,模式.信息->定义,原文);
            if (!全) return 采用状态::输入拒绝;
            词面=std::array{(*全)[0],(*全)[1]};
            for (std::size_t i=0;i<2;++i) {
                const auto 叶=std::ranges::find(采用.网.内容项组,例.子项[i],&新关系出现::编号);
                if (叶==采用.网.内容项组.end()) return 采用状态::输入拒绝;
                const auto 端=解码接收准确值叶(*叶,例.子句[i],true);
                if (!端) return 采用状态::输入拒绝;
                const auto 状态=核验接收准确值叶(*this,采用.语言,*端,角色,*依赖.词,*依赖.名称,
                    *依赖.存在,*依赖.存在概念,*依赖.特征,保护);
                if (状态!=采用状态::已采用) return 状态;
            }
            using B=基础结构操作状态;
            const auto 规则=依赖.世界->按基础类型读取语言比较保护(例.类型);
            if (规则.前提已变化) return 采用状态::前提已变化;
            if (规则.状态==B::资源失败) return 采用状态::资源失败;
            if (规则.状态==B::节点不存在) return 采用状态::输入拒绝;
            if (规则.状态!=B::已完成 || !规则.信息 || 规则.预期节点组.empty())
                throw std::logic_error("direction example rule unavailable");
            if (规则.信息->节点!=称名->比较.节点) return 采用状态::输入拒绝;
            合并采用保护(保护,规则.预期节点组);
            using S=新特征比较状态;
            const auto 比=依赖.特征->按概念比较特征值(例.类型,例.值[0],例.值[1]);
            if (比.状态==S::资源失败) return 采用状态::资源失败;
            if (比.状态==S::前提已变化) return 采用状态::前提已变化;
            if (比.状态==S::结构不一致) throw std::logic_error("direction example comparison invalid");
            if (比.状态!=S::已完成 || 比.材料!=新特征比较材料::双准确值
                || 比.数值类型!=新特征比较数值类型::有向差值 || !比.比较值)
                return 采用状态::输入拒绝;
        } else {
            词面=读取接收正式槽词面(称名->范围,称名->全文,*槽,
                结构.信息->定义,模式.信息->定义,原文);
            if (!词面) return 采用状态::输入拒绝;
        }
        if (模式.完整保护.empty() || 结构.完整保护.empty())
            throw std::logic_error("direction naming knowledge evidence unavailable");
        合并采用保护(保护,模式.完整保护);
        合并采用保护(保护,结构.完整保护);
        const std::array 端点{称名->名称,称名->比较};
        for (std::size_t i = 0; i < 端点.size(); ++i) {
            const auto 读 = 读取方向称名指称(i == 0,采用.语言,(*词面)[i],*依赖.词,
                *依赖.存在概念,*依赖.名称,*依赖.特征,*依赖.世界);
            using S = 方向称名取材状态;
            if (读.状态 == S::资源失败) return 采用状态::资源失败;
            if (读.状态 == S::前提变化) return 采用状态::前提已变化;
            if (读.状态 != S::已读取 || 读.指称 != 端点[i]) return 采用状态::输入拒绝;
            合并采用保护(保护,读.保护);
        }
        return 采用状态::已采用;
    }
    if (const auto 目标 = 解码接收需求网(采用); 目标 && 目标->方向) {
        const auto& 网 = 采用.网;
        const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
        const auto& 态度 = std::get<新内容算子>(根->内容);
        const auto 子 = std::ranges::find(网.内容项组,态度.内容引用组.front(),&新关系出现::编号);
        if (根->所用知识组.size() != 1 || 子->所用知识组 != 根->所用知识组
            || 根->原文范围组.size() != 1 || 子->原文范围组.size() != 2) return 采用状态::输入拒绝;

        const auto 模式 = 获取表达模式(根->所用知识组.front(),*依赖.词);
        using K = 知识状态;
        if (模式.状态 == K::工程未完成 || 模式.状态 == K::额度不足) return 采用状态::资源失败;
        if (模式.状态 == K::读取漂移) return 采用状态::前提已变化;
        if (!模式.信息 || 模式.信息->语言节点 != 采用.语言 || 模式.信息->定义.实现知识节点)
            return 采用状态::输入拒绝;
        const auto 结构 = 获取结构概念(模式.信息->结构概念节点);
        if (结构.状态 == K::工程未完成 || 结构.状态 == K::额度不足) return 采用状态::资源失败;
        if (结构.状态 == K::读取漂移) return 采用状态::前提已变化;
        if (!结构.信息) return 采用状态::输入拒绝;
        const auto& 定义 = 结构.信息->定义;
        if (定义.种类 != 新语言结构信息种类::需求 || 定义.细目 != 新语言结构目的细目::陈述
            || 定义.含义角色组.size() != 3 || !定义.句型展开) return 采用状态::输入拒绝;
        const auto& 模板 = *定义.句型展开;
        if (模板.根.has_value()==false || 模板.根.value().表达用途 != 新表达用途::陈述
            || 模板.内容项组.size() != 2) return 采用状态::输入拒绝;
        const auto 模板根 = std::ranges::find(模板.内容项组,模板.根.value().内容引用,&新关系出现::编号);
        if (模板根 == 模板.内容项组.end()) return 采用状态::输入拒绝;
        const auto* 模板态度 = std::get_if<新内容算子>(&模板根->内容);
        if (!模板态度 || 模板态度->态度种类 != 新态度种类::需要 || 模板态度->内容引用组.size() != 1
            || 模板态度->角色组.size() != 1 || 模板态度->角色组.front().名称 != "持有者")
            return 采用状态::输入拒绝;
        const auto 模板子 = std::ranges::find(模板.内容项组,模板态度->内容引用组.front(),&新关系出现::编号);
        if (模板子 == 模板.内容项组.end() || 读取需求事件方向(*模板子) != 目标->方向)
            return 采用状态::输入拒绝;

        using R = 新语言知识参数角色;
        using C = 新语言知识角色类别;
        using S = 新语言知识角色种类;
        const auto 核模板角色 = [&](const 新表达指称& 指称, R 参数, S 种类, C 类别) {
            const auto* 局部 = std::get_if<新模板局部指称>(&指称);
            if (!局部) return false;
            const auto 声明 = std::ranges::find(定义.含义角色组,局部->局部角色,&新语言结构含义角色::局部编号);
            return 声明 != 定义.含义角色组.end() && !声明->可选 && 声明->参数角色 == 参数
                && 声明->种类 == 种类 && 声明->允许类别组 == std::vector{类别};
        };
        const auto& 模板变化 = *std::get<新事件含义单元>(模板子->内容).状态变化;
        const auto 模板类型 = 查找状态变化特征类型模板槽(模板子->角色映射);
        if (模板类型 == 模板子->角色映射.end()
            || !核模板角色(模板态度->角色组.front().指称,R::主体,S::领域对象引用,C::存在)
            || !核模板角色(模板变化.对象,R::目标存在,S::领域对象引用,C::存在)
            || !核模板角色(模板类型->指称,R::特征类型,S::特征类型引用,C::正式特征类型))
            return 采用状态::输入拒绝;

        const auto 全文长度 = static_cast<std::int64_t>(来源.原文终点);
        // 实例化先绑定变化项的类型，再绑定对象。词面核验按持有者、对象、类型取值。
        const std::array 词位{根->原文范围组.front(),子->原文范围组[1],子->原文范围组[0]};
        if (!std::ranges::all_of(词位,[全文长度](const 新含义原文范围& 范围) {
            return 范围.起始 >= 0 && 范围.起始 <= 全文长度 && 范围.长度 > 0 && 范围.长度 <= 全文长度 - 范围.起始;
        })) return 采用状态::输入拒绝;
        const auto 词面 = 读取接收正式槽词面(词位,新含义原文范围{0,全文长度},
            std::array{R::主体,R::目标存在,R::特征类型},定义,模式.信息->定义,原文);
        if (!词面) return 采用状态::输入拒绝;
        合并采用保护(保护,模式.完整保护);
        合并采用保护(保护,结构.完整保护);
        const auto 读名称 = [&](const std::string& 字面) {
            return 读取接收词面名称(采用.语言,字面,*依赖.词,*依赖.名称,保护);
        };
        if (!核验接收存在词面(目标->主体,角色,读名称((*词面)[0]),*依赖.存在,*依赖.存在概念,保护)
            || !核验接收存在词面(目标->E,角色,读名称((*词面)[1]),*依赖.存在,*依赖.存在概念,保护))
            return 采用状态::输入拒绝;
        std::set<稳定编码> 可用类型;
        using T = 特征概念规则状态;
        for (const auto& 候选 : 读名称((*词面)[2])) {
            const auto* 名称 = std::get_if<概念名称关系信息>(&候选);
            if (!名称) continue;
            const auto 类型 = 依赖.特征->读取正式特征类型保护(名称->概念节点);
            if (类型.状态 == T::资源失败) return 采用状态::资源失败;
            if (类型.状态 == T::前提已变化) return 采用状态::前提已变化;
            if (类型.状态 == T::规则不支持 || 类型.状态 == T::值不存在 || 类型.状态 == T::材料类型不相容) continue;
            if (类型.状态 != T::已完成 || !类型.信息 || 类型.保护.empty())
                throw std::logic_error("formal demand direction feature evidence unavailable");
            合并采用保护(保护,类型.保护);
            if (类型.信息->完整域.材料类型 == 特征概念材料物理类型::I64标量)
                可用类型.insert(名称->概念节点);
        }
        return 可用类型.size() == 1 && 可用类型.contains(目标->C)
            ? 采用状态::已采用 : 采用状态::输入拒绝;
    }
    const auto 陈述 = 解码接收语言陈述网(采用);
    if (!陈述) return 采用状态::输入拒绝;
    std::set<std::int64_t> 组合归类项;
    std::set<std::int64_t> 闭合子句归类项;
    std::set<std::int64_t> 句组单项;
    for (const auto& 项 : *陈述) {
        if (const auto* 内联 = std::get_if<接收内联转折否定归类端>(&项.内容)) {
            const auto 前项 = std::ranges::find(*陈述,内联->前项,&接收语言陈述项::编号);
            if (前项 == 陈述->end()) return 采用状态::输入拒绝;
            if (std::holds_alternative<接收归类端>(前项->内容)) 组合归类项.insert(前项->编号);
        }
        std::span<const std::int64_t> 闭合子句;
        if (是普通子句篇章(项)) 闭合子句 = std::get<接收篇章端>(项.内容).子项编号;
        else if (const auto* 条件 = std::get_if<接收条件子句端>(&项.内容)) 闭合子句 = 条件->引用.子项;
        else if (const auto* 条件 = std::get_if<接收条件内联归类端>(&项.内容))
            闭合子句 = std::span{&条件->闭合项编号,1u};
        else if (const auto* 条件 = std::get_if<接收条件内联动作端>(&项.内容))
            闭合子句 = std::span{&条件->闭合项编号,1u};
        for (const auto 编号 : 闭合子句) {
            const auto 子项 = std::ranges::find(*陈述,编号,&接收语言陈述项::编号);
            if (子项 == 陈述->end()) return 采用状态::输入拒绝;
            if (std::holds_alternative<接收归类端>(子项->内容)) 闭合子句归类项.insert(编号);
        }
        if (!是中性句组(项)) continue;
        const auto& 子项组 = std::get<接收篇章端>(项.内容).子项编号;
        if (子项组.size() != 2 || 子项组[0] == 子项组[1]) return 采用状态::输入拒绝;
        for (std::size_t 位置 = 0; 位置 < 子项组.size(); ++位置) {
            const auto 子项 = std::ranges::find(*陈述,子项组[位置],&接收语言陈述项::编号);
            if (子项 == 陈述->end()) return 采用状态::输入拒绝;
            if (std::holds_alternative<接收归类端>(子项->内容)) {
                组合归类项.insert(子项->编号);
                句组单项.insert(子项->编号);
            } else if (std::holds_alternative<接收动作端>(子项->内容)
                || 是普通子句篇章(*子项)
                || 是条件陈述(*子项)
                || std::holds_alternative<接收内联转折否定归类端>(子项->内容)
                || std::holds_alternative<接收共享主体归类端>(子项->内容)) {
                句组单项.insert(子项->编号);
            } else if (位置 == 0 || !是中性句组(*子项)) {
                return 采用状态::输入拒绝;
            }
        }
    }
    const auto 读名称 = [&](const std::string& 字面) {
        return 读取接收词面名称(采用.语言,字面,*依赖.词,*依赖.名称,保护);
    };
    const auto 核存在端 = [&](稳定编码 E, 稳定编码 约束, const std::string& 字面) {
        const auto C = 核验接收存在词面(E,角色,读名称(字面),*依赖.存在,*依赖.存在概念,保护);
        return C && 接收概念符合类属限制(*依赖.存在概念,*C,约束,保护);
    };
    const auto 核动作材料 = [&](稳定编码 动作节点, 稳定编码 主体节点, 稳定编码 目标节点,
        const std::string& 动作词面, const std::string& 主体词面, const std::string& 目标词面) {
        if (!std::ranges::any_of(读名称(动作词面),[&](const auto& 项) {
            const auto* 候选 = std::get_if<概念名称关系信息>(&项);
            return 候选 && 候选->概念节点 == 动作节点;
        }) || !依赖.动作概念->是动作概念节点(动作节点)) return 采用状态::输入拒绝;
        const auto 动作 = 依赖.动作概念->读取动作概念定义保护(动作节点);
        using D = 动作概念定义保护状态;
        if (动作.状态 == D::前提已变化 || 动作.状态 == D::概念不存在) return 采用状态::前提已变化;
        if (动作.状态 != D::已读取 || !动作.信息 || 动作.信息->节点 != 动作节点
            || !动作.信息->动作定义 || 动作.完整保护组.empty())
            throw std::logic_error("statement action definition evidence invalid");
        合并采用保护(保护,动作.完整保护组);
        const auto& 定义 = *动作.信息->动作定义;
        const auto& 主体 = 定义.执行主体;
        const auto& 目标 = 定义.作用目标;
        using C = 动作参数对象类别;
        if (主体.对象类别 != C::普通世界 || 目标.对象类别 != C::普通世界
            || !主体.存在概念节点 || !目标.存在概念节点 || !定义.参数规格组.empty() || 定义.信息关系规格
            || !核存在端(主体节点,*主体.存在概念节点,主体词面)
            || !核存在端(目标节点,*目标.存在概念节点,目标词面)) return 采用状态::输入拒绝;
        return 采用状态::已采用;
    };
    for (const auto& 项 : *陈述) {
        const bool 普通子句篇章 = 是普通子句篇章(项);
        const bool 条件 = 是条件陈述(项);
        const bool 闭合子句归类 = 闭合子句归类项.contains(项.编号);
        const auto* 共享动作 = std::get_if<接收共享主体动作端>(&项.内容);
        if (!需复核结构化陈述(项) && !组合归类项.contains(项.编号) && !闭合子句归类) continue;
        if (const auto* 端 = std::get_if<接收事实准确值端>(&项.内容)) {
            const auto 状态 = 核验接收准确值叶(*this,采用.语言,*端,角色,*依赖.词,*依赖.名称,
                *依赖.存在,*依赖.存在概念,*依赖.特征,保护);
            if (状态 != 采用状态::已采用) return 状态;
            continue;
        }
        const auto* 直接组成 = std::get_if<接收直接组成端>(&项.内容);
        const auto 核知识状态 = [&](知识状态 状态) {
            if ((普通子句篇章 || 条件 || 闭合子句归类 || 共享动作 || 直接组成)
                && (状态 == 知识状态::内部不一致 || 状态 == 知识状态::尚未初始化))
                throw std::logic_error("formal composite statement knowledge unavailable or inconsistent");
        };
        const auto 模式 = 获取表达模式(项.模式,*依赖.词);
        核知识状态(模式.状态);
        if (模式.状态 == 知识状态::工程未完成 || 模式.状态 == 知识状态::额度不足)
            return 采用状态::资源失败;
        if (模式.状态 == 知识状态::读取漂移) return 采用状态::前提已变化;
        if (!模式.信息 || 模式.信息->语言节点 != 采用.语言 || 模式.信息->定义.实现知识节点)
            return 采用状态::输入拒绝;
        const auto 结构 = 获取结构概念(模式.信息->结构概念节点);
        核知识状态(结构.状态);
        if (结构.状态 == 知识状态::工程未完成 || 结构.状态 == 知识状态::额度不足)
            return 采用状态::资源失败;
        if (结构.状态 == 知识状态::读取漂移) return 采用状态::前提已变化;
        if (!结构.信息) return 采用状态::输入拒绝;
        if (结构.完整保护.empty() || 模式.完整保护.empty())
            throw std::logic_error("formal statement mode evidence unavailable");
        合并采用保护(保护,结构.完整保护);
        合并采用保护(保护,模式.完整保护);
        if (直接组成) {
            const bool 全文 = 项.编号 == 采用.网.根.value().内容引用;
            const auto 状态 = 核验接收直接组成叶(*直接组成,结构.信息->定义,*模式.信息,原文,全文,
                角色,采用.语言,*依赖.词,*依赖.名称,*依赖.存在,*依赖.存在概念,*依赖.特征,保护,首次登记句型);
            if (状态 != 采用状态::已采用) return 状态;
            continue;
        }
        if (普通子句篇章) {
            if (!核验接收子句篇章词面(std::get<接收篇章端>(项.内容),结构.信息->定义,*模式.信息,采用.网,原文))
                return 采用状态::输入拒绝;
            continue;
        }
        if (const auto* 端 = std::get_if<接收状态变化端>(&项.内容)) {
            const auto& 定义 = 结构.信息->定义;
            const auto* 模板 = 定义.句型展开 ? &*定义.句型展开 : nullptr;
            if (定义.种类 != 新语言结构信息种类::特征方向 || 定义.细目 != 新语言结构目的细目::陈述
                || !模板 || 模板->内容项组.size() != 1 || !读取未限定状态变化(模板->内容项组.front())
                || 定义.含义角色组.size() != 2) return 采用状态::输入拒绝;
            const auto& 组成 = 模式.信息->定义.组成项组;
            const bool 顶层 = 项.编号 == 采用.网.根.value().内容引用;
            if (组成.empty() || 组成.back().种类 != 新语言表达组成种类::固定词面
                || 组成.back().词面 != (顶层 ? "。" : "发生变化")) return 采用状态::输入拒绝;
            using R = 新语言知识参数角色;
            using C = 新语言知识角色类别;
            using K = 新语言知识角色种类;
            const std::array 参数角色{R::主体,R::特征类型};
            const std::array 类别{C::存在,C::正式特征类型};
            const std::array 种类{K::领域对象引用,K::特征类型引用};
            for (std::size_t i = 0; i < 参数角色.size(); ++i) {
                const auto 声明 = std::ranges::find(定义.含义角色组,参数角色[i],&新语言结构含义角色::参数角色);
                if (声明 == 定义.含义角色组.end() || 声明->可选 || 声明->种类 != 种类[i]
                    || 声明->允许类别组 != std::vector{类别[i]}) return 采用状态::输入拒绝;
            }
            const auto 字面 = 读取接收正式槽词面(端->原文范围,端->本文,参数角色,
                定义,模式.信息->定义,原文);
            if (!字面 || !核验接收存在词面(端->对象,角色,读名称((*字面)[0]),
                *依赖.存在,*依赖.存在概念,保护)) return 采用状态::输入拒绝;
            std::set<稳定编码> 可用类型;
            using T = 特征概念规则状态;
            for (const auto& 候选 : 读名称((*字面)[1])) {
                const auto* 名称 = std::get_if<概念名称关系信息>(&候选);
                if (!名称) continue;
                const auto 类型 = 依赖.特征->读取正式特征类型保护(名称->概念节点);
                if (类型.状态 == T::资源失败) return 采用状态::资源失败;
                if (类型.状态 == T::前提已变化) return 采用状态::前提已变化;
                if (类型.状态 == T::规则不支持 || 类型.状态 == T::值不存在 || 类型.状态 == T::材料类型不相容) continue;
                if (类型.状态 != T::已完成 || !类型.信息 || 类型.保护.empty())
                    throw std::logic_error("formal state change feature evidence unavailable");
                合并采用保护(保护,类型.保护);
                可用类型.insert(名称->概念节点);
            }
            if (可用类型.size() != 1 || *可用类型.begin() != 端->特征类型) return 采用状态::输入拒绝;
            continue;
        }
        if (条件) {
            const auto& 组成 = 模式.信息->定义.组成项组;
            if (组成.empty()) return 采用状态::输入拒绝;
            const bool 仅子句 = 组成.back().种类 == 新语言表达组成种类::模式槽位;
            const bool 顶层 = 项.编号 == 采用.网.根.value().内容引用;
            if (仅子句 == 顶层) return 采用状态::输入拒绝;
            if (const auto* 端 = std::get_if<接收条件子句端>(&项.内容)) {
                if (!核验接收条件子句词面(*端,结构.信息->定义,*模式.信息,采用.网,原文))
                    return 采用状态::输入拒绝;
            } else if (const auto* 端 = std::get_if<接收条件内联归类端>(&项.内容)) {
                const auto 字面 = 读取接收条件内联归类词面(*端,结构.信息->定义,*模式.信息,原文);
                if (!字面 || !核验接收存在词面(端->主体,角色,读名称((*字面)[1]),
                    *依赖.存在,*依赖.存在概念,保护)) return 采用状态::输入拒绝;
                const auto 状态 = 核验接收抽象类属词面(端->类属,读名称((*字面)[2]),*依赖.存在概念,保护);
                if (状态 != 采用状态::已采用) return 状态;
            } else if (const auto* 端 = std::get_if<接收条件内联动作端>(&项.内容)) {
                const auto 字面 = 读取接收条件内联动作词面(*端,结构.信息->定义,*模式.信息,原文);
                if (!字面) return 采用状态::输入拒绝;
                const auto 状态 = 核动作材料(端->动作,端->主体,端->作用目标,(*字面)[3],(*字面)[1],(*字面)[2]);
                if (状态 != 采用状态::已采用) return 状态;
            } else {
                const auto& 角色端 = std::get<接收条件端>(项.内容);
                const auto 字面 = 读取接收条件角色词面(角色端,结构.信息->定义,*模式.信息,原文);
                if (!字面) return 采用状态::输入拒绝;
                for (const auto i : {0u,2u,3u}) {
                    if (!核验接收存在词面(角色端.角色材料[i].节点,角色,读名称((*字面)[i]),
                        *依赖.存在,*依赖.存在概念,保护)) return 采用状态::输入拒绝;
                }
                const auto 状态 = 核验接收抽象类属词面(角色端.角色材料[1].节点,读名称((*字面)[1]),*依赖.存在概念,保护);
                if (状态 != 采用状态::已采用) return 状态;
            }
            continue;
        }
        if (是中性句组(项)) {
            using W = 新句号闭合句组文面;
            const auto& 端 = std::get<接收篇章端>(项.内容);
            const bool 顶层 = 项.编号 == 采用.网.根.value().内容引用;
            if (const auto 嵌入 = 读取受约束文本顺序是否嵌入(*模式.信息,结构.信息->定义)) {
                const auto& 模板 = *结构.信息->定义.句型展开;
                const auto 根 = std::ranges::find(模板.内容项组,模板.根.value().内容引用,
                    &新关系出现::编号);
                const auto& 篇章 = std::get<新篇章组合>(根->内容);
                if (*嵌入 == 顶层 || !核验接收子句槽词面(篇章.有序子项组,端.子项编号,端.子项范围,
                    端.本文,结构.信息->定义,*模式.信息,采用.网,原文)) return 采用状态::输入拒绝;
                continue;
            }
            const auto 文面 = 识别正式句号闭合句组(*模式.信息,结构.信息->定义);
            if (文面 != (顶层 ? W::全文 : W::子项)) return 采用状态::输入拒绝;
            const std::array 范围{端.子项范围[0],端.子项范围[1]};
            const auto 字面 = 读取接收正式槽词面(范围,端.本文,std::array{std::string("P"),std::string("Q")},
                结构.信息->定义,模式.信息->定义,原文);
            if (!字面) return 采用状态::输入拒绝;
            const auto 末 = 端.本文.起始 + 端.本文.长度;
            const auto 本文正文 = 截取已校验UTF8标量范围(原文,端.本文.起始,末);
            const auto 同层句号 = 读取外层句号范围(本文正文,端.本文.起始);
            if (!同层句号) return 采用状态::输入拒绝;
            const auto 有句号 = [&](std::int64_t 起点,std::int64_t 终点) {
                return std::ranges::any_of(*同层句号,[&](const auto& 点) {
                    return 点.起始 >= 起点 && 点.起始 < 终点;
                });
            };
            if (!有句号(范围[0].起始 + 范围[0].长度,范围[1].起始)
                || (顶层 && !有句号(范围[1].起始 + 范围[1].长度,末))) return 采用状态::输入拒绝;
            for (std::size_t i = 0; i < 范围.size(); ++i) {
                if (句组单项.contains(端.子项编号[i]) && 有句号(范围[i].起始,范围[i].起始 + 范围[i].长度))
                    return 采用状态::输入拒绝;
            }
            continue;
        }
        if (const auto* 端 = std::get_if<接收归类端>(&项.内容)) {
            using R = 新语言知识参数角色;
            const auto& 定义 = 结构.信息->定义;
            const auto 结构种类 = 端->否定所引类属 ? 新语言结构信息种类::否定归类 : 新语言结构信息种类::归类;
            if (定义.种类 != 结构种类 || 定义.细目 != 新语言结构目的细目::陈述)
                return 采用状态::输入拒绝;
            if (端->显式关系) {
                if (端->否定所引类属 || !定义.句型展开 || 定义.含义角色组.size()!=2)
                    return 采用状态::输入拒绝;
                const auto& 模板=*定义.句型展开;
                if (模板.根.has_value()==false || 模板.根.value().表达用途!=新表达用途::陈述
                    || 模板.内容项组.size()!=1 || !模板.内容项组.front().角色映射.empty()
                    || 模板.根.value().内容引用!=模板.内容项组.front().编号)
                    return 采用状态::输入拒绝;
                const auto* 关系=std::get_if<新定义关系实例>(&模板.内容项组.front().内容);
                if (!关系 || 关系->定义!=*端->显式关系 || 关系->参数组.size()!=2)
                    return 采用状态::输入拒绝;
                using K=新语言知识角色种类;
                using C=新语言知识角色类别;
                const auto 核模板端=[&](std::size_t 位,R 角色,K 种类,C 类型) {
                    const auto& p=关系->参数组[位];
                    const auto* 槽=std::get_if<新模板局部指称>(&p.取值);
                    if (!槽 || p.逻辑位置!=static_cast<std::int64_t>(位) || 有效(p.待求单位)) return false;
                    const auto 声明=std::ranges::find(定义.含义角色组,槽->局部角色,&新语言结构含义角色::局部编号);
                    return 声明!=定义.含义角色组.end() && !声明->可选 && 声明->参数角色==角色
                        && 声明->种类==种类 && 声明->允许类别组==std::vector{类型};
                };
                if (!核模板端(0,R::主体,K::领域对象引用,C::存在)
                    || !核模板端(1,R::归类概念,K::概念引用,C::存在概念))
                    return 采用状态::输入拒绝;
                // 角色先后已由所有者核唯一槽及顺序，次数和实际原文仍分别核对。
                const auto& 语法=模式.信息->可执行语法;
                if (语法.size()!=模式.信息->定义.适用语法编号组.size()) return 采用状态::输入拒绝;
                for (const auto& 规则:语法) {
                    if (std::holds_alternative<新语法角色先后约束>(规则)) continue;
                    const auto* 次数=std::get_if<新语法角色出现数约束>(&规则);
                    if (!次数 || 次数->最少!=1 || 次数->最多!=1
                        || std::ranges::none_of(定义.含义角色组,[&](const auto& d){return d.局部编号==次数->局部角色;}))
                        return 采用状态::输入拒绝;
                }
            }
            if (端->否定所引类属) {
                if (!定义.句型展开 || 定义.含义角色组.size() != 2) return 采用状态::输入拒绝;
                const auto& 模板 = *定义.句型展开;
                if (模板.根.has_value()==false || 模板.根.value().表达用途 != 新表达用途::陈述
                    || 模板.内容项组.size() != 2) return 采用状态::输入拒绝;
                const auto 根 = std::ranges::find(模板.内容项组,模板.根.value().内容引用,&新关系出现::编号);
                const auto* 叶 = 根 == 模板.内容项组.end() ? nullptr : 读取否定归类子项(模板,*根);
                if (!叶) return 采用状态::输入拒绝;
                const auto& 归类 = std::get<新静态含义单元>(叶->内容);
                const auto 核模板角色 = [&](const 新表达指称& 指称, R 参数) {
                    const auto* 局部 = std::get_if<新模板局部指称>(&指称);
                    if (!局部) return false;
                    const auto 声明 = std::ranges::find(定义.含义角色组,局部->局部角色,&新语言结构含义角色::局部编号);
                    return 声明 != 定义.含义角色组.end() && !声明->可选 && 声明->参数角色 == 参数;
                };
                if (!核模板角色(归类.主体,R::主体)
                    || !核模板角色(std::get<新概念归属谓项>(归类.谓项).概念,R::归类概念)) return 采用状态::输入拒绝;
                const auto& 组成 = 模式.信息->定义.组成项组;
                if (组成.empty()) return 采用状态::输入拒绝;
                const bool 仅子句 = 组成.back().种类 == 新语言表达组成种类::模式槽位;
                const bool 顶层 = 项.编号 == 采用.网.根.value().内容引用;
                if (仅子句 == 顶层) return 采用状态::输入拒绝;
            }
            const auto 字面 = 读取接收正式槽词面(端->原文范围,端->本文,std::array{R::主体,R::归类概念},
                定义,模式.信息->定义,原文);
            if (!字面 || !核验接收存在词面(端->主体,角色,读名称((*字面)[0]),
                *依赖.存在,*依赖.存在概念,保护)) return 采用状态::输入拒绝;
            const auto& 名称组=读名称((*字面)[1]);
            auto 状态 = 核验接收抽象类属词面(端->类属,名称组,*依赖.存在概念,保护);
            if (状态==采用状态::输入拒绝 && 采用.网.内容项组.size()==1
                && 采用.网.根.value().表达用途==新表达用途::陈述)
                状态=核验词典归类身份(端->类属,*依赖.存在概念,保护,&名称组);
            if (状态 != 采用状态::已采用) return 状态;
            if (端->显式关系) {
                using RS=统一关系状态;
                const auto R身份=*端->显式关系;
                const 关系概念类 登记;
                const 关系处理服务 服务(登记,*依赖.存在,*依赖.特征);
                const std::vector<统一关系绑定> 外参{{0,端->主体},{1,统一关系存在概念{端->类属}}};
                const auto 用=[&]() -> 统一关系使用结果 {
                    if (!首次登记句型) return 服务.核验含义已知外参(R身份,外参);
                    const auto 句型=登记.读取先天句型组(R身份);
                    if (句型.状态!=RS::已读取) return {句型.状态};
                    const auto 是完整陈述=[](const auto& q) {
                        return q.用途==新表达用途::陈述 && q.待求角色位.empty()
                            && q.输入角色位==std::vector<std::int64_t>{0,1};
                    };
                    if (std::ranges::count_if(句型.句型组,是完整陈述)!=1) return {RS::定义冲突};
                    const auto q=std::ranges::find_if(句型.句型组,是完整陈述);
                    return 服务.核验已登记陈述外参(R身份,q->身份,外参);
                }();
                if (用.状态==RS::资源失败) return 采用状态::资源失败;
                if (用.状态==RS::前提已变化) return 采用状态::前提已变化;
                if (用.状态==RS::结构不一致 || 用.状态==RS::定义冲突)
                    throw std::logic_error("formal instance classification role evidence invalid");
                if (用.状态!=RS::已读取 || !用.使用 || 用.正式读据.empty()) return 采用状态::输入拒绝;
                合并采用保护(保护,用.正式读据);
            }
            continue;
        }
        if (const auto* 端 = std::get_if<接收共享主体归类端>(&项.内容)) {
            const auto 字面 = 读取接收共享主体归类词面(*端,结构.信息->定义,*模式.信息,原文);
            if (!字面 || !核验接收存在词面(端->主体及类属[0],角色,读名称((*字面)[0]),
                *依赖.存在,*依赖.存在概念,保护)) return 采用状态::输入拒绝;
            for (std::size_t i=1; i<字面->size(); ++i) {
                const auto 状态 = 核验接收抽象类属词面(端->主体及类属[i],读名称((*字面)[i]),*依赖.存在概念,保护);
                if (状态 != 采用状态::已采用) return 状态;
            }
            continue;
        }
        if (共享动作) {
            const auto 字面 = 读取接收共享主体动作词面(*共享动作,结构.信息->定义,*模式.信息,原文,
                项.编号 == 采用.网.根.value().内容引用);
            if (!字面) return 采用状态::输入拒绝;
            for (std::size_t i = 0; i < 共享动作->动作.size(); ++i) {
                const auto 状态 = 核动作材料(共享动作->动作[i],共享动作->主体,共享动作->作用目标[i],
                    (*字面)[2+2*i],(*字面)[0],(*字面)[1+2*i]);
                if (状态 != 采用状态::已采用) return 状态;
            }
            continue;
        }
        if (const auto* 端 = std::get_if<接收内联转折否定归类端>(&项.内容)) {
            const auto 字面 = 读取接收内联转折词面(*端,结构.信息->定义,*模式.信息,原文,
                项.编号 == 采用.网.根.value().内容引用);
            if (!字面 || !核验接收存在词面(端->主体,角色,读名称((*字面)[1]),
                *依赖.存在,*依赖.存在概念,保护)) return 采用状态::输入拒绝;
            const auto 状态 = 核验接收抽象类属词面(端->类属,读名称((*字面)[2]),*依赖.存在概念,保护);
            if (状态 != 采用状态::已采用) return 状态;
            continue;
        }
        const auto* 端 = &std::get<接收动作端>(项.内容);
        const auto 字面 = 读取接收动作词面(*端,结构.信息->定义,模式.信息->定义,原文,
            端->本文.起始 == 0 && static_cast<std::uint64_t>(端->本文.长度) == 来源.原文终点);
        if (!字面) return 采用状态::输入拒绝;
        const auto 状态 = 核动作材料(端->动作,端->主体,端->作用目标,(*字面)[0],(*字面)[1],(*字面)[2]);
        if (状态 != 采用状态::已采用) return 状态;
    }
    return 采用状态::已采用;
}

namespace {
采用状态 核验接收准确值叶(const 新_语言类& 语言, 稳定编码 语种, const 接收事实准确值端& 事实,
    const 新正式消息角色材料& 角色, const 新_词类& 词, const 概念_名称关系类& 名称关系,
    const 新_存在类& 存在, const 概念_存在类& 存在概念, const 新_特征类& 特征,
    std::vector<基础联合节点快照>& 保护, bool 真值问) {
    const auto 归语法状态 = [](知识状态 状态) {
        if (状态 == 知识状态::工程未完成 || 状态 == 知识状态::额度不足) return 采用状态::资源失败;
        if (状态 == 知识状态::读取漂移) return 采用状态::前提已变化;
        if (状态 == 知识状态::内部不一致 || 状态 == 知识状态::尚未初始化)
            throw std::logic_error("formal exact statement knowledge read invalid");
        return 状态 == 知识状态::已完成 ? 采用状态::已采用 : 采用状态::输入拒绝;
    };
    const auto 模式 = 语言.获取表达模式(事实.模式,词);
    if (const auto S = 归语法状态(模式.状态); S != 采用状态::已采用) return S;
    if (!模式.信息 || 模式.信息->语言节点 != 语种 || 模式.信息->定义.实现知识节点)
        return 采用状态::输入拒绝;
    const auto 结构 = 语言.获取结构概念(模式.信息->结构概念节点);
    if (const auto S = 归语法状态(结构.状态); S != 采用状态::已采用) return S;
    if (!结构.信息 || !结构.信息->定义.句型展开) return 采用状态::输入拒绝;
    const auto& 定义 = 结构.信息->定义;
    const auto& 模板 = *定义.句型展开;
    using R = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    const 新关系出现* 关系项{};
    if (定义.种类 != 新语言结构信息种类::特征值) return 采用状态::输入拒绝;
    if (真值问) {
        if (事实.嵌入 || 定义.细目!=新语言结构目的细目::是非问 || 定义.含义角色组.size()!=5)
            return 采用状态::输入拒绝;
        const 新关系出现* 模板根{};
        关系项=读取单项疑问内容(模板,新确认范围::真值,模板根);
        if (!关系项 || 关系项==模板根) return 采用状态::输入拒绝;
        const auto& 算子=std::get<新内容算子>(模板根->内容);
        const auto 核对问方=[&](std::string_view 名,R 参数) {
            const auto it=std::ranges::find(算子.角色组,名,&新含义具名角色::名称);
            const auto* 局部=it==算子.角色组.end() ? nullptr : std::get_if<新模板局部指称>(&it->指称);
            if (!局部) return false;
            const auto 声明=std::ranges::find(定义.含义角色组,局部->局部角色,&新语言结构含义角色::局部编号);
            return 声明!=定义.含义角色组.end() && 声明->参数角色==参数 && 声明->可选
                && 声明->种类==K::领域对象引用 && 声明->允许类别组==std::vector{C::存在};
        };
        if (!核对问方("询问者",R::询求者) || !核对问方("受询者",R::受询者)) return 采用状态::输入拒绝;
    } else {
        if (定义.细目!=新语言结构目的细目::陈述 || 模板.根.has_value()==false
            || 模板.根.value().表达用途!=新表达用途::陈述 || 模板.内容项组.size()!=1
            || 定义.含义角色组.size()!=3) return 采用状态::输入拒绝;
        关系项=&模板.内容项组.front();
    }
    const auto* 正式关系 = std::get_if<新定义关系实例>(&关系项->内容);
    if (!正式关系 || 正式关系->定义 != 事实.关系 || 正式关系->参数组.size() != 3) return 采用状态::输入拒绝;

    const std::array 参数角色{R::主体,R::特征类型,R::特征值};
    const std::array 种类{K::领域对象引用,K::特征类型引用,K::准确值};
    const std::array 类别{C::存在,真值问 ? C::正式特征类型 : C::I64标量特征类型,C::I64标量};
    for (std::size_t i = 0; i < 参数角色.size(); ++i) {
        const auto& 参数 = 正式关系->参数组[i];
        const auto* 局部 = std::get_if<新模板局部指称>(&参数.取值);
        if (!局部 || 参数.逻辑位置 != static_cast<std::int64_t>(i) || 有效(参数.待求单位)) return 采用状态::输入拒绝;
        const auto 声明 = std::ranges::find(定义.含义角色组,局部->局部角色,&新语言结构含义角色::局部编号);
        if (声明 == 定义.含义角色组.end() || 声明->可选 || 声明->参数角色 != 参数角色[i]
            || 声明->种类 != 种类[i] || 声明->允许类别组 != std::vector{类别[i]}) return 采用状态::输入拒绝;
    }
    const auto& 组成 = 模式.信息->定义.组成项组;
    if (组成.empty()) return 采用状态::输入拒绝;
    const auto& 末项 = 组成.back();
    const auto& 映射组 = 模式.信息->定义.映射组;
    if (事实.嵌入) {
        const auto& 值角色 = std::get<新模板局部指称>(正式关系->参数组.back().取值);
        if (末项.种类 != 新语言表达组成种类::模式槽位 || std::ranges::none_of(映射组,[&](const auto& 映射) {
            return 映射.槽位字母 == 末项.槽位字母 && 映射.含义角色局部编号 == 值角色.局部角色;
        })) return 采用状态::输入拒绝;
    } else if (!真值问 && (末项.种类 != 新语言表达组成种类::固定词面 || 末项.词面 != "。")) {
        return 采用状态::输入拒绝;
    }
    if (真值问) {
        // 先后约束已核正式槽序，仍逐项核次数及原文。
        if (模式.信息->可执行语法.size()!=模式.信息->定义.适用语法编号组.size()) return 采用状态::输入拒绝;
        for (const auto& 约束 : 模式.信息->可执行语法) {
            if (std::holds_alternative<新语法角色先后约束>(约束)) continue;
            const auto* 出现=std::get_if<新语法角色出现数约束>(&约束);
            if (!出现) return 采用状态::输入拒绝;
            const auto 声明=std::ranges::find(定义.含义角色组,出现->局部角色,&新语言结构含义角色::局部编号);
            if (声明==定义.含义角色组.end()) return 采用状态::输入拒绝;
            const auto 次数=std::ranges::count_if(组成,[&](const auto& 项) {
                return 项.种类==新语言表达组成种类::模式槽位
                    && std::ranges::any_of(映射组,[&](const auto& m) {
                        return m.槽位字母==项.槽位字母 && m.含义角色局部编号==出现->局部角色;
                    });
            });
            if (次数<出现->最少 || (出现->最多>=0 && 次数>出现->最多)) return 采用状态::输入拒绝;
        }
    }
    if (模式.完整保护.empty() || 结构.完整保护.empty())
        throw std::logic_error("formal exact value knowledge protection unavailable");
    合并采用保护(保护,模式.完整保护);
    合并采用保护(保护,结构.完整保护);
    const auto 词面 = 读取接收正式槽词面(事实.原文范围,事实.本文,参数角色,
        定义,模式.信息->定义,角色.消息.UTF8正文);
    if (!词面) return 采用状态::输入拒绝;
    const auto 主体名称 = 读取接收词面名称(语种,(*词面)[0],词,名称关系,保护);
    if (!核验接收存在词面(事实.主体,角色,主体名称,存在,存在概念,保护))
        return 采用状态::输入拒绝;

    const auto 类型名称 = 读取接收词面名称(语种,(*词面)[1],词,名称关系,保护);
    const auto 值 = 语言.读取显式带单位I64(语种,(*词面)[2],词);
    using S = 新语言分界工程状态;
    if (值.状态 == S::资源失败) return 采用状态::资源失败;
    if (值.状态 == S::前提已变化) return 采用状态::前提已变化;
    if (值.状态 == S::未初始化) throw std::logic_error("formal unit mapping not initialized");
    if (值.状态 != S::已完成 || !值.信息 || 值.信息->值 != 事实.值 || 值.信息->单位 != 事实.单位)
        return 采用状态::输入拒绝;
    合并采用保护(保护,值.信息->保护);
    std::set<稳定编码> 可用类型;
    using T = 特征概念规则状态;
    for (const auto& 项 : 类型名称) {
        const auto* 名称 = std::get_if<概念名称关系信息>(&项);
        if (!名称) continue;
        const auto 类型 = 特征.读取正式特征类型保护(名称->概念节点);
        if (类型.状态 == T::资源失败) return 采用状态::资源失败;
        if (类型.状态 == T::前提已变化) return 采用状态::前提已变化;
        if (类型.状态 == T::规则不支持 || 类型.状态 == T::值不存在 || 类型.状态 == T::材料类型不相容) continue;
        if (类型.状态 != T::已完成 || !类型.信息 || 类型.保护.empty())
            throw std::logic_error("formal exact statement feature evidence unavailable");
        const auto& 域 = 类型.信息->完整域;
        if (域.材料类型 != 特征概念材料物理类型::I64标量) continue;
        合并采用保护(保护,类型.保护);
        if (名称->概念节点 == 事实.类型 && 域.单位 != 事实.单位) return 采用状态::输入拒绝;
        可用类型.insert(名称->概念节点);
    }
    if (可用类型.size() != 1 || *可用类型.begin() != 事实.类型) return 采用状态::输入拒绝;

    using RS = 统一关系状态;
    const 关系概念类 登记;
    if (!真值问) {
        const auto 正式 = 登记.读取首批特征取值身份();
        if (正式.状态 == RS::资源失败) return 采用状态::资源失败;
        if (正式.状态 == RS::前提已变化) return 采用状态::前提已变化;
        if (正式.状态 == RS::定义未登记) return 采用状态::输入拒绝;
        if (正式.状态 != RS::已读取 || !正式.身份)
            throw std::logic_error("formal exact statement relation identity unavailable");
        if (正式.身份 != 事实.关系) return 采用状态::输入拒绝;
    } else {
        const auto 定义读=登记.读取关系定义(事实.关系);
        if (定义读.状态==RS::资源失败) return 采用状态::资源失败;
        if (定义读.状态==RS::前提已变化) return 采用状态::前提已变化;
        if (定义读.状态==RS::结构不一致 || 定义读.状态==RS::定义冲突)
            throw std::logic_error("formal bound polar definition invalid");
        if (定义读.状态!=RS::已读取 || 定义读.读据.empty()) return 采用状态::输入拒绝;
        const auto 定义项=std::ranges::find(定义读.闭包,事实.关系,&统一关系定义项::身份);
        if (定义项==定义读.闭包.end()) return 采用状态::输入拒绝;
        using T=统一关系信息类型;
        using V=统一关系可见性;
        constexpr std::array 支持类型{T::存在,T::正式特征类型,T::带单位I64};
        std::array<bool,支持类型.size()> 已核{};
        for (const auto& 规格 : 定义项->定义.角色) {
            if (规格.可见性!=V::对外) continue;
            if (规格.逻辑位置<0 || 规格.逻辑位置>=static_cast<std::int64_t>(支持类型.size()))
                return 采用状态::输入拒绝;
            const auto 位=static_cast<std::size_t>(规格.逻辑位置);
            if (已核[位] || 规格.类型!=支持类型[位]) return 采用状态::输入拒绝;
            已核[位]=true;
        }
        if (!std::ranges::all_of(已核,[](bool v){return v;})) return 采用状态::输入拒绝;
        合并采用保护(保护,定义读.读据);
    }
    const 关系处理服务 关系(登记,存在,特征);
    // 只核当次已知参数，不读取待判事实；同一合法问题在成立/不成立/当前未知时均可发表。
    const auto 读据 = 关系.核验含义已知外参(事实.关系,{{0,事实.主体},
        {1,统一关系正式特征类型{事实.类型}},{2,统一关系带单位I64{事实.值,事实.单位}}});
    if (读据.状态 == RS::资源失败) return 采用状态::资源失败;
    if (读据.状态 == RS::前提已变化) return 采用状态::前提已变化;
    if (读据.状态 == RS::结构不一致 || 读据.状态 == RS::定义冲突)
        throw std::logic_error("formal exact statement relation evidence invalid");
    if (读据.状态 != RS::已读取) return 采用状态::输入拒绝;
    if (!读据.使用 || 读据.正式读据.empty())
        throw std::logic_error("formal exact statement relation protection missing");
    合并采用保护(保护,读据.正式读据);
    return 采用状态::已采用;
}
} // namespace

新语言含义采用状态 新_语言类::核验接收事实准确值陈述(const 新接收统一含义& 采用,
    const 新正式消息角色材料& 角色, std::vector<基础联合节点快照>& 保护) const {
    const auto 依赖 = [&] {
        std::lock_guard 锁(新语言互斥);
        if (!接收正式语言依赖_) throw std::logic_error("formal language providers unavailable");
        return *接收正式语言依赖_;
    }();
    const auto 来源 = 核验接收正式语言来源(采用,角色,*依赖.世界,保护);
    if (来源 != 采用状态::已采用) return 来源;
    const auto 事实 = 解码接收事实准确值陈述网(采用);
    if (!事实) return 采用状态::输入拒绝;
    return 核验接收准确值叶(*this,采用.语言,*事实,角色,*依赖.词,*依赖.名称,
        *依赖.存在,*依赖.存在概念,*依赖.特征,保护);
}

新语言含义采用状态 新_语言类::核验接收认知内嵌类属(const 新接收统一含义& 采用,
    const 新正式消息角色材料& 角色, std::vector<基础联合节点快照>& 保护) const {
    const auto 依赖 = [&] {
        std::lock_guard 锁(新语言互斥);
        if (!接收正式语言依赖_) throw std::logic_error("formal language providers unavailable");
        return *接收正式语言依赖_;
    }();
    const auto 来源 = 核验接收正式语言来源(采用,角色,*依赖.世界,保护);
    if (来源 != 采用状态::已采用) return 来源;
    const auto 认知 = 解码接收认知内嵌类属(采用);
    if (!认知) return 采用状态::输入拒绝;
    const auto 归知识状态 = [](知识状态 状态) {
        if (状态 == 知识状态::工程未完成 || 状态 == 知识状态::额度不足) return 采用状态::资源失败;
        if (状态 == 知识状态::读取漂移) return 采用状态::前提已变化;
        if (状态 == 知识状态::内部不一致 || 状态 == 知识状态::尚未初始化)
            throw std::logic_error("formal cognition classification knowledge read invalid");
        return 状态 == 知识状态::已完成 ? 采用状态::已采用 : 采用状态::输入拒绝;
    };
    const auto 模式 = 获取表达模式(认知->模式,*依赖.词);
    if (const auto 状态 = 归知识状态(模式.状态); 状态 != 采用状态::已采用) return 状态;
    if (!模式.信息 || 模式.信息->语言节点 != 采用.语言 || 模式.信息->定义.实现知识节点)
        return 采用状态::输入拒绝;
    const auto 结构 = 获取结构概念(模式.信息->结构概念节点);
    if (const auto 状态 = 归知识状态(结构.状态); 状态 != 采用状态::已采用) return 状态;
    if (!结构.信息) return 采用状态::输入拒绝;
    const auto& 定义 = 结构.信息->定义;
    using S = 新语言结构信息种类;
    const auto 宿主 = !认知->态度 ? S::归类 : 认知->态度==新态度种类::期望 ? S::需求 : S::认知态度;
    if (定义.种类 != 宿主 || 定义.细目 != 新语言结构目的细目::陈述
        || !定义.句型展开 || 定义.含义角色组.size() != 认知->绑定.size()) return 采用状态::输入拒绝;
    const auto 模板 = 读取认知内嵌类属(*定义.句型展开);
    if (!模板 || 模板->外层否定 != 认知->外层否定 || 模板->内层形状 != 认知->内层形状
        || (模板->引述项!=nullptr)!=认知->引述 || 模板->态度!=认知->态度) return 采用状态::输入拒绝;

    using R = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    std::vector<std::string> 槽位;
    for (const auto* 指称 : {模板->原说话者,模板->持有者,模板->内层主体,模板->类属}) {
        if (!指称) continue;
        const auto* 局部 = std::get_if<新模板局部指称>(指称);
        if (!局部 || std::ranges::find(槽位,局部->局部角色)!=槽位.end()) return 采用状态::输入拒绝;
        const auto 声明 = std::ranges::find(定义.含义角色组,局部->局部角色,&新语言结构含义角色::局部编号);
        const bool 类属=指称==模板->类属;
        if (声明==定义.含义角色组.end() || 声明->可选
            || 声明->参数角色!=(类属 ? R::归类概念 : R::主体)
            || 声明->种类!=(类属 ? K::概念引用 : K::领域对象引用)
            || 声明->允许类别组!=std::vector{类属 ? C::存在概念 : C::存在}) return 采用状态::输入拒绝;
        槽位.push_back(局部->局部角色);
    }
    std::vector<std::string> 词面(槽位.size());
    if (!核验接收正式槽词面到<std::string>(认知->范围,认知->全文,槽位,
        定义,模式.信息->定义,角色.消息.UTF8正文,词面)) return 采用状态::输入拒绝;
    if (模式.完整保护.empty() || 结构.完整保护.empty())
        throw std::logic_error("formal cognition classification knowledge protection unavailable");
    合并采用保护(保护,模式.完整保护);
    合并采用保护(保护,结构.完整保护);
    for (std::size_t i = 0; i + 1 < 槽位.size(); ++i) {
        const auto 名称 = 读取接收词面名称(采用.语言,词面[i],*依赖.词,*依赖.名称,保护);
        if (!核验接收存在词面(认知->绑定[i],角色,名称,*依赖.存在,*依赖.存在概念,保护))
            return 采用状态::输入拒绝;
    }
    const auto 类属名称 = 读取接收词面名称(采用.语言,词面.back(),*依赖.词,*依赖.名称,保护);
    return 核验接收抽象类属词面(认知->绑定.back(),类属名称,*依赖.存在概念,保护);
}

新语言含义采用状态 新_语言类::核验接收语言疑问(const 新接收统一含义& 采用,
    const 新正式消息角色材料& 角色, std::vector<基础联合节点快照>& 保护, bool 内嵌取值) const {
    const auto 依赖 = [&] {
        std::lock_guard 锁(新语言互斥);
        if (!接收正式语言依赖_) throw std::logic_error("formal language providers unavailable");
        return *接收正式语言依赖_;
    }();
    const auto 来源状态 = 核验接收正式语言来源(采用,角色,*依赖.世界,保护);
    if (来源状态 != 采用状态::已采用) return 来源状态;
    if(!内嵌取值)if(const auto* r=读取组合关系填问(采用)) {
        using S=采用状态;
        using U=统一关系状态;
        using M=表达模式匹配状态;
        const 新关系出现* 根{};
        const auto* 叶=读取单项疑问内容(采用.网,新确认范围::填项内容,根);
        const auto& 给=r->参数组.front();
        const auto& 求=r->参数组.back();
        const auto E=std::get<新绑定指称>(给.取值).节点;
        const auto 类型=依赖.存在概念->读取存在根概念保护();
        if(类型.状态==正式概念读取状态::前提已变化)return S::前提已变化;
        if(类型.状态!=正式概念读取状态::已读取 || !类型.信息 || 类型.完整保护组.empty()
            || 类型.信息->节点!=std::get<新疑问代词实例>(求.取值).待求类型概念)return S::输入拒绝;
        合并采用保护(保护,类型.完整保护组);
        const 关系概念类 登记;
        const auto 闭=登记.读取关系定义(r->定义);
        const auto 核读=[&](const auto& b) {
            if(b.状态==U::资源失败)throw S::资源失败;
            if(b.状态==U::前提已变化)throw S::前提已变化;
            if(b.状态!=U::已读取 || b.读据.empty())throw S::输入拒绝;
            合并采用保护(保护,b.读据);
        };
        核读(闭);
        const auto 查=[&](稳定编码 id)->const 统一关系定义项& {
            const auto i=std::ranges::find(闭.闭包,id,&统一关系定义项::身份);
            if(i==闭.闭包.end())throw S::输入拒绝;
            return *i;
        };
        const auto& 主=查(r->定义);
        const auto* 链=std::get_if<std::vector<统一关系子项>>(&主.定义.体);
        if(!链 || 链->size()!=2 || 主.输入位!=给.逻辑位置 || 主.输出位!=求.逻辑位置
            || 主.执行次序.size()!=2 || 主.定义.角色.size()!=3)return S::输入拒绝;
        const auto 中=std::ranges::find(主.定义.角色,统一关系可见性::内部,&统一关系角色规格::可见性);
        if(中==主.定义.角色.end() || 主.定义.唯一见证位
            || !std::ranges::all_of(主.定义.角色,[](const auto& v){return v.类型==统一关系信息类型::存在;}))
            return S::输入拒绝;
        const auto 核知识=[&](const auto& a) {
            if(a.状态==知识状态::读取漂移)throw S::前提已变化;
            if(a.状态==知识状态::工程未完成 || a.状态==知识状态::额度不足)throw S::资源失败;
            if(a.状态!=知识状态::已完成 || a.完整保护.empty())throw S::输入拒绝;
            合并采用保护(保护,a.完整保护);
        };
        const auto 语法=枚举全部语法规则(采用.语言);
        核知识(语法);
        // 依据两次实际句型出现检查子位到本位的映射，不能只按两段文面相同认定共享。
        const auto 核模式=[&](稳定编码 id,bool 外,std::string_view 文) {
            const auto 模=获取表达模式(id,*依赖.词);
            核知识(模);
            if(!模.信息 || 模.信息->语言节点!=采用.语言)throw S::输入拒绝;
            const auto 结=获取结构概念(模.信息->结构概念节点);
            核知识(结);
            if(!结.信息 || !结.信息->定义.句型展开 || 结.信息->定义.有句型子项())throw S::输入拒绝;
            const auto& 模板=*结.信息->定义.句型展开;
            const 新关系出现* 问{};
            const auto* 项=外 ? 读取单项疑问内容(模板,新确认范围::填项内容,问,false,true)
                : 模板.内容项组.size()==1 ? &模板.内容项组.front() : nullptr;
            const auto* 体=项 ? std::get_if<新定义关系实例>(&项->内容) : nullptr;
            const auto& 映=链->at(主.执行次序.at(外 ? 1 : 0));
            if(!体 || 体->定义!=映.子关系 || 体->参数组.size()!=2 || 映.映射.size()!=2)throw S::输入拒绝;
            const auto& 子=查(体->定义);
            const auto 句=登记.读取先天句型组(子.身份);
            核读(句);
            const auto s=std::ranges::find(句.句型组,结.信息->基础句型,&先天关系句型项::身份);
            if(s==句.句型组.end() || s->用途!=(外 ? 新表达用途::疑问 : 新表达用途::陈述)
                || s->待求角色位!=(外 ? std::vector<std::int64_t>{子.输出位} : std::vector<std::int64_t>{}))throw S::输入拒绝;
            const auto 槽=[&](std::int64_t 位,std::int64_t 本位) {
                const auto a=std::ranges::find(体->参数组,位,&新关系实例参数::逻辑位置);
                const auto* k=a==体->参数组.end() ? nullptr : std::get_if<新模板局部指称>(&a->取值);
                if(!k || std::ranges::count(映.映射,统一关系参数映射{位,本位})!=1)throw S::输入拒绝;
                return k->局部角色;
            };
            const auto 入=槽(子.输入位,外 ? 中->逻辑位置 : 主.输入位);
            const auto 出=槽(子.输出位,外 ? 主.输出位 : 中->逻辑位置);
            const auto& md=模.信息->定义;
            if(入==出 || (!外 && !std::ranges::any_of(语法.信息组,[&](const auto& g){
                const auto& x=g.定义;
                if(!x.角色先后 || x.角色先后->前角色!=入 || x.角色先后->后角色!=出 || !x.依据语法规则
                    || std::ranges::find(md.适用语法编号组,x.编号)==md.适用语法编号组.end())return false;
                const auto b=std::ranges::find(语法.信息组,*x.依据语法规则,&新语言语法规则信息::节点);
                return b!=语法.信息组.end() && b->定义.编号=="GR-O03";
            })))throw S::输入拒绝;
            const auto v=外 ? 匹配正式表达模式(文,*模.信息)
                : 匹配正式表达缺项(文,*模.信息,结.信息->定义.含义角色组,false,{});
            if(v.状态==M::额度不足)throw S::资源失败;
            if(v.状态==M::前提变化 || v.状态==M::停止)throw S::前提已变化;
            if(v.状态!=M::已完成 || v.候选组.size()!=1)throw S::输入拒绝;
            const auto 字=绑定正式模式局部角色(md,v.候选组.front().材料);
            if(!字 || !字->contains(入) || 字->at(入).empty() || (外 && !字->contains(出)))throw S::输入拒绝;
            const auto 输出=字->contains(出) ? 字->at(出) : std::string_view{};
            if(输出.empty()==外)throw S::输入拒绝;
            return std::pair{字->at(入),输出};
        };
        const auto& 文=角色.消息.UTF8正文;
        const auto [限定,查询]=核模式(根->所用知识组.front(),true,文);
        const auto 给定=核模式(叶->所用知识组.front(),false,限定).first;
        const auto 同出现=[&](const 新含义原文范围& 范围,std::string_view 字){
            const auto 计=[](std::string_view t){return std::ranges::count_if(t,[](unsigned char c){return (c&0xc0)!=0x80;});};
            return 范围.起始==计(std::string_view(文).substr(0,字.data()-文.data())) && 范围.长度==计(字);
        };
        if(!同出现(叶->原文范围组.front(),给定) || !同出现(叶->原文范围组.back(),查询))return S::输入拒绝;
        const auto 名称=读取接收词面名称(采用.语言,std::string(给定),*依赖.词,*依赖.名称,保护);
        return 核验接收存在词面(E,角色,名称,*依赖.存在,*依赖.存在概念,保护) ? S::已采用 : S::输入拒绝;
    }
    if (!内嵌取值) if (const auto 真值=解码接收绑定关系真值问(采用)) {
        return 核验接收准确值叶(*this,采用.语言,*真值,角色,*依赖.词,*依赖.名称,
            *依赖.存在,*依赖.存在概念,*依赖.特征,保护,true);
    }
    const auto 被询 = 内嵌取值 ? std::nullopt : 解码接收语言疑问网(采用);
    const auto 单选 = 内嵌取值 || 被询 ? std::nullopt : 解码接收类属单选问(采用);
    const auto 人项 = 内嵌取值 || 被询 || 单选 ? std::nullopt : 解码接收类属主体填项问(采用);
    const auto 事实 = 内嵌取值 ? 解码接收认知内嵌取值(采用)
        : (被询 || 人项 || 单选 ? std::nullopt : 解码接收事实填项问(采用));
    const bool 只读祈使 = 事实 && !内嵌取值 && 读取直接只读祈使取值形状(采用.网).has_value();
    if (!被询 && !事实 && !人项 && !单选) return 采用状态::输入拒绝;
    const auto 归语法状态 = [](知识状态 状态) {
        if (状态 == 知识状态::工程未完成 || 状态 == 知识状态::额度不足) return 采用状态::资源失败;
        if (状态 == 知识状态::读取漂移) return 采用状态::前提已变化;
        if (状态 == 知识状态::内部不一致 || 状态 == 知识状态::尚未初始化)
            throw std::logic_error("formal question knowledge read invalid");
        return 状态 == 知识状态::已完成 ? 采用状态::已采用 : 采用状态::输入拒绝;
    };
    const auto 模式节点 = 被询 ? 被询->模式 : 单选 ? 单选->模式 : 人项 ? 人项->模式 : 事实->模式;
    const auto 模式 = 获取表达模式(模式节点,*依赖.词);
    if (const auto S = 归语法状态(模式.状态); S != 采用状态::已采用) return S;
    if (!模式.信息 || 模式.信息->语言节点 != 采用.语言 || 模式.信息->定义.实现知识节点)
        return 采用状态::输入拒绝;
    const auto 结构 = 获取结构概念(模式.信息->结构概念节点);
    if (const auto S = 归语法状态(结构.状态); S != 采用状态::已采用) return S;
    if (!结构.信息 || !结构.信息->定义.句型展开) return 采用状态::输入拒绝;
    const auto& 定义 = 结构.信息->定义;
    const auto 认知模板 = 内嵌取值 ? 读取认知内嵌关系(*定义.句型展开) : std::nullopt;
    const 新关系出现* 根{};
    const auto& 模板 = *定义.句型展开;
    const 新关系出现* 子项{};
    std::optional<std::array<const 新关系出现*,2>> 选择叶;
    if (单选) {
        if (定义.种类 != 新语言结构信息种类::归类 || 定义.细目 != 新语言结构目的细目::选择问
            || 模板.根.has_value()==false || 模板.根.value().表达用途 != 新表达用途::疑问
            || 模板.内容项组.size() != 3) return 采用状态::输入拒绝;
        根 = 读取认知内容项(模板,模板.根.value().内容引用);
        if (根) 选择叶 = 读取内联类属单选(模板,*根);
        if (!选择叶) return 采用状态::输入拒绝;
    } else if (内嵌取值) {
        子项 = 认知模板 ? 认知模板->内容项 : nullptr;
    } else {
        if (模板.根.has_value()==false || 模板.根.value().表达用途!=采用.网.根.value().表达用途)
            return 采用状态::输入拒绝;
        if (被询) {
            if (!读取类属真值内容(模板,根,子项)) return 采用状态::输入拒绝;
            const auto 内容=读取真值问内知态(采用.网),规格=读取真值问内知态(模板);
            if (内容.has_value()!=规格.has_value() || (内容 && (内容->态度!=规格->态度
                || 内容->内层形状!=规格->内层形状))) return 采用状态::输入拒绝;
        } else {
            子项 = 读取单项疑问内容(模板,新确认范围::填项内容,根,只读祈使,true);
        }
    }
    if ((!子项 && !选择叶) || 定义.含义角色组.size() != (单选 || (事实 && !内嵌取值) ? 5u : 4u))
        return 采用状态::输入拒绝;
    using R = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    const auto 核模板角色 = [&](const 新表达指称& 指称,R 参数,K 种类,C 类别) {
        const auto* 局部 = std::get_if<新模板局部指称>(&指称);
        if (!局部) return false;
        const auto 角色项 = std::ranges::find(定义.含义角色组,局部->局部角色,&新语言结构含义角色::局部编号);
        return 角色项 != 定义.含义角色组.end() && 角色项->参数角色 == 参数
            && 角色项->种类 == 种类 && 角色项->允许类别组 == std::vector{类别};
    };
    if (内嵌取值) {
        if (定义.种类 != 新语言结构信息种类::认知态度 || 定义.细目 != 新语言结构目的细目::陈述
            || 认知模板->外层否定 != 事实->知态持有者->外层否定
            || !核模板角色(*认知模板->持有者,R::主体,K::领域对象引用,C::存在))
            return 采用状态::输入拒绝;
    } else {
        const auto& 双方 = std::get<新内容算子>(根->内容).角色组;
        const auto 询问者 = std::ranges::find_if(双方,[](const auto& 项) { return 项.名称 == "询问者"; });
        const auto 受询者 = std::ranges::find_if(双方,[](const auto& 项) { return 项.名称 == "受询者"; });
        if (询问者 == 双方.end() || 受询者 == 双方.end()
            || !核模板角色(询问者->指称,R::询求者,K::领域对象引用,C::存在)
            || !核模板角色(受询者->指称,R::受询者,K::领域对象引用,C::存在))
            return 采用状态::输入拒绝;
    }
    if (模式.完整保护.empty() || 结构.完整保护.empty())
        throw std::logic_error("question mode protection unavailable");
    合并采用保护(保护,模式.完整保护);
    合并采用保护(保护,结构.完整保护);
    if (单选) {
        const auto& 第一 = std::get<新静态含义单元>((*选择叶)[0]->内容);
        const auto& 第二 = std::get<新静态含义单元>((*选择叶)[1]->内容);
        const auto& C1 = std::get<新概念归属谓项>(第一.谓项).概念;
        const auto& C2 = std::get<新概念归属谓项>(第二.谓项).概念;
        if (!核模板角色(第一.主体,R::主体,K::领域对象引用,C::存在)
            || !核模板角色(C1,R::归类概念,K::概念引用,C::存在概念)
            || !核模板角色(C2,R::归类概念,K::概念引用,C::存在概念)) return 采用状态::输入拒绝;
        const std::array 局部角色{std::get<新模板局部指称>(第一.主体).局部角色,
            std::get<新模板局部指称>(C1).局部角色,std::get<新模板局部指称>(C2).局部角色};
        const auto& 语法 = 模式.信息->可执行语法;
        if (语法.size() != 局部角色.size() || 语法.size() != 模式.信息->定义.适用语法编号组.size())
            return 采用状态::输入拒绝;
        for (const auto& 局部 : 局部角色) {
            const auto 声明 = std::ranges::find(定义.含义角色组,局部,&新语言结构含义角色::局部编号);
            if (声明->可选 || std::ranges::count_if(语法,[&](const auto& 项) {
                const auto* 次数 = std::get_if<新语法角色出现数约束>(&项);
                return 次数 && 次数->局部角色 == 局部 && 次数->最少 == 1 && 次数->最多 == 1;
            }) != 1) return 采用状态::输入拒绝;
        }
        const auto 词面 = 读取接收正式槽词面(单选->原文范围,单选->本文,局部角色,
            定义,模式.信息->定义,角色.消息.UTF8正文);
        if (!词面) return 采用状态::输入拒绝;
        const auto 主体名称 = 读取接收词面名称(采用.语言,(*词面)[0],*依赖.词,*依赖.名称,保护);
        if (!核验接收存在词面(单选->主体,角色,主体名称,*依赖.存在,*依赖.存在概念,保护))
            return 采用状态::输入拒绝;
        for (std::size_t i=0; i<单选->类属.size(); ++i) {
            const auto 名称 = 读取接收词面名称(采用.语言,(*词面)[i+1],*依赖.词,*依赖.名称,保护);
            const auto 状态 = 核验接收抽象类属词面(单选->类属[i],名称,*依赖.存在概念,保护);
            if (状态 != 采用状态::已采用) return 状态;
        }
        return 采用状态::已采用;
    }
    if (人项) {
        if (定义.种类 != 新语言结构信息种类::归类 || 定义.细目 != 新语言结构目的细目::填项问)
            return 采用状态::输入拒绝;
        const auto* 静态 = std::get_if<新静态含义单元>(&子项->内容);
        const auto* 谓项 = 静态 ? std::get_if<新概念归属谓项>(&静态->谓项) : nullptr;
        if (!谓项 || 静态->时间 || 静态->范围
            || !核模板角色(静态->主体,R::主体,K::查询变量,C::查询存在)
            || !核模板角色(谓项->概念,R::归类概念,K::概念引用,C::存在概念))
            return 采用状态::输入拒绝;
        const auto& X = std::get<新模板局部指称>(静态->主体).局部角色;
        const auto& 限制 = std::get<新模板局部指称>(谓项->概念).局部角色;
        const auto& 语法 = 模式.信息->可执行语法;
        if (std::ranges::count_if(语法,[](const auto& 项) {
                return !std::holds_alternative<新语法角色先后约束>(项);
            }) != 2 || 语法.size() != 模式.信息->定义.适用语法编号组.size())
            return 采用状态::输入拒绝;
        for (const auto& 局部 : {X,限制}) {
            const auto 声明 = std::ranges::find(定义.含义角色组,局部,&新语言结构含义角色::局部编号);
            if (声明->可选 || std::ranges::count_if(语法,[&](const auto& 项) {
                const auto* 次数 = std::get_if<新语法角色出现数约束>(&项);
                return 次数 && 次数->局部角色 == 局部 && 次数->最少 == 1 && 次数->最多 == 1;
            }) != 1) return 采用状态::输入拒绝;
        }
        const auto 词面 = 读取接收正式槽词面(人项->原文范围,人项->本文,
            std::array{R::主体,R::归类概念},定义,模式.信息->定义,角色.消息.UTF8正文,R::主体);
        const auto 查询词条 = 读取接收查询槽词条(*模式.信息,X);
        if (!词面 || !查询词条) return 采用状态::输入拒绝;
        const auto 材料 = 读取接收人项填问材料(采用.语言,*查询词条,(*词面)[1]);
        using S = 新接收指代调用状态;
        if (材料.状态 == S::资源失败) return 采用状态::资源失败;
        if (材料.状态 == S::前提已变化) return 采用状态::前提已变化;
        if (材料.状态 == S::目标保护未装配)
            throw std::logic_error("restricted identity providers unavailable");
        if (材料.状态 != S::已完成 || !材料.信息 || 材料.信息->限制概念 != 人项->类属
            || 材料.信息->指代定义 != 人项->指代定义) return 采用状态::输入拒绝;
        合并采用保护(保护,材料.信息->完整保护);
        return 采用状态::已采用;
    }
    if (事实) {
        if (!内嵌取值 && (定义.种类 != 新语言结构信息种类::特征值
            || 定义.细目 != (只读祈使 ? 新语言结构目的细目::指令 : 新语言结构目的细目::填项问)))
            return 采用状态::输入拒绝;
        const auto* 模板关系 = std::get_if<新定义关系实例>(&子项->内容);
        if (!模板关系 || 模板关系->定义 != 事实->关系 || 模板关系->参数组.size() != 3)
            return 采用状态::输入拒绝;
        const auto& 参数 = 模板关系->参数组;
        if (参数[0].逻辑位置 != 0 || 参数[1].逻辑位置 != 1 || 参数[2].逻辑位置 != 2
            || !核模板角色(参数[0].取值,R::主体,K::领域对象引用,C::存在)
            || !核模板角色(参数[1].取值,R::特征类型,K::特征类型引用,C::I64标量特征类型)
            || !核模板角色(参数[2].取值,R::特征值,K::查询变量,C::查询特征值))
            return 采用状态::输入拒绝;
        const auto& 文面 = 模式.信息->定义;
        const auto 词面 = [&]() -> std::optional<std::array<std::string,3>> {
            if (!内嵌取值) return 读取接收正式槽词面(事实->原文范围,事实->本文,
                std::array{R::主体,R::特征类型,R::特征值},定义,文面,角色.消息.UTF8正文,R::特征值);
            const auto 局部角色 = [](const 新表达指称& 指称) -> std::string_view {
                return std::get<新模板局部指称>(指称).局部角色;
            };
            const auto& H = *事实->知态持有者;
            const auto& 范围 = 事实->原文范围;
            auto 完整 = 读取接收正式槽词面(std::array{H.范围,范围[0],范围[1],范围[2]},事实->本文,
                std::array{局部角色(*认知模板->持有者),局部角色(参数[0].取值),局部角色(参数[1].取值),
                    局部角色(参数[2].取值)},定义,文面,角色.消息.UTF8正文,R::特征值);
            if (!完整) return {};
            const auto 名称 = 读取接收词面名称(采用.语言,(*完整)[0],*依赖.词,*依赖.名称,保护);
            if (!核验接收存在词面(H.节点,角色,名称,*依赖.存在,*依赖.存在概念,保护)) return {};
            return std::array{std::move((*完整)[1]),std::move((*完整)[2]),std::move((*完整)[3])};
        }();
        if (!词面) return 采用状态::输入拒绝;
        const auto& V = std::get<新模板局部指称>(参数[2].取值).局部角色;
        if (读取接收查询槽词条(*模式.信息,V) != 事实->查询词条) return 采用状态::输入拒绝;
        const auto 主体名称 = 读取接收词面名称(采用.语言,(*词面)[0],*依赖.词,*依赖.名称,保护);
        if (!核验接收存在词面(事实->主体,角色,主体名称,*依赖.存在,*依赖.存在概念,保护))
            return 采用状态::输入拒绝;
        const auto 类型名称 = 读取接收词面名称(采用.语言,(*词面)[1],*依赖.词,*依赖.名称,保护);
        if (!std::ranges::any_of(类型名称,[&](const auto& 项) {
            const auto* 名称 = std::get_if<概念名称关系信息>(&项);
            return 名称 && 名称->概念节点 == 事实->类型;
        })) return 采用状态::输入拒绝;
        const auto 类型 = 依赖.特征->读取正式特征类型保护(事实->类型);
        using T = 特征概念规则状态;
        if (类型.状态 == T::资源失败) return 采用状态::资源失败;
        if (类型.状态 == T::前提已变化) return 采用状态::前提已变化;
        if (类型.状态 == T::规则不支持 || 类型.状态 == T::值不存在 || 类型.状态 == T::材料类型不相容)
            return 采用状态::输入拒绝;
        if (类型.状态 != T::已完成 || !类型.信息 || 类型.保护.empty())
            throw std::logic_error("formal fact question feature evidence unavailable");
        if (类型.信息->完整域.材料类型 != 特征概念材料物理类型::I64标量
            || 类型.信息->完整域.单位 != 事实->单位) return 采用状态::输入拒绝;
        合并采用保护(保护,类型.保护);

        using RS = 统一关系状态;
        const 关系概念类 关系登记;
        if (只读祈使) {
            const auto 正式关系=关系登记.读取关系定义(事实->关系);
            if (正式关系.状态==RS::资源失败) return 采用状态::资源失败;
            if (正式关系.状态==RS::前提已变化) return 采用状态::前提已变化;
            if (正式关系.状态==RS::结构不一致 || 正式关系.状态==RS::定义冲突)
                throw std::logic_error("formal read-only request definition is invalid");
            if (正式关系.状态!=RS::已读取 || 正式关系.读据.empty()) return 采用状态::输入拒绝;
            const auto 项=std::ranges::find(正式关系.闭包,事实->关系,&统一关系定义项::身份);
            if (项==正式关系.闭包.end()) return 采用状态::输入拒绝;
            using T=统一关系信息类型;
            using V=统一关系可见性;
            constexpr std::array 类型表{T::存在,T::正式特征类型,T::带单位I64};
            std::array<bool,3> 已核{};
            for (const auto& 规格:项->定义.角色) {
                if (规格.可见性!=V::对外) continue;
                if (规格.逻辑位置<0 || 规格.逻辑位置>=static_cast<std::int64_t>(类型表.size()))
                    return 采用状态::输入拒绝;
                const auto 位=static_cast<std::size_t>(规格.逻辑位置);
                if (已核[位] || 规格.类型!=类型表[位]) return 采用状态::输入拒绝;
                已核[位]=true;
            }
            if (!std::ranges::all_of(已核,[](bool v){return v;})) return 采用状态::输入拒绝;
            合并采用保护(保护,正式关系.读据);
        } else {
            const auto 正式关系 = 关系登记.读取首批特征取值身份();
            if (正式关系.状态 == RS::资源失败) return 采用状态::资源失败;
            if (正式关系.状态 == RS::前提已变化) return 采用状态::前提已变化;
            if (正式关系.状态 == RS::定义未登记) return 采用状态::输入拒绝;
            if (正式关系.状态 != RS::已读取 || !正式关系.身份)
                throw std::logic_error("formal fact question relation identity unavailable");
            if (正式关系.身份 != 事实->关系) return 采用状态::输入拒绝;
        }
        const 关系处理服务 关系(关系登记,*依赖.存在,*依赖.特征);
        const auto 读据 = 关系.核验含义已知外参(事实->关系,
            {{0,事实->主体},{1,统一关系正式特征类型{事实->类型}}});
        if (读据.状态 == RS::资源失败) return 采用状态::资源失败;
        if (读据.状态 == RS::前提已变化) return 采用状态::前提已变化;
        if (读据.状态 == RS::结构不一致 || 读据.状态 == RS::定义冲突)
            throw std::logic_error("formal fact question relation evidence invalid");
        if (读据.状态 != RS::已读取) return 采用状态::输入拒绝;
        if (!读据.使用 || 读据.正式读据.empty()) throw std::logic_error("formal fact question relation evidence missing");
        合并采用保护(保护,读据.正式读据);
        return 采用状态::已采用;
    }
    if (定义.种类 != (读取真值问内知态(模板) ? 新语言结构信息种类::认知态度 : 新语言结构信息种类::归类)
        || 定义.细目 != 新语言结构目的细目::是非问) return 采用状态::输入拒绝;
    const auto* 类属 = std::get_if<新静态含义单元>(&子项->内容);
    if (!类属 || !核模板角色(类属->主体,R::主体,K::领域对象引用,C::存在)
        || !核模板角色(std::get<新概念归属谓项>(类属->谓项).概念,R::归类概念,K::概念引用,C::存在概念))
        return 采用状态::输入拒绝;
    const auto 词面 = 读取接收正式槽词面(被询->原文范围,被询->本文,
        std::array{R::主体,R::归类概念},定义,模式.信息->定义,角色.消息.UTF8正文);
    if (!词面) return 采用状态::输入拒绝;
    const auto 主体名称 = 读取接收词面名称(采用.语言,(*词面)[0],*依赖.词,*依赖.名称,保护);
    if (!核验接收存在词面(被询->主体,角色,主体名称,*依赖.存在,*依赖.存在概念,保护))
        return 采用状态::输入拒绝;
    const auto 概念名称 = 读取接收词面名称(采用.语言,(*词面)[1],*依赖.词,*依赖.名称,保护);
    return 核验接收抽象类属词面(被询->类属,概念名称,*依赖.存在概念,保护);
}

新语言含义采用状态 新_语言类::读回接收角色绑定(新接收统一含义结果& r,
    const 新_自然语言世界树类& 世界) const {
    using S=新来源子场景状态;
    using R=统一关系状态;
    if (!r.信息) return 采用状态::输入拒绝;
    const auto& u=*r.信息;
    const auto d=读取定量描述(u);
    if (!d || !d->引入整体()) return 采用状态::已采用;
    if (!有效(u.节点) || u.网.身份!=u.节点) throw std::logic_error("missing local binding owner");
    const auto 父=*u.网.所属语言场景;
    const auto& 场景=世界.场景服务_;
    // 场景绑定按实际采用身份定位。相同的词、类别或数量不能作为复用键。
    const auto x=场景.读取来源子场景(父,u.节点);
    if (x.状态==S::资源失败) return 采用状态::资源失败;
    if (x.状态==S::前提已变化) return 采用状态::前提已变化;
    if (x.状态!=S::已存在 || !x.信息 || x.信息->来源节点!=u.节点 || x.信息->父场景节点!=父
        || x.完整保护.empty()) throw std::logic_error("missing adopted role binding");
    const auto 子=x.信息->场景节点;
    合并采用保护(r.完整保护,x.完整保护);
    // 用正式的场景直接父子关系独立核验。这里判断的是语言场景结构，不是原话的现实真值。
    const 关系概念类 登记;
    稳定编码 归属{},句型{};
    const auto 核验=读取内部场景归属句型(登记,归属,句型,r.完整保护);
    if (核验!=采用状态::已采用) return 核验;
    const 关系处理服务 服务(登记,世界.存在服务_,世界.特征服务_,nullptr,nullptr,nullptr,nullptr,nullptr,&场景);
    const auto 关系=服务.判断关系({归属,{{0,统一关系普通场景{父}},{1,统一关系普通场景{子}}}});
    if (关系.状态==R::资源失败) return 采用状态::资源失败;
    if (关系.状态==R::前提已变化) return 采用状态::前提已变化;
    if (关系.状态!=R::成立 || !关系.已核使用 || 关系.正式读据.empty())
        throw std::logic_error("local containment not established");
    合并采用保护(r.完整保护,关系.正式读据);
    const auto 内部=场景.获取场景(子);
    if (!内部 || 内部->父场景节点!=父) return 采用状态::前提已变化;
    r.整体绑定=新接收整体绑定{归属,句型,父,子,d->类别,d->数量,
        内部->直接成员存在组.size(),内部->直接子场景组.size()};
    return 采用状态::已采用;
}

新接收统一含义结果 新_语言类::读取正式接收统一含义(const 新接收认知来源键& 来源) const {
    try {
        if (!有效(来源.接收消息节点) || 来源.原文起点 != 0 || !来源.原文终点 || !来源.根出现路径.empty())
            return {采用状态::输入拒绝};
        auto 结果 = [&] {
            std::lock_guard 锁(新语言互斥);
            return 读取接收统一含义已加锁(来源, false, 入站统一种类::全部);
        }();
        if (!结果.信息) return 结果;
        const auto& 网 = 结果.信息->网;
        const bool 疑问 = 网.根.value().表达用途 == 新表达用途::疑问
            || 读取直接只读祈使取值形状(网).has_value();
        const bool 准确值 = 解码接收事实准确值陈述网(*结果.信息).has_value();
        const bool 认知 = 读取认知内嵌类属(网).has_value();
        const bool 认知取值 = 读取认知内嵌关系(网).has_value();
        const bool 场景调整 = 是场景调整需求复合含义(*结果.信息);
        const auto 需求 = 解码接收需求网(*结果.信息);
        const bool 直接方向 = 需求 && 需求->方向;
        if (!疑问 && !准确值 && !认知 && !认知取值 && !场景调整 && !直接方向 && !读取定量描述(*结果.信息) && !读取原文关系描述(*结果.信息)
            && !解码方向称名(*结果.信息) && !std::ranges::any_of(网.内容项组,[&](const auto& 项) {
            const auto* 事件 = std::get_if<新事件含义单元>(&项.内容);
            const auto* 篇章 = std::get_if<新篇章组合>(&项.内容);
            const auto* 关系 = std::get_if<新定义关系实例>(&项.内容);
            return 是限域关系陈述(网,项) ||
                (关系 && (读取二元存在关系外参(*关系) || 读取实例归类关系外参(*关系))) || (事件 && 事件->动作发生) || 读取未限定状态变化(项)
                || (篇章 && 篇章->种类 == 新篇章组合种类::文本顺序)
                || (项.所用知识组.size() == 1 && 读取否定归类子项(网,项))
                || 读取内联并列归类(网,项).has_value() || 读取内联共享主体动作(网,项).has_value()
                || 读取内联转折否定归类(网,项).has_value()
                || 是普通子句篇章(网,项)
                || (网.根.value().表达用途 == 新表达用途::陈述 && 是双分支条件算子(项));
        })) return 结果;
        const auto 角色 = 读取入站文本角色(来源.接收消息节点);
        using R = 新接收指代调用状态;
        if (角色.状态 == R::资源失败) return {采用状态::资源失败};
        if (角色.状态 == R::前提已变化 || 角色.状态 == R::引用失效 || 角色.状态 == R::未找到)
            return {采用状态::前提已变化};
        if (角色.状态 != R::已完成 || !角色.信息)
            throw std::logic_error("formal language source role evidence invalid");
        const auto 状态 = 疑问 ? 核验接收语言疑问(*结果.信息,*角色.信息,结果.完整保护)
            : 准确值 ? 核验接收事实准确值陈述(*结果.信息,*角色.信息,结果.完整保护)
            : 认知 ? 核验接收认知内嵌类属(*结果.信息,*角色.信息,结果.完整保护)
            : 认知取值 ? 核验接收语言疑问(*结果.信息,*角色.信息,结果.完整保护,true)
            : 场景调整 ? 核验接收场景调整复合含义(*结果.信息,*角色.信息,结果.完整保护,false)
            : 核验接收结构化陈述(*结果.信息,*角色.信息,结果.完整保护);
        if (状态 != 采用状态::已采用)
            return {状态 == 采用状态::输入拒绝 ? 采用状态::前提已变化 : 状态};
        if (const auto 投影=读取定量描述(*结果.信息);投影 && 投影->引入整体()) {
            const auto* 世界=[&]{
                std::lock_guard 锁(新语言互斥);
                if (!接收正式语言依赖_) throw std::logic_error("missing language world");
                return 接收正式语言依赖_->世界;
            }();
            const auto 绑定=读回接收角色绑定(结果,*世界);
            if (绑定!=采用状态::已采用) return {绑定};
        }
        复核接收正式语言保护(结果.完整保护,角色.信息->证据预期);
        return 结果;
    } catch (采用状态 状态) { return {状态}; }
    catch (const std::bad_alloc&) { return {采用状态::资源失败}; }
    catch (const std::length_error&) { return {采用状态::资源失败}; }
}

新定量前提读取结果 新_语言类::读取正式定量前提(const 新接收认知来源& 来源) const {
    if (!有效(来源.采用含义节点)) return {采用状态::输入拒绝};
    // 原所有者核原消息、当前双方、句型、词段、单次选义与计量材料。
    auto r=读取正式接收统一含义(来源.键);
    if (r.状态!=采用状态::已采用) return {r.状态};
    if (!r.信息 || r.完整保护.empty()) throw std::logic_error("missing premise evidence");
    const auto& u=*r.信息;
    if (u.节点!=来源.采用含义节点 || u.来源!=来源.键) return {采用状态::前提已变化};
    const auto h=读取定量描述(u);
    if (!h || h->引入整体()) return {采用状态::输入拒绝};
    if (!有效(u.原文材料) || u.网.身份!=u.节点 || !u.网.所属语言场景 || !有效(*u.网.所属语言场景) || !有效(u.说话者) || !有效(u.受话者))
        return {采用状态::输入拒绝};
    try {
        return {采用状态::已采用,新定量前提读据{来源,u.原文材料,*u.网.所属语言场景,u.说话者,u.受话者,
            h->提出.编号,h->约束.编号,h->归类.编号,h->归类.原文范围组.front(),
            h->约束.原文范围组.back(),u.网.根->表达用途,h->类别,h->数量},std::move(r.完整保护)};
    } catch (const std::bad_alloc&) { return {采用状态::资源失败}; }
    catch (const std::length_error&) { return {采用状态::资源失败}; }
}

新接收统一含义结果 新_语言类::读取接收认知主张(const 新接收认知来源键& 来源) const {
    if (!有效(来源.接收消息节点) || 来源.原文起点 != 0 || !来源.原文终点 || !来源.根出现路径.empty())
        return {采用状态::输入拒绝};
    try {
        std::lock_guard 锁(新语言互斥);
        return 读取接收统一含义已加锁(来源, false, 入站统一种类::认知主张);
    } catch (采用状态 状态) { return {状态}; }
    catch (const std::bad_alloc&) { return {采用状态::资源失败}; }
    catch (const std::length_error&) { return {采用状态::资源失败}; }
}

新接收统一含义结果 新_语言类::建立或取得接收认知主张(
    const 新接收统一含义& 采用, std::span<const 基础联合节点快照> 读据, const 新_自然语言世界树类& 世界) {
    return 建立或取得接收统一含义(采用, 读据, 世界, nullptr, nullptr, nullptr, true);
}

新接收统一含义结果 新_语言类::建立或取得接收需求含义(
    const 新接收统一含义& 采用, std::span<const 基础联合节点快照> 解释读据,
    const 新_自然语言世界树类& 世界, const 新_存在类& 存在, const 新_特征类& 特征, const 新接收词序凭据* 凭据) {
    return 建立或取得接收统一含义(采用, 解释读据, 世界, &存在, &特征, nullptr,false,nullptr,false,
        凭据 ? &凭据->词序() : nullptr);
}

新接收统一含义结果 新_语言类::建立或取得接收身份含义(
    const 新接收统一含义& 采用, std::span<const 基础联合节点快照> 解释读据,
    const 新_自然语言世界树类& 世界, const 新_词类& 词) {
    return 建立或取得接收统一含义(采用, 解释读据, 世界, nullptr, nullptr, &词);
}

新接收统一含义结果 新_语言类::建立或取得接收语言陈述(
    const 新接收统一含义& 采用, std::span<const 基础联合节点快照> 解释读据,
    const 新_自然语言世界树类& 世界, const 新_存在类& 存在, const 概念_存在类& 概念, const 新_词类& 词) {
    return 建立或取得接收统一含义(采用,解释读据,世界,&存在,nullptr,&词,false,&概念);
}

新接收统一含义结果 新_语言类::建立或取得接收语言疑问(
    const 新接收统一含义& 采用, std::span<const 基础联合节点快照> 解释读据,
    const 新_自然语言世界树类& 世界, const 新_存在类& 存在, const 概念_存在类& 概念, const 新_词类& 词) {
    return 建立或取得接收统一含义(采用,解释读据,世界,&存在,nullptr,&词,false,&概念,true);
}

新接收统一含义结果 新_语言类::建立或取得接收统一含义(
    const 新接收统一含义& 采用, std::span<const 基础联合节点快照> 解释读据,
    const 新_自然语言世界树类& 世界, const 新_存在类* 存在, const 新_特征类* 特征, const 新_词类* 词,
    bool 认知主张, const 概念_存在类* 陈述概念, bool 疑问, const 新接收词序* 词序) {
    try {
        const auto& 来源=采用.来源;
        if(有效(采用.节点)||采用.网.身份||!采用.网.所属语言场景||!有效(采用.语言)||解释读据.empty()
            || !有效(来源.接收消息节点)||来源.原文起点!=0||来源.原文终点==0||!来源.根出现路径.empty())
            return {采用状态::输入拒绝};
        const bool 身份自述 = 词 && !陈述概念;
        const auto 身份 = 身份自述 ? 解码接收身份网(采用) : std::nullopt;
        const bool 场景调整 = 陈述概念 && !疑问 && 是场景调整需求复合含义(采用);
        const auto 陈述 = 陈述概念 && !疑问 && !场景调整 ? 解码接收语言陈述网(采用) : std::nullopt;
        const auto 定量=读取定量描述(采用);
        const bool 描述 = 陈述概念 && !疑问 && (读取原文关系描述(采用) || 定量);
        const bool 引入整体 = 描述 && 定量 && 定量->引入整体();
        const bool 称名 = 陈述概念 && !疑问 && !陈述 && 解码方向称名(采用).has_value();
        const bool 准确值 = 陈述概念 && !疑问 && !陈述 && 解码接收事实准确值陈述网(采用).has_value();
        const bool 认知 = 陈述概念 && !疑问 && !陈述 && !准确值 && 解码接收认知内嵌类属(采用).has_value();
        const bool 认知取值 = 陈述概念 && !疑问 && !陈述 && !准确值 && !认知
            && 解码接收认知内嵌取值(采用).has_value();
        const bool 人项填问 = 疑问 && 解码接收类属主体填项问(采用).has_value();
        const bool 类属单选 = 疑问 && 解码接收类属单选问(采用).has_value();
        const auto 绑定真值=疑问 ? 解码接收绑定关系真值问(采用) : std::nullopt;
        const auto 只读祈使=疑问 && 读取直接只读祈使取值形状(采用.网)
            ? 解码接收事实填项问(采用) : std::nullopt;
        const auto* 组合填问=疑问 ? 读取组合关系填问(采用) : nullptr;
        const bool 被询 = 疑问 && (组合填问 || 人项填问 || 类属单选 || 绑定真值 || 只读祈使
            || 解码接收语言疑问网(采用)
            || (采用.网.根.value().表达用途==新表达用途::疑问 && 解码接收事实填项问(采用)));
        const auto 投影 = 身份自述 || 认知主张 || 陈述概念 ? std::nullopt : 解码接收需求网(采用);
        const auto* 引文 = 认知主张 ? 接收认知引文项(采用) : nullptr;
        const bool 待决 = !身份自述 && !认知主张 && !陈述概念 && !投影;
        if ((身份自述 && !身份) || (认知主张 && !引文)
            || (陈述概念 && !陈述 && !描述 && !称名 && !准确值 && !认知 && !认知取值 && !被询 && !场景调整)
            || (待决 && !是同源待决需求网(采用)))
            return {采用状态::输入拒绝};
        const auto 种类 = 认知主张 ? 入站统一种类::认知主张
            : 身份自述 ? 入站统一种类::身份自述
            : 疑问 ? 入站统一种类::语言疑问
            : 场景调整 ? 入站统一种类::场景调整
            : 陈述概念 ? 入站统一种类::语言陈述 : 入站统一种类::需求;
        const bool 复核正式语言 = 疑问 || 描述 || 称名 || 准确值 || 认知 || 认知取值 || 场景调整 || (投影 && 投影->方向)
            || (陈述 && std::ranges::any_of(*陈述,需复核结构化陈述));
        const bool 需要完整模式读据 = 组合填问 || 描述 || 称名 || 人项填问 || 类属单选 || 绑定真值 || 只读祈使 || (陈述 && std::ranges::any_of(*陈述,[](const auto& 项) {
            return 是中性句组(项) || 是否定陈述(项) || std::holds_alternative<接收内联转折否定归类端>(项.内容)
                || std::holds_alternative<接收共享主体动作端>(项.内容)
                || std::holds_alternative<接收状态变化端>(项.内容)
                || std::holds_alternative<接收直接组成端>(项.内容) || 是显式关系归类陈述(项)
                || 是普通子句篇章(项) || 是条件陈述(项);
        }));
        const auto 同次采用 = [&](const 新接收统一含义& 已有) {
            auto 网 = 已有.网;
            网.身份.reset();
            return 网 == 采用.网 && 已有.语言 == 采用.语言 && 已有.原文材料 == 采用.原文材料
                && 已有.说话者 == 采用.说话者 && 已有.受话者 == 采用.受话者;
        };
        bool 首次采用 = true;
        if (复核正式语言) {
            std::lock_guard 锁(新语言互斥);
            const auto 已有 = 读取接收统一含义已加锁(来源,false,入站统一种类::全部);
            if (已有.信息 && !同次采用(*已有.信息)) return {采用状态::来源冲突};
            首次采用 = !已有.信息;
        }
        const auto 角色=读取入站文本角色(来源.接收消息节点);
        if (角色.信息 && 角色.信息->消息.来源.方向==新外设消息方向::文件读取
            && (种类!=入站统一种类::语言陈述 || 采用.网.根.value().表达用途!=新表达用途::陈述))
            return {采用状态::输入拒绝};
        using R=新接收指代调用状态;
        if(角色.状态==R::资源失败) return {采用状态::资源失败};
        if(角色.状态==R::前提已变化) return {采用状态::前提已变化};
        if(角色.状态!=R::已完成 || !角色.信息 || !角色.信息->事实
            || 角色.信息->说话者!=采用.说话者 || 角色.信息->受话者!=采用.受话者
            || 角色.信息->消息.正文材料节点!=采用.原文材料
            || 角色.信息->消息.消息节点!=来源.接收消息节点
            || static_cast<std::uint64_t>(std::ranges::count_if(角色.信息->消息.UTF8正文,
                [](unsigned char b){return (b&0xc0u)!=0x80u;}))!=来源.原文终点)
            return {采用状态::输入拒绝};
        const auto 场景=世界.读取接收来源场景(来源.接收消息节点);
        if(场景.状态==新来源子场景状态::资源失败) return {采用状态::资源失败};
        if(场景.状态==新来源子场景状态::前提已变化) return {采用状态::前提已变化};
        if(场景.状态!=新来源子场景状态::已存在 || !场景.信息
            || 场景.信息->场景节点!=采用.网.所属语言场景 || 场景.完整保护.empty())
            return {采用状态::输入拒绝};
        if (身份) {
            const auto 端组 = 世界.读取接收局部对象组(来源.接收消息节点);
            if (端组.状态 == 新来源子场景状态::资源失败) return {采用状态::资源失败};
            if (端组.状态 == 新来源子场景状态::前提已变化) return {采用状态::前提已变化};
            if (端组.状态 != 新来源子场景状态::已存在) return {采用状态::输入拒绝};
            const auto 查端 = [&](稳定编码 端, 新含义原文范围 范围) -> std::optional<稳定编码> {
                if (!std::ranges::any_of(解释读据, [端](const auto& 快照) { return 快照.结构.节点.编码 == 端; }))
                    return {};
                const auto it = std::ranges::find(端组.对象组, 端, &新接收局部对象信息::存在);
                const auto 起点 = static_cast<std::uint64_t>(范围.起始);
                if (it == 端组.对象组.end() || it->场景 != 场景.信息->场景节点 || it->声明.构式 != 身份->模式
                    || it->声明.起始标量 != 起点 || it->声明.结束标量 != 起点 + static_cast<std::uint64_t>(范围.长度))
                    return {};
                return it->声明.前置来源;
            };
            const auto 主体源 = 查端(身份->第一人称, 身份->第一人称范围);
            const auto 目标源 = 查端(身份->专名, 身份->专名范围);
            if (!主体源 || !目标源 || 主体源 != 目标源) return {采用状态::输入拒绝};
            const auto 模式 = 获取表达模式(身份->模式, *词);
            if (模式.状态 == 知识状态::工程未完成) return {采用状态::资源失败};
            if (模式.状态 == 知识状态::读取漂移) return {采用状态::前提已变化};
            if (!模式.信息 || 模式.信息->语言节点 != 采用.语言 || 模式.信息->定义.实现知识节点)
                return {采用状态::输入拒绝};
            const auto 结构 = 获取结构概念(模式.信息->结构概念节点);
            if (结构.状态 == 知识状态::工程未完成) return {采用状态::资源失败};
            if (结构.状态 == 知识状态::读取漂移) return {采用状态::前提已变化};
            if (!结构.信息 || 结构.信息->定义.种类 != 新语言结构信息种类::同一指认
                || 结构.信息->定义.细目 != 新语言结构目的细目::陈述
                || !结构.信息->定义.句型展开)
                return {采用状态::输入拒绝};
            const auto& 模板 = *结构.信息->定义.句型展开;
            const auto 项 = std::ranges::find(模板.内容项组,模板.根.value().内容引用,&新关系出现::编号);
            const auto* 静态 = 项 == 模板.内容项组.end() ? nullptr : std::get_if<新静态含义单元>(&项->内容);
            const auto* 指认 = 静态 ? std::get_if<新同一指认谓项>(&静态->谓项) : nullptr;
            if (!指认 || 模板.根.value().表达用途 != 新表达用途::陈述)
                return {采用状态::输入拒绝};
            const auto& 声明 = 结构.信息->定义.含义角色组;
            using 参数 = 新语言知识参数角色;
            const auto 是身份端 = [&](const 新表达指称& 材料, 参数 角色) {
                const auto* 局部 = std::get_if<新模板局部指称>(&材料);
                if (!局部) return false;
                const auto 端 = std::ranges::find(声明,局部->局部角色,&新语言结构含义角色::局部编号);
                return 端 != 声明.end() && !端->可选 && 端->参数角色 == 角色
                    && 端->种类 == 新语言知识角色种类::领域对象引用
                    && 端->允许类别组 == std::vector{新语言知识角色类别::存在};
            };
            if (声明.size() != 2 || !是身份端(静态->主体,参数::主体)
                || !是身份端(指认->另一指称,参数::目标存在)) return {采用状态::输入拒绝};
        }
        std::vector<基础联合节点快照> 关系读据;
        if (复核正式语言) {
            const auto 状态 = 疑问 ? 核验接收语言疑问(采用,*角色.信息,关系读据)
                : 准确值 ? 核验接收事实准确值陈述(采用,*角色.信息,关系读据)
                : 认知 ? 核验接收认知内嵌类属(采用,*角色.信息,关系读据)
                : 认知取值 ? 核验接收语言疑问(采用,*角色.信息,关系读据,true)
                : 场景调整 ? 核验接收场景调整复合含义(采用,*角色.信息,关系读据,首次采用)
                : 核验接收结构化陈述(采用,*角色.信息,关系读据,首次采用);
            if (状态 != 采用状态::已采用) return {状态};
        }
        if ((绑定真值 || 只读祈使) && 首次采用) {
            using U=统一关系状态;
            const auto 句型=关系概念类{}.读取先天句型组(只读祈使 ? 只读祈使->关系 : 绑定真值->关系);
            if (句型.状态==U::资源失败) return {采用状态::资源失败};
            if (句型.状态==U::前提已变化) return {采用状态::前提已变化};
            if (句型.状态==U::结构不一致 || 句型.状态==U::定义冲突)
                throw std::logic_error("registered bound polar pattern is invalid");
            if (句型.状态!=U::已读取 || 句型.读据.empty()) return {采用状态::输入拒绝};
            const auto 是正式询求=[&](const auto& q) {
                if (只读祈使) return q.用途==新表达用途::祈使
                    && q.输入角色位==std::vector<std::int64_t>{0,1}
                    && q.待求角色位==std::vector<std::int64_t>{2};
                return q.用途==新表达用途::疑问 && q.待求角色位.empty()
                    && q.输入角色位==std::vector<std::int64_t>{0,1,2};
            };
            if (std::ranges::count_if(句型.句型组,是正式询求)!=1) return {采用状态::输入拒绝};
            合并采用保护(关系读据,句型.读据);
        }
        if (需要完整模式读据 && 首次采用) {
            if (!词) throw std::logic_error("formal statement word provider unavailable");
            std::vector<基础联合节点快照> 当前全集;
            const auto 当前模式 = 枚举全部表达模式(采用.语言,*词,true,&当前全集);
            if (当前模式.状态 == 知识状态::读取漂移) return {采用状态::前提已变化};
            if (当前模式.状态 == 知识状态::工程未完成 || 当前模式.状态 == 知识状态::额度不足)
                return {采用状态::资源失败};
            if (当前模式.状态 != 知识状态::已完成 || 当前全集.empty())
                throw std::logic_error("formal statement mode catalog unavailable");
            const auto 编码 = [](const 基础联合节点快照& 快照) { return 快照.结构.节点.编码; };
            const auto 原语种 = std::ranges::find(解释读据,采用.语言,编码);
            const auto 现语种 = std::ranges::find(当前全集,采用.语言,编码);
            if (现语种 == 当前全集.end()) throw std::logic_error("formal statement catalog omitted its language");
            if (原语种 == 解释读据.end()) return {采用状态::输入拒绝};
            if (!同采用联合(*原语种,*现语种)) return {采用状态::前提已变化};
            for (const auto& 快照 : 当前全集) {
                const auto 原快照 = std::ranges::find(解释读据,编码(快照),编码);
                if (原快照 == 解释读据.end()) return {采用状态::输入拒绝};
                if (!同采用联合(*原快照,快照)) return {采用状态::前提已变化};
            }
        }
        const auto 核对陈述端点 = [&](const 新绑定指称& 端) {
            if (端.类别 == 新指称类别::存在) {
                const auto E = 存在->读取存在身份保护(端.节点);
                if (E.状态 == 基础结构操作状态::资源失败) return 采用状态::资源失败;
                if (E.前提已变化) return 采用状态::前提已变化;
                if (!E.信息 || E.预期节点组.empty()) return 采用状态::输入拒绝;
                关系读据.insert(关系读据.end(),E.预期节点组.begin(),E.预期节点组.end());
            } else {
                const auto C = 陈述概念->读取普通存在概念定义保护(端.节点);
                if (C.状态 == 正式概念读取状态::依赖未就绪) return 采用状态::资源失败;
                if (C.状态 == 正式概念读取状态::前提已变化) return 采用状态::前提已变化;
                if (C.状态==正式概念读取状态::非本提供者概念 && 采用.网.内容项组.size()==1)
                    return 核验词典归类身份(端.节点,*陈述概念,关系读据);
                if (!C.信息 || C.信息->种类 != 存在概念种类::抽象 || C.完整保护组.empty())
                    return 采用状态::输入拒绝;
                关系读据.insert(关系读据.end(),C.完整保护组.begin(),C.完整保护组.end());
            }
            return 采用状态::已采用;
        };
        if (陈述) for (const auto& 项 : *陈述) {
            if (需复核结构化陈述(项)) continue;
            const auto 模式 = 获取表达模式(项.模式,*词);
            if (模式.状态 == 知识状态::工程未完成 || 模式.状态 == 知识状态::额度不足)
                return {采用状态::资源失败};
            if (模式.状态 == 知识状态::读取漂移) return {采用状态::前提已变化};
            if (!模式.信息 || 模式.信息->语言节点 != 采用.语言
                || 模式.信息->定义.实现知识节点) return {采用状态::输入拒绝};
            const auto 结构 = 获取结构概念(模式.信息->结构概念节点);
            if (结构.状态 == 知识状态::工程未完成 || 结构.状态 == 知识状态::额度不足)
                return {采用状态::资源失败};
            if (结构.状态 == 知识状态::读取漂移) return {采用状态::前提已变化};
            if (!结构.信息 || 结构.信息->定义.细目 != 新语言结构目的细目::陈述
                || !结构.信息->定义.句型展开) return {采用状态::输入拒绝};
            const auto& 定义 = 结构.信息->定义;
            const auto& 网 = *定义.句型展开;
            const auto& 顶 = 网.根.value();
            const auto 根 = std::ranges::find(网.内容项组,顶.内容引用,&新关系出现::编号);
            if (顶.表达用途 != 新表达用途::陈述) return {采用状态::输入拒绝};
            if (const auto* 端 = std::get_if<接收归类端>(&项.内容)) {
                const auto* 静态 = std::get_if<新静态含义单元>(&根->内容);
                if (定义.种类 != 新语言结构信息种类::归类 || !静态
                    || !std::holds_alternative<新概念归属谓项>(静态->谓项)) return {采用状态::输入拒绝};
                for (const auto& 材料 : {新绑定指称{新指称类别::存在,端->主体},新绑定指称{新指称类别::概念,端->类属}}) {
                    const auto 状态 = 核对陈述端点(材料);
                    if (状态 != 采用状态::已采用) return {状态};
                }
            } else if (const auto* 端 = std::get_if<接收篇章端>(&项.内容)) {
                const auto* 篇章 = std::get_if<新篇章组合>(&根->内容);
                if ((定义.种类 != 新语言结构信息种类::复合含义 && 定义.种类 != 新语言结构信息种类::方法)
                    || !篇章 || 篇章->种类 != 端->种类
                    || !核对接收子句文面(端->子项范围,篇章->有序子项组,网,模式.信息->定义))
                    return {采用状态::输入拒绝};
                const auto& 语法 = 模式.信息->可执行语法;
                if (语法.size() != 模式.信息->定义.适用语法编号组.size())
                    return {采用状态::输入拒绝};
                if (std::ranges::any_of(语法,[](const auto& 约束) {
                    return !std::holds_alternative<新语法角色出现数约束>(约束) && !std::holds_alternative<新语法角色先后约束>(约束);
                })) {
                    std::vector<新语法子项绑定> 子项绑定;
                    子项绑定.reserve(篇章->有序子项组.size());
                    for (std::size_t i=0; i<篇章->有序子项组.size(); ++i) {
                        const auto 子项 = std::ranges::find(网.内容项组,篇章->有序子项组[i],&新关系出现::编号);
                        const auto& 槽 = std::get<新模板子含义槽>(子项->内容);
                        const auto 实际子项 = 端->子项编号.at(i);
                        子项绑定.push_back({槽.局部角色,采用.网,实际子项,读实际陈述子模式(采用.网,实际子项)});
                    }
                    const auto 判定 = 判定正式语法子项条件(语法,子项绑定);
                    if (判定 == 新语法子项条件判定::技术失败)
                        throw std::logic_error("formal discourse syntax binding invalid");
                    if (判定 != 新语法子项条件判定::成立) return {采用状态::输入拒绝};
                }
            } else {
                throw std::logic_error("statement owner verification branch missing");
            }
            for (const auto* 保护 : {&模式.完整保护,&结构.完整保护})
                关系读据.insert(关系读据.end(),保护->begin(),保护->end());
        }
        if (待决) {
            const auto 定义=关系概念类{}.读取首批特征取值身份();
            using U=统一关系状态;
            if (定义.状态==U::资源失败) return {采用状态::资源失败};
            if (定义.状态==U::前提已变化) return {采用状态::前提已变化};
            const auto 关系=std::ranges::find_if(采用.网.内容项组, [](const auto& 项) {
                return std::holds_alternative<新定义关系实例>(项.内容);
            });
            if (定义.状态!=U::已读取 || !定义.身份 || 关系==采用.网.内容项组.end()
                || *定义.身份!=std::get<新定义关系实例>(关系->内容).定义) return {采用状态::输入拒绝};
        }
        if(投影 && !投影->方向) {
            const 关系概念类 登记;
            const auto 定义=登记.读取首批特征取值身份();
            using U=统一关系状态;
            if(定义.状态==U::资源失败) return {采用状态::资源失败};
            if(定义.状态==U::前提已变化) return {采用状态::前提已变化};
            if(定义.身份!=投影->关系) return {采用状态::输入拒绝};
            std::vector<统一关系绑定> 参数{{0,投影->E},{1,统一关系正式特征类型{投影->C}}};
            if(投影->V) 参数.push_back({2,统一关系带单位I64{
                std::get<std::int64_t>(投影->V->准确值),投影->V->单位}});
            auto 使用=关系处理服务{登记,*存在,*特征}.形成关系使用(投影->关系,std::move(参数));
            if(使用.状态==U::资源失败) return {采用状态::资源失败};
            if(使用.状态==U::前提已变化) return {采用状态::前提已变化};
            if(!使用.使用 || 使用.正式读据.empty()) return {采用状态::输入拒绝};
            关系读据=std::move(使用.正式读据);
        }

        std::lock_guard 锁(新语言互斥);
        auto 已有=读取接收统一含义已加锁(来源,false,种类);
        if(已有.信息) {
            if (!同次采用(*已有.信息)) return {采用状态::来源冲突};
            if (复核正式语言) {
                const std::vector<基础联合节点快照> 本次解释保护(解释读据.begin(),解释读据.end());
                合并采用保护(已有.完整保护,本次解释保护);
                合并采用保护(已有.完整保护,场景.完整保护);
                合并采用保护(已有.完整保护,关系读据);
                复核接收正式语言保护(已有.完整保护,角色.信息->证据预期);
            }
            已有.状态=采用状态::精确重复;
            return 已有;
        }
        if(查采用源已加锁(来源)) return {采用状态::来源冲突};
        if ((场景调整 || 需要完整模式读据) && !首次采用) return {采用状态::前提已变化};
        if(待决) {
            auto 原材料=读取接收统一含义已加锁(来源,true);
            if(原材料.待决材料) return 原材料;
        }

        组织读取现场 现场;
        const auto 并读据=[&](const auto& 读据){
            for(const auto& 快照:读据) {
                const auto [it,新增]=现场.快照.try_emplace(快照.结构.节点.编码,快照);
                if(!新增 && !同一联合(it->second,快照)) throw 采用状态::前提已变化;
            }
        };
        并读据(解释读据);
        并读据(场景.完整保护);
        并读据(关系读据);
        if (引文 && !接收认知引文同源(现场, 采用, *引文)) return {采用状态::输入拒绝};
        组织写入现场 写;
        std::optional<std::size_t> 词序根;
        if (词序) {
            if (!待决 || !同源待决词序(现场,*词序,采用,&角色.信息->消息.UTF8正文)) return {采用状态::输入拒绝};
            词序根=写.写(*词序);
        }
        const auto 网节点=写.写(采用.网);
        const auto 根=写.请求.新节点组.size();
        基础组内新节点 采用根;
        采用根.字段组={
            {节点类型字段,采用键(待决 ? U键::关系根待决类型 : U键::关系根采用类型)},
            {采用键(待决 ? U键::待决来源消息 : U键::来源消息),来源.接收消息节点},
            {采用键(U键::来源范围),基础值{std::vector<std::uint64_t>{来源.原文起点,来源.原文终点}}},
            {采用键(U键::来源路径),基础值{来源.根出现路径}},
            {采用键(U键::原文材料),采用.原文材料},
            {采用键(U键::语言),采用.语言},
            {采用键(U键::场景),*采用.网.所属语言场景},
            {采用键(U键::说话者),采用.说话者},
            {采用键(U键::受话者),采用.受话者},
            {采用键(U键::关系根),基础组内节点引用{网节点}}
        };
        if (词序根) 采用根.字段组.push_back({组键(组织键::待决词序),基础组内节点引用{*词序根}});
        写.请求.新节点组.push_back(std::move(采用根));
        if(!写.保护(现场)) return {采用状态::前提已变化};
        写.请求.只读预期=角色.信息->证据预期;
        if (引入整体) {
            const auto 状态=世界.准备接收内部场景(场景,写.请求,基础组内节点引用{根});
            if (状态==新存在操作状态::前提已变化) return {采用状态::前提已变化};
            if (状态!=新存在操作状态::已完成) throw std::logic_error("invalid local role preparation");
        }
        const auto 发布=全局基础数据集.原子追加节点组(写.请求);
        using P=基础节点组追加状态;
        if(发布.状态==P::资源失败) return {采用状态::资源失败};
        if(发布.状态==P::预期不符 || 发布.状态==P::节点不存在 || 发布.状态==P::引用不存在)
            return {采用状态::前提已变化};
        组织要求(发布.状态==P::已完成 && 发布.新节点组.size()==写.请求.新节点组.size());
        auto 读回=读取接收统一含义已加锁(来源,待决,种类);
        const auto& 材料=待决 ? 读回.待决材料 : 读回.信息;
        组织要求(材料 && 材料->节点==发布.新节点组.at(根));
        if (词序根) 组织要求(读回.词序节点==发布.新节点组.at(*词序根) && 读回.词序==*词序);
        return 读回;
    } catch(采用状态 状态) { return {状态}; }
    catch(const std::bad_alloc&) { return {采用状态::资源失败}; }
    catch(const std::length_error&) { return {采用状态::资源失败}; }
}

namespace {
新词典归类材料信息 读取词典语言行(组织读取现场& 读, 稳定编码 行根) {
    组织要求(读.整数(行根, 组织键::类型) == 106);
    std::set<稳定编码> 路径;
    新词典归类材料信息 结果{行根,
        组织读值<新词典归类材料定义>(读, 读.引用(行根, 组织键::定义), 路径), {}};
    const auto 解读 = 读.字段(行根, 组织键::词典归类解读);
    if (!解读.empty()) {
        组织要求(解读.size() == 1);
        结果.概念解读 = 组织读值<新词典归类概念解读>(读, std::get<稳定编码>(解读.front()), 路径);
    }
    return 结果;
}

bool 是正式词典语言行(稳定编码 R) {
    if (!有效(R) || !有效(组键(组织键::登记根))) return false;
    const auto 登记 = 全局基础数据集.查询目标字段(R, 组键(组织键::词典材料登记));
    return std::any_of(登记.begin(), 登记.end(), [](const auto& 字段) {
        return 字段.所属节点 == 组键(组织键::登记根);
    });
}

std::vector<新词典归类材料信息> 查询词典语言行(组织读取现场& 读, 稳定编码 Q) {
    std::vector<新词典归类材料信息> 结果;
    for (const auto& 字段 : 读.字段(组键(组织键::登记根), 组织键::词典材料登记)) {
        const auto 行根 = std::get<稳定编码>(字段);
        if (读.引用(行根, 组织键::来源) == Q)
            结果.push_back(读取词典语言行(读, 行根));
    }
    return 结果;
}

bool 补充词典语言引用身份(组织写入现场& 写) {
    const auto 结果 = 全局基础数据集.查询节点组完整结构({写.引用组.begin(), 写.引用组.end()});
    if (结果.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (结果.状态 == 基础结构操作状态::节点不存在) return false;
    if (结果.状态 != 基础结构操作状态::已完成)
        throw std::logic_error("词典语言材料的引用身份读取失败");
    for (const auto& 项 : 结果.节点组) {
        if (!项.快照) return false;
        写.请求.只读预期.节点组.push_back(项.快照->结构.节点);
    }
    return true;
}

void 替换词典语言私有定义(组织读取现场& 读, 组织写入现场& 写,
    稳定编码 行根, std::size_t 新定义, 组织键 字段键 = 组织键::定义) {
    const auto 旧字段 = 读.字段(行根, 字段键);
    组织要求(旧字段.size() <= 1);
    std::set<稳定编码> 私有节点;
    std::vector<稳定编码> 待遍历;
    if (!旧字段.empty()) 待遍历.push_back(std::get<稳定编码>(旧字段.front()));
    while (!待遍历.empty()) {
        const auto 节点 = 待遍历.back();
        待遍历.pop_back();
        if (!私有节点.insert(节点).second) continue;
        for (const auto& 子项 : 读.字段(节点, 组织键::子项))
            待遍历.push_back(std::get<稳定编码>(子项));
    }
    std::set<稳定编码> 联合节点{行根};
    for (const auto 节点 : 私有节点) {
        联合节点.insert(节点);
        写.请求.删除节点组.push_back(节点);
        for (const auto& 字段 : 读.读(节点).结构.字段组) {
            写.请求.删除字段关系组.push_back(字段.编码);
            if (const auto* 目标 = std::get_if<稳定编码>(&字段.内容)) 联合节点.insert(*目标);
        }
    }
    for (const auto& 字段 : 读.读(行根).结构.字段组)
        if (字段.字段节点 == 组键(字段键)) 写.请求.删除字段关系组.push_back(字段.编码);
    for (const auto 节点 : 联合节点) {
        const auto& 已有 = 写.请求.预期联合节点组;
        if (std::none_of(已有.begin(), 已有.end(), [&](const auto& 项) {
            return 项.结构.节点.编码 == 节点;
        })) 写.请求.预期联合节点组.push_back(读.读(节点));
    }
    写.请求.追加字段组.push_back({行根, 组键(字段键), 基础组内节点引用{新定义}});
}
} // namespace

namespace {
新接收词序 解码部分词序(组织读取现场& 读,稳定编码 前置,稳定编码 id) {
    组织要求(读.引用(id,组织键::部分词序来源)==前置);
    std::set<稳定编码> 路径;
    const auto extra=读.字段(id,组织键::本次词义依据);
    组织要求(extra.size()<=1);
    auto v=组织读值<新接收词序>(读,id,路径,1+extra.size());
    组织要求(v.前置来源==前置 && 有效(v.模式) && !v.角色组.empty());
    const auto 原=解析分界来源(读.读(前置).结构);
    auto 游标=原.来源.原文起点;
    std::size_t i=0;
    for (const auto& x:v.词段组) {
        组织要求(x.起始标量==游标 && x.结束标量>游标 && x.结束标量<=原.来源.原文终点);
        游标=x.结束标量;
        if (!x.词条) continue;
        组织要求(i<v.角色组.size() && 有效(*x.词条));
        const auto& r=v.角色组[i++];
        组织要求(r.起始标量==x.起始标量 && r.结束标量==游标 && !r.值);
    }
    组织要求(i==v.角色组.size() && 游标==原.来源.原文终点);
    return v;
}
}
// 学习按交接时的词序身份取材。独立出现和待决含义各自核原文，不补造需求含义。
新接收统一含义结果 新_语言类::读取名称学习词序(const 新接收认知来源键& 键,
    const 新正式消息角色材料& r,稳定编码 id,稳定编码 语种) const try {
    using U=新语言含义采用状态;
    if(!有效(id)||键.接收消息节点!=r.消息.消息节点)return {U::输入拒绝};
    {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        const auto 结果=全局基础数据集.查询节点组完整结构({id});
        if(结果.状态==基础结构操作状态::资源失败)return {U::资源失败};
        if(结果.状态!=基础结构操作状态::已完成 || 结果.节点组.size()!=1 || !结果.节点组.front().快照)
            return {U::前提已变化};
        读.快照.emplace(id,*结果.节点组.front().快照);
        if(!读.字段(id,组织键::部分词序来源).empty()){
            const auto 前置=读.引用(id,组织键::部分词序来源);
            const auto 原=解析分界来源(读.读(前置).结构);
            if(原.来源!=键 || 原.正文材料!=r.消息.正文材料节点)return {U::来源冲突};
            auto v=解码部分词序(读,前置,id);
            const auto& 字段=读.读(v.模式).结构.字段组;
            if(std::ranges::count_if(字段,[&](const auto& f){
                const auto* p=std::get_if<稳定编码>(&f.内容);
                return f.字段节点==知识键(结构键::表达模式语言) && p && 有效(*p) && (!有效(语种)||*p==语种);
            })!=1)return {U::来源冲突};
            // 未找到完整含义，仅交付已复核的词序。
            return {U::未找到,{},读.保护(),{},id,std::move(v)};
        }
    }
    auto u=读取接收需求含义(键,true);
    if(u.状态==U::资源失败 || u.状态==U::前提已变化)return u;
    if(u.信息 || !u.待决材料 || u.词序节点!=id || !u.词序 || u.待决材料->来源!=键
        || u.待决材料->原文材料!=r.消息.正文材料节点 || u.待决材料->说话者!=r.说话者
        || u.待决材料->受话者!=r.受话者 || (有效(语种)&&u.待决材料->语言!=语种))return {U::来源冲突};
    return u;
} catch(const std::bad_alloc&){return {新语言含义采用状态::资源失败};}

static 新语言分界调用结果<新接收词序读据> 读部分词序已加锁(稳定编码 前置,稳定编码 id) {
    using S=新语言分界工程状态;
    if (!有效(前置)||!有效(id)) return {S::输入拒绝};
    组织读取现场 读;
    for (const auto& f:读.读(前置).入向字段组)
        if (f.字段节点==组键(组织键::部分词序来源) && f.所属节点==id) {
            auto v=解码部分词序(读,前置,id);
            return {S::已完成,新接收词序读据{id,std::move(v),读.保护()}};
        }
    return {S::未找到};
}

新语言分界调用结果<新接收词序读据> 新_语言类::读取部分词序(稳定编码 前置,稳定编码 id) const try {
    std::lock_guard 锁(新语言互斥);
    return 读部分词序已加锁(前置,id);
} catch(const std::bad_alloc&) {return {新语言分界工程状态::资源失败};}

新语言分界调用结果<新句式学习读据> 新_语言类::读取句式原话(
    稳定编码 pre,const 新正式消息角色材料& r) const try {
    using S=新语言分界工程状态;
    const auto& m=r.消息;
    if(!有效(pre) || !r.事实 || m.来源.方向!=新外设消息方向::接收 || m.回应消息节点
        || !严格UTF8字节串有效(m.UTF8正文)) return {S::输入拒绝};
    const auto count=std::ranges::count_if(m.UTF8正文,[](unsigned char c){return (c&0xc0)!=0x80;});
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    const auto p=解析分界来源(读.读(pre).结构);
    if (!count || p.正文材料!=m.正文材料节点 ||
        p.来源!=新接收认知来源键{m.消息节点,0,static_cast<std::uint64_t>(count),{}}) return {S::输入拒绝};
    (void)读.读(p.正文材料);
    auto proof=读.保护();
    复核采用保护(proof);
    return {S::已完成,新句式学习读据{pre,{},{},{},std::move(proof)}};
} catch (新语言含义采用状态 s) {
    if (s==新语言含义采用状态::前提已变化) return {新语言分界工程状态::前提已变化};
    if (s==新语言含义采用状态::资源失败) return {新语言分界工程状态::资源失败};
    throw;
} catch(const std::bad_alloc&) {return {新语言分界工程状态::资源失败};}

// 一条有源采用只引用原话、已收答的正式问题和模式。读回不凭正文、缓存或模式标识推定。
新语言分界调用结果<新句式学习读据> 新_语言类::读取所学句式(
    稳定编码 M,稳定编码 pre,稳定编码 lang) const try {
    using S=新语言分界工程状态;
    if (!有效(M) || !有效(pre) || !有效(lang)) return {S::输入拒绝};
    新句式学习读据 out{pre};
    const 新_词类* words=nullptr;
    {
        std::lock_guard lock(新语言互斥);
        组织读取现场 读;
        if (解析分界来源(读.读(pre).结构).来源.接收消息节点!=M) return {S::输入拒绝};
        for (const auto& i:读.读(pre).入向字段组) {
            if (i.字段节点!=组键(组织键::句式原话)) continue;
            const auto id=i.所属节点;
            组织要求(!有效(out.模式) && 读.引用(id,组织键::句式原话)==pre);
            const auto E=读.引用(id,组织键::句式说明);
            const auto e=读字段表达需求(读,E);
            const auto& x=std::get<正式表达名称方向>(e.表达对象);
            组织要求(x.求句义() && x.采用含义==pre && x.原消息==M && e.成文参数.语言节点==lang);
            const auto a=读方向回答(读,E,&e);
            组织要求(a && 方向答语内部::完整说明(a->含义));
            out.模式=读.引用(id,组织键::所学模式);
            out.原问表达=E;out.回答=a->节点;
        }
        out.保护=读.保护();
        if (!有效(out.模式)) {复核采用保护(out.保护);return {S::未找到};}
        if (接收正式语言依赖_) words=接收正式语言依赖_->词;
    }
    if (!words) return {S::材料未就绪};
    const auto p=获取表达模式(out.模式,*words);
    if (p.状态==知识状态::读取漂移) return {S::前提已变化};
    if (p.状态==知识状态::工程未完成) return {S::资源失败};
    组织要求(p.信息 && p.信息->节点==out.模式 && p.信息->语言节点==lang && !p.完整保护.empty());
    复核采用保护(out.保护);
    out.保护.insert(out.保护.end(),p.完整保护.begin(),p.完整保护.end());
    return {S::已完成,std::move(out)};
} catch(新语言含义采用状态 s) {
    if (s==新语言含义采用状态::前提已变化) return {新语言分界工程状态::前提已变化};
    if (s==新语言含义采用状态::资源失败) return {新语言分界工程状态::资源失败};
    throw;
} catch (const std::bad_alloc&) {return {新语言分界工程状态::资源失败};}

基础节点组追加状态 新_语言类::采用句式解释(稳定编码 D,稳定编码 T,稳定编码 pre,
    const 新提问回答& a,std::span<const 基础联合节点快照> 保护,const 基础只读预期& 消息) const try {
    using S=基础节点组追加状态;
    using B=新语言分界工程状态;
    using R=新接收指代调用状态;
    if (保护.empty() || a.完整保护.empty() || 消息.字段集合组.empty() || !有效(pre)) return S::入口拒绝;
    const auto E=a.表达需求;
    const auto e=读取正式表达需求(E);
    if (!e || e->来源关联.触发需求节点!=D) return S::入口拒绝;
    const auto* x=std::get_if<正式表达名称方向>(&e->表达对象);
    if (!x || !x->求句义() || x->原任务!=T || x->采用含义!=pre) return S::入口拒绝;
    const auto lang=e->成文参数.语言节点;
    const auto 现=读取所学句式(x->原消息,pre,lang);
    if (现.状态==B::资源失败) return S::资源失败;
    if (现.信息) return 现.信息->原问表达==E && 现.信息->回答==a.节点 ? S::已完成 : S::入口拒绝;
    if (现.状态!=B::未找到) return S::预期不符;
    const auto env=[&]{std::lock_guard 锁(新语言互斥);return 接收正式语言依赖_;}();
    if (!env || !env->词) return S::入口拒绝;
    const auto 原=读取正式消息角色(x->原消息,新外设消息方向::接收);
    const auto 回=读取正式消息角色(a.接收消息,新外设消息方向::接收);
    for (auto r:{&原,&回}) {
        if (r->状态==R::资源失败) return S::资源失败;
        if (!r->信息 || r->状态!=R::已完成) return S::预期不符;
        if (r->信息->说话者!=e->受话者.节点 || r->信息->受话者!=e->说话者.节点
            || r->信息->消息.窗口节点!=e->成文参数.交互窗口) return S::入口拒绝;
    }
    新语言表达模式信息 新;
    std::vector<基础联合节点快照> 依据;
    std::vector<新语言语法规则定义> 派生;
    const auto 状态=方向答语内部::抽取说明句式(*this,*env->词,lang,a.含义,原.信息->消息.UTF8正文,
        回.信息->消息.UTF8正文,新,依据,{},&派生);
    if (状态!=S::已完成) return 状态;
    for (const auto& g:派生) {
        const auto rule=登记规则(lang,g,{},新语言结构来源种类::规则派生);
        if (rule.状态==知识状态::工程未完成) return S::资源失败;
        if (rule.状态==知识状态::读取漂移) return S::预期不符;
        if (rule.状态!=知识状态::已完成 || !rule.信息 || rule.信息->定义!=g) return S::入口拒绝;
    }
    // 新语法改变了同语种登记集合，不能沿用旧闭包发表模式。
    if (!派生.empty()) {
        依据.clear();
        新语言表达模式信息 重读;
        const auto 复核=方向答语内部::抽取说明句式(*this,*env->词,lang,a.含义,原.信息->消息.UTF8正文,
            回.信息->消息.UTF8正文,重读,依据,{});
        if (复核!=S::已完成) return 复核;
        if (重读.定义!=新.定义 || 重读.可执行语法!=新.可执行语法) return S::预期不符;
    }
    const auto 登记=登记表达模式(lang,新.结构概念节点,新.定义,{},*env->词,
        [&](基础节点组追加请求& req,稳定编码 已有){
            组织读取现场 读;
            const auto 实答=读方向回答(读,E,&*e);
            if (!实答 || 实答->节点!=a.节点 || 实答->含义!=a.含义 || 实答->接收消息!=a.接收消息) return false;
            for (const auto& i:读.读(pre).入向字段组) if (i.字段节点==组键(组织键::句式原话)) return false;
            const auto 核=[&](const auto& rows){
                for (const auto& n:rows) if (!同采用联合(读.读(n.结构.节点.编码),n)) return false;
                return true;
            };
            if (!核(保护) || !核(依据) || !核(a.完整保护)) return false;
            if (有效(已有)) (void)读.读(已有);
            for (auto k:{组织键::句式原话,组织键::句式说明,组织键::所学模式}) (void)读.读(组键(k));
            基础组内新节点 link;
            link.字段组.push_back({组键(组织键::句式原话),pre});
            link.字段组.push_back({组键(组织键::句式说明),E});
            if (有效(已有)) link.字段组.push_back({组键(组织键::所学模式),已有});
            else link.字段组.push_back({组键(组织键::所学模式),基础组内节点引用{0}});
            req.新节点组.push_back(std::move(link));
            req.预期联合节点组=读.保护();
            合入指代只读字段(req.只读预期,消息);
            return true;
        });
    if (登记.状态==知识状态::工程未完成) return S::资源失败;
    if (登记.状态==知识状态::读取漂移) return S::预期不符;
    if (!登记.信息 || 登记.信息->定义!=新.定义 || 登记.信息->结构概念节点!=新.结构概念节点) return S::入口拒绝;
    return S::已完成;
} catch (新语言含义采用状态 s) {
    if (s==新语言含义采用状态::前提已变化) return 基础节点组追加状态::预期不符;
    if (s==新语言含义采用状态::资源失败) return 基础节点组追加状态::资源失败;
    throw;
} catch (const std::bad_alloc&) {return 基础节点组追加状态::资源失败;}

// 采用是词出现指向已答表达的一条边。词义、实际收发及原问均从正式回答反读。
新语言分界调用结果<新语境选择读据> 新_语言类::读取单次词义(
    稳定编码 消息,稳定编码 材料,稳定编码 限定) const try {
    using S=新语言分界工程状态;
    if (!有效(消息) || !有效(材料)) return {S::输入拒绝};
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    std::optional<新语境选择读据> out;
    for (const auto& src:读.读(材料).入向字段组) {
        if (src.字段节点!=分界键(语言分界键::来源正文材料)) continue;
        const auto pre=src.所属节点;
        if (解析分界来源(读.读(pre).结构).来源.接收消息节点!=消息) continue;
        for (const auto& in:读.读(pre).入向字段组) {
            const auto seq=in.所属节点;
            if (in.字段节点!=组键(组织键::部分词序来源) || (有效(限定) && 限定!=seq)) continue;
            if (读.字段(seq,组织键::本次词义依据).empty()) continue;
            if (out) return {S::材料未就绪};
            const auto v=解码部分词序(读,pre,seq);
            const auto E=读.引用(seq,组织键::本次词义依据);
            const auto e=读字段表达需求(读,E);
            const auto& x=std::get<正式表达名称方向>(e.表达对象);
            组织要求(x.限本次 && x.采用含义==seq && x.原消息==消息 && v.角色组.size()==1);
            const auto a=读方向回答(读,E,&e);
            组织要求(a.has_value());
            const auto c=读取同义答复概念(a->含义,e);
            组织要求(c.has_value());
            out=新语境选择读据{seq,v.模式,x.词条,*c,E,a->节点,v.角色组.front(),{}};
        }
    }
    if (!out) return {S::未找到};
    out->保护=读.保护();
    复核采用保护(out->保护);
    return {S::已完成,std::move(out)};
} catch (新语言含义采用状态 s) {
    if (s==新语言含义采用状态::前提已变化) return {新语言分界工程状态::前提已变化};
    if (s==新语言含义采用状态::资源失败) return {新语言分界工程状态::资源失败};
    throw;
} catch(const std::bad_alloc&) {return {新语言分界工程状态::资源失败};}

基础节点组追加状态 新_语言类::采用单次词义(稳定编码 D,稳定编码 T,稳定编码 seq,稳定编码 W,
    稳定编码 C,const 新提问回答& a,std::span<const 基础联合节点快照> 保护,const 基础只读预期& 消息) const try {
    using S=基础节点组追加状态;
    if (保护.empty() || a.完整保护.empty() || 消息.字段集合组.empty() || !有效(seq) || !有效(C)) return S::入口拒绝;
    const auto E=a.表达需求;
    const auto e=读取正式表达需求(E);
    if (!e || e->来源关联.触发需求节点!=D) return S::入口拒绝;
    const auto* x=std::get_if<正式表达名称方向>(&e->表达对象);
    if (!x || !x->限本次 || x->原任务!=T || x->采用含义!=seq || x->词条!=W) return S::入口拒绝;
    const auto 依赖=[&]{std::lock_guard 锁(新语言互斥);return 接收正式语言依赖_;}();
    if (!依赖 || !依赖->词 || !依赖->名称 || !依赖->存在概念) return S::入口拒绝;
    稳定编码 pre;
    {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 tmp;
        pre=tmp.引用(seq,组织键::部分词序来源);
    }
    const auto ds=读取单次词义候选(pre,seq,*依赖->词,*依赖->名称,*依赖->存在概念);
    if (ds.状态==新语言分界工程状态::资源失败) return S::资源失败;
    if (ds.状态==新语言分界工程状态::前提已变化) return S::预期不符;
    if (!ds.信息 || ds.信息->词条!=W) return S::入口拒绝;
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    const auto actual=读方向回答(读,E,&*e);
    if (!actual || actual->节点!=a.节点 || actual->含义!=a.含义 || actual->接收消息!=a.接收消息
        || actual->发送消息!=a.发送消息 || 读取同义答复概念(a.含义,*e)!=C) return S::入口拒绝;
    const auto root=读.引用(E,组织键::关系实例树);
    std::set<稳定编码> path;
    const auto options=读原问单选(读,E,root,组织读值<新关系实例树>(读,root,path));
    if (options.size()!=ds.信息->候选.size()) return S::预期不符;
    for (const auto& z:ds.信息->候选)
        if (std::ranges::none_of(options,[&](const auto& row){
            return row.绑定.成员==新类型化表达值{x->方向类型,{},z.概念};
        })) return S::预期不符;
    if (!读.字段(seq,组织键::本次词义依据).empty())
        return 读.引用(seq,组织键::本次词义依据)==E ? S::已完成 : S::入口拒绝;
    const auto 核=[&](const auto& rows){
        for (const auto& n:rows) if (!同采用联合(读.读(n.结构.节点.编码),n)) return false;
        return true;
    };
    if (!核(保护) || !核(a.完整保护) || !核(ds.信息->保护)) return S::预期不符;
    组织写入现场 写;
    写.请求.追加字段组.push_back({seq,组键(组织键::本次词义依据),E});
    if (!写.保护(读)) return S::预期不符;
    写.请求.只读预期=消息;
    return 全局基础数据集.原子追加节点组(写.请求).状态;
} catch(const std::bad_alloc&) {return 基础节点组追加状态::资源失败;}

// 仅从已定界的单次出现恢复选项。不能以“先拿到两项”代替候选范围已查全。
新语言分界调用结果<新语境义项读据> 新_语言类::读取单次词义候选(稳定编码 前置,稳定编码 id,
    const 新_词类& 词,const 概念_名称关系类& 名称,const 概念_存在类& 存在) const try {
    using S=新语言分界工程状态;
    using K=新语言知识状态;
    using N=概念名称关系查询状态;
    using C=正式概念读取状态;
    using P=待完善存在概念状态;
    const auto seq=读取部分词序(前置,id);
    if (!seq.信息) return {seq.状态};
    const auto& v=seq.信息->序;
    if (v.角色组.size()!=1) return {S::未支持};
    const auto& r=v.角色组.front();
    const auto 本段=[&](const auto& t) {
        return t.词条 && t.起始标量==r.起始标量 && t.结束标量==r.结束标量;
    };
    if (r.角色编号<0 || r.值 || r.结束标量<=r.起始标量 || std::ranges::count_if(v.词段组,本段)!=1)
        return {S::输入拒绝};
    const auto w=std::ranges::find_if(v.词段组,本段);
    const auto 核知识=[](K k) {
        if (k==K::工程未完成 || k==K::额度不足) throw S::资源失败;
        if (k==K::读取漂移 || k==K::未找到) throw S::前提已变化;
        if (k!=K::已完成) throw S::输入拒绝;
    };
    const auto m=获取表达模式(v.模式,词);
    核知识(m.状态);
    if (!m.信息) return {S::前提已变化};
    const auto sc=获取结构概念(m.信息->结构概念节点);
    核知识(sc.状态);
    if (!sc.信息 || static_cast<std::size_t>(r.角色编号)>=sc.信息->定义.含义角色组.size()) return {S::前提已变化};
    const auto& a=sc.信息->定义.含义角色组.at(r.角色编号);
    if (a.可选 || a.参数角色!=r.参数 || a.种类!=新语言知识角色种类::概念引用
        || a.允许类别组!=std::vector{新语言知识角色类别::存在概念}) return {S::未支持};
    新语境义项读据 out{id,*w->词条,v.模式,r,{},seq.信息->保护};
    合并采用保护(out.保护,m.完整保护);
    合并采用保护(out.保护,sc.完整保护);
    const auto 核名=[](N s) {
        if (s==N::依赖已变化 || s==N::读取漂移 || s==N::未找到) throw S::前提已变化;
        if (s==N::资源失败 || s==N::读取未完成 || s==N::工程未完成) throw S::资源失败;
        组织要求(s==N::已找到);
    };
    const auto names=名称.读取词条名称候选保护(out.词条);
    if (names.状态==N::未找到) return {S::未找到};
    核名(names.状态);
    合并采用保护(out.保护,names.完整保护);
    const auto 反查唯一=[&](稳定编码 W,稳定编码 C0,std::optional<稳定编码> edge) {
        const auto t=词.读取词条保护(W);
        using T=新词条保护状态;
        if (t.状态==T::资源失败) throw S::资源失败;
        if (t.状态==T::未找到 || t.状态==T::前提已变化) throw S::前提已变化;
        组织要求(t.状态==T::已读取 && t.信息 && t.信息->节点==W);
        合并采用保护(out.保护,t.完整保护);
        if (t.信息->语言节点!=m.信息->语言节点) return false;
        const auto back=名称.读取词条名称候选保护(W);
        核名(back.状态);
        合并采用保护(out.保护,back.完整保护);
        bool 找到=false,竞争=false;
        for (const auto& item:back.候选组) {
            const auto* a=std::get_if<概念名称关系信息>(&item);
            if (!a || a->概念节点!=C0) {竞争=true;continue;}
            if (!edge || a->节点==*edge) 找到=true;
        }
        if (edge && !找到) throw S::前提已变化;
        return 找到 && !竞争;
    };
    // 证据只用于投影当前名词角色。允许中心有多个名词义，不采用它的任何一个义项。
    const auto 取描述=[&](const 新释义称名& 读) {
        std::vector<稳定编码> ids;
        using T=新词条保护状态;
        for(const auto& part:读.成分) {
            const auto w=词.按规范化词面查询保护(m.信息->语言节点,严格UTF8字节精确规范化合同节点,part.规范化词面);
            if (w.状态==T::前提已变化) throw S::前提已变化;
            if (w.状态==T::资源失败) throw S::资源失败;
            if (w.状态==T::未找到) return std::vector<稳定编码>{};
            组织要求(w.状态==T::已读取 && w.信息);
            合并采用保护(out.保护,w.完整保护);
            const auto id0=w.信息->节点;
            if (id0==out.词条 && (读.成分.size()==1 || &part!=&读.成分.front())) return std::vector<稳定编码>{};
            const auto back=名称.读取词条名称候选保护(id0);
            if (back.状态==N::未找到) return std::vector<稳定编码>{};
            核名(back.状态);
            合并采用保护(out.保护,back.完整保护);
            bool 名物=false;
            for(const auto& n:back.候选组) {
                const auto* a=std::get_if<概念名称关系信息>(&n);
                if (!a) continue;
                const auto e=存在.读取正式概念身份保护(a->概念节点);
                if(e.状态==C::非本提供者概念) continue;
                if(e.状态==C::前提已变化) throw S::前提已变化;
                if(e.状态==C::依赖未就绪) throw S::资源失败;
                组织要求(e.状态==C::已读取 && e.身份);
                合并采用保护(out.保护,e.身份->完整保护组);
                名物=true;
            }
            if (!名物) return std::vector<稳定编码>{};
            ids.push_back(id0);
        }
        return ids;
    };
    // 只从概念所有者读出的名称边取同语种称名。反查必须唯一返回该概念。
    const auto 收集=[&](新语境义项 z,const std::vector<稳定编码>& 边组) {
        if (std::ranges::find(边组,z.名称)==边组.end()) throw S::前提已变化;
        for (const auto edge:边组) {
            if (edge==z.名称) continue;
            const auto n=名称.获取名称关系(edge);
            核名(n.状态);
            组织要求(n.信息 && n.信息->节点==edge && n.信息->概念节点==z.概念);
            const auto W=n.信息->词条节点;
            if (W==out.词条) continue;
            if (反查唯一(W,z.概念,edge)) z.独立称名.push_back(W);
        }
        out.候选.push_back(std::move(z));
    };
    std::set<稳定编码> 已读;
    for (const auto& name:names.候选组) {
        const auto* n=std::get_if<概念名称关系信息>(&name);
        if (!n || !已读.insert(n->概念节点).second) continue;
        组织要求(n->词条节点==out.词条);
        const auto c=存在.读取普通存在概念定义保护(n->概念节点);
        if (c.状态==C::前提已变化) return {S::前提已变化};
        if (c.状态==C::依赖未就绪) return {S::资源失败};
        if (c.状态==C::已读取 && c.信息) {
            合并采用保护(out.保护,c.完整保护组);
            组织要求(c.信息->节点==n->概念节点);
            if (c.信息->种类==存在概念种类::抽象)
                收集({n->概念节点,n->节点,{},{},{},{}},c.信息->名称关系);
            continue;
        }
        组织要求(c.状态==C::非本提供者概念);
        const auto p=存在.读取待完善存在概念(n->概念节点);
        if (p.状态==P::未找到) continue;
        if (p.状态==P::前提已变化) return {S::前提已变化};
        if (p.状态==P::资源失败 || p.状态==P::依赖未就绪) return {S::资源失败};
        组织要求(p.状态==P::已读取 && p.信息 && p.信息->节点==n->概念节点);
        合并采用保护(out.保护,p.完整保护组);
        const auto& src=p.信息->来源;
        新语境义项 z{n->概念节点,n->节点,src.词典依据,{},{},{}};
        if (src.词典依据) {
            const auto d=读词典概念依据(*src.词典依据);
            组织要求(d.信息.词条==src.词条 && d.信息.类别==词典概念类别::存在);
            合并采用保护(out.保护,d.保护);
            if (d.信息.上位 && d.信息.上位!=p.信息->归属父端) return {S::前提已变化};
            z.描述词=取描述(d.称名);
            if(!z.描述词.empty()) z.描述角色=d.称名.角色;
            if (d.信息.上位 && d.信息.中心词条 && *d.信息.中心词条!=out.词条
                && 反查唯一(*d.信息.中心词条,*d.信息.上位,{})) {
                z.上位=d.信息.上位;
                z.中心词条=d.信息.中心词条;
            }
        }
        收集(std::move(z),p.信息->名称关系);
    }
    复核采用保护(out.保护);
    if (out.候选.size()<2) return {S::未找到};
    // 同一归类不足以区分同类的两个义项，即使其中一个另有独立称名。
    std::map<稳定编码,std::size_t> 分类数;
    for (const auto& z:out.候选) if (z.上位) ++分类数[*z.上位];
    for (auto& z:out.候选) if (z.上位 && 分类数.at(*z.上位)>1) z.中心词条.reset();
    // 以完整词项身份判定竞争。不能因首个命中就把另一义项从候选中移除。
    std::map<std::vector<稳定编码>,std::set<稳定编码>> owner;
    for(const auto& z:out.候选) {
        if (!z.描述词.empty()) owner[z.描述词].insert(z.概念);
        for(auto W:z.独立称名) owner[{W}].insert(z.概念);
        if (z.中心词条) owner[{*z.中心词条}].insert(z.概念);
    }
    for(auto& z:out.候选) {
        if(!z.描述词.empty() && owner.at(z.描述词).size()!=1) { z.描述词.clear(); z.描述角色={}; }
        if(z.中心词条 && owner.at({*z.中心词条}).size()!=1) z.中心词条.reset();
        std::erase_if(z.独立称名,[&](auto W){return owner.at({W}).size()!=1;});
    }
    std::ranges::sort(out.候选,{},[](const 新语境义项& x){return x.概念.值;});
    return {S::已完成,std::move(out)};
} catch (新语言分界工程状态 s) {return {s};}
catch (新语言含义采用状态 s) {
    if (s==新语言含义采用状态::前提已变化) return {新语言分界工程状态::前提已变化};
    if (s==新语言含义采用状态::资源失败) return {新语言分界工程状态::资源失败};
    throw;
} catch (const std::bad_alloc&) {return {新语言分界工程状态::资源失败};}

新语言分界调用结果<新接收词序读据> 新_语言类::建立或取得部分词序(
    const 新接收词序凭据& 凭据,std::span<const 基础联合节点快照> 依据) try {
    using S=新语言分界工程状态;
    using P=基础节点组追加状态;
    const auto& v=凭据.词序();
    if (!有效(v.前置来源)||!有效(v.模式)||v.角色组.empty()||依据.empty()) return {S::输入拒绝};
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    for (const auto& x:依据) {
        const auto [i,ok]=读.快照.try_emplace(x.结构.节点.编码,x);
        if (!ok && !同一联合(i->second,x)) return {S::前提已变化};
    }
    if (!读.快照.contains(v.模式)) return {S::输入拒绝};
    for (const auto& x:v.词段组) if (x.词条 && !读.快照.contains(*x.词条)) return {S::输入拒绝};
    for (const auto& f:读.读(v.前置来源).入向字段组) {
        if (f.字段节点!=组键(组织键::部分词序来源)) continue;
        if (解码部分词序(读,v.前置来源,f.所属节点)!=v) continue;
        const auto s=全局基础数据集.核验联合节点预期(读.保护());
        if (s==P::资源失败) return {S::资源失败};
        if (s!=P::已完成) return {S::前提已变化};
        return 读部分词序已加锁(v.前置来源,f.所属节点);
    }
    组织写入现场 写;
    const auto n=写.写(v);
    写.引用(n,组织键::部分词序来源,v.前置来源);
    if (!写.保护(读)) return {S::前提已变化};
    const auto r=全局基础数据集.原子追加节点组(写.请求);
    if (r.状态==P::资源失败) return {S::资源失败};
    if (r.状态==P::预期不符||r.状态==P::节点不存在||r.状态==P::引用不存在) return {S::前提已变化};
    组织要求(r.状态==P::已完成);
    auto out=读部分词序已加锁(v.前置来源,r.新节点组.at(n));
    out.本次已发表身份=r.新节点组.at(n);
    if (out.信息) 组织要求(out.信息->序==v);
    return out;
} catch(const std::bad_alloc&) {return {新语言分界工程状态::资源失败};}

namespace {
constexpr std::int64_t 可信词头来源组织类型 = 115;

auto 可信词头来源键(const 新可信词头来源定义& 定义) {
    return std::tie(定义.语言节点, 定义.规范化合同, 定义.批次, 定义.原包, 定义.语种, 定义.词面);
}

bool 可信词头来源有效(const 新可信词头来源定义& 定义) {
    const auto 有效文本 = [](const std::string& 文本) {
        return !文本.empty() && 文本.find('\0') == std::string::npos && 新_语言类::严格UTF8字节串有效(文本);
    };
    return 有效(定义.语言节点) && 定义.规范化合同 == 严格UTF8字节精确规范化合同节点
        && 有效(定义.规范化合同) && 有效文本(定义.批次) && 有效文本(定义.原包)
        && 有效文本(定义.语种) && 有效文本(定义.词面) && !定义.记录键组.empty()
        && std::ranges::all_of(定义.记录键组, 有效文本);
}

std::optional<新可信词头来源信息> 解码可信词头来源(const 基础节点结构& 结构) {
    const auto 单字段 = [&](组织键 键) -> const 基础字段关系* {
        const auto id = 组键(键);
        const auto 项 = std::ranges::find(结构.字段组, id, &基础字段关系::字段节点);
        if (项 == 结构.字段组.end()) return nullptr;
        组织要求(std::count_if(结构.字段组.begin(), 结构.字段组.end(),
            [id](const auto& f) { return f.字段节点 == id; }) == 1);
        return &*项;
    };
    const auto 类型 = 单字段(组织键::类型);
    const auto 值 = 类型 ? std::get_if<基础值>(&类型->内容) : nullptr;
    const auto 编号 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
    if (!编号 || *编号 != 可信词头来源组织类型) return std::nullopt;
    const auto 引用 = [&](组织键 键) {
        const auto f = 单字段(键);
        组织要求(f != nullptr);
        return std::get<稳定编码>(f->内容);
    };
    const auto 文本 = [&](组织键 键) {
        const auto f = 单字段(键);
        组织要求(f != nullptr);
        return std::get<std::string>(std::get<基础值>(f->内容).材料);
    };
    新可信词头来源定义 定义{引用(组织键::词头来源语言), 引用(组织键::词头规范化),
        文本(组织键::词头批次), 文本(组织键::词头原包), 文本(组织键::词头语种), 文本(组织键::原文), {}};
    for (const auto& 字段 : 结构.字段组)
        if (字段.字段节点 == 组键(组织键::词头记录键))
            定义.记录键组.push_back(std::get<std::string>(std::get<基础值>(字段.内容).材料));
    std::ranges::sort(定义.记录键组);
    组织要求(可信词头来源有效(定义) && 结构.字段组.size() == 7 + 定义.记录键组.size()
        && std::ranges::adjacent_find(定义.记录键组) == 定义.记录键组.end());
    return 新可信词头来源信息{结构.节点.编码, std::move(定义)};
}
} // namespace

新语言分界调用结果<新可信词头来源信息> 新_语言类::读取可信词头来源(稳定编码 节点) const {
    using S = 新语言分界工程状态;
    using L1 = 基础结构操作状态;
    if (!有效(节点)) return {};
    try {
        if (!有效(组键(组织键::词头来源语言))) return {S::未初始化};
        const auto 读取 = 全局基础数据集.查询节点组完整结构({节点});
        if (读取.状态 == L1::资源失败) return {S::资源失败};
        if (读取.状态 == L1::节点不存在) return {S::未找到};
        组织要求(读取.状态 == L1::已完成 && 读取.节点组.size() == 1);
        const auto& 项 = 读取.节点组.front();
        auto 结果 = 项.快照 ? 解码可信词头来源(项.快照->结构) : std::nullopt;
        return 结果 ? 新语言分界调用结果<新可信词头来源信息>{S::已完成, std::move(结果)}
                    : 新语言分界调用结果<新可信词头来源信息>{S::未找到};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
}

namespace {
新语言分界调用结果<新可信词头来源信息> 查可信词头已加锁(新可信词头来源定义& 定义) {
    using S = 新语言分界工程状态;
    using L1 = 基础结构操作状态;
    if (!有效(组键(组织键::词头来源语言))) return {S::未初始化};
    if (!可信词头来源有效(定义)) return {S::输入拒绝};
    std::ranges::sort(定义.记录键组);
    定义.记录键组.erase(std::unique(定义.记录键组.begin(), 定义.记录键组.end()), 定义.记录键组.end());
    const auto 全组 = 全局基础数据集.查询字段引用节点结构(定义.语言节点, 组键(组织键::词头来源语言));
    if (全组.状态 == L1::资源失败) return {S::资源失败};
    if (全组.状态 == L1::节点不存在 || 全组.状态 == L1::引用不存在) return {S::前提已变化};
    组织要求(全组.状态 == L1::已完成);
    std::optional<新可信词头来源信息> 已有;
    for (const auto& 结构 : 全组.来源节点组) {
        auto 候选 = 解码可信词头来源(结构);
        组织要求(候选.has_value());
        if (可信词头来源键(候选->定义) != 可信词头来源键(定义)) continue;
        组织要求(!已有);
        已有 = std::move(候选);
    }
    if (已有) {
        if (已有->定义.记录键组 != 定义.记录键组) return {S::输入拒绝};
        return {S::已完成, std::move(已有)};
    }
    return {S::未找到};
}
}

新语言分界调用结果<新可信词头来源信息> 新_语言类::按定义读取可信词头来源(新可信词头来源定义 定义) const {
    using S = 新语言分界工程状态;
    try {
        std::lock_guard 锁(新语言互斥);
        return 查可信词头已加锁(定义);
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
}

新语言分界调用结果<新可信词头来源信息> 新_语言类::建立或取得可信词头来源(新可信词头来源定义 定义) {
    using S = 新语言分界工程状态;
    using L1 = 基础结构操作状态;
    try {
        std::lock_guard 锁(新语言互斥);
        auto 定位 = 查可信词头已加锁(定义);
        if (定位.状态 != S::未找到) return 定位;

        基础组内新节点 新来源{{
            {组键(组织键::类型), 基础值{可信词头来源组织类型}},
            {组键(组织键::词头来源语言), 定义.语言节点},
            {组键(组织键::词头规范化), 定义.规范化合同},
            {组键(组织键::词头批次), 基础值{定义.批次}},
            {组键(组织键::词头原包), 基础值{定义.原包}},
            {组键(组织键::词头语种), 基础值{定义.语种}},
            {组键(组织键::原文), 基础值{定义.词面}},
        }};
        for (const auto& 键 : 定义.记录键组)
            新来源.字段组.push_back({组键(组织键::词头记录键), 基础值{键}});
        const auto 发表 = 全局基础数据集.原子建立节点组({std::move(新来源)});
        if (发表.状态 == L1::资源失败) return {S::资源失败};
        if (发表.状态 == L1::节点不存在 || 发表.状态 == L1::引用不存在) return {S::前提已变化};
        组织要求(发表.状态 == L1::已完成 && 发表.节点组.size() == 1);
        auto 回执 = 读取可信词头来源(发表.节点组.front());
        回执.本次已发表身份 = 发表.节点组.front();
        if (回执.状态 == S::未找到) 回执.状态 = S::前提已变化;
        if (回执.状态 == S::已完成) 组织要求(回执.信息 && 回执.信息->定义 == 定义);
        return 回执;
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
}


namespace {
稳定编码 读取词典组织项(组织读取现场& 读, 稳定编码 记录, std::int64_t 序号) {
    for (const auto& 子项 : 读.字段(记录,组织键::子项)) {
        const auto 节点 = std::get<稳定编码>(子项);
        // 只用兄弟节点的直接序号定位，正文及引用对象不进入参数取材。
        const auto 字段 = 全局基础数据集.查询字段(节点,组键(组织键::序号));
        组织要求(字段.size() == 1);
        const auto 当前序号 = std::get<std::int64_t>(std::get<基础值>(字段.front().内容).材料);
        if (当前序号 == 序号) return 节点;
    }
    throw std::logic_error("dictionary claim formal field path missing");
}

// 归类解读确认的是中心词的概念。只有同一正式词条才能直接复用该概念。
// 空返回表示材料自相矛盾。材料有效但只说明上位归属时，采用参数保持未知。
std::optional<正式信息参数投影> 投影词典归类参数(
    稳定编码 R, const 新词典归类信息概念组& 概念组, 稳定编码 X,
    std::optional<稳定编码> N, 新词典归类概念状态 状态,
    std::optional<稳定编码> 所据词条, std::optional<稳定编码> C) {
    if (!有效(X) || (N && !有效(*N))) return std::nullopt;
    正式内容值 采用{正式内容值种类::概念引用,正式内容值状态::当前未知,{}};
    if (状态 == 新词典归类概念状态::已明确) {
        if (!N || 所据词条 != N || !C || !有效(*C)) return std::nullopt;
        if (*N == X) 采用 = {正式内容值种类::概念引用,正式内容值状态::已知,正式内容准确值{*C}};
    }
    return 正式信息参数投影{R,概念组.材料范围,{
        {概念组.目标词条FT,{正式内容值种类::词条引用,正式内容值状态::已知,正式内容准确值{X}}},
        {概念组.采用概念FT,std::move(采用)}},std::nullopt};
}
} // namespace

新词典归类参数批次结果 新_语言类::解码词典归类参数批次(
    稳定编码 R,const 新词典归类信息概念组& 概念组,
    std::span<const 基础联合节点读取项> 批次) const {
    using 状态=新词典归类参数批次状态;
    struct 待补 final { std::vector<稳定编码> 节点; };
    struct 不可解码 final {};
    std::lock_guard 锁(新语言互斥);
    for(const auto key:{组键(组织键::登记根),组键(组织键::类型),组键(组织键::序号),组键(组织键::值),
        组键(组织键::引用),组键(组织键::子项),组键(组织键::定义),组键(组织键::词典材料登记),
        组键(组织键::词典归类解读),概念组.材料范围,概念组.目标词条FT,概念组.采用概念FT})
        if(!有效(key))return {状态::未初始化};
    if(!有效(R))return {状态::信息不存在};
    const auto find=[&](稳定编码 id)->const 基础联合节点读取项* {
        const auto it=std::find_if(批次.begin(),批次.end(),[&](const auto& item){return item.查询节点==id;});
        return it==批次.end() ? nullptr : &*it;
    };
    const auto root=find(R);
    if(!root)return {状态::需补快照,{}, {R}};
    if(!root->快照)return {状态::信息不存在};
    if(root->快照->结构.节点.编码!=R)return {状态::结构不可解码};
    const auto registered=std::any_of(root->快照->入向字段组.begin(),root->快照->入向字段组.end(),[&](const auto& field) {
        const auto* ref=std::get_if<稳定编码>(&field.内容);
        return field.所属节点==组键(组织键::登记根) && field.字段节点==组键(组织键::词典材料登记)
            && ref && *ref==R;
    });
    if(!registered)return {状态::信息不存在};
    try {
        const auto read=[&](稳定编码 id)->const 基础联合节点快照& {
            const auto item=find(id);
            if(!item)throw 待补{{id}};
            if(!item->快照 || item->快照->结构.节点.编码!=id)throw 不可解码{};
            return *item->快照;
        };
        const auto fields=[](const 基础联合节点快照& snapshot,组织键 key) {
            std::vector<const 基础字段关系*> out;
            for(const auto& field:snapshot.结构.字段组)if(field.字段节点==组键(key))out.push_back(&field);
            return out;
        };
        const auto single=[&](const 基础联合节点快照& snapshot,组织键 key)->const 基础字段关系& {
            const auto list=fields(snapshot,key);if(list.size()!=1)throw 不可解码{};return *list.front();
        };
        const auto number=[&](const 基础联合节点快照& snapshot,组织键 key) {
            const auto* raw=std::get_if<基础值>(&single(snapshot,key).内容);
            const auto* value=raw ? std::get_if<std::int64_t>(&raw->材料) : nullptr;
            if(!value)throw 不可解码{};return *value;
        };
        const auto reference=[&](const 基础字段关系& field) {
            const auto* value=std::get_if<稳定编码>(&field.内容);
            if(!value || !有效(*value))throw 不可解码{};return *value;
        };
        const auto recordItem=[&](稳定编码 id,std::int64_t wanted) {
            const auto& record=read(id);
            if(number(record,组织键::类型)!=5)throw 不可解码{};
            std::set<稳定编码> missing;
            std::optional<稳定编码> found;
            for(const auto* field:fields(record,组织键::子项)) {
                const auto child=reference(*field);
                const auto item=find(child);
                if(!item){missing.insert(child);continue;}
                if(!item->快照 || item->快照->结构.节点.编码!=child)throw 不可解码{};
                if(number(*item->快照,组织键::序号)==wanted) {
                    if(found)throw 不可解码{};found=child;
                }
            }
            if(!missing.empty())throw 待补{{missing.begin(),missing.end()}};
            if(!found)throw 不可解码{};return *found;
        };
        const auto directRef=[&](稳定编码 id) {
            const auto& node=read(id);
            if(number(node,组织键::类型)!=4 || !fields(node,组织键::子项).empty())throw 不可解码{};
            return reference(single(node,组织键::引用));
        };
        const auto optionalRef=[&](稳定编码 id)->std::optional<稳定编码> {
            const auto& node=read(id);
            if(number(node,组织键::类型)!=7)throw 不可解码{};
            const auto children=fields(node,组织键::子项);
            if(children.empty())return {};
            if(children.size()!=1)throw 不可解码{};
            const auto child=reference(*children.front());
            if(number(read(child),组织键::序号)!=0)throw 不可解码{};
            return directRef(child);
        };
        if(number(*root->快照,组织键::类型)!=106)return {状态::信息不存在};
        const auto definition=reference(single(*root->快照,组织键::定义));
        const auto W=directRef(recordItem(definition,5));
        const auto N=optionalRef(recordItem(definition,17));
        auto 解读状态=新词典归类概念状态::未解析;
        std::optional<稳定编码> 所据词条,C;
        const auto interpretations=fields(*root->快照,组织键::词典归类解读);
        if(interpretations.size()>1)throw 不可解码{};
        if(!interpretations.empty()) {
            const auto interpretation=reference(*interpretations.front());
            const auto statusId=recordItem(interpretation,0);
            const auto& statusNode=read(statusId);
            if(number(statusNode,组织键::类型)!=2 || !fields(statusNode,组织键::子项).empty())throw 不可解码{};
            const auto v=number(statusNode,组织键::值);
            if(v<1 || v>7)throw 不可解码{};
            解读状态=static_cast<新词典归类概念状态>(v);
            if(解读状态==新词典归类概念状态::已明确) {
                所据词条=optionalRef(recordItem(interpretation,1));
                C=optionalRef(recordItem(interpretation,3));
            }
        }
        auto out=投影词典归类参数(R,概念组,W,N,解读状态,所据词条,C);
        if(!out)throw 不可解码{};
        (void)read(W);
        if(N)(void)read(*N);
        if(C)(void)read(*C);
        for(const auto id:{概念组.材料范围,概念组.目标词条FT,概念组.采用概念FT})(void)read(id);
        return {状态::已解码,std::move(*out),{}};
    } catch(const 待补& missing) {return {状态::需补快照,{},missing.节点};}
    catch(const 不可解码&) {return {状态::结构不可解码,{},{}};}
}

正式信息参数读取结果 新_语言类::读取词典归类参数保护(
    稳定编码 R, 稳定编码 请求范围, const 新词典归类信息概念组& 概念组) const noexcept {
    using S = 正式信息参数读取状态;
    try {
        if (请求范围 != 概念组.材料范围) return {S::范围未支持,{},{}};
        std::lock_guard 锁(新语言互斥);
        if (!有效(组键(组织键::登记根))) return {S::依赖未就绪,{},{}};
        if (!是正式词典语言行(R)) return {S::信息不存在,{},{}};
        组织读取现场 读;
        组织要求(读.整数(R,组织键::类型) == 106);
        std::set<稳定编码> 路径;
        const auto 定义 = 读.引用(R,组织键::定义);
        const auto X = 组织读值<稳定编码>(读,读取词典组织项(读,定义,5),路径);
        const auto N = 组织读值<std::optional<稳定编码>>(读,读取词典组织项(读,定义,17),路径);
        auto 状态 = 新词典归类概念状态::未解析;
        std::optional<稳定编码> 所据词条,C;
        const auto 解读组 = 读.字段(R,组织键::词典归类解读);
        if (!解读组.empty()) {
            组织要求(解读组.size() == 1);
            const auto 解读 = std::get<稳定编码>(解读组.front());
            状态 = 组织读值<新词典归类概念状态>(读,读取词典组织项(读,解读,0),路径);
            if (状态 == 新词典归类概念状态::已明确) {
                所据词条 = 组织读值<std::optional<稳定编码>>(读,读取词典组织项(读,解读,1),路径);
                C = 组织读值<std::optional<稳定编码>>(读,读取词典组织项(读,解读,3),路径);
            }
        }
        auto 输出 = 投影词典归类参数(R,概念组,X,N,状态,所据词条,C);
        组织要求(输出.has_value());
        for (const auto 节点 : {概念组.材料范围,概念组.目标词条FT,概念组.采用概念FT}) 读.读(节点);
        return {S::已读取,std::move(*输出),读.保护()};
    } catch (const std::bad_alloc&) { return {S::资源失败,{},{}}; }
    catch (const std::exception& 错误) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取词典归类参数",L"正式归类材料参数读取发生工程错误。",错误.what());
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"读取词典归类参数",L"正式归类材料参数读取发生未知工程错误。");
    }
}

std::optional<新词典归类材料信息> 新_语言类::读取词典归类材料(稳定编码 R) const {
    std::lock_guard 锁(新语言互斥);
    if (!是正式词典语言行(R)) return std::nullopt;
    组织读取现场 读;
    return 读取词典语言行(读, R);
}


std::vector<新词典归类材料信息> 新_语言类::查询词典归类材料(稳定编码 Q) const {
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    return 查询词典语言行(读, Q);
}

namespace {
std::optional<稳定编码> 查找词典语言组(组织读取现场& 读, 稳定编码 Q) {
    for (const auto& 字段 : 读.字段(组键(组织键::登记根), 组织键::词典材料组登记)) {
        const auto 根 = std::get<稳定编码>(字段);
        if (读.引用(根, 组织键::来源) == Q) return 根;
    }
    return std::nullopt;
}

新词典语言材料组定义 读取词典语言组定义(组织读取现场& 读, 稳定编码 根) {
    组织要求(读.整数(根, 组织键::类型) == 107);
    std::set<稳定编码> 路径;
    return 组织读值<新词典语言材料组定义>(读, 读.引用(根, 组织键::定义), 路径);
}
} // namespace


新接收指代调用结果<bool> 新_语言类::判断词典材料正式归类行保护(
    稳定编码 Q, 稳定编码 行, std::vector<基础联合节点快照>& 保护) const {
    using S = 新接收指代调用状态;
    using V = 基础节点组追加状态;
    if (!有效(Q) || !有效(行)) return {S::输入拒绝};
    try {
        std::lock_guard 锁(新语言互斥);
        if (!有效(组键(组织键::登记根)) || !有效(组键(组织键::词典材料登记)) ||
            !有效(组键(组织键::词典材料组登记))) return {S::目标保护未装配};
        组织读取现场 读;
        const auto 登记 = 读.字段(组键(组织键::登记根),组织键::词典材料登记);
        const auto n = std::ranges::count(登记,基础字段内容{行});
        if (!n) return {S::未找到};
        组织要求(n == 1);
        const auto 行来源 = 读.引用(行,组织键::来源);
        const auto 行信息 = 读取词典语言行(读,行);
        组织要求(行信息.定义.材料Q == 行来源);
        (void)读.读(Q);
        // 已登记的具体行给出正例。否定还需要正式组的完整已处理范围及一致来源。
        bool 属于 = 行来源 == Q;
        if (const auto 组 = 查找词典语言组(读,Q)) {
            const auto 定义 = 读取词典语言组定义(读,*组);
            std::set<稳定编码> 去重;
            for (const auto i : 定义.已处理行组) {
                组织要求(去重.insert(i).second && std::ranges::count(登记,基础字段内容{i}) == 1);
                const auto x = 读取词典语言行(读,i);
                组织要求(读.引用(i,组织键::来源) == Q && x.定义.材料Q == Q && x.定义.来源场景 == 定义.来源场景);
            }
            if (属于 && !去重.contains(行)) return {S::材料未就绪};
        } else if (!属于) return {S::材料未就绪};
        auto 证据 = 读.保护();
        const auto 状态 = 全局基础数据集.核验联合节点预期(证据);
        if (状态 == V::资源失败) return {S::资源失败};
        if (状态 != V::已完成) return {S::前提已变化};
        保护 = std::move(证据);
        return {S::已完成,属于};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (...) { return {S::结构不一致}; }
}

std::optional<新_语言类::词典解释依赖> 新_语言类::取得词典解释依赖(const 新_词类& 词) const {
    std::lock_guard 锁(新语言互斥);
    if (!接收正式语言依赖_) return {};
    const auto& d=*接收正式语言依赖_;
    组织要求(d.词==&词 && d.世界 && d.名称 && d.存在概念 && d.特征概念);
    return 词典解释依赖{*d.世界,*d.名称,*d.存在概念,*d.特征概念};
}

namespace {
constexpr std::int64_t 词典递归类型=121;
新词典递归来源 解码递归来源(组织读取现场& 读,稳定编码 E) {
    组织要求(读.整数(E,组织键::类型)==词典递归类型);
    std::set<稳定编码> 路径;
    auto v=组织读值<新词典递归来源>(读,读.引用(E,组织键::定义),路径);
    组织要求(v.父==读.引用(E,组织键::词典递归上文));
    return v;
}

std::optional<新词典递归取材> 解码递归取材(组织读取现场& 读,稳定编码 E) {
    组织要求(读.整数(E,组织键::类型)==词典递归类型);
    const auto 结果=读.字段(E,组织键::词典递归取材);
    if (结果.empty()) return {};
    组织要求(结果.size()==1);
    std::set<稳定编码> 路径;
    return 组织读值<新词典递归取材>(读,std::get<稳定编码>(结果.front()),路径);
}

// 只保护实际登记端点。已发布定义不可改，引用对象只需核身份。
std::optional<稳定编码> 追加词典解释(组织写入现场& 写,组织读取现场& 读,稳定编码 端点,std::size_t 根) {
    写.请求.预期联合节点组.push_back(读.读(端点));
    写.引用组.erase(端点);
    if (!写.引用组.empty() && !补充词典语言引用身份(写)) throw std::logic_error("词典解释引用已失效");
    auto 回=全局基础数据集.原子追加节点组(写.请求);
    using S=基础节点组追加状态;
    if (回.状态==S::预期不符) return {};
    if (回.状态==S::资源失败) throw std::bad_alloc{};
    组织要求(回.状态==S::已完成);
    return 回.新节点组.at(根);
}
}

// 解析的是有来源的词头位置。注音只认完整拉丁注音括注，不删除正文内未识别的补充说明。
新释义称名 读取释义称名(const std::vector<新词典语言词段>& 段,std::string_view 词性,
    const std::optional<新词典语言词段>& 中心) {
    using R=新释义称名角色;
    if (词性!="noun" && 词性!="name") return {};
    if (中心 && 中心->依据==新词典词段依据::同批词头表) return {R::定义中心,{*中心}};
    if (段.empty()) return {};
    std::size_t n=段.size();
    const auto 字=[&](std::size_t j)->std::string_view{return 段.at(j).规范化词面;};
    R 角色=R::无;
    if (n>2 && 字(n-2)=="的" && (字(n-1)=="简称" || 字(n-1)=="全称")) {
        角色=字(n-1)=="简称" ? R::简称所指 : R::全称所指;
        n-=2;
    } else if (词性=="name") 角色=R::完整专名;
    else return {};
    if (n && (字(n-1)==")" || 字(n-1)=="）")) {
        const auto 左=字(n-1)==")" ? "(" : "（";
        auto i=n-1;
        std::string 注;
        while (i && 字(i-1)!=左) --i;
        if (!i || i>=n-1) return {};
        for(auto j=i;j<n-1;++j) 注+=字(j);
        bool 音=false;
        const std::string_view 调="āáǎàēéěèīíǐìōóǒòūúǔùǖǘǚǜüńňǹḿ";
        for (std::size_t j=0;j<注.size();) {
            const auto c=static_cast<unsigned char>(注[j]);
            if (c<128) {
                if (!((c>='a' && c<='z') || (c>='A' && c<='Z') || c==' ' || c=='-'
                    || c==39)) return {};
                ++j;
            } else {
                const auto k=c<224 ? 2u:3u;
                if (调.find(std::string_view(注).substr(j,k))==调.npos) return {};
                j+=k;音=true;
            }
        }
        if (!音) return {};
        n=i-1;
        while (n && 字(n-1)==" ") --n;
    }
    新释义称名 out{角色,{}};
    std::vector<新词典语言词段> 组;
    for(std::size_t i=0;i<=n;++i) {
        if (i==n || 字(i)=="／" || 字(i)=="/") {
            if (组.empty()) return {};
            if (out.成分.empty()) out.成分=组;
            else if (!std::ranges::equal(out.成分,组,{},&新词典语言词段::规范化词面,&新词典语言词段::规范化词面)) return {};
            组.clear();
        } else {
            if (段[i].依据!=新词典词段依据::同批词头表 || 字(i)=="的") return {};
            组.push_back(段[i]);
        }
    }
    return out;
}

词典释义用法 读取释义用法(const std::string& 原行) {
    // 标签是数据源的元数据，按完整标注核定，不把释义中的普通词面当标签。
    static constexpr std::pair<std::string_view,std::string_view> 标签[]{
        {"名词","noun"},{"专名","name"},{"专有名词","name"},{"动词","verb"},
        {"形容词","adj"},{"副词","adv"},{"介词","prep"}};
    static constexpr std::pair<std::string_view,std::string_view> 括号[]{
        {"（","）"},{"(",")"},{"【","】"},{"［","］"}};
    词典释义用法 r;
    std::string_view s=原行;
    const auto 记=[&](std::string_view v) {
        if (!r.词性.empty() && r.词性!=v) r.冲突=true;
        else r.词性=v;
    };
    const auto 清空白=[&] {
        while (!s.empty() && (s.front()==' ' || s.front()=='\t')) s.remove_prefix(1);
    };
    清空白();
    for (;;) {
        bool 已读=false;
        for (const auto& [左,右]:括号) if (s.starts_with(左)) {
            const auto e=s.find(右,左.size());
            if (e==s.npos) { r.冲突=true; return r; }
            auto v=s.substr(左.size(),e-左.size());
            while (!v.empty()) {
                const auto 分=v.find("、");
                for (const auto& [名,码]:标签) if (v.substr(0,分)==名) 记(码);
                if (分==v.npos) break;
                v.remove_prefix(分+std::string_view("、").size());
            }
            s.remove_prefix(e+右.size());
            清空白();
            已读=true;
            break;
        }
        if (!已读) break;
    }
    for (const auto& [名,码]:标签) if (s.starts_with(名)) {
        const auto 余=s.substr(名.size());
        if (余.starts_with("。") || 余.starts_with("：")) 记(码);
    }
    while (!s.empty() && (s.back()==' ' || s.back()=='\t' || s.back()=='\r')) s.remove_suffix(1);
    if (s.ends_with("。")) s.remove_suffix(std::string_view("。").size());
    const auto 数=[](std::string_view v) {
        return std::ranges::count_if(v,[](unsigned char c){return (c&0xc0)!=0x80;});
    };
    r.正文起点=数(std::string_view(原行).substr(0,s.data()-原行.data()));
    r.正文终点=r.正文起点+数(s);
    return r;
}

namespace {
constexpr std::int64_t 词典概念依据类型=122;
新词典概念依据 解码词典概念依据(组织读取现场& 读,稳定编码 id) {
    组织要求(读.整数(id,组织键::类型)==词典概念依据类型);
    std::set<稳定编码> 路径;
    auto v=组织读值<新词典概念依据>(读,读.引用(id,组织键::定义),路径);
    组织要求(v.行或递归来源==读.引用(id,组织键::词典概念行) && v.词条==读.引用(id,组织键::词典概念词条));
    return v;
}

void 核词典概念依据(组织读取现场& 读,const 新词典概念依据& d) {
    const auto 类=原词性定类(d.有效词性());
    const auto 核释词=[&](const std::string& 原行) {
        if (d.原词性!="unknown") {
            组织要求(d.释义词性.empty() && !d.释词);
            return;
        }
        const auto 用法=读取释义用法(原行);
        组织要求(!用法.冲突 && 用法.词性==d.释义词性);
        if (d.释词) {
            组织要求(!d.上位 && d.释词->起始标量==用法.正文起点 && d.释词->结束标量==用法.正文终点
                && d.释词->依据==新词典词段依据::同批词头表 && d.参照词条!=d.词条);
            (void)读.读(*d.参照词条);
            (void)读.读(*d.参照概念);
        }
    };
    组织要求(d.消息 && d.起点>=0 && d.终点>d.起点 && d.行号>=0
        && d.中心词条.has_value()==d.上位.has_value() && d.词条!=d.中心词条
        && !d.记录键.empty() && !d.义项键.empty() && 读取词性用途(d.有效词性())!=词典语义用途::关系连接
        && d.参照词条.has_value()==d.释词.has_value() && d.参照概念.has_value()==d.释词.has_value()
        && (类 ? *类==d.类别 : (d.上位 || d.释词))
        && (d.上位 ? (d.结构>=1 && d.结构<=词典上下位结构) : d.结构==0));
    const auto 头=解码可信词头来源(读.读(d.可信词头).结构);
    组织要求(头 && std::ranges::binary_search(头->定义.记录键组,d.记录键));
    for (const auto id:{d.主动作,d.交互场景,d.材料Q,d.语言场景,d.词条})
        (void)读.读(id);
    if (d.上位) { (void)读.读(*d.中心词条); (void)读.读(*d.上位); }
    const auto 核义=[&](const 新词典归类概念解读& 义) {
        组织要求(义.状态==新词典归类概念状态::已明确 && 义.依据词条N==d.中心词条
            && 义.采用概念==d.上位 && 义.候选概念组.size()==1 && 义.候选概念组.front()==d.上位);
    };
    const auto L=d.行或递归来源;
    if (读.整数(L,组织键::类型)==词典递归类型) {
        const auto 源=解码递归来源(读,L);
        const auto 材料=解码递归取材(读,L);
        组织要求(源.主动作==d.主动作 && 源.材料Q==d.材料Q && 源.词段.规范化词面==头->定义.词面
            && 源.语言==头->定义.语言节点 && 源.语种==头->定义.语种 && 材料 && 材料->命中 && 材料->词条==d.词条);
        const auto i=std::ranges::find(材料->义项组,d.消息,&新词典释义依据::消息);
        组织要求(i!=材料->义项组.end() && i->记录键==d.记录键 && i->义项键==d.义项键 && i->原词性==d.原词性
            && std::ranges::count(材料->义项组,d.消息,&新词典释义依据::消息)==1);
        // 外设消息中的行号可跳过空行。按原 UTF-8 释义核对标量范围，不拿规范化字节下标代替。
        const std::string_view 原文=i->释义;
        std::size_t 起=0;
        for (std::int64_t n=0;n<d.行号;++n) {
            const auto 换行=原文.find('\n',起);
            组织要求(换行!=原文.npos);
            起=换行+1;
        }
        const auto 止=原文.find('\n',起);
        const auto 标量数=[](std::string_view 文) {
            return std::ranges::count_if(文,[](unsigned char c){return (c&0xc0)!=0x80;});
        };
        组织要求(标量数(原文.substr(0,起))==d.起点
            && 标量数(原文.substr(起,止-起))==d.终点-d.起点);
        核释词(std::string(原文.substr(起,止-起)));
        组织要求(std::ranges::count(i->行组,d.行号,&新词典内层解读::行号)==1);
        if (!d.上位) return;
        const auto& 行=*std::ranges::find(i->行组,d.行号,&新词典内层解读::行号);
        组织要求(行.结构==d.结构 && 行.中心词 && 行.中心词->依据==新词典词段依据::同批词头表);
        核义(行.解读);
    } else {
        const auto 组=查找词典语言组(读,d.材料Q);
        组织要求(组.has_value());
        const auto 定义=读取词典语言组定义(读,*组);
        组织要求(定义.来源场景==d.语言场景 && std::ranges::count(定义.已处理行组,L)==1);
        const auto 行=读取词典语言行(读,L);
        const auto& v=行.定义;
        组织要求(v.材料Q==d.材料Q && v.来源场景==d.语言场景 && v.词条X==d.词条
            && v.原行号==d.行号 && v.原文起始标量==d.起点 && v.原文结束标量==d.终点
            && v.记录键==d.记录键 && v.义项键==d.义项键 && v.原词性==d.原词性 && v.义项消息==d.消息);
        核释词(v.释义原文);
        if (d.释词) 组织要求(std::ranges::count(v.词段组,*d.释词)==1);
        if (!d.上位) return;
        组织要求(v.结构编号==d.结构 && v.词条N==d.中心词条 && v.中心词
            && v.中心词->依据==新词典词段依据::同批词头表);
        核义(行.概念解读);
    }
}
}

稳定编码 新_语言类::登记词典概念依据(const 新词典概念依据& d) {
    for (;;) {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        核词典概念依据(读,d);
        std::optional<稳定编码> 已有;
        for (const auto& f:读.读(d.行或递归来源).入向字段组) {
            if (f.字段节点!=组键(组织键::词典概念行)) continue;
            const auto v=解码词典概念依据(读,f.所属节点);
            if (v.消息!=d.消息 || v.行号!=d.行号) continue;
            组织要求(!已有 && v==d);
            已有=f.所属节点;
        }
        if (已有) return *已有;
        组织写入现场 写;
        const auto 根=写.节点(词典概念依据类型,0);
        写.引用(根,组织键::词典概念行,d.行或递归来源);
        写.引用(根,组织键::词典概念词条,d.词条);
        写.子(根,组织键::定义,写.写(d));
        if (auto r=追加词典解释(写,读,d.行或递归来源,根)) return *r;
    }
}

新词典概念依据读回 新_语言类::读词典概念依据(稳定编码 id) const {
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    auto v=解码词典概念依据(读,id);
    核词典概念依据(读,v);
    新释义称名 r;
    if (读.整数(v.行或递归来源,组织键::类型)!=词典递归类型) {
        const auto row=读取词典语言行(读,v.行或递归来源);
        r=读取释义称名(row.定义.词段组,v.有效词性(),row.定义.中心词);
    }
    return {std::move(r),std::move(v),读.保护()};
}

std::vector<稳定编码> 新_语言类::按词条读取词典概念依据组(稳定编码 W) const {
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    std::vector<稳定编码> ids;
    for (const auto& f:读.读(W).入向字段组)
        if (f.字段节点==组键(组织键::词典概念词条)) ids.push_back(f.所属节点);
    return ids;
}

稳定编码 新_语言类::登记词典递归来源(const 新词典递归来源& d) {
    组织要求(有效(d.主动作) && 有效(d.材料Q) && 有效(d.父) && 有效(d.语言) && d.父消息
        && d.行号>=0 && d.行起点>=0 && d.词段.起始标量>=0 && d.词段.结束标量>d.词段.起始标量
        && d.词段.依据==新词典词段依据::同批词头表 && !d.词段.规范化词面.empty() && !d.语种.empty());
    for (;;) {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        std::optional<稳定编码> 已有;
        for (const auto& f:读.读(d.父).入向字段组) {
            if (f.字段节点!=组键(组织键::词典递归上文)) continue;
            const auto v=解码递归来源(读,f.所属节点);
            if (v.主动作!=d.主动作 || v.父消息!=d.父消息 || v.行号!=d.行号
                || v.词段.起始标量!=d.词段.起始标量) continue;
            组织要求(v==d && !已有);
            已有=f.所属节点;
        }
        if (已有) return *已有;
        组织写入现场 写;
        const auto 根=写.节点(词典递归类型,0);
        写.引用(根,组织键::词典递归上文,d.父);
        写.子(根,组织键::定义,写.写(d));
        if (auto r=追加词典解释(写,读,d.父,根)) return *r;
    }
}

新词典递归来源 新_语言类::读取词典递归来源(稳定编码 E) const {
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    return 解码递归来源(读,E);
}

void 新_语言类::记录词典递归取材(稳定编码 E,const 新词典递归取材& v) {
    组织要求(v.查询记录 && v.命中==v.词条.has_value() && v.命中==!v.义项组.empty());
    for (;;) {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        if (const auto old=解码递归取材(读,E)) {
            组织要求(*old==v);
            return;
        }
        组织写入现场 写;
        const auto 根=写.写(v);
        写.请求.追加字段组.push_back({E,组键(组织键::词典递归取材),基础组内节点引用{根}});
        if (追加词典解释(写,读,E,根)) return;
    }
}

std::optional<新词典递归取材> 新_语言类::读取词典递归取材(稳定编码 E) const {
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    return 解码递归取材(读,E);
}

稳定编码 新_语言类::发表词典语言行组(稳定编码 Q,稳定编码 场景,const std::vector<新词典归类材料信息>& 行组) {
    组织要求(有效(Q) && 有效(场景));
    for (;;) {
        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        if (const auto 已有=查找词典语言组(读,Q)) {
            const auto 组=读取词典语言组定义(读,*已有);
            组织要求(组.来源场景==场景 && 组.已处理行组.size()==行组.size());
            for (std::size_t i=0;i<行组.size();++i)
                组织要求(读取词典语言行(读,组.已处理行组[i]).定义==行组[i].定义);
            return *已有;
        }
        组织要求(查询词典语言行(读,Q).empty());
        const auto 登记=组键(组织键::登记根);
        组织写入现场 写;
        const auto 组=写.节点(107,0);
        写.引用(组,组织键::来源,Q);
        写.引用(组,组织键::场景,场景);
        // 与新词典语言材料组定义的两个字段同序。引用同次新行，避免逐行公开半组。
        const auto 定义=写.节点(5,0), 序列=写.节点(6,1);
        写.子(组,组织键::定义,定义);
        写.子(定义,组织键::子项,写.写(场景,0));
        写.子(定义,组织键::子项,序列);
        std::int64_t 序=0;
        std::set<std::pair<稳定编码,std::int64_t>> 行键;
        for (const auto& 行:行组) {
            const auto& d=行.定义;
            组织要求(d.材料Q==Q && d.来源场景==场景 && 有效(d.义项I) && 有效(d.词条X)
                && 有效(d.说话者) && 有效(d.释义语言) && d.原行号>=0 && d.原文起始标量>=0
                && d.原文结束标量>d.原文起始标量 && 行键.emplace(d.义项I,d.原行号).second);
            const auto 根=写.节点(106,0);
            写.引用(根,组织键::来源,Q);
            写.引用(根,组织键::场景,场景);
            写.子(根,组织键::定义,写.写(d));
            写.子(根,组织键::词典归类解读,写.写(行.概念解读));
            const auto 引用=写.节点(4,序++);
            写.子(引用,组织键::引用,根);
            写.子(序列,组织键::子项,引用);
            写.请求.追加字段组.push_back({登记,组键(组织键::词典材料登记),基础组内节点引用{根}});
        }
        写.请求.追加字段组.push_back({登记,组键(组织键::词典材料组登记),基础组内节点引用{组}});
        if (auto r=追加词典解释(写,读,登记,组)) return *r;
    }
}

std::optional<新词典语言材料组信息> 新_语言类::读取词典语言材料组(稳定编码 Q) const {
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    const auto 根 = 查找词典语言组(读, Q);
    if (!根) return std::nullopt;
    const auto 定义 = 读取词典语言组定义(读, *根);
    新词典语言材料组信息 结果{*根, Q, 定义.来源场景, {}};
    for (const auto 行根 : 定义.已处理行组) 结果.行组.push_back(读取词典语言行(读, 行根));
    return 结果;
}

namespace {
using 分界状态 = 新语言分界工程状态;
using 追加状态 = 基础节点组追加状态;

bool 分界追加需要重读(追加状态 状态) noexcept {
    return 状态 == 追加状态::预期不符 || 状态 == 追加状态::节点不存在
        || 状态 == 追加状态::引用不存在;
}

const 基础字段内容* 查分界材料字段(const 基础节点结构& 结构, 语言分界键 键) {
    const 基础字段内容* 结果 = nullptr;
    for (const auto& 项 : 结构.字段组) {
        if (项.字段节点 != 分界键(键)) continue;
        if (结果) throw std::logic_error("boundary material field duplicated");
        结果 = &项.内容;
    }
    return 结果;
}

const 基础字段内容& 取分界材料字段(const 基础节点结构& 结构, 语言分界键 键) {
    const auto* 项 = 查分界材料字段(结构, 键);
    if (!项) throw std::logic_error("boundary material field missing");
    return *项;
}

std::optional<新语言分界材料信息> 读分界材料已加锁(稳定编码 节点,
    std::vector<基础联合节点快照>* 完整保护 = nullptr) {
    if (!有效(节点)) return {};
    const auto 批 = 全局基础数据集.查询节点组完整结构({节点});
    if (批.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (批.状态 == 基础结构操作状态::节点不存在) return {};
    if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 1)
        throw std::logic_error("boundary material read failed");
    if (!批.节点组.front().快照) return {};
    const auto& 结构 = 批.节点组.front().快照->结构;
    const auto* 角色项 = 查分界材料字段(结构, 语言分界键::角色);
    const auto* 值 = 角色项 ? std::get_if<基础值>(角色项) : nullptr;
    const auto* 角色 = 值 ? std::get_if<std::int64_t>(&值->材料) : nullptr;
    if (!角色 || *角色 < 首个分界材料角色 || *角色 > 末个分界材料角色) return {};

    const auto* 组织 = 查分界材料字段(结构, 语言分界键::所属语言组织);
    if (!组织 || *组织 != 基础字段内容{语言组织根节点}) return {};
    if (结构.字段组.size() != 4) throw std::logic_error("invalid boundary material header");

    组织读取现场 读;
    std::set<稳定编码> 路径;
    auto 定义 = 组织读值<新语言分界材料定义>(读,
        std::get<稳定编码>(取分界材料字段(结构, 语言分界键::材料定义)), 路径);
    if (定义.index() != static_cast<std::size_t>(*角色 - 首个分界材料角色))
        throw std::logic_error("boundary material role does not match definition");
    if (完整保护) {
        完整保护->push_back(*批.节点组.front().快照);
        auto 子 = 读.保护();
        for (auto& s : 子) 完整保护->push_back(std::move(s));
    }
    return 新语言分界材料信息{节点,
        std::get<稳定编码>(取分界材料字段(结构, 语言分界键::材料范围)), std::move(定义)};
}

bool 分界词段完整(const std::vector<新语言分界词段>& 词段, const 新语言材料范围请求& 范围) {
    auto 当前位置 = 范围.起始标量;
    for (const auto& 项 : 词段) {
        if (项.起始标量 != 当前位置 || 项.结束标量 <= 项.起始标量
            || 项.结束标量 > 范围.结束标量 || (项.词条 && !有效(*项.词条))) return false;
        if (项.用途 != 新语言分界段用途::词面
            && (项.用途 != 新语言分界段用途::分隔 || 项.词条)) return false;
        当前位置 = 项.结束标量;
    }
    return !词段.empty() && 当前位置 == 范围.结束标量;
}

class 分界回答字面读取 final {
public:
    explicit 分界回答字面读取(const std::string& 文本) : 文本_(文本) {}

    std::vector<新语言分界词段> 对齐(const 新语言范围原文信息& 原文) {
        std::vector<新语言分界词段> 词段组;
        std::size_t 原文字节 = 0;
        auto 标量 = 原文.范围.定位.起始标量;
        要求('[');
        do {
            auto 用途 = 新语言分界段用途::词面;
            if (取得('{')) {
                if (读字符串() != "分隔") throw 分界输入拒绝{};
                要求(':');
                用途 = 新语言分界段用途::分隔;
            }
            const auto 字面 = 读字符串();
            if (用途 == 新语言分界段用途::分隔) 要求('}');
            if (字面.empty() || !新_语言类::严格UTF8字节串有效(字面)
                || 原文.范围UTF8原文.compare(原文字节, 字面.size(), 字面) != 0)
                throw 分界输入拒绝{};
            const auto 起点 = 标量;
            for (std::size_t i=0; i<字面.size(); ++标量) (void)读取已校验码点(字面,i);
            词段组.push_back({起点,标量,{},用途});
            原文字节 += 字面.size();
        } while (取得(','));
        要求(']');
        跳过空白();
        if (位置_ != 文本_.size() || 原文字节 != 原文.范围UTF8原文.size()
            || !分界词段完整(词段组,原文.范围.定位)) throw 分界输入拒绝{};
        return 词段组;
    }

private:
    void 跳过空白() {
        while (位置_<文本_.size() && std::string_view(" \t\r\n").find(文本_[位置_])!=std::string_view::npos) ++位置_;
    }
    bool 取得(char 字符) {
        跳过空白();
        if (位置_==文本_.size() || 文本_[位置_]!=字符) return false;
        ++位置_;
        return true;
    }
    void 要求(char 字符) { if (!取得(字符)) throw 分界输入拒绝{}; }

    std::uint32_t 读转义码元() {
        if (文本_.size()-位置_<4) throw 分界输入拒绝{};
        std::uint32_t 码元=0;
        for (int i=0;i<4;++i) {
            constexpr std::string_view 字母表="0123456789abcdef";
            const auto c=文本_[位置_++];
            const auto digit=字母表.find(c>='A'&&c<='F' ? static_cast<char>(c-'A'+'a') : c);
            if (digit==std::string_view::npos) throw 分界输入拒绝{};
            码元=(码元<<4)|static_cast<std::uint32_t>(digit);
        }
        return 码元;
    }
    void 追加转义码点(std::string& 字面) {
        auto 码点=读转义码元();
        if (码点>=0xD800 && 码点<=0xDBFF) {
            if (std::string_view(文本_).substr(位置_,2)!="\\u") throw 分界输入拒绝{};
            位置_+=2;
            const auto 低位=读转义码元();
            if (低位<0xDC00 || 低位>0xDFFF) throw 分界输入拒绝{};
            码点=0x10000+((码点-0xD800)<<10)+(低位-0xDC00);
        } else if (码点>=0xDC00 && 码点<=0xDFFF) throw 分界输入拒绝{};
        if (码点<0x80) {
            字面.push_back(static_cast<char>(码点));
            return;
        }
        const int 后续字节数=码点<0x800 ? 1 : 码点<0x10000 ? 2 : 3;
        constexpr std::array<std::uint32_t,4> 首字节标识{0,0xC0,0xE0,0xF0};
        字面.push_back(static_cast<char>(首字节标识[后续字节数]|(码点>>(后续字节数*6))));
        for (int i=后续字节数-1;i>=0;--i) 字面.push_back(static_cast<char>(0x80|((码点>>(i*6))&0x3F)));
    }
    std::string 读字符串() {
        要求('"');
        std::string 字面;
        while (位置_<文本_.size()) {
            const auto c=static_cast<unsigned char>(文本_[位置_++]);
            if (c=='"') return 字面;
            if (c<0x20) throw 分界输入拒绝{};
            if (c!='\\') {
                字面.push_back(static_cast<char>(c));
                continue;
            }
            if (位置_==文本_.size()) throw 分界输入拒绝{};
            const auto 转义=文本_[位置_++];
            switch (转义) {
            case '"': case '\\': case '/': 字面.push_back(转义); break;
            case 'b': 字面.push_back('\b'); break;
            case 'f': 字面.push_back('\f'); break;
            case 'n': 字面.push_back('\n'); break;
            case 'r': 字面.push_back('\r'); break;
            case 't': 字面.push_back('\t'); break;
            case 'u': 追加转义码点(字面); break;
            default: throw 分界输入拒绝{};
            }
        }
        throw 分界输入拒绝{};
    }

    const std::string& 文本_;
    std::size_t 位置_=0;
};

std::optional<新语言分界回答信息> 读分界首答(组织读取现场& 读,const 新语言问题信息& 问题) {
    const auto& 定位=问题.定义.分界目标;
    if (!定位 || !问题.答案) return {};
    const auto A=问题.答案->答案信息;
    组织要求(问题.答案->来源==新问题答案来源::原文分界回答
        &&读.整数(A,组织键::类型)==分界回答组织类型);
    const auto I=读.引用(A,组织键::子项);
    组织要求(读.整数(I,组织键::类型)==分界对齐组织类型);
    std::set<稳定编码> 访问路径;
    const auto 答复=组织读值<分界回答定义>(读,读.引用(A,组织键::定义),访问路径);
    auto 对齐=组织读值<分界对齐定义>(读,读.引用(I,组织键::定义),访问路径);
    组织要求(答复.问题==问题.问题节点 && 答复.说话者==问题.定义.交互者
        &&对齐.范围==定位->范围 && 有效(答复.回复) && 有效(答复.输出)
        &&有效(答复.实际发送) && !对齐.词段组.empty());
    return 新语言分界回答信息{A,I,答复.问题,对齐.范围,答复.回复,答复.说话者,
        答复.输出,答复.实际发送,std::move(对齐.词段组)};
}

新语言分界候选路径 构造未知原文路径(const 新语言材料范围请求& 范围) {
    return {{{范围.起始标量, 范围.结束标量, {}}}, {}};
}

bool 分界证明细化候选(const std::vector<新语言分界词段>& 候选,
    const std::vector<新语言分界词段>& 证明) {
    std::size_t 下一段 = 0;
    for (const auto& 原段 : 候选) {
        if (下一段 == 证明.size()) return false;
        if (原段.词条 || 原段.用途 == 新语言分界段用途::分隔) {
            if (原段 != 证明[下一段++]) return false;
            continue;
        }
        auto 终点 = 原段.起始标量;
        while (下一段 < 证明.size() && 证明[下一段].起始标量 == 终点
            && 证明[下一段].结束标量 <= 原段.结束标量)
            终点 = 证明[下一段++].结束标量;
        if (终点 != 原段.结束标量) return false;
    }
    return 下一段 == 证明.size();
}

bool 分界各段相符(const std::vector<新语言分界词段>& 原词段,
    const std::vector<新语言分界词段>& 新词段) {
    return std::equal(原词段.begin(), 原词段.end(), 新词段.begin(), 新词段.end(),
        [](const auto& 原段, const auto& 新段) {
            return 原段.起始标量 == 新段.起始标量 && 原段.结束标量 == 新段.结束标量
                && 原段.用途 == 新段.用途 && (!原段.词条 || 原段.词条 == 新段.词条);
        });
}

bool 分界来源完整(const 新语言分界取材来源& 来源) {
    return std::visit([](const auto& 项) {
        if constexpr (std::is_same_v<std::decay_t<decltype(项)>, 新语言规则分界来源>)
            return 有效(项.正式匹配记录);
        else
            return 有效(项.正式问题) && 有效(项.正式回答) && 有效(项.分段对齐材料);
    }, 来源);
}

新语言范围特征信息 取得分界范围(const 新_语言类& 语言, 稳定编码 R) {
    auto 范围 = 语言.读取材料范围特征(R);
    if (范围.状态 != 分界状态::已完成) throw 范围.状态;
    if (!范围.信息) throw std::logic_error("boundary range missing on success");
    return std::move(*范围.信息);
}

新语言分界材料信息 取得分界材料已加锁(稳定编码 R, 稳定编码 节点, 新语言范围特征种类 种类) {
    auto 材料 = 读分界材料已加锁(节点);
    if (!材料) throw 分界状态::材料未就绪;
    if (材料->所属范围 != R || 材料->定义.index() != static_cast<std::size_t>(种类))
        throw 分界输入拒绝{};
    return std::move(*材料);
}

std::vector<新语言分界词段> 取得有效分界词段已加锁(稳定编码 R, 稳定编码 有效结果) {
    using 种类 = 新语言范围特征种类;
    const auto 有效材料 = 取得分界材料已加锁(R, 有效结果, 种类::有效分界结果);
    auto 依据 = 取得分界材料已加锁(R,
        std::get<新语言有效分界定义>(有效材料.定义).正式依据, 种类::分界依据);
    return std::move(std::get<新语言分界依据定义>(依据.定义).取材.已证明词段);
}

void 保存分界材料已加锁(稳定编码 R, 新语言分界材料定义 定义,
    新语言分界调用结果<新语言分界材料信息>& 结果) {
    if (!有效(组织句柄.front())) throw 分界状态::未初始化;
    // 语言锁维护同R同定义唯一，L1只核对本次追加使用的端点。
    for (int 尝试 = 0; 尝试 < 2; ++尝试) {
        for (const auto& 登记 : 全局基础数据集.查询字段(R, 分界键(语言分界键::范围材料登记))) {
            auto 已有 = 读分界材料已加锁(std::get<稳定编码>(登记.内容));
            if (!已有 || 已有->所属范围 != R) throw std::logic_error("invalid range material registration");
            if (已有->定义 == 定义) {
                结果.信息 = std::move(已有);
                结果.状态 = 分界状态::已完成;
                return;
            }
        }

        组织写入现场 写;
        const auto 定义槽 = 写.写(定义);
        const auto 材料槽 = 写.请求.新节点组.size();
        写.请求.新节点组.push_back({{
            {分界键(语言分界键::角色), 基础值{首个分界材料角色 + static_cast<std::int64_t>(定义.index())}},
            {分界键(语言分界键::所属语言组织), 语言组织根节点},
            {分界键(语言分界键::材料范围), R},
            {分界键(语言分界键::材料定义), 基础组内节点引用{定义槽}}}});
        const auto 登记键 = 分界键(语言分界键::范围材料登记);
        写.请求.当前追加字段键组.push_back({R, 登记键});
        写.请求.追加字段组.push_back({R, 登记键, 基础组内节点引用{材料槽}});
        for (const auto 引用 : 写.引用组) 写.请求.只读预期.节点组.push_back({引用});
        const auto 发布 = 全局基础数据集.原子追加节点组(写.请求);
        if (分界追加需要重读(发布.状态)) continue;
        if (发布.状态 == 追加状态::资源失败) throw std::bad_alloc{};
        if (发布.状态 != 追加状态::已完成 || 发布.新节点组.size() != 写.请求.新节点组.size())
            throw std::logic_error("boundary material publication failed");
        结果.本次已发表身份 = 发布.新节点组[材料槽];
        结果.信息 = 新语言分界材料信息{*结果.本次已发表身份, R, std::move(定义)};
        结果.状态 = 分界状态::已完成;
        return;
    }
    throw 分界状态::材料未就绪;
}

template<class 材料 = 新语言分界材料信息, class 操作>
新语言分界调用结果<材料> 调用分界材料入口(const wchar_t* 入口, 操作&& 执行) {
    新语言分界调用结果<材料> 结果;
    try { 执行(结果); }
    catch (const 分界输入拒绝&) { 结果.状态 = 分界状态::输入拒绝; }
    catch (分界状态 状态) { 结果.状态 = 状态; }
    catch (追加状态 状态) {
        if (状态 == 追加状态::资源失败) 结果.状态 = 分界状态::资源失败;
        else if (分界追加需要重读(状态)) 结果.状态 = 分界状态::材料未就绪;
        else 分界来源工程终止(入口, {}, 结果.本次已发表身份, "boundary write endpoint rejected");
    }
    catch (const std::bad_alloc&) { 结果.状态 = 分界状态::资源失败; }
    catch (const std::length_error&) { 结果.状态 = 分界状态::资源失败; }
    catch (const std::exception& 异常) { 分界来源工程终止(入口, {}, 结果.本次已发表身份, 异常.what()); }
    catch (...) { 分界来源工程终止(入口, {}, 结果.本次已发表身份, nullptr); }
    if (结果.状态 != 分界状态::已完成) 结果.信息.reset();
    return 结果;
}

struct 分界采用记录值 final {
    稳定编码 范围, 实际材料, 特征类型, 特征, 来源;
    std::optional<稳定编码> 新状态;
    std::optional<std::int64_t> 新状态UTC纳秒;
};

std::optional<分界采用记录值> 读已有分界采用已加锁(
    稳定编码 范围, 语言分界键 登记键, 新语言范围特征种类 目标种类, 稳定编码 来源) {
    for (const auto& 登记 : 全局基础数据集.查询字段(范围, 分界键(登记键))) {
        const auto 节点 = std::get<稳定编码>(登记.内容);
        const auto 批 = 读取分界节点组({节点});
        const auto& 结构 = 取分界快照(批, 节点).结构;
        const auto 取引用 = [&](语言分界键 键) {
            return std::get<稳定编码>(取分界材料字段(结构, 键));
        };
        const auto 种类 = std::get<std::int64_t>(
            std::get<基础值>(取分界材料字段(结构, 语言分界键::采用种类)).材料);
        if (取引用(语言分界键::采用来源) != 来源 || 种类 != static_cast<std::int64_t>(目标种类))
            continue;
        if (取引用(语言分界键::材料范围) != 范围)
            throw std::logic_error("boundary adoption registered on a different range");
        分界采用记录值 结果{范围,
            取引用(语言分界键::采用材料), 取引用(语言分界键::采用特征类型),
            取引用(语言分界键::采用特征), 来源, {}, {}};
        const auto* 状态 = 查分界材料字段(结构, 语言分界键::采用状态);
        const auto* 状态时间 = 查分界材料字段(结构, 语言分界键::采用状态时间);
        if ((状态 == nullptr) != (状态时间 == nullptr))
            throw std::logic_error("boundary adoption state and time must be recorded together");
        if (状态) {
            结果.新状态 = std::get<稳定编码>(*状态);
            结果.新状态UTC纳秒 = std::get<std::int64_t>(std::get<基础值>(*状态时间).材料);
        }
        return 结果;
    }
    return {};
}

新语言分界采用回执 投影执行分界采用(const 分界采用记录值& 记录) {
    return {记录.范围, 记录.实际材料, 记录.特征类型, 记录.特征, 记录.来源,
        记录.新状态, 记录.新状态UTC纳秒};
}

新语言分界依据采用回执 投影分界依据采用(const 分界采用记录值& 记录) {
    return {记录.范围, 记录.实际材料, 记录.特征类型, 记录.特征, 记录.新状态, 记录.新状态UTC纳秒};
}

class 分界采用记录参与 final : public 新状态结果引用参与接口 {
public:
    分界采用记录参与(分界采用记录值& 回执, 新语言范围特征种类 种类, 语言分界键 登记键)
        : 回执_(回执), 种类_(种类), 登记键_(登记键) {}

    基础节点组追加请求 构造记录() const {
        return 构造记录(0);
    }

    新状态结果追加构造 构造同组状态引用(const 新同组状态端点& 状态) const override {
        状态槽_ = std::get<基础组内节点引用>(状态.状态定位).索引;
        auto 请求 = 构造记录(状态.后续新节点起点);
        auto& 字段组 = 请求.新节点组.front().字段组;
        字段组.push_back({分界键(语言分界键::采用状态), 基础组内节点引用{*状态槽_}});
        字段组.push_back({分界键(语言分界键::采用状态时间), 基础值{状态.强时间.纳秒}});
        回执_.新状态UTC纳秒 = 状态.强时间.纳秒;
        return {std::move(请求), 1};
    }

    void 登记共同发表回执(const 基础片段发布回执& 发布) noexcept override {
        const auto& 节点组 = 发布.新节点组();
        if (记录槽_ >= 节点组.size() || (状态槽_ && *状态槽_ >= 节点组.size()))
            分界来源工程终止(L"登记分界采用回执", {}, {}, "boundary adoption receipt missing nodes");
        记录身份_ = 节点组[记录槽_];
        if (状态槽_) 回执_.新状态 = 节点组[*状态槽_];
    }

    稳定编码 记录身份() const noexcept { return 记录身份_; }

private:
    基础节点组追加请求 构造记录(std::size_t 记录槽) const {
        记录槽_ = 记录槽;
        基础节点组追加请求 请求;
        请求.新节点组.push_back({{
            {分界键(语言分界键::材料范围), 回执_.范围},
            {分界键(语言分界键::采用来源), 回执_.来源},
            {分界键(语言分界键::采用种类), 基础值{static_cast<std::int64_t>(种类_)}},
            {分界键(语言分界键::采用材料), 回执_.实际材料},
            {分界键(语言分界键::采用特征类型), 回执_.特征类型},
            {分界键(语言分界键::采用特征), 回执_.特征}}});
        const auto 登记键 = 分界键(登记键_);
        请求.追加字段组.push_back({回执_.范围, 登记键, 基础组内节点引用{记录槽}});
        请求.当前追加字段键组.push_back({回执_.范围, 登记键});
        const std::set<稳定编码> 引用{回执_.范围, 回执_.来源, 回执_.实际材料, 回执_.特征类型, 回执_.特征};
        for (const auto 节点 : 引用) 请求.只读预期.节点组.push_back({节点});
        return 请求;
    }

    分界采用记录值& 回执_;
    新语言范围特征种类 种类_;
    语言分界键 登记键_;
    mutable std::size_t 记录槽_ = 0;
    mutable std::optional<std::size_t> 状态槽_;
    稳定编码 记录身份_;
};

新状态强时间 取得分界当前UTC() {
    using namespace std::chrono;
    const auto 当前 = system_clock::now().time_since_epoch();
    if (当前 < system_clock::duration::zero()
        || 当前 > duration_cast<system_clock::duration>((nanoseconds::max)()))
        throw std::logic_error("boundary adoption time cannot be represented as UTC nanoseconds");
    return {新状态时间语义::实例绝对UTC, duration_cast<nanoseconds>(当前).count()};
}
} // namespace

auto 新_语言类::提交分界材料采用(
    稳定编码 R, 新语言范围特征种类 目标种类, 稳定编码 材料, 稳定编码 来源,
    分界采用来路 来路, 新_场景类& 场景, 新_状态类& 状态,
    std::optional<稳定编码>& 本次已发表身份, std::stop_token 停止, std::optional<稳定编码> 预期当前依据) {
    using 准备状态 = 新特征I64准备状态;
    const auto 种类 = static_cast<std::size_t>(目标种类);
    const auto 登记键 = [来路] {
        switch (来路) {
        case 分界采用来路::执行: return 语言分界键::范围采用登记;
        case 分界采用来路::接收候选: return 语言分界键::接收候选采用登记;
        case 分界采用来路::正式依据: return 语言分界键::正式依据采用登记;
        case 分界采用来路::接收准入: return 语言分界键::接收准入采用登记;
        }
        throw std::logic_error("unknown boundary adoption origin");
    }();
    auto& 特征 = *分界特征服务_;
    std::lock_guard 采用锁(新语言分界采用互斥);
    for (int 尝试 = 0; 尝试 < 2; ++尝试) {
        if (停止.stop_requested()) throw 分界状态::材料未就绪;
        std::optional<稳定编码> 依据候选;
        {
            std::lock_guard 锁(新语言互斥);
            if (!有效(组织句柄.front())) throw 分界状态::未初始化;
            if (const auto 已有 = 读已有分界采用已加锁(R, 登记键, 目标种类, 来源))
                return *已有;
            if (!有效(材料)) throw 分界输入拒绝{};
            const auto 材料信息 = 取得分界材料已加锁(R, 材料, 目标种类);
            if (来路 == 分界采用来路::正式依据)
                依据候选 = std::get<新语言分界依据定义>(材料信息.定义).候选材料;
            if (来路 == 分界采用来路::接收准入
                && std::get<新语言词条准入定义>(材料信息.定义).有效结果 != 来源)
                throw 分界输入拒绝{};
        }

        // 先取场景／状态构造绑定；取得特征准备后只调用纯构造入口。
        const auto 范围 = 取得分界范围(*this, R);
        if (依据候选) {
            using 读取状态 = 新特征完整读取状态;
            constexpr auto 候选槽 = static_cast<std::size_t>(新语言范围特征种类::分词候选材料);
            const auto 现候选 = 特征.读取特征完整保护(范围.范围.特征节点组[候选槽]);
            switch (现候选.状态) {
            case 读取状态::资源失败: throw std::bad_alloc{};
            case 读取状态::前提已变化: throw 分界状态::前提已变化;
            case 读取状态::特征不存在:
            case 读取状态::依赖未就绪: throw 分界状态::材料未就绪;
            case 读取状态::已读取: break;
            default: throw std::logic_error("boundary candidate feature is not supported");
            }
            if (!现候选.信息) throw std::logic_error("boundary candidate feature read is empty");
            const auto& 当前值 = 现候选.信息->特征.当前值;
            if (!当前值) throw 分界状态::材料未就绪;
            if (*当前值 != 新特征准确值{*依据候选}) throw 分界状态::前提已变化;
        }
        const auto F = 范围.范围.特征节点组[种类];
        分界采用记录值 回执{R, 材料, 范围.特征类型组[种类], F, 来源, {}, {}};
        std::optional<新场景状态参与绑定> 场景绑定;
        try {
            场景绑定 = 场景.取得场景状态参与绑定(范围.范围.定位.所属语言场景);
        } catch (追加状态 状态码) {
            if (分界追加需要重读(状态码)) continue;
            throw;
        }
        const auto 状态绑定 = 状态.取得特征状态构造绑定();
        std::vector<新特征当前值设置项> 设置组{{F, 新特征准确值{材料}, false}};
        std::optional<稳定编码> 有效结果特征;
        if (来路 == 分界采用来路::接收准入) {
            constexpr auto 结果槽 = static_cast<std::size_t>(新语言范围特征种类::有效分界结果);
            有效结果特征 = 范围.范围.特征节点组[结果槽];
            设置组.push_back({*有效结果特征, 新特征准确值{来源}, false});
        }
        auto 准备 = 特征.准备特征当前值组(设置组);
        if (准备.状态 == 准备状态::预期已变化 || 准备.状态 == 准备状态::特征不存在
            || 准备.状态 == 准备状态::概念不存在) continue;
        if (准备.状态 == 准备状态::联合更新占用) throw 分界状态::材料未就绪;
        if (准备.状态 == 准备状态::资源失败) throw std::bad_alloc{};
        if (准备.状态 != 准备状态::已准备 || !准备.准备)
            throw std::logic_error("boundary feature group preparation failed");

        if (有效结果特征 && 特征.读取准备原当前值(*准备.准备, *有效结果特征)
            != 新特征准确值{来源}) {
            特征.取消特征当前值组(*准备.准备);
            throw 分界状态::前提已变化;
        }

        if (来路 == 分界采用来路::正式依据) {
            const auto 原值 = 特征.读取准备原当前值(*准备.准备, F);
            std::optional<新特征准确值> 预期;
            if (预期当前依据) 预期 = 新特征准确值{*预期当前依据};
            if (原值 != 预期 && 原值 != 新特征准确值{材料}) {
                特征.取消特征当前值组(*准备.准备);
                throw 分界状态::前提已变化;
            }
        }
        const auto 候选 = 特征.读取准备当前值候选(*准备.准备, F);
        分界采用记录参与 参与(回执, 目标种类, 登记键);
        auto 封存 = [&] {
            if (!候选.已改变_)
                return 全局基础数据集.封存原子追加片段(参与.构造记录());
            const auto 时间 = 取得分界当前UTC();
            auto 状态材料 = 状态.准备特征状态(状态绑定, 候选, R, 时间);
            状态.合并结果引用(状态材料, 参与);
            return 场景.封存场景状态挂接(*场景绑定, std::move(状态材料)).封存;
        }();
        if (封存.状态 != 追加状态::已完成) {
            特征.取消特征当前值组(*准备.准备);
            if (分界追加需要重读(封存.状态)) continue;
            throw 封存.状态;
        }
        if (!封存.片段) throw std::logic_error("boundary adoption seal missing");
        if (停止.stop_requested()) {
            特征.取消特征当前值组(*准备.准备);
            throw 分界状态::材料未就绪;
        }
        const auto 发布 = 特征.提交特征当前值组(*准备.准备, {*封存.片段});
        if (发布.状态 != 追加状态::已完成) {
            特征.取消特征当前值组(*准备.准备);
            if (分界追加需要重读(发布.状态)) continue;
            throw 发布.状态;
        }
        if (发布.附加片段回执组.size() != 1)
            分界来源工程终止(L"采用分界材料", 来源, {}, "published boundary adoption receipt missing");
        参与.登记共同发表回执(发布.附加片段回执组.front());
        本次已发表身份 = 参与.记录身份();
        (void)特征.完成特征当前值组(*准备.准备);
        特征.结束特征当前值组(*准备.准备);
        return 回执;
    }
    throw 分界状态::材料未就绪;
}

新语言分界调用结果<新语言分界材料信息> 新_语言类::保存分界候选(
    稳定编码 R, const 新语言分界候选定义& 输入) {
    return 调用分界材料入口(L"保存分界候选", [&](auto& 结果) {
        const auto 范围 = 取得分界范围(*this, R);
        if (输入.路径组.empty()) throw 分界输入拒绝{};
        新语言分界候选定义 定义{{构造未知原文路径(范围.范围.定位)}};
        for (const auto& 路径 : 输入.路径组) {
            if (!分界词段完整(路径.词段组, 范围.范围.定位)
                || !std::all_of(路径.规则应用记录组.begin(), 路径.规则应用记录组.end(),
                    [](稳定编码 节点) { return 有效(节点); }))
                throw 分界输入拒绝{};
            if (std::find(定义.路径组.begin(), 定义.路径组.end(), 路径) == 定义.路径组.end())
                定义.路径组.push_back(路径);
        }
        std::lock_guard 锁(新语言互斥);
        保存分界材料已加锁(R, std::move(定义), 结果);
    });
}

新语言分界调用结果<新语言分界回答信息> 新_语言类::接纳原文分界回答(
    const 新语言明确回复事实& 事实, const 新_特征值类& 值服务) {
    return 调用分界材料入口<新语言分界回答信息>(L"接纳原文分界回答", [&](auto& 结果) {
        const auto& M=事实.回复;
        const auto& O=事实.输出;
        const auto& Send=事实.实际发送;
        if (!明确回复传输一致(事实)) throw 分界输入拒绝{};

        const auto Q=*O.关联问题;
        const auto 问题=读取问题(Q);
        if (!问题) throw 分界状态::前提已变化;
        if (问题->定义.被问种类!=新问题被问种类::原文分界 || !问题->定义.分界目标)
            throw 分界输入拒绝{};
        const auto& 目标=*问题->定义.分界目标;
        const auto 同一对话框=[&](const 新外设消息信息& 消息) {
            return 消息.场景节点==目标.外设场景 && 消息.窗口节点==目标.外设窗口
                &&消息.来源.公开宿主会话==目标.公开会话 && 消息.来源.对话框标识==目标.对话框;
        };
        if (!同一对话框(M) || !同一对话框(O) || !同一对话框(Send)
            || 问题->定义.交互者!=事实.说话者 || M.正式记录时间.纳秒<=问题->定义.提问时刻
            || M.正式记录时间.纳秒<=Send.正式记录时间.纳秒)
            throw 分界输入拒绝{};
        const auto R=目标.范围;
        const auto 原文=读取材料范围原文(R,值服务);
        if (原文.状态!=分界状态::已完成) throw 原文.状态;
        组织要求(原文.信息.has_value());
        const auto 词段组=分界回答字面读取(M.UTF8正文).对齐(*原文.信息);

        std::lock_guard 锁(新语言互斥);
        组织读取现场 读;
        const auto 问题组=读全部问题(读);
        const auto 当前=std::find_if(问题组.begin(),问题组.end(),[&](const auto& x){return x.问题节点==Q;});
        if (当前==问题组.end() || 当前->定义!=问题->定义) throw 分界状态::前提已变化;
        if (const auto 已有=读分界首答(读,*当前)) {
            if (已有->回复!=M.消息节点) throw 分界输入拒绝{};
            组织要求(已有->输出==O.消息节点 && 已有->实际发送==Send.消息节点 && 已有->词段组==词段组);
            结果.信息=已有;
            结果.状态=分界状态::已完成;
            return;
        }

        组织写入现场 写;
        const auto A=写.节点(分界回答组织类型,0), I=写.节点(分界对齐组织类型,0);
        const auto 回答体=写.写(分界回答定义{Q,M.消息节点,事实.说话者,O.消息节点,Send.消息节点});
        const auto 对齐体=写.写(分界对齐定义{R,词段组});
        写.子(A,组织键::定义,回答体);
        写.子(A,组织键::子项,I);
        写.子(I,组织键::定义,对齐体);
        写.请求.追加字段组.push_back({Q,组键(组织键::答案),基础组内节点引用{A}});
        写.请求.追加字段组.push_back({Q,组键(组织键::答案来源),
            基础值{static_cast<std::int64_t>(新问题答案来源::原文分界回答)}});
        写.请求.预期既有节点组.push_back(读.读(Q).结构);
        for (const auto 节点 : {M.消息节点,O.消息节点,Send.消息节点}) {
            const auto 快照=std::find_if(事实.正式消息保护.begin(),事实.正式消息保护.end(),
                [&](const auto& 项){return 项.结构.节点.编码==节点;});
            组织要求(快照!=事实.正式消息保护.end());
            写.请求.预期既有节点组.push_back(快照->结构);
        }
        for (const auto 引用 : 写.引用组) 写.请求.只读预期.节点组.push_back({引用});
        const auto 发布=全局基础数据集.原子追加节点组(写.请求);
        if (发布.状态==追加状态::资源失败) throw std::bad_alloc{};
        if (分界追加需要重读(发布.状态)) throw 分界状态::前提已变化;
        组织要求(发布.状态==追加状态::已完成 && 发布.新节点组.size()==写.请求.新节点组.size());
        结果.本次已发表身份=发布.新节点组.at(A);
        组织读取现场 读回;
        auto 已回答=*当前;
        已回答.答案=新问题答案引用{std::get<稳定编码>(读回.唯一(Q,组织键::答案)),
            static_cast<新问题答案来源>(读回.整数(Q,组织键::答案来源))};
        组织要求(已回答.答案->答案信息==*结果.本次已发表身份);
        结果.信息=读分界首答(读回,已回答);
        组织要求(结果.信息.has_value());
        结果.状态=分界状态::已完成;
    });
}

std::optional<新语言分界回答信息> 新_语言类::读取原文分界回答(稳定编码 Q) const {
    std::lock_guard 锁(新语言互斥);
    组织读取现场 读;
    for (const auto& 问题 : 读全部问题(读))
        if (问题.问题节点==Q) return 读分界首答(读,问题);
    return {};
}

namespace {
// 取材只确认原文边界。词面来自已经登记词条的整段模式，不能据此采用省略语义。
class 同源分界读口 final : public 新语言正式分界取材接口 {
    const 新_语言类& 语言;
    const 新_特征值类& 值;
    const 新_词类& 词;
public:
    mutable std::vector<基础联合节点快照> 规则保护;
    同源分界读口(const 新_语言类& l,const 新_特征值类& v,const 新_词类& w):语言(l),值(v),词(w){}
    新语言分界调用结果<新语言正式分界取材> 读取已确认分界(稳定编码 R,稳定编码 C) const override {
        using S=新语言分界工程状态;
        const auto 文=语言.读取材料范围原文(R,值);
        if (文.状态!=S::已完成) return {文.状态};
        const auto 候选=语言.读取分界材料(C);
        if (候选.状态!=S::已完成) return {候选.状态};
        if (!文.信息 || !候选.信息 || 候选.信息->所属范围!=R
            || !std::holds_alternative<新语言分界候选定义>(候选.信息->定义)) return {S::输入拒绝};
        const auto& p=文.信息->范围.定位;
        if (const auto q=语言.按出站来源读取问题(R)) {
            if (!q->定义.分界目标 || q->定义.分界目标->范围!=R) return {S::输入拒绝};
            const auto a=语言.读取原文分界回答(q->问题节点);
            if (!a) return {S::材料未就绪};
            if (a->范围!=R || a->问题!=q->问题节点 || a->说话者!=q->定义.交互者) return {S::输入拒绝};
            return {S::已完成,新语言正式分界取材{a->词段组,新语言回答分界来源{a->问题,a->节点,a->对齐}}};
        }
        auto& proof=规则保护;
        const auto 目录=语言.枚举全部表达模式(p.语言节点,词,true,&proof);
        using K=新语言知识状态;
        if (目录.状态==K::读取漂移) return {S::前提已变化};
        if (目录.状态==K::工程未完成 || 目录.状态==K::额度不足) return {S::资源失败};
        if (目录.状态!=K::已完成 || proof.empty() || !目录.受阻节点组.empty()) return {S::未支持};
        std::optional<新语言正式分界取材> hit;
        for (const auto& m:目录.信息组) {
            const auto& items=m.定义.组成项组;
            if (items.empty() || !m.定义.槽位表.empty() || 有子项语法条件(m)
                || items.size()!=m.固定词条节点组.size()
                || !std::ranges::all_of(items,[](const auto& i){return i.种类==新语言表达组成种类::固定词面;})) continue;
            const auto match=匹配正式表达模式(文.信息->范围UTF8原文,m,false);
            if (match.状态!=表达模式匹配状态::已完成) return {S::未支持};
            if (match.候选组.empty()) continue;
            if (hit || match.候选组.size()!=1) return {S::材料未就绪};
            std::uint64_t pos=p.起始标量;
            std::vector<新语言分界词段> words;
            std::string text;
            for (std::size_t j=0;j<items.size();++j) {
                const auto& s=items[j].词面;
                const auto start=pos;
                for (std::size_t k=0;k<s.size();++pos) (void)读取已校验码点(s,k);
                words.push_back({start,pos,m.固定词条节点组[j]});
                text+=s;
            }
            if (text!=文.信息->范围UTF8原文 || pos!=p.结束标量) return {S::材料未就绪};
            // 匹配记录由本次 R、候选、完整词段与实际规则引用共同构成。重读必须再验整段。
            hit=新语言正式分界取材{std::move(words),新语言规则分界来源{m.节点}};
        }
        if (!hit) return {S::材料未就绪};
        const auto check=全局基础数据集.核验联合节点预期(proof);
        if (check==基础节点组追加状态::资源失败) return {S::资源失败};
        if (check!=基础节点组追加状态::已完成) return {S::前提已变化};
        return {S::已完成,std::move(hit)};
    }
};
}

新语言分界调用结果<新语言分界依据采用回执> 新_语言类::确认当前分界依据(
    稳定编码 R,稳定编码 C,const 新_特征值类& 值,const 新_词类& 词,
    新_场景类& 场景,新_状态类& 状态,std::stop_token 停止) {
    using S=新语言分界工程状态;
    if (停止.stop_requested()) return {S::材料未就绪};
    const auto b=形成分界依据(R,C,同源分界读口{*this,值,词});
    if (b.状态!=S::已完成) return {b.状态};
    if (!b.信息) throw std::logic_error("boundary proof missing");
    return 采用已形成分界依据({R,b.信息->节点,{}},场景,状态,停止);
}

// 从已采用材料向前取证，结果、依据、候选必须指向同一个 R。仅报告正式依赖，不能由此推断动作已发生。
新语言分界调用结果<std::vector<新语言分界材料信息>> 新_语言类::读取当前分界来路(
    稳定编码 R,稳定编码 M,const 新_特征值类& 值,const 新_词类& 词,
    std::vector<基础联合节点快照>& 保护) const {
    保护.clear();
    if (!分界配置就绪_.load(std::memory_order_acquire) || !分界特征服务_) return {分界状态::未初始化};
    using S=新语言分界工程状态;
    return 调用分界材料入口<std::vector<新语言分界材料信息>>(L"读取当前分界来路",[&](auto& out) {
        const auto r=取得分界范围(*this,R);
        std::map<稳定编码,基础联合节点快照> snapshots;
        const auto merge=[&](const 基础联合节点快照& s) {
            auto [it,added]=snapshots.try_emplace(s.结构.节点.编码,s);
            if (!added && !同采用联合(it->second,s)) throw S::前提已变化;
        };
        merge(r.范围快照);
        std::vector<新语言分界材料信息> chain;
        std::vector<基础联合节点快照> evidence;
        {
            std::lock_guard guard(新语言互斥);
            for (;;) {
                auto m=读分界材料已加锁(M,&evidence);
                if (!m) throw S::未找到;
                if (m->所属范围!=R || (!chain.empty() && m->定义.index()+1!=chain.back().定义.index()))
                    throw 分界输入拒绝{};
                chain.push_back(std::move(*m));
                const auto& def=chain.back().定义;
                if (auto w=std::get_if<新语言词条准入定义>(&def)) M=w->有效结果;
                else if (auto v=std::get_if<新语言有效分界定义>(&def)) M=v->正式依据;
                else if (auto b=std::get_if<新语言分界依据定义>(&def)) M=b->候选材料;
                else break;
            }
        }
        for (const auto& s:evidence) merge(s);
        if (chain.size()<2) throw S::材料未就绪;
        for (const auto& m:chain) {
            const auto i=m.定义.index();
            auto f=分界特征服务_->读取特征完整保护(r.范围.特征节点组.at(i));
            using F=新特征完整读取状态;
            if (f.状态==F::资源失败) throw std::bad_alloc{};
            if (f.状态==F::前提已变化) throw S::前提已变化;
            if (f.状态!=F::已读取 || !f.信息 || f.信息->完整保护组.empty()) throw S::未初始化;
            if (f.信息->特征.当前值!=新特征准确值{m.节点}) throw S::前提已变化;
            for (const auto& s:f.信息->完整保护组) merge(s);
        }
        const auto& b=std::get<新语言分界依据定义>(chain[chain.size()-2].定义);
        const 同源分界读口 port{*this,值,词};
        const auto fresh=port.读取已确认分界(R,b.候选材料);
        if (fresh.状态!=S::已完成) throw fresh.状态;
        if (!fresh.信息 || *fresh.信息!=b.取材) throw S::前提已变化;
        for (const auto& s:port.规则保护) merge(s);
        const auto& paths=std::get<新语言分界候选定义>(chain.back().定义).路径组;
        if (!分界词段完整(b.取材.已证明词段,r.范围.定位) || !std::ranges::any_of(paths,[&](const auto& p) {
            return 分界证明细化候选(p.词段组,b.取材.已证明词段);
        })) throw 分界输入拒绝{};
        if (const auto* w=std::get_if<新语言词条准入定义>(&chain.front().定义))
            if (!分界各段相符(b.取材.已证明词段,w->词段组)) throw 分界输入拒绝{};
        evidence.clear();
        for (auto& [_,s]:snapshots) evidence.push_back(std::move(s));
        const auto check=全局基础数据集.核验联合节点预期(evidence);
        if (check==基础节点组追加状态::资源失败) throw std::bad_alloc{};
        if (check!=基础节点组追加状态::已完成) throw S::前提已变化;
        保护=std::move(evidence);
        out.信息=std::move(chain);
        out.状态=S::已完成;
    });
}

新语言分界调用结果<新语言分界材料信息> 新_语言类::形成分界依据(
    稳定编码 R, 稳定编码 候选, const 新语言正式分界取材接口& 端口) {
    return 调用分界材料入口(L"形成分界依据", [&](auto& 结果) {
        const auto 范围 = 取得分界范围(*this, R);
        const auto 原材料 = [&] {
            std::lock_guard 锁(新语言互斥);
            if (!有效(组织句柄.front())) throw 分界状态::未初始化;
            return 取得分界材料已加锁(R, 候选, 新语言范围特征种类::分词候选材料);
        }();
        auto 取材 = 端口.读取已确认分界(R, 候选);
        if (取材.状态 != 分界状态::已完成) {
            结果.状态 = 取材.状态 == 分界状态::未找到 ? 分界状态::材料未就绪 : 取材.状态;
            return;
        }
        if (!取材.信息) throw std::logic_error("confirmed boundary source missing on success");
        const auto& 证明 = 取材.信息->已证明词段;
        const auto& 路径组 = std::get<新语言分界候选定义>(原材料.定义).路径组;
        if (!分界词段完整(证明, 范围.范围.定位) || !分界来源完整(取材.信息->来源)
            || std::none_of(路径组.begin(), 路径组.end(), [&](const auto& 路径) {
                return 分界证明细化候选(路径.词段组, 证明);
            }))
            throw 分界输入拒绝{};
        std::lock_guard 锁(新语言互斥);
        保存分界材料已加锁(R, 新语言分界依据定义{候选, std::move(*取材.信息)}, 结果);
    });
}

新语言分界调用结果<新语言分界材料信息> 新_语言类::保存有效分界结果(稳定编码 R, 稳定编码 依据) {
    return 调用分界材料入口(L"保存有效分界结果", [&](auto& 结果) {
        (void)取得分界范围(*this, R);
        std::lock_guard 锁(新语言互斥);
        if (!有效(组织句柄.front())) throw 分界状态::未初始化;
        (void)取得分界材料已加锁(R, 依据, 新语言范围特征种类::分界依据);
        保存分界材料已加锁(R, 新语言有效分界定义{依据}, 结果);
    });
}

新语言分界调用结果<新语言分界材料信息> 新_语言类::保存词条准入回执(
    稳定编码 R, const 新语言词条准入定义& 定义) {
    return 调用分界材料入口(L"保存词条准入回执", [&](auto& 结果) {
        (void)取得分界范围(*this, R);
        std::lock_guard 锁(新语言互斥);
        if (!有效(组织句柄.front())) throw 分界状态::未初始化;
        const auto 证明 = 取得有效分界词段已加锁(R, 定义.有效结果);
        if (!分界各段相符(证明, 定义.词段组)
            || !std::all_of(定义.词段组.begin(), 定义.词段组.end(),
                [](const auto& 词段) {
                    return 词段.用途 == 新语言分界段用途::分隔
                        ? !词段.词条 : 词段.词条 && 有效(*词段.词条);
                }))
            throw 分界输入拒绝{};
        保存分界材料已加锁(R, 定义, 结果);
    });
}

新语言分界调用结果<新语言分界材料信息> 新_语言类::读取分界材料(稳定编码 节点) const {
    return 调用分界材料入口(L"读取分界材料", [&](auto& 结果) {
        std::lock_guard 锁(新语言互斥);
        if (!分界配置就绪_.load(std::memory_order_acquire) || !有效(组织句柄.front()))
            throw 分界状态::未初始化;
        结果.信息 = 读分界材料已加锁(节点);
        结果.状态 = 结果.信息 ? 分界状态::已完成 : 分界状态::未找到;
    });
}

新语言分界调用结果<新语言分界采用回执> 新_语言类::读取执行分界采用(
    稳定编码 范围, 新语言范围特征种类 种类, 稳定编码 执行) const {
    return 调用分界材料入口<新语言分界采用回执>(L"读取执行分界采用", [&](auto& 结果) {
        if (!有效(范围) || !有效(执行) || static_cast<std::size_t>(种类) >= 范围特征键组.size())
            throw 分界输入拒绝{};
        std::lock_guard 锁(新语言互斥);
        if (!分界配置就绪_.load(std::memory_order_acquire) || !有效(组织句柄.front()))
            throw 分界状态::未初始化;
        const auto 记录 = 读已有分界采用已加锁(范围, 语言分界键::范围采用登记, 种类, 执行);
        if (记录) 结果.信息 = 投影执行分界采用(*记录);
        结果.状态 = 记录 ? 分界状态::已完成 : 分界状态::未找到;
    });
}

新语言分界调用结果<新语言分界采用回执> 新_语言类::读取执行分界采用(
    稳定编码 范围, 稳定编码 特征类型, 稳定编码 执行) const {
    using 状态 = 新语言分界工程状态;
    if (!有效(范围) || !有效(特征类型) || !有效(执行))
        return {状态::输入拒绝, {}, {}};
    if (!分界配置就绪_.load(std::memory_order_acquire))
        return {状态::未初始化, {}, {}};
    const auto& 类型组 = 分界特征配置_.特征类型组;
    const auto 槽 = std::find(类型组.begin(), 类型组.end(), 特征类型);
    if (槽 == 类型组.end()) return {状态::输入拒绝, {}, {}};
    return 读取执行分界采用(范围,
        static_cast<新语言范围特征种类>(槽 - 类型组.begin()), 执行);
}

新语言分界调用结果<新语言分界采用回执> 新_语言类::采用分界材料(
    const 新语言分界采用请求& 输入, 新_场景类& 场景, 新_状态类& 状态) {
    return 调用分界材料入口<新语言分界采用回执>(L"采用分界材料", [&](auto& 结果) {
        if (!有效(输入.范围) || !有效(输入.执行) || static_cast<std::size_t>(输入.种类) >= 范围特征键组.size())
            throw 分界输入拒绝{};
        if (!分界配置就绪_.load(std::memory_order_acquire)) throw 分界状态::未初始化;
        const auto 采用 = 提交分界材料采用(输入.范围, 输入.种类, 输入.材料, 输入.执行,
            分界采用来路::执行, 场景, 状态, 结果.本次已发表身份, {});
        结果.信息 = 投影执行分界采用(采用);
        结果.状态 = 分界状态::已完成;
    });
}

新语言分界调用结果<新语言分界依据采用回执> 新_语言类::采用已形成分界依据(
    const 新语言分界依据采用请求& 输入, 新_场景类& 场景, 新_状态类& 状态, std::stop_token 停止) {
    return 调用分界材料入口<新语言分界依据采用回执>(L"采用已形成分界依据", [&](auto& 结果) {
        if (!有效(输入.范围) || !有效(输入.依据) || (输入.预期当前依据 && !有效(*输入.预期当前依据)))
            throw 分界输入拒绝{};
        if (!分界配置就绪_.load(std::memory_order_acquire)) throw 分界状态::未初始化;
        const auto 采用 = 提交分界材料采用(输入.范围, 新语言范围特征种类::分界依据, 输入.依据, 输入.依据,
            分界采用来路::正式依据, 场景, 状态, 结果.本次已发表身份, 停止, 输入.预期当前依据);
        结果.信息 = 投影分界依据采用(采用);
        结果.状态 = 分界状态::已完成;
    });
}

新接收指代调用结果<bool> 新_语言类::判断范围正式分界材料保护(
    稳定编码 R, 稳定编码 M, std::vector<基础联合节点快照>& 保护) const {
    using S = 新接收指代调用状态;
    using F = 新特征完整读取状态;
    using K = 新语言范围特征种类;
    if (!有效(R) || !有效(M)) return {S::输入拒绝};
    try {
        if (!分界配置就绪_.load(std::memory_order_acquire) || !分界特征服务_)
            return {S::目标保护未装配};
        const auto 范围 = 读取材料范围特征(R);
        using B = 新语言分界工程状态;
        if (范围.状态 == B::资源失败) return {S::资源失败};
        if (范围.状态 == B::前提已变化) return {S::前提已变化};
        if (范围.状态 == B::未找到) return {S::未找到};
        if (范围.状态 != B::已完成 || !范围.信息) return {S::目标保护未装配};
        std::vector<基础联合节点快照> 证据{范围.信息->范围快照};
        std::optional<新语言分界材料信息> 索引;
        {
            std::lock_guard 锁(新语言互斥);
            索引 = 读分界材料已加锁(M,&证据);
        }
        if (!索引) return {S::未找到};
        const auto i = 索引->定义.index();
        if (i == static_cast<std::size_t>(K::分词候选材料)) return {S::材料未就绪};
        if (i >= 范围.信息->范围.特征节点组.size()) return {S::结构不一致};
        if (索引->所属范围 != R) {
            const auto 核验 = 全局基础数据集.核验联合节点预期(证据);
            using V = 基础节点组追加状态;
            if (核验 == V::资源失败) return {S::资源失败};
            if (核验 != V::已完成) return {S::前提已变化};
            保护 = std::move(证据);
            return {S::已完成,false};
        }
        auto 特征 = 分界特征服务_->读取特征完整保护(范围.信息->范围.特征节点组.at(i));
        if (特征.状态 == F::资源失败) return {S::资源失败};
        if (特征.状态 == F::前提已变化) return {S::前提已变化};
        if (特征.状态 != F::已读取 || !特征.信息 || 特征.信息->完整保护组.empty())
            return {S::材料未就绪};
        const auto& 值 = 特征.信息->特征.当前值;
        const auto* 当前 = 值 ? std::get_if<稳定编码>(&*值) : nullptr;
        if (值 && (!当前 || !有效(*当前))) return {S::结构不一致};
        for (auto& s : 特征.信息->完整保护组) 证据.push_back(std::move(s));
        if (当前) {
            std::lock_guard 锁(新语言互斥);
            auto 实际 = *当前 == M ? 索引 : 读分界材料已加锁(*当前,&证据);
            组织要求(实际 && 实际->所属范围 == R && 实际->定义.index() == i);
            const auto 核链 = [&](稳定编码 节点, K 种类) {
                auto m = 读分界材料已加锁(节点,&证据);
                组织要求(m && m->所属范围 == R && m->定义.index() == static_cast<std::size_t>(种类));
                return std::move(*m);
            };
            if (const auto* w = std::get_if<新语言词条准入定义>(&实际->定义)) {
                组织要求(分界词段完整(w->词段组,范围.信息->范围.定位));
                实际 = 核链(w->有效结果,K::有效分界结果);
            }
            if (const auto* v = std::get_if<新语言有效分界定义>(&实际->定义))
                实际 = 核链(v->正式依据,K::分界依据);
            const auto& 依据 = std::get<新语言分界依据定义>(实际->定义);
            组织要求(分界词段完整(依据.取材.已证明词段,范围.信息->范围.定位));
            (void)核链(依据.候选材料,K::分词候选材料);
        }
        // 同一快照中的重复节点必须一致，不能用较新的单条读覆盖旧读。
        std::map<稳定编码,基础联合节点快照> 唯一;
        for (auto& s : 证据) {
            const auto [it,新] = 唯一.try_emplace(s.结构.节点.编码,std::move(s));
            if (!新 && !同采用联合(it->second,s)) return {S::前提已变化};
        }
        证据.clear();
        for (auto& [_,s] : 唯一) 证据.push_back(std::move(s));
        using V = 基础节点组追加状态;
        const auto 核验 = 全局基础数据集.核验联合节点预期(证据);
        if (核验 == V::资源失败) return {S::资源失败};
        if (核验 != V::已完成) return {S::前提已变化};
        保护 = std::move(证据);
        if (!当前) return {S::已完成};
        return {S::已完成,*当前 == M};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
      catch (...) { return {S::结构不一致}; }
}

新语言分界调用结果<新语言分界依据采用回执> 新_语言类::读取分界依据采用(
    稳定编码 R, 稳定编码 依据) const {
    return 调用分界材料入口<新语言分界依据采用回执>(L"读取分界依据采用", [&](auto& 结果) {
        if (!有效(R) || !有效(依据)) throw 分界输入拒绝{};
        std::lock_guard 锁(新语言互斥);
        if (!分界配置就绪_.load(std::memory_order_acquire) || !有效(组织句柄.front()))
            throw 分界状态::未初始化;
        const auto 记录 = 读已有分界采用已加锁(R, 语言分界键::正式依据采用登记,
            新语言范围特征种类::分界依据, 依据);
        if (记录) 结果.信息 = 投影分界依据采用(*记录);
        结果.状态 = 记录 ? 分界状态::已完成 : 分界状态::未找到;
    });
}

新语言分界调用结果<稳定编码> 新_语言类::采用接收分词候选(
    稳定编码 R, 稳定编码 前置来源, const 新_特征值类& 值, const 新_词类& 词条,
    新_场景类& 场景, 新_状态类& 状态, std::stop_token 停止) {
    return 调用分界材料入口<稳定编码>(L"采用接收分词候选", [&](auto& 结果) {
        if (!有效(R) || !有效(前置来源)) throw 分界输入拒绝{};
        if (停止.stop_requested()) throw 分界状态::材料未就绪;
        if (!分界配置就绪_.load(std::memory_order_acquire)) throw 分界状态::未初始化;
        const auto 范围 = 取得分界范围(*this, R);
        if (范围.范围.定位.前置来源节点 != 前置来源) throw 分界输入拒绝{};
        constexpr auto 登记键 = 语言分界键::接收候选采用登记;
        constexpr auto 种类 = 新语言范围特征种类::分词候选材料;
        {
            std::lock_guard 锁(新语言互斥);
            if (const auto 已有 = 读已有分界采用已加锁(R, 登记键, 种类, 前置来源)) {
                结果.信息 = 已有->实际材料;
                结果.状态 = 分界状态::已完成;
                return;
            }
        }

        const auto 候选 = 生成分词候选(R, 值, 词条, 停止);
        if (候选.状态 != 分界状态::已完成) throw 候选.状态;
        if (停止.stop_requested()) throw 分界状态::材料未就绪;
        const auto 材料 = 保存分界候选(R, *候选.信息);
        if (材料.状态 != 分界状态::已完成) throw 材料.状态;
        const auto 采用 = 提交分界材料采用(R, 种类, 材料.信息->节点, 前置来源,
            分界采用来路::接收候选, 场景, 状态, 结果.本次已发表身份, 停止);
        结果.信息 = 采用.实际材料;
        结果.状态 = 分界状态::已完成;
    });
}

namespace {
std::optional<稳定编码> 读取分界槽当前引用(const 新_特征类& 特征, 稳定编码 F) {
    using S = 新特征完整读取状态;
    const auto 读 = 特征.读取特征完整保护(F);
    switch (读.状态) {
    case S::资源失败: throw std::bad_alloc{};
    case S::前提已变化: throw 分界状态::前提已变化;
    case S::特征不存在:
    case S::依赖未就绪: throw 分界状态::材料未就绪;
    case S::已读取: break;
    default: throw std::logic_error("formal reception boundary feature unreadable");
    }
    if (!读.信息) throw std::logic_error("formal reception boundary feature read missing");
    const auto& 当前值 = 读.信息->特征.当前值;
    if (!当前值) return {};
    const auto* 引用 = std::get_if<稳定编码>(&*当前值);
    if (!引用 || !有效(*引用)) throw std::logic_error("formal reception boundary value is not a reference");
    return *引用;
}
}

新语言分界调用结果<新语言分界材料信息> 新_语言类::保存已确认词条准入(
    稳定编码 R, 稳定编码 有效结果, const 新语言词条准入取材& 取材, 新_词类& 词条服务,
    const std::function<bool()>& 停止已请求) {
    return 调用分界材料入口(L"保存已确认词条准入", [&](auto& 结果) {
        新语言词条准入定义 定义{有效结果, {}};
        定义.词段组.reserve(取材.词段材料组.size());
        for (const auto& 材料 : 取材.词段材料组) {
            if (停止已请求()) throw 分界状态::材料未就绪;
            auto 词段 = 材料.词段;
            if (词段.用途 == 新语言分界段用途::词面 && !词段.词条) {
                if (!材料.未登记原文词面) throw std::logic_error("confirmed source word surface missing");
                const auto 词条 = 词条服务.建立或取得词条({取材.语言节点,
                    取材.规范化合同节点, *材料.未登记原文词面, 有效结果});
                using S = 新词条建立状态;
                if (词条.状态 == S::依赖已变化) throw 分界状态::前提已变化;
                if (词条.状态 == S::依赖不存在) throw 分界状态::材料未就绪;
                if (词条.状态 == S::资源失败) throw std::bad_alloc{};
                if (!词条.词条节点) throw std::logic_error("confirmed source word was not admitted");
                词段.词条 = *词条.词条节点;
            }
            定义.词段组.push_back(std::move(词段));
        }
        if (停止已请求()) throw 分界状态::材料未就绪;
        结果 = 保存词条准入回执(R, 定义);
    });
}

新语言分界调用结果<新语言分界材料信息> 新_语言类::读取当前接收词条准入(
    稳定编码 R, 稳定编码 前置来源) const {
    return 调用分界材料入口(L"读取当前接收词条准入", [&](auto& 结果) {
        if (!分界配置就绪_.load(std::memory_order_acquire)) throw 分界状态::未初始化;
        std::lock_guard 采用锁(新语言分界采用互斥);
        const auto 范围 = 取得分界范围(*this, R);
        if (范围.范围.定位.前置来源节点 != 前置来源) throw 分界输入拒绝{};
        constexpr auto 结果槽 = static_cast<std::size_t>(新语言范围特征种类::有效分界结果);
        constexpr auto 准入槽 = static_cast<std::size_t>(新语言范围特征种类::词条准入结果);
        const auto 有效结果 = 读取分界槽当前引用(*分界特征服务_, 范围.范围.特征节点组[结果槽]);
        const auto 准入 = 读取分界槽当前引用(*分界特征服务_, 范围.范围.特征节点组[准入槽]);
        if (!有效结果 || !准入) throw 分界状态::未找到;
        std::lock_guard 锁(新语言互斥);
        auto 材料 = 取得分界材料已加锁(R, *准入, 新语言范围特征种类::词条准入结果);
        if (std::get<新语言词条准入定义>(材料.定义).有效结果 != *有效结果) throw 分界状态::未找到;
        结果.信息 = std::move(材料);
        结果.状态 = 分界状态::已完成;
    });
}

新语言分界调用结果<新语言分界材料信息> 新_语言类::采用接收词条准入(
    稳定编码 R, 稳定编码 前置来源, const 新_特征值类& 值, 新_词类& 词条,
    新_场景类& 场景, 新_状态类& 状态, std::stop_token 停止) {
    return 调用分界材料入口(L"采用接收词条准入", [&](auto& 结果) {
        if (停止.stop_requested()) throw 分界状态::材料未就绪;
        结果 = 读取当前接收词条准入(R, 前置来源);
        if (结果.状态 != 分界状态::未找到) return;
        const auto 范围 = 取得分界范围(*this, R);
        if (范围.范围.定位.前置来源节点 != 前置来源) throw 分界输入拒绝{};
        constexpr auto 结果槽 = static_cast<std::size_t>(新语言范围特征种类::有效分界结果);
        const auto 有效结果 = 读取分界槽当前引用(*分界特征服务_, 范围.范围.特征节点组[结果槽]);
        if (!有效结果) throw 分界状态::未找到;
        const auto 取材 = 读取词条准入取材(R, *有效结果, 值);
        if (取材.状态 != 分界状态::已完成) throw 取材.状态;
        if (!取材.信息) throw std::logic_error("formal reception admission source missing");
        const auto 保存 = 保存已确认词条准入(R, *有效结果, *取材.信息, 词条,
            [&] { return 停止.stop_requested(); });
        if (保存.状态 != 分界状态::已完成) throw 保存.状态;
        if (!保存.信息) throw std::logic_error("formal reception admission material missing");
        (void)提交分界材料采用(R, 新语言范围特征种类::词条准入结果, 保存.信息->节点,
            *有效结果, 分界采用来路::接收准入, 场景, 状态, 结果.本次已发表身份, 停止);
        auto 读回 = 读取当前接收词条准入(R, 前置来源);
        if (读回.状态 != 分界状态::已完成) throw 读回.状态;
        结果.信息 = std::move(读回.信息);
        结果.状态 = 分界状态::已完成;
    });
}

新语言分界调用结果<新语言范围原文信息> 新_语言类::读取材料范围原文(
    稳定编码 R, const 新_特征值类& 值服务) const {
    return 调用分界材料入口<新语言范围原文信息>(L"读取材料范围原文", [&](auto& 结果) {
        const auto 读快照 = [](稳定编码 节点) -> std::optional<基础联合节点快照> {
            auto 批 = 全局基础数据集.查询节点组完整结构({节点});
            if (批.状态 == 基础结构操作状态::资源失败) throw std::bad_alloc{};
            if (批.状态 == 基础结构操作状态::节点不存在) return {};
            if (批.状态 != 基础结构操作状态::已完成 || 批.节点组.size() != 1)
                throw std::logic_error("boundary fixed source read failed");
            return std::move(批.节点组.front().快照);
        };

        for (int 尝试 = 0; 尝试 < 2; ++尝试) {
            auto 范围读 = 读取材料范围(R);
            if (范围读.状态 != 分界状态::已完成) {
                if (尝试 > 0 && 范围读.状态 == 分界状态::未找到) break;
                throw 范围读.状态;
            }
            if (!范围读.信息) throw std::logic_error("boundary text range missing on success");
            auto& 范围 = *范围读.信息;
            const auto 来源快照 = 读快照(范围.定位.前置来源节点);
            if (!来源快照) continue;
            const auto 来源 = 解析分界来源(来源快照->结构);
            const auto 正文快照 = 读快照(来源.正文材料);
            if (!正文快照) continue;
            auto 正文 = 值服务.解码特征值快照(正文快照->结构);
            if (正文.状态 == 新特征值快照解码状态::未初始化) throw 分界状态::未初始化;
            if (正文.状态 != 新特征值快照解码状态::已解码 || !正文.信息
                || 正文.信息->物理类型 != 材料物理类型::UTF8字符串)
                throw std::logic_error("fixed boundary text material is not UTF8 text");
            auto 文本 = std::get<std::string>(std::move(正文.信息->材料));

            auto 区间文本 = 截取已校验UTF8标量范围(文本, 范围.定位.起始标量, 范围.定位.结束标量);
            结果.信息 = 新语言范围原文信息{std::move(范围), 来源.正文材料,
                std::move(文本), std::move(区间文本)};
            结果.状态 = 分界状态::已完成;
            return;
        }
        throw 分界状态::材料未就绪;
    });
}

新语言分界调用结果<新语言范围原文信息> 新_语言类::读取认知原始语言材料(
    const 新原始语言材料引用& 引用, 稳定编码 所属语言场景,
    const 新_自然语言世界树类& 世界, const 新语言分界消息读取接口& 消息读取,
    const 新_特征值类& 值服务, 新语言原文范围关系证据* 证据) const {
    using S = 新语言分界工程状态;
    using B = 基础结构操作状态;
    return 调用分界材料入口<新语言范围原文信息>(L"读取认知原始语言材料", [&](auto& 结果) {
        if (!有效(引用.范围节点) || !有效(所属语言场景)) throw S::输入拒绝;
        组织读取现场 保护;
        新语言材料范围信息 范围;
        分界来源记录 来源;
        {
            std::lock_guard 锁(新语言互斥);
            if (!分界结构就绪已加锁()) throw S::未初始化;
            const auto& 根 = 保护.读(语言组织根节点).结构;
            const auto 登记数 = std::ranges::count_if(根.字段组, [&](const auto& 字段) {
                return 字段.字段节点 == 分界键(语言分界键::范围登记)
                    && 字段.内容 == 基础字段内容{引用.范围节点};
            });
            if (登记数 == 0) throw S::未找到;
            if (登记数 != 1) throw std::logic_error("cognition raw range registered more than once");
            try {
                范围 = 解码语言范围(保护.读(引用.范围节点).结构);
            } catch (const 分界输入拒绝&) {
                throw std::logic_error("registered cognition raw range has wrong role");
            }
            if (范围.定位.所属语言场景 != 所属语言场景) throw S::未支持;
            const auto 登记 = 读取分界登记(根);
            if (!std::binary_search(登记.begin(), 登记.end(), 范围.定位.前置来源节点)
                || 范围.定位.规范化合同节点 != 严格UTF8字节精确规范化合同节点)
                throw std::logic_error("registered cognition raw range has invalid origin");
            来源 = 解析分界来源(保护.读(范围.定位.前置来源节点).结构);
            if (范围.定位.结束标量 > 来源.来源.原文终点)
                throw std::logic_error("registered cognition raw range exceeds its original text");
        }

        // 跨所有者读取沿实际入站消息和语言场景；不要求产生解析或采用记录。
        auto 消息 = 消息读取.读取分界消息正文(来源.来源.接收消息节点);
        核验分界消息端口(消息, 来源.来源.接收消息节点);
        if (消息.状态 != S::已完成) throw 消息.状态;
        if (消息.消息->正文材料节点 != 来源.正文材料
            || 计数分界原文标量(消息.消息->UTF8正文) != 来源.来源.原文终点)
            throw std::logic_error("cognition raw source no longer agrees with its received text");

        const auto 场景 = 世界.读取接收来源场景(来源.来源.接收消息节点);
        switch (场景.状态) {
        case 新来源子场景状态::资源失败: throw S::资源失败;
        case 新来源子场景状态::前提已变化: throw S::前提已变化;
        case 新来源子场景状态::未建立: throw S::材料未就绪;
        case 新来源子场景状态::已存在: break;
        default: throw std::logic_error("cognition raw source scene read failed");
        }
        if (!场景.信息 || 场景.完整保护.empty()
            || 场景.信息->来源节点 != 来源.来源.接收消息节点
            || 场景.信息->场景节点 != 所属语言场景)
            throw std::logic_error("cognition raw source scene mismatch");

        std::set<稳定编码> 节点组;
        for (const auto& [节点, 快照] : 保护.快照) 节点组.insert(节点);
        for (const auto& 快照 : 场景.完整保护) 节点组.insert(快照.结构.节点.编码);
        for (const auto& 节点 : 消息.发布前提.节点组) 节点组.insert(节点.编码);
        const auto 批 = 全局基础数据集.查询节点组完整结构({节点组.begin(), 节点组.end()});
        if (批.状态 == B::资源失败) throw S::资源失败;
        if (批.状态 == B::节点不存在) throw S::前提已变化;
        if (批.状态 != B::已完成 || 批.节点组.size() != 节点组.size())
            throw std::logic_error("cognition raw source protection could not be verified");
        if (std::ranges::any_of(批.节点组, [](const auto& 项) { return !项.快照; }))
            throw S::前提已变化;
        for (const auto& [节点, 快照] : 保护.快照)
            if (!同一联合(快照, 取分界快照(批, 节点))) throw S::前提已变化;
        for (const auto& 快照 : 场景.完整保护)
            if (!同一联合(快照, 取分界快照(批, 快照.结构.节点.编码))) throw S::前提已变化;
        if (!分界消息投影相符(消息.发布前提, 批)) throw S::前提已变化;

        auto 正文 = 值服务.解码特征值快照(取分界快照(批, 来源.正文材料).结构);
        if (正文.状态 == 新特征值快照解码状态::未初始化) throw S::未初始化;
        if (正文.状态 != 新特征值快照解码状态::已解码 || !正文.信息
            || 正文.信息->物理类型 != 材料物理类型::UTF8字符串)
            throw std::logic_error("cognition raw body is not fixed UTF8 material");
        auto 文本 = std::get<std::string>(std::move(正文.信息->材料));
        if (文本 != 消息.消息->UTF8正文) throw S::前提已变化;
        auto 区间 = 截取已校验UTF8标量范围(文本, 范围.定位.起始标量, 范围.定位.结束标量);
        if (证据) {
            新语言原文范围关系证据 p{来源.来源.接收消息节点,{}};
            p.完整保护.reserve(批.节点组.size());
            for (const auto& 项 : 批.节点组) {
                if (!项.快照) throw S::前提已变化;
                p.完整保护.push_back(*项.快照);
            }
            *证据 = std::move(p);
        }
        结果.信息 = 新语言范围原文信息{std::move(范围), 来源.正文材料, std::move(文本), std::move(区间)};
        结果.状态 = S::已完成;
    });
}

新语言分界调用结果<新语言词条准入取材> 新_语言类::读取词条准入取材(
    稳定编码 R, 稳定编码 有效结果, const 新_特征值类& 值服务) const {
    return 调用分界材料入口<新语言词条准入取材>(L"读取词条准入取材", [&](auto& 结果) {
        const auto 原文 = 读取材料范围原文(R, 值服务);
        if (原文.状态 != 分界状态::已完成) throw 原文.状态;
        const auto 词段组 = [&] {
            std::lock_guard 锁(新语言互斥);
            if (!有效(组织句柄.front())) throw 分界状态::未初始化;
            return 取得有效分界词段已加锁(R, 有效结果);
        }();
        const auto& 定位 = 原文.信息->范围.定位;
        const auto& 文本 = 原文.信息->范围UTF8原文;
        新语言词条准入取材 材料{定位.语言节点, 定位.规范化合同节点, {}};
        材料.词段材料组.reserve(词段组.size());

        // 正式依据已经保证各词段连续覆盖同一范围。这里将标量位置换算成原文字节位置。
        auto 标量位置 = 定位.起始标量;
        std::size_t 字节位置 = 0;
        for (const auto& 词段 : 词段组) {
            const auto 起始字节 = 字节位置;
            while (标量位置 < 词段.结束标量) {
                if (字节位置 >= 文本.size())
                    throw std::logic_error("boundary admission segment exceeds fixed text");
                (void)读取已校验码点(文本, 字节位置);
                ++标量位置;
            }
            新语言词条准入词段材料 项{词段, {}};
            if (词段.用途 == 新语言分界段用途::词面 && !词段.词条)
                项.未登记原文词面 = 文本.substr(起始字节, 字节位置 - 起始字节);
            材料.词段材料组.push_back(std::move(项));
        }
        结果.信息 = std::move(材料);
        结果.状态 = 分界状态::已完成;
    });
}

新语言分界调用结果<新语言分界候选定义> 新_语言类::生成分词候选(
    稳定编码 R, const 新_特征值类& 值服务, const 新_词类& 词服务, std::stop_token 停止) const {
    return 调用分界材料入口<新语言分界候选定义>(L"生成分词候选", [&](auto& 结果) {
        if (停止.stop_requested()) throw 分界状态::材料未就绪;
        const auto 原文读 = 读取材料范围原文(R, 值服务);
        if (原文读.状态 != 分界状态::已完成) throw 原文读.状态;
        if (!原文读.信息) throw std::logic_error("boundary candidate text missing on success");
        const auto& 定位 = 原文读.信息->范围.定位;
        std::vector<本次词面匹配节点> 匹配树;
        switch (读取本次词面匹配树(定位.语言节点, 词服务, 匹配树)) {
        case 新语言查询状态::已找到: break;
        case 新语言查询状态::未找到: throw 分界状态::材料未就绪;
        case 新语言查询状态::资源失败: throw std::bad_alloc{};
        case 新语言查询状态::输入不合法: throw 分界输入拒绝{};
        default: throw std::logic_error("current lexical trie read failed");
        }
        const auto& 文本 = 原文读.信息->范围UTF8原文;
        std::vector<std::uint32_t> 码点组;
        for (std::size_t 字节位置 = 0; 字节位置 < 文本.size();)
            码点组.push_back(读取已校验码点(文本, 字节位置));

        struct 匹配边 final { std::size_t 结束; std::optional<稳定编码> 词条; };
        std::vector<std::vector<匹配边>> 后继组(码点组.size());
        for (std::size_t 起点 = 0; 起点 < 码点组.size(); ++起点) {
            if (停止.stop_requested()) throw 分界状态::材料未就绪;
            std::size_t 树位置 = 0;
            for (auto i = 起点; i < 码点组.size(); ++i) {
                const auto 后继 = 匹配树[树位置].后继.find(码点组[i]);
                if (后继 == 匹配树[树位置].后继.end()) break;
                树位置 = 后继->second;
                if (匹配树[树位置].词条节点)
                    后继组[起点].push_back({i + 1, 匹配树[树位置].词条节点});
            }
            if (后继组[起点].empty()) 后继组[起点].push_back({起点 + 1, {}});
        }

        新语言分界候选定义 定义{{构造未知原文路径(定位)}};
        struct 路径帧 final { std::size_t 起点, 下条边; };
        std::vector<路径帧> 路径栈{{0, 0}};
        std::vector<新语言分界词段> 当前词段;
        while (!路径栈.empty()) {
            if (停止.stop_requested()) throw 分界状态::材料未就绪;
            auto& 帧 = 路径栈.back();
            if (帧.起点 == 码点组.size()) {
                新语言分界候选路径 路径;
                for (const auto& 段 : 当前词段) {
                    if (!段.词条 && !路径.词段组.empty() && !路径.词段组.back().词条)
                        路径.词段组.back().结束标量 = 段.结束标量;
                    else
                        路径.词段组.push_back(段);
                }
                if (路径 != 定义.路径组.front()) 定义.路径组.push_back(std::move(路径));
            } else if (帧.下条边 < 后继组[帧.起点].size()) {
                const auto 起点 = 帧.起点;
                const auto& 边 = 后继组[起点][帧.下条边++];
                当前词段.push_back({定位.起始标量 + 起点, 定位.起始标量 + 边.结束, 边.词条});
                路径栈.push_back({边.结束, 0});
                continue;
            }
            路径栈.pop_back();
            if (!当前词段.empty()) 当前词段.pop_back();
        }
        结果.信息 = std::move(定义);
        结果.状态 = 分界状态::已完成;
    });
}

} // namespace 海中鱼巣


namespace 海中鱼巣::学习读据内部 {
bool 语言身份(const 基础节点结构& s) {
    return std::ranges::any_of(s.字段组,[](const auto& f){
        return f.字段节点==节点类型字段 && f.内容==基础字段内容{语言节点类型};
    });
}
}
