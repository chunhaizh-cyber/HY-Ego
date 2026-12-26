#include "表达.组织.h"
#include "表达.基础语言.h"
#include "转换.语言场景基础.h"
#include "../领域/语言含义图.数据.h"
#include <limits>
#include "../领域/关系概念类.h"
#include "../领域/关系处理服务.h"
#include "../领域/新_特征类.h"
#include "../领域/新_需求类.h"
#include <array>
#include <algorithm>
#include <deque>
#include <new>
#include <set>
#include <tuple>
#include "../领域/概念_存在类.h"
#include "../领域/概念_特征类.h"

namespace 海中鱼巣 {
namespace {
using 表达组成 = 新语言表达组成种类;
}

std::vector<正式子句说明> 读取正式子句说明(const 新语言结构概念定义& sc,const 新关系实例树& net,
    const 关系概念类& 登记,std::vector<基础联合节点快照>& 保护) {
    if (!sc.句型展开 || sc.句型展开->根.has_value()==false || net.根.has_value()==false
        || sc.句型展开->根.value().表达用途!=net.根.value().表达用途) return {};
    const auto item=[](const 新关系实例树& g,std::int64_t id)->const 新关系出现& {
        const auto i=std::ranges::find(g.内容项组,id,&新关系出现::编号);
        if (i==g.内容项组.end()) throw std::logic_error("broken clause reference");
        return *i;
    };
    const auto group=[&](const 新关系实例树& g) {
        return std::get_if<新篇章组合>(&item(g,g.根.value().内容引用).内容);
    };
    const auto* actual=group(net);
    if (!sc.组合 || !actual || sc.组合->篇章!=actual->种类
        || sc.组合->子项组.size()!=actual->有序子项组.size()) return {};
    std::vector<正式子句说明> out;
    std::set<std::string> used;
    for (std::size_t i=0;i<sc.组合->子项组.size();++i) {
        const auto& term=sc.组合->子项组[i];
        if (term.基元!="子句" || term.外层 || term.局部组.size()!=1) return {};
        const auto& idRole=term.局部组.front();
        const auto role=std::ranges::find(sc.含义角色组,idRole,&新语言结构含义角色::局部编号);
        if (role==sc.含义角色组.end() || !role->说明外参 || !used.insert(idRole).second) return {};
        const auto [R,pos]=*role->说明外参;
        const auto read=登记.读取关系定义(R);
        using S=统一关系状态;
        if (read.状态==S::资源失败) throw std::bad_alloc{};
        if (read.状态==S::前提已变化) throw 基础节点组追加状态::预期不符;
        if (read.状态!=S::已读取 || read.读据.empty()) throw std::logic_error("missing relation evidence");
        const auto def=std::ranges::find(read.闭包,R,&统一关系定义项::身份);
        if (def==read.闭包.end()) throw std::logic_error("missing role definition");
        const auto arg=std::ranges::find(def->定义.角色,pos,&统一关系角色规格::逻辑位置);
        if (arg==def->定义.角色.end() || arg->可见性!=统一关系可见性::对外 || arg->声明类型.empty()) return {};
        正式子句说明 part{R,pos,arg->声明类型,def->定义.角色.front().声明类型,arg->声明角色名,{},{}};
        const auto& subtree=item(net,actual->有序子项组[i]);
        auto id=subtree.编号;
        if (是双分支条件算子(subtree)) {
            const auto& test=std::get<新内容算子>(subtree.内容);
            if (!test.共享角色映射.empty()) return {};
            part.前件=test.内容引用组.front();
            id=test.内容引用组.back();
        }
        std::vector<std::int64_t> todo{id};
        std::set<std::int64_t> seen;
        while (!todo.empty()) {
            auto next=todo.back(); todo.pop_back();
            if (!seen.insert(next).second) return {};
            const auto* seq=std::get_if<新篇章组合>(&item(net,next).内容);
            if (seq && seq->种类==新篇章组合种类::时间顺序)
                todo.insert(todo.end(),seq->有序子项组.rbegin(),seq->有序子项组.rend());
            else part.有序内容.push_back(next);
        }
        if (part.有序内容.empty() || (arg->最大>=0 && part.有序内容.size()>static_cast<std::size_t>(arg->最大))) return {};
        保护.insert(保护.end(),read.读据.begin(),read.读据.end());
        out.push_back(std::move(part));
    }
    return out;
}

正式句式句型对应结果 读取组合句型对应(const 新语言表达模式信息& 模式,const 新语言结构概念结果& 结构) {
    using S=统一关系状态;
    if (结构.状态!=新语言知识状态::已完成 || !结构.信息 || 结构.完整保护.empty()
        || !有效(模式.节点) || 模式.结构概念节点!=结构.信息->节点) return {S::输入不合法};
    const auto& sc=*结构.信息;
    const auto& g=sc.定义.组合;
    const auto& 网=sc.定义.句型展开;
    if (g && (g->一元() || g->选项展开() || 有效(g->固定特征类型))) return {S::未支持}; // 非关系基元没有独立的正式关系句型。
    if (!g && !有效(sc.基础句型)) return {S::未支持};
    if (!网 || 网->根.has_value()==false || 网->内容项组.empty()) return {S::结构不一致};
    正式句式句型对应结果 结果{S::已读取,{},结构.完整保护};
    const auto 加入=[&](const 新关系出现& 叶,稳定编码 句型,std::vector<std::size_t> 路径) {
        const auto* r=std::get_if<新定义关系实例>(&叶.内容);
        if (!r || !有效(句型)) return false;
        正式句式句型对应项 项{模式.节点,r->定义,句型,std::move(路径),叶.编号,网->根.value().表达用途,{}};
        for (const auto& p:r->参数组) {
            if (std::holds_alternative<新明确未知>(p.取值)) 项.明确未知位.push_back(p.逻辑位置);
            else if (std::holds_alternative<新限域变量>(p.取值)) 项.限域位.push_back(p.逻辑位置);
            else if (const auto* v=std::get_if<新模板局部指称>(&p.取值))
                项.局部槽位.emplace_back(p.逻辑位置,v->局部角色);
            else return false;
        }
        结果.项组.push_back(std::move(项));
        return true;
    };
    if (!g) {
        if (!加入(网->内容项组.back(),sc.基础句型,std::vector<std::size_t>(网->内容项组.size(),0))) return {S::结构不一致};
    } else {
        if (g->子项组.size()!=sc.子句型组.size() || 有效(sc.基础句型)) return {S::结构不一致};
        std::size_t pos=1;
        for (std::size_t i=0;i<g->子项组.size();++i) {
            const auto& 子=g->子项组[i];
            std::vector<std::size_t> path{0,i};
            if (子.外层) {++pos;path.push_back(0);}
            if (pos>=网->内容项组.size()) return {S::结构不一致};
            const auto& 叶=网->内容项组[pos++];
            if (有效(子.关系)) {
                if (!加入(叶,sc.子句型组[i],std::move(path)) || 结果.项组.back().关系!=子.关系) return {S::结构不一致};
            } else if (有效(sc.子句型组[i])) return {S::结构不一致};
        }
        if (pos!=网->内容项组.size()) return {S::结构不一致};
    }
    if (结果.项组.empty()) return {S::未支持};
    return 结果;
}
std::pair<统一关系状态,稳定编码> 语言取材内部::读取声明待求类型(
    const 正式句式句型对应项& 项,std::string_view 局部角色,const 概念_存在类& 概念,
    std::vector<基础联合节点快照>& 保护) {
    using S=统一关系状态;
    using C=正式结构操作状态;
    if (项.用途!=新表达用途::疑问 && 项.用途!=新表达用途::祈使) return {S::类型不适用,{}};
    const auto 读=关系概念类{}.读取先天句型组(项.关系);
    if (读.状态!=S::已读取) return {读.状态,{}};
    const auto q=std::ranges::find(读.句型组,项.句型,&先天关系句型项::身份);
    if (q==读.句型组.end() || q->关系!=项.关系 || q->用途!=项.用途
        || q->待求角色位.size()!=1 || 读.读据.empty()) return {S::结构不一致,{}};
    const auto 位=q->待求角色位.front();
    const auto p=std::ranges::find(q->对外角色组,位,&统一关系角色规格::逻辑位置);
    if (p==q->对外角色组.end() || p->类型!=统一关系信息类型::声明材料
        || std::ranges::count_if(项.局部槽位,[&](const auto& m){return m.second==局部角色;})!=1
        || !std::ranges::any_of(项.局部槽位,[&](const auto& m){return m.first==位 && m.second==局部角色;}))
        return {S::类型不适用,{}};
    // 声明类型限制来自该关系的该位。步骤、I 没有单独的步骤/配对类型根，
    // 按正式信息身份限域，保留原关系与外参限制，不把整个执行组织或条件当所求。
    std::uint32_t 槽=0;
    if (p->声明类型=="参数规格") 槽=304;
    else if (p->声明类型=="条件项") 槽=512;
    else if (p->声明类型=="结果项") 槽=513;
    else if (p->声明类型=="步骤" || p->声明类型=="I") 槽=405;
    else if (p->声明类型!="M") return {S::未支持,{}};
    const auto 组=概念.读取先天需求任务方法概念();
    if (组.状态==C::前提已变化) return {S::前提已变化,{}};
    if (组.状态!=C::已读取 || !组.信息) return {S::范围未完成,{}};
    auto 类型=组.信息->方法;
    if (槽) {
        类型={};
        for (const auto& [号,id]:组.信息->子类与支持定义) if (号==槽) {
            if (有效(类型)) return {S::定义冲突,{}};
            类型=id;
        }
    }
    if (!有效(类型)) return {S::范围未完成,{}};
    const auto 证=概念.读取正式结构概念保护(类型);
    if (证.状态==C::前提已变化) return {S::前提已变化,{}};
    if (证.状态!=C::已读取 || !证.信息 || 证.信息->节点!=类型 || 证.完整保护组.empty())
        return {S::范围未完成,{}};
    保护.insert(保护.end(),读.读据.begin(),读.读据.end());
    保护.insert(保护.end(),证.完整保护组.begin(),证.完整保护组.end());
    return {S::已读取,类型};
}

正式句式句型对应结果 读取单关系句型对应(const 新语言表达模式信息& 模式,const 新语言结构概念结果& 结构) {
    if (结构.信息 && 结构.信息->定义.组合) return {统一关系状态::未支持};
    return 读取组合句型对应(模式,结构);
}

正式句式句型对应结果 投影正式句式句型对应(
    const 正式含义模式视图& 视图,const 关系概念类& 登记,std::stop_token 停止) {
    using S = 统一关系状态;
    try {
        if (!有效(视图.模式.节点) || 视图.模板.根.has_value()==false) return {S::输入不合法};
        std::map<std::int64_t,const 新关系出现*> 项字典;
        for (const auto& x : 视图.模板.内容项组)
            if (!项字典.emplace(x.编号,&x).second) return {S::结构不一致};
        std::map<稳定编码,基础联合节点快照> 保护;
        正式句式句型对应结果 r{S::已读取};
        std::set<std::int64_t> 活动;
        std::vector<std::size_t> 路径;
        const auto 走 = [&](auto&& 自身,std::int64_t 编号,新表达用途 用途) -> void {
            if (停止.stop_requested()) throw S::前提已变化;
            const auto i = 项字典.find(编号);
            if (i == 项字典.end() || !活动.insert(编号).second) throw S::结构不一致;
            const auto& 内容 = i->second->内容;
            if (const auto* 子组 = std::get_if<新篇章组合>(&内容)) {
                for (std::size_t j = 0; j < 子组->有序子项组.size(); ++j) {
                    路径.push_back(j); 自身(自身,子组->有序子项组[j],用途); 路径.pop_back();
                }
            } else if (const auto* 算子 = std::get_if<新内容算子>(&内容)) {
                // 作用域和有序组合仍留在原关系实例树；本投影不执行子关系。
                const bool 本根确认只读祈使 = [&] {
                    if (用途 != 新表达用途::祈使) return false;
                    const auto 只读=读取直接只读祈使取值形状(视图.模板,true);
                    return (只读 && 只读->根==i->second && 只读->询问==算子)
                        || (i->second->编号==视图.模板.根.value().内容引用
                            && 是只读关系描述请求(视图.模板,true));
                }();
                const bool 透明 = 本根确认只读祈使 || 算子->种类 == 新内容算子种类::否定
                    || (用途 == 新表达用途::疑问 && 算子->种类 == 新内容算子种类::态度
                        && 算子->态度种类 == 新态度种类::询问
                        && (算子->确认范围 == 新确认范围::真值 || 算子->确认范围 == 新确认范围::填项内容));
                if (!透明 || 算子->内容引用组.size() != 1) throw S::未支持;
                路径.push_back(0); 自身(自身,算子->内容引用组.front(),用途); 路径.pop_back();
            } else if (const auto* 关系 = std::get_if<新定义关系实例>(&内容)) {
                const auto 读 = 登记.读取先天句型组(关系->定义);
                if (读.状态 != S::已读取) throw 读.状态;
                if (读.读据.empty()) throw S::范围未完成;
                std::vector<std::int64_t> 待求,输入;
                正式句式句型对应项 对应{视图.模式.节点,关系->定义,{},路径,编号,用途,{}};
                for (const auto& p : 关系->参数组) {
                    const auto* 局部 = std::get_if<新模板局部指称>(&p.取值);
                    if (!局部) throw S::未支持;
                    const auto 角色 = std::ranges::find(视图.角色组,局部->局部角色,&新语言结构含义角色::局部编号);
                    if (角色 == 视图.角色组.end()) throw S::结构不一致;
                    对应.局部槽位.emplace_back(p.逻辑位置,局部->局部角色);
                    (角色->种类 == 新语言知识角色种类::查询变量 ? 待求 : 输入).push_back(p.逻辑位置);
                }
                std::ranges::sort(待求);
                std::ranges::sort(输入);
                const auto 符合 = [&](const auto& q) {
                    return q.关系 == 关系->定义 && q.用途 == 用途 && q.待求角色位 == 待求 && q.输入角色位 == 输入;
                };
                const auto n = std::ranges::count_if(读.句型组,符合);
                if (n == 0) throw S::未支持;
                if (n != 1) throw S::定义冲突;
                对应.句型 = std::ranges::find_if(读.句型组,符合)->身份;
                for (const auto& p : 读.读据) {
                    const auto [it,新] = 保护.try_emplace(p.结构.节点.编码,p);
                    const auto& a = it->second;
                    if (!新 && (a.结构.节点 != p.结构.节点 || a.结构.字段组 != p.结构.字段组
                        || a.入向字段组 != p.入向字段组 || a.入向外部关系组 != p.入向外部关系组
                        || a.出向外部关系组 != p.出向外部关系组)) throw S::前提已变化;
                }
                r.项组.push_back(std::move(对应));
            } else throw S::未支持;
            活动.erase(编号);
        };
        const auto& 入口=视图.模板.根.value();
        路径={0}; 走(走,入口.内容引用,入口.表达用途);
        if (r.项组.empty() || 保护.empty()) return {S::未支持};
        for (auto& [id,p] : 保护) r.句型读据.push_back(std::move(p));
        const auto 核验 = 全局基础数据集.核验联合节点预期(r.句型读据);
        if (核验 == 基础节点组追加状态::资源失败) return {S::资源失败};
        if (核验 != 基础节点组追加状态::已完成) return {S::前提已变化};
        return r;
    } catch (S s) { return {s}; }
      catch (const std::bad_alloc&) { return {S::资源失败}; }
      catch (const std::length_error&) { return {S::资源失败}; }
}

const 新模板局部指称* 读取单内容态度持有者(const 新语言结构概念定义& d,新态度种类 t,bool 否定) {
    if (!d.组合 || !d.组合->一元() || !d.句型展开 || d.细目!=新语言结构目的细目::陈述
        || d.组合->子项组.size()!=1 || d.组合->子项组.front().局部组.size()!=1) return nullptr;
    const auto& 层=d.组合->作用域;
    if (层.size()!=(否定 ? 2u : 1u) || (否定 && 层.front().种类!=新内容算子种类::否定)) return nullptr;
    const auto& op=层.back();
    if (op.种类!=新内容算子种类::态度 || op.态度种类!=t || op.角色组.size()!=1
        || op.角色组.front().名称!="持有者") return nullptr;
    return std::get_if<新模板局部指称>(&op.角色组.front().指称);
}

新语言分界调用结果<新关系实例树> 按正式态度取材(const 新_语言类& 语言,稳定编码 场景,
    稳定编码 持有者,新态度种类 t,bool 否定,const 正式强类型角色取材& 内容) {
    using K=新语言知识状态;
    using S=新语言分界工程状态;
    using C=新语言知识角色类别;
    using P=基础节点组追加状态;
    if (!有效(持有者) || !有效(场景) || 内容.类别!=C::子含义) return {S::输入拒绝};
    const auto* 子网=std::get_if<std::reference_wrapper<const 新关系实例树>>(&内容.材料);
    if (子网 && 子网->get().所属语言场景!=场景) return {S::输入拒绝};
    if (!子网 && !std::holds_alternative<新原始语言材料引用>(内容.材料)) return {S::输入拒绝};
    const auto 状态=[](K k) {
        if (k==K::工程未完成 || k==K::额度不足) return S::资源失败;
        if (k==K::读取漂移) return S::前提已变化;
        if (k==K::尚未初始化 || k==K::未找到) return S::材料未就绪;
        if (k==K::未支持) return S::未支持;
        throw std::logic_error("invalid attitude knowledge source");
    };
    const auto 目录=语言.枚举全部结构概念();
    if (目录.状态!=K::已完成) return {状态(目录.状态)};
    std::optional<新关系实例树> 成立;
    for (const auto& 项:目录.信息组) {
        const auto& d=项.定义;
        const auto* 主=读取单内容态度持有者(d,t,否定);
        if (!主) continue;
        const auto& 叶=d.组合->子项组.front();
        if (子网 && 叶.基元!="子句") continue;
        if (!子网 && 叶.基元!="原文") continue;
        const auto 证=语言.获取结构概念(项.节点);
        if (证.状态!=K::已完成) return {状态(证.状态)};
        if (!证.信息 || 证.完整保护.empty()) throw std::logic_error("attitude evidence missing");
        if (证.信息->定义!=d) return {S::前提已变化};
        const 正式模板角色取材组 实参{
            {主->局部角色,{C::存在,新绑定指称{新指称类别::存在,持有者}}},
            {叶.局部组.front(),内容}};
        auto 网=实例化表达关系实例树(*d.句型展开,{},{},{d.含义角色组,实参,场景});
        const auto 核=全局基础数据集.核验联合节点预期(证.完整保护);
        if (核==P::资源失败) return {S::资源失败};
        if (核==P::预期不符 || 核==P::节点不存在) return {S::前提已变化};
        if (核!=P::已完成) throw std::logic_error("attitude evidence invalid");
        if (!网) continue;
        if (成立 && !正式含义语义等价(*成立,*网)) return {S::未支持};
        成立=std::move(网);
    }
    if (!成立) return {S::未支持};
    return {S::已完成,std::move(*成立)};
}

bool 正式模板角色材料符合(const 新语言结构含义角色& 角色, const 正式强类型角色取材& 材料) {
    using C = 新语言知识角色类别;
    using K = 新语言知识角色种类;
    using D = 新指称类别;
    if (std::ranges::find(角色.允许类别组, 材料.类别) == 角色.允许类别组.end()) return false;
    if (有效(材料.待求单位) && (材料.类别 != C::查询特征值
        || !std::holds_alternative<新疑问代词实例>(材料.材料))) return false;
    if (!std::ranges::all_of(材料.原文出现组, [](const auto& 区间) {
        return 区间.起始 >= 0 && 区间.长度 > 0
            && 区间.起始 <= (std::numeric_limits<std::int64_t>::max)() - 区间.长度;
    })) return false;
    if (const auto* 指称 = std::get_if<新绑定指称>(&材料.材料)) {
        if (!有效(指称->节点)) return false;
        switch (材料.类别) {
        case C::存在: return 角色.种类 == K::领域对象引用 && 指称->类别 == D::存在;
        case C::特征实例: return 角色.种类 == K::领域对象引用 && 指称->类别 == D::特征;
        case C::正式信息节点:
            return 角色.种类 == K::领域对象引用 && 指称->类别 == D::正式信息 && 有效(指称->范围概念);
        case C::存在概念: case C::特征概念:
            return 角色.种类 == K::概念引用 && 指称->类别 == D::概念;
        case C::动作概念:
            return 角色.种类 == K::概念引用 && 指称->类别 == D::概念
                && !有效(指称->范围概念);
        case C::正式特征类型: case C::I64标量特征类型:
            return 角色.种类 == K::特征类型引用 && 指称->类别 == D::特征类型;
        default: return false;
        }
    }
    if (const auto* 值 = std::get_if<新类型化表达值>(&材料.材料)) {
        return 角色.种类 == K::准确值 && 有效(值->类型)
            && std::holds_alternative<std::int64_t>(值->准确值)
            && ((材料.类别 == C::I64标量 && 有效(值->单位)) || 材料.类别 == C::十进制整数);
    }
    if (const auto* 待求=std::get_if<新疑问代词实例>(&材料.材料))
        return 角色.种类==K::查询变量 && (材料.类别==C::查询存在 || 材料.类别==C::查询特征值
            || (材料.类别==C::正式信息节点 && 角色.参数角色==新语言知识参数角色::目标内容
                && 角色.允许类别组==std::vector{C::正式信息节点})
            || (材料.类别==C::正式特征类型 && 角色.参数角色==新语言知识参数角色::特征类型
                && 角色.允许类别组.size()==1))
            && 待求->局部指称编号>=0 && 有效(待求->待求类型概念) && !待求->类型取材步骤;
    if (const auto* 变量 = std::get_if<新限域变量>(&材料.材料))
        return 角色.种类 == K::领域对象引用 && 材料.类别 == C::存在 && 有效(变量->限域概念);
    if (std::holds_alternative<新明确未知>(材料.材料)) {
        switch (材料.类别) {
        case C::存在: case C::特征实例: case C::正式信息节点: return 角色.种类 == K::领域对象引用;
        case C::存在概念: case C::特征概念: return 角色.种类 == K::概念引用;
        case C::正式特征类型: case C::I64标量特征类型: return 角色.种类 == K::特征类型引用;
        case C::I64标量: case C::十进制整数: return 角色.种类 == K::准确值;
        default: return false;
        }
    }
    if (const auto* 未绑定 = std::get_if<新名称描述指称>(&材料.材料))
        return !未绑定->名称.empty() && !未绑定->描述内容
            && (((材料.类别 == C::存在 || 材料.类别 == C::正式信息节点) && 角色.种类 == K::领域对象引用)
                || (材料.类别 == C::正式特征类型 && 角色.种类 == K::特征类型引用)
                || (材料.类别 == C::I64标量 && 角色.种类 == K::准确值));
    if (角色.种类 != K::子含义引用 || 材料.类别 != C::子含义) return false;
    if (const auto* 原文 = std::get_if<新原始语言材料引用>(&材料.材料)) return 有效(原文->范围节点);
    return std::holds_alternative<std::reference_wrapper<const 新关系实例树>>(材料.材料);
}

统一关系使用结果 绑定正式关系含义(const 新定义关系实例& 内容, const 关系处理服务& 服务) {
    using S=统一关系状态;
    using T=统一关系信息类型;
    const auto 正式=关系概念类{}.读取关系定义(内容.定义);
    if (正式.状态!=S::已读取) return {正式.状态};
    const auto 定义=std::ranges::find(正式.闭包,内容.定义,&统一关系定义项::身份);
    if (定义==正式.闭包.end()) return {S::结构不一致};
    const auto* 基础 = std::get_if<统一关系基础体>(&定义->定义.体);
    if (基础 && 基础->选择器 == 统一关系选择器::语言问题实际答复消息)
        return {S::未支持};

    // 声明读口的 E×EC：仅转换角色材料，不用词面或目录编号选择关系；
    // 不匹配已有纯资格读口的正式关系会在关系服务内拒绝。
    if (const auto EC=读取实例归类关系外参(内容)) {
        const auto& 规格=定义->定义.角色;
        if (规格.size()!=2 || 规格[0].逻辑位置!=0 || 规格[1].逻辑位置!=1
            || 规格[0].可见性!=统一关系可见性::对外 || 规格[1].可见性!=统一关系可见性::对外
            || 规格[0].声明类型!="E" || 规格[1].声明类型!="EC") return {S::类型不适用};
        return 服务.核验含义已知外参(内容.定义,{{0,(*EC)[0]->节点},
            {1,统一关系存在概念{(*EC)[1]->节点}}});
    }

    auto 参数=内容.参数组.begin();
    std::vector<统一关系绑定> 外参;
    for (const auto& 规格 : 定义->定义.角色) {
        if (规格.可见性!=统一关系可见性::对外) continue;
        if (参数==内容.参数组.end() || 参数->逻辑位置!=规格.逻辑位置) return {S::输入不合法};
        const auto& 材料=*(参数++);
        if (const auto* 待求=std::get_if<新疑问代词实例>(&材料.取值)) {
            if (!有效(待求->待求类型概念) || 待求->类型取材步骤
                || (规格.类型==T::带单位I64)!=有效(材料.待求单位)) return {S::类型不适用};
            continue;
        }
        if (有效(材料.待求单位)) return {S::输入不合法};
        if (std::holds_alternative<新明确未知>(材料.取值)) continue;
        if (const auto* 未绑定 = std::get_if<新名称描述指称>(&材料.取值)) {
            if (未绑定->名称.empty() || 未绑定->描述内容
                || (规格.类型 != T::存在 && 规格.类型 != T::正式特征类型 && 规格.类型 != T::带单位I64
                    && 规格.类型 != T::声明材料))
                return {S::类型不适用};
            continue;
        }
        if (const auto* 变量=std::get_if<新限域变量>(&材料.取值)) {
            if (规格.类型!=T::存在 || !有效(变量->限域概念)) return {S::类型不适用};
            continue;
        }
        const auto* 指称=std::get_if<新绑定指称>(&材料.取值);
        const auto* 值=std::get_if<新类型化表达值>(&材料.取值);
        if (规格.类型==T::带单位I64) {
            const auto* 整数=值 ? std::get_if<std::int64_t>(&值->准确值) : nullptr;
            if (!整数 || !有效(值->类型) || !有效(值->单位)) return {S::类型不适用};
            外参.push_back({材料.逻辑位置,统一关系带单位I64{*整数,值->单位}});
        } else if (指称 && 规格.类型==T::存在 && 指称->类别==新指称类别::存在) {
            外参.push_back({材料.逻辑位置,指称->节点});
        } else if (指称 && 规格.类型==T::特征实例 && 指称->类别==新指称类别::特征) {
            外参.push_back({材料.逻辑位置,统一关系特征实例{指称->节点}});
        } else if (指称 && 规格.类型==T::正式特征类型 && 指称->类别==新指称类别::特征类型) {
            外参.push_back({材料.逻辑位置,统一关系正式特征类型{指称->节点}});
        } else return {S::类型不适用};
    }
    if (参数!=内容.参数组.end()) return {S::输入不合法};

    // 全部外参仍为语词描述。保留声明读据，不把文字或位置转换为领域绑定。
    if (外参.empty() && std::holds_alternative<统一关系声明体>(定义->定义.体)
        && std::ranges::all_of(定义->定义.角色,[](const auto& p) {
            return p.类型==T::声明材料 && !p.声明类型.empty();
        }) && std::ranges::all_of(内容.参数组,[](const auto& p) {
            return std::holds_alternative<新名称描述指称>(p.取值)
                || std::holds_alternative<新疑问代词实例>(p.取值);
        })) {
        if (正式.读据.empty()) return {S::范围未完成};
        return {S::已读取,统一关系使用{内容.定义,{}},正式.读据};
    }
    auto 使用=服务.核验含义已知外参(内容.定义,std::move(外参));
    if (使用.状态!=S::已读取) return 使用;
    using A=基础节点组追加状态;
    switch (全局基础数据集.核验联合节点预期(正式.读据)) {
    case A::已完成: return 使用;
    case A::资源失败: return {S::资源失败};
    case A::预期不符: case A::节点不存在: return {S::前提已变化};
    default: return {S::结构不一致};
    }
}

namespace {
// 子网只带自己的正式来源。重新安置内容索引，跨场景和自由局部角色留待有显式作用域映射时接通。
std::optional<std::vector<新关系出现>> 拼合闭合子网(const 新关系实例树& 子网,
    std::optional<稳定编码> 场景, std::int64_t 接入编号, std::int64_t& 最大,
    const std::vector<新含义原文范围>& 外层出现) {
    if (!场景 || 子网.所属语言场景 != 场景 || 子网.根.has_value()==false
        || (子网.根.value().表达用途 != 新表达用途::陈述
            && 子网.根.value().表达用途 != 新表达用途::疑问)) return {};
    核验关系实例树结构(子网);
    const auto 根 = 子网.根.value().内容引用;
    std::map<std::int64_t,std::int64_t> 编号{{根,接入编号}};
    for (const auto& 项 : 子网.内容项组) {
        if (项.编号 == 根) continue;
        if (最大 == (std::numeric_limits<std::int64_t>::max)()) throw std::length_error("meaning content IDs exhausted");
        编号.emplace(项.编号,++最大);
    }
    const auto 改内容编号 = [&](std::int64_t& 编码) {
        const auto 对应 = 编号.find(编码);
        if (对应 == 编号.end()) return false;
        编码 = 对应->second;
        return true;
    };
    std::map<std::pair<std::int64_t,std::int64_t>,std::int64_t> 待求编号;
    const auto 改指称 = [&](新表达指称& 指称) {
        if (auto* 待求=std::get_if<新疑问代词实例>(&指称)) {
            const auto 旧作用域=待求->询问内容;
            if (!改内容编号(待求->询问内容)) return false;
            const auto 键=std::pair{旧作用域,待求->局部指称编号};
            auto 位置=待求编号.find(键);
            if (位置==待求编号.end()) {
                if (最大==(std::numeric_limits<std::int64_t>::max)()) throw std::length_error("meaning IDs exhausted");
                位置=待求编号.emplace(键,++最大).first;
            }
            待求->局部指称编号=位置->second;
            return true;
        }
        if (auto* 变量=std::get_if<新限域变量>(&指称))
            return 改内容编号(变量->绑定算子);
        if (auto* 名称 = std::get_if<新名称描述指称>(&指称))
            return !名称->描述内容 || 改内容编号(*名称->描述内容);
        if (const auto* 指代 = std::get_if<新指代实例引用>(&指称))
            return !指代->局部指称编号;
        return std::holds_alternative<新绑定指称>(指称) || std::holds_alternative<新类型化表达值>(指称)
            || std::holds_alternative<新明确未知>(指称);
    };
    const auto 改可选 = [&](std::optional<新表达指称>& x) { return !x || 改指称(*x); };
    const auto 改值 = [&](新表达特征值& 值) {
        auto* 指称 = std::get_if<新表达指称>(&值);
        return !指称 || 改指称(*指称);
    };
    const auto 改角色 = [&](auto& 角色) {
        return std::ranges::all_of(角色,[&](auto& 项) { return 改指称(项.指称); });
    };
    auto 结果 = 子网.内容项组;
    for (auto& 项 : 结果) {
        if (!改内容编号(项.编号) || !改角色(项.角色映射)) return {};
        const bool 合格 = std::visit([&](auto& x) {
            using T = std::decay_t<decltype(x)>;
            if constexpr (std::is_same_v<T,新静态含义单元>) {
                return 改指称(x.主体) && 改可选(x.时间) && 改可选(x.范围)
                    && std::visit([&](auto& p) {
                        using P = std::decay_t<decltype(p)>;
                        if constexpr (std::is_same_v<P,新特征值谓项>) return 改指称(p.特征类型) && 改值(p.值);
                        else if constexpr (std::is_same_v<P,新概念归属谓项>) return 改指称(p.概念);
                        else return 改指称(p.另一指称);
                    }, x.谓项);
            } else if constexpr (std::is_same_v<T,新内容算子>) {
                return 改角色(x.角色组) && std::ranges::all_of(x.内容引用组,改内容编号)
                    && std::ranges::all_of(x.共享角色映射,[&](auto& 映射) {
                        return 改内容编号(映射.源角色.内容编号) && 改内容编号(映射.目标角色.内容编号);
                    });
            } else if constexpr (std::is_same_v<T,新定义关系实例>) {
                return std::ranges::all_of(x.参数组,[&](auto& a){return 改指称(a.取值);});
            } else if constexpr (std::is_same_v<T,新篇章组合>) {
                return std::ranges::all_of(x.有序子项组,改内容编号);
            } else if constexpr (std::is_same_v<T,新事件含义单元>) {
                if (x.动作发生 && (!改可选(x.动作发生->主体) || !改角色(x.动作发生->对象角色组))) return false;
                if (x.状态变化) {
                    auto& s = *x.状态变化;
                    if (!改指称(s.对象) || !改可选(s.时间) || (s.前值 && !改值(*s.前值))
                        || (s.后值或方向 && !改值(*s.后值或方向))) return false;
                }
                return !x.关联主张 || (改内容编号(x.关联主张->动作发生引用)
                    && 改内容编号(x.关联主张->状态变化引用));
            }
            return std::is_same_v<T,新原始语言材料引用>;
        },项.内容);
        if (!合格) return {};
        if (项.编号 == 接入编号) {
            for (const auto& 区间 : 外层出现)
                if (std::ranges::find(项.原文范围组,区间) == 项.原文范围组.end()) 项.原文范围组.push_back(区间);
        }
    }
    return 结果;
}
} // namespace

新表达结构组织结果 按已取角色组织含义(const 新表达组织知识信息& k,const 组织角色绑定& 绑定) {
    using S=新表达结构组织状态;
    if (!有效(k.节点) || k.完整保护.empty() || k.定义.取材步骤组.empty()) return {S::缺组织知识};
    新表达结构组织结果 out;
    组织步骤绑定 步骤;
    for (const auto& t:k.定义.取材步骤组) {
        if (t.算子!=新组织取材算子::绑定角色) return {S::范围未支持};
        const auto i=绑定.find(t.输出角色);
        if (i==绑定.end() || !有效(i->second.节点)) return {S::缺材};
        if (!步骤.emplace(t.编号,i->second).second) throw std::logic_error("duplicate organization step");
        out.取材材料组.push_back({t.编号,t.输出角色,i->second});
    }
    auto 网=实例化表达关系实例树(k.定义.句型展开,绑定,步骤);
    if (!网) return {S::条件不成立};
    out.关系实例树=std::move(*网);
    out.完整保护=k.完整保护;
    out.所用组织知识节点=k.节点;
    out.状态=S::已组织;
    return out;
}

// 表达路径负责取材。这里只把正式材料代入数据模板。
std::optional<新关系实例树> 实例化表达关系实例树(const 新关系实例树& 模板,
    const 组织角色绑定& 角色, const 组织步骤绑定& 步骤, const 正式模板绑定& 正式) {
    auto 网 = 模板;
    if (正式.所属语言场景) {
        if (网.所属语言场景 && 网.所属语言场景 != 正式.所属语言场景) return {};
        网.所属语言场景 = 正式.所属语言场景;
    }
    for (const auto& 声明 : 正式.角色声明组) {
        const auto 材料 = 正式.取材组.find(声明.局部编号);
        if (材料 == 正式.取材组.end()) {
            if (!声明.可选) return {};
        } else if (!正式模板角色材料符合(声明,材料->second)) return {};
    }
    for (const auto& [角色名,材料] : 正式.取材组) {
        (void)材料;
        if (std::ranges::find(正式.角色声明组,角色名,&新语言结构含义角色::局部编号)
            == 正式.角色声明组.end()) return {};
    }
    std::vector<新关系出现> 已拼子项;
    std::int64_t 最大 = -1;
    for (const auto& 项 : 网.内容项组) 最大 = (std::max)(最大,项.编号);
    std::vector<新含义原文范围>* 当前位置 = nullptr;
    // 模板只规定变量所在的量化层。限制域来自此次已取到的概念，不能把概念当实例。
    std::map<std::int64_t,稳定编码> 限制域;
    for (const auto& 项:网.内容项组) {
        const auto* a=std::get_if<新内容算子>(&项.内容);
        if (!a || a->种类!=新内容算子种类::量化) continue;
        // 在候选阶段排除与量化方式相冲突的实参，不把无解输入升级为结构损坏。
        const auto 数量=std::ranges::find(a->角色组,"数量",&新含义具名角色::名称);
        if (数量!=a->角色组.end()) {
            if (const auto* slot=std::get_if<新模板局部指称>(&数量->指称)) {
                const auto v=正式.取材组.find(slot->局部角色);
                if (v==正式.取材组.end()) return {};
                const auto* x=std::get_if<新类型化表达值>(&v->second.材料);
                const auto* n=x ? std::get_if<std::int64_t>(&x->准确值) : nullptr;
                if (!n || !有效(x->单位) || *n<0 || (*n==0 && a->量化方式==新量化方式::存在)) return {};
            }
        }
        const auto it=std::ranges::find(a->角色组,"限制域",&新含义具名角色::名称);
        if (it==a->角色组.end()) return {};
        if (const auto* r=std::get_if<新模板局部指称>(&it->指称)) {
            const auto data=正式.取材组.find(r->局部角色);
            if (data==正式.取材组.end()) return {};
            const auto* k=std::get_if<新绑定指称>(&data->second.材料);
            if (!k || k->类别!=新指称类别::概念 || !有效(k->节点)) return {};
            限制域.emplace(项.编号,k->节点);
        }
    }
    const auto 绑定 = [&](新表达指称& 位置) {
        if (auto* q=std::get_if<新限域变量>(&位置)) {
            if (const auto it=限制域.find(q->绑定算子);it!=限制域.end()) {
                if (有效(q->限域概念) && q->限域概念!=it->second) return false;
                q->限域概念=it->second;
            }
            return 有效(q->限域概念);
        }
        if (const auto* 局部 = std::get_if<新模板局部指称>(&位置)) {
            const auto 材料 = 正式.取材组.find(局部->局部角色);
            if (材料 == 正式.取材组.end()) return false;
            if (const auto* 指称 = std::get_if<新绑定指称>(&材料->second.材料)) 位置 = *指称;
            else if (const auto* 值 = std::get_if<新类型化表达值>(&材料->second.材料)) 位置 = *值;
            else if (const auto* 待求 = std::get_if<新疑问代词实例>(&材料->second.材料)) 位置 = *待求;
            else if (const auto* 变量 = std::get_if<新限域变量>(&材料->second.材料)) 位置 = *变量;
            else if (const auto* 未绑定 = std::get_if<新名称描述指称>(&材料->second.材料)) 位置 = *未绑定;
            else if (std::holds_alternative<新明确未知>(材料->second.材料)) 位置 = 新明确未知{};
            else return false;
            for (const auto& 区间 : 材料->second.原文出现组)
                if (std::ranges::find(*当前位置,区间) == 当前位置->end()) 当前位置->push_back(区间);
        } else if (const auto* 变量 = std::get_if<新规则角色变量>(&位置)) {
            const auto 材料 = 角色.find(变量->角色);
            if (材料 == 角色.end() || !有效(材料->second.节点)) return false;
            位置 = 材料->second;
        } else if (auto* 待求 = std::get_if<新疑问代词实例>(&位置)) {
            if (!待求->类型取材步骤)
                throw std::logic_error("meaning template query lacks a type source");
            const auto 类型 = 步骤.find(*待求->类型取材步骤);
            if (类型 == 步骤.end() || !有效(类型->second.节点)) return false;
            const auto 类别 = 类型->second.类别;
            if (类别 != 新指称类别::概念 && 类别 != 新指称类别::特征类型) return false;
            待求->待求类型概念 = 类型->second.节点;
            待求->类型取材步骤.reset();
        }
        return true;
    };
    const auto 绑可选 = [&](std::optional<新表达指称>& 位置) { return !位置 || 绑定(*位置); };
    const auto 绑角色组 = [&](std::vector<新含义具名角色>& 组) {
        return std::ranges::all_of(组, [&](auto& 项) { return 绑定(项.指称); });
    };
    const auto 绑值 = [&](新表达特征值& 值) {
        auto* 位置 = std::get_if<新表达指称>(&值);
        if (!位置) return true;
        if (!绑定(*位置)) return false;
        if (const auto* 准确值 = std::get_if<新类型化表达值>(位置)) {
            auto 已绑定值 = *准确值;
            值 = std::move(已绑定值);
        }
        return true;
    };

    std::vector<基础联合节点快照> 已绑定关系读据;
    for (auto& 项 : 网.内容项组) {
        当前位置 = &项.原文范围组;
        if (const auto* 槽 = std::get_if<新模板原文槽>(&项.内容)) {
            const auto 取材 = 正式.取材组.find(槽->局部角色);
            if (取材 == 正式.取材组.end()) return {};
            const auto* 原文 = std::get_if<新原始语言材料引用>(&取材->second.材料);
            if (!原文) return {};
            项.内容 = *原文;
            项.原文范围组 = 取材->second.原文出现组;
        } else if (const auto* 槽 = std::get_if<新模板子含义槽>(&项.内容)) {
            const auto 取材 = 正式.取材组.find(槽->局部角色);
            if (取材 == 正式.取材组.end()) return {};
            const auto* 子网 = std::get_if<std::reference_wrapper<const 新关系实例树>>(&取材->second.材料);
            if (!子网) return {};
            const auto& 顶层=子网->get().根;
            if (顶层 && 顶层->表达用途==新表达用途::疑问) {
                const auto 认知直接引用=[&](const auto& 项目) {
                    const auto* 算子=std::get_if<新内容算子>(&项目.内容);
                    return 算子 && 算子->种类==新内容算子种类::态度
                        && (算子->态度种类==新态度种类::知道 || 算子->态度种类==新态度种类::理解)
                        && 算子->内容引用组==std::vector{项.编号};
                };
                if (!std::ranges::any_of(网.内容项组,认知直接引用)) return {};
            }
            auto 子项 = 拼合闭合子网(子网->get(),网.所属语言场景,项.编号,最大,取材->second.原文出现组);
            if (!子项) return {};
            const auto 根 = std::ranges::find(*子项,项.编号,&新关系出现::编号);
            if (根 == 子项->end()) throw std::logic_error("meaning subtree root is not closed");
            // 子网结构保留自己的局部角色。当前闭合合同没有跨网角色别名。
            if (!项.角色映射.empty()) return {};
            项 = std::move(*根);
            子项->erase(根);
            for (auto& 子 : *子项) 已拼子项.push_back(std::move(子));
            continue;
        }
        if (!绑角色组(项.角色映射)) return {};
        const bool 完备 = std::visit([&](auto& 内容) {
            using T = std::decay_t<decltype(内容)>;
            if constexpr (std::is_same_v<T,新静态含义单元>) {
                if (!绑定(内容.主体) || !绑可选(内容.时间) || !绑可选(内容.范围)) return false;
                return std::visit([&](auto& 谓项) {
                    using P = std::decay_t<decltype(谓项)>;
                    if constexpr (std::is_same_v<P,新特征值谓项>) {
                        return 绑定(谓项.特征类型) && 绑值(谓项.值);
                    } else if constexpr (std::is_same_v<P,新概念归属谓项>) {
                        return 绑定(谓项.概念);
                    } else {
                        return 绑定(谓项.另一指称);
                    }
                }, 内容.谓项);
            } else if constexpr (std::is_same_v<T,新定义关系实例>) {
                if (!正式.关系服务 || !正式.关系读据) return false;
                for (auto& 参数 : 内容.参数组) {
                    if (const auto* 局部 = std::get_if<新模板局部指称>(&参数.取值)) {
                        const auto 取材 = 正式.取材组.find(局部->局部角色);
                        if (取材 == 正式.取材组.end()) return false;
                        const auto 单位 = 取材->second.待求单位;
                        if (有效(单位)) {
                            if (有效(参数.待求单位) && 参数.待求单位 != 单位) return false;
                            参数.待求单位 = 单位;
                        }
                    }
                    if (!绑定(参数.取值)) return false;
                }
                auto 已读=绑定正式关系含义(内容,*正式.关系服务);
                if (正式.关系结果) *正式.关系结果 = 已读.状态;
                if (已读.状态==统一关系状态::资源失败) throw std::bad_alloc{};
                if (已读.状态==统一关系状态::结构不一致) throw std::logic_error("formal relation evidence invalid");
                if (已读.状态!=统一关系状态::已读取 || !已读.使用) return false;
                已绑定关系读据.insert(已绑定关系读据.end(),已读.正式读据.begin(),已读.正式读据.end());
                return true;
            } else if constexpr (std::is_same_v<T,新内容算子>) {
                return 绑角色组(内容.角色组);
            } else if constexpr (std::is_same_v<T,新事件含义单元>) {
                if (内容.动作发生) {
                    auto& 动作 = *内容.动作发生;
                    const auto 动作槽 = 查找动作概念模板槽(项.角色映射);
                    if (动作槽 != 项.角色映射.end()) {
                        const auto* 指称 = std::get_if<新绑定指称>(&动作槽->指称);
                        if (有效(动作.动作概念) || !指称 || 指称->类别 != 新指称类别::概念
                            || !有效(指称->节点) || 有效(指称->范围概念)) return false;
                        动作.动作概念 = 指称->节点;
                        项.角色映射.erase(动作槽);
                    }
                    if (!绑可选(动作.主体) || !绑角色组(动作.对象角色组)) return false;
                }
                if (内容.状态变化) {
                    auto& 状态 = *内容.状态变化;
                    const auto 类型槽 = 查找状态变化特征类型模板槽(项.角色映射);
                    if (类型槽 != 项.角色映射.end()) {
                        const auto* 类型 = std::get_if<新绑定指称>(&类型槽->指称);
                        if (有效(状态.特征类型) || !类型 || 类型->类别 != 新指称类别::特征类型
                            || !有效(类型->节点) || 有效(类型->范围概念)) return false;
                        状态.特征类型 = 类型->节点;
                        项.角色映射.erase(类型槽);
                    }
                    return 有效(状态.特征类型) && 绑定(状态.对象) && 绑可选(状态.时间)
                        && (!状态.前值 || 绑值(*状态.前值))
                        && (!状态.后值或方向 || 绑值(*状态.后值或方向));
                }
            }
            return true;
        }, 项.内容);
        if (!完备) return {};
    }
    for (auto& 项 : 已拼子项) 网.内容项组.push_back(std::move(项));
    // 内容引用、组合及询问局部作用域由原模板决定，成品走同一闭包核验。
    核验关系实例树结构(网);
    if (正式.关系读据)
        正式.关系读据->insert(正式.关系读据->end(),已绑定关系读据.begin(),已绑定关系读据.end());
    return 网;
}

namespace {
void 合并等义出现(新关系实例树&, const 新关系实例树&, 稳定编码 模式);

struct 特征取值查询槽 final {
    std::string_view 类型角色, 查询角色, 词面;
    稳定编码 词条;
    std::int64_t 待求作用域, 取值项;
};

std::optional<特征取值查询槽> 读特征取值查询槽(const 正式含义模式视图& 正式) {
    using R = 新语言知识参数角色;
    using K = 新语言知识角色种类;
    using C = 新语言知识角色类别;
    const auto& 网 = 正式.模板;
    if (正式.仅子句 || 网.根.has_value()==false) return {};
    // 只沿唯一内容链取询问的绑定域。认知内容内部的待求在子项闭合，不向外层发问。
    const auto& 顶=网.根.value();
    if (顶.表达用途==新表达用途::祈使 && !读取直接只读祈使取值形状(网,true)) return {};
    auto 编号=顶.内容引用;
    std::optional<std::int64_t> 作用域;
    auto 取值=网.内容项组.end();
    for (std::size_t i=0;i<网.内容项组.size();++i) {
        取值=std::ranges::find(网.内容项组,编号,&新关系出现::编号);
        if (取值==网.内容项组.end()) return {};
        const auto* 层=std::get_if<新内容算子>(&取值->内容);
        if (!层) {
            if (i+1!=网.内容项组.size()) return {};
            break;
        }
        if (层->内容引用组.size()!=1) return {};
        编号=层->内容引用组.front();
        if (层->种类==新内容算子种类::否定) continue;
        if (层->种类!=新内容算子种类::态度) return {};
        if (层->态度种类==新态度种类::询问) {
            if (层->确认范围!=新确认范围::填项内容) return {};
            作用域=取值->编号;
        } else if (层->态度种类==新态度种类::知道 || 层->态度种类==新态度种类::理解) {
            作用域=编号;
        } else if (层->态度种类!=新态度种类::期望 && 层->态度种类!=新态度种类::需要) return {};
    }
    if (!作用域 || 取值==网.内容项组.end() || !std::holds_alternative<新定义关系实例>(取值->内容)) return {};
    const auto& 参数 = std::get<新定义关系实例>(取值->内容).参数组;
    if (参数.size() != 3 || 参数[0].逻辑位置 != 0 || 参数[1].逻辑位置 != 1 || 参数[2].逻辑位置 != 2) return {};
    const auto 读局部 = [&](const 新表达指称& 指称, R 角色, K 种类, C 类别) -> const 新语言结构含义角色* {
        const auto* 局部 = std::get_if<新模板局部指称>(&指称);
        if (!局部) return nullptr;
        const auto 声明 = std::ranges::find(正式.角色组, 局部->局部角色, &新语言结构含义角色::局部编号);
        return 声明 != 正式.角色组.end() && 声明->参数角色 == 角色 && 声明->种类 == 种类
            && std::ranges::find(声明->允许类别组, 类别) != 声明->允许类别组.end() ? &*声明 : nullptr;
    };
    const auto* 类型 = 读局部(参数[1].取值, R::特征类型, K::特征类型引用, C::I64标量特征类型);
    const auto* 查询 = 读局部(参数[2].取值, R::特征值, K::查询变量, C::查询特征值);
    if (!类型 || !查询 || !读局部(参数[0].取值, R::主体, K::领域对象引用, C::存在)) return {};

    const auto& 文面 = 正式.模式.定义;
    const auto 映射 = std::ranges::find(文面.映射组, 查询->局部编号, &新语言槽位含义映射::含义角色局部编号);
    if (映射 == 文面.映射组.end()
        || std::ranges::count(文面.映射组, 查询->局部编号, &新语言槽位含义映射::含义角色局部编号) != 1) return {};
    std::optional<特征取值查询槽> 结果;
    std::size_t 词次序 = 0;
    for (const auto& 项 : 文面.组成项组) {
        if (项.种类 == 表达组成::模式槽位) {
            if (项.槽位字母==映射->槽位字母) {
                if (结果) return {};
                结果=特征取值查询槽{类型->局部编号,查询->局部编号,{},{},*作用域,取值->编号};
            }
            continue;
        }
        const auto 词条 = 正式.模式.固定词条节点组.at(词次序++);
        if (项.种类 != 表达组成::词条约束槽位 || 项.槽位字母 != 映射->槽位字母) continue;
        if (结果 || 项.词面.empty() || !有效(词条)) return {};
        结果 = 特征取值查询槽{类型->局部编号, 查询->局部编号, 项.词面, 词条,
            *作用域, 取值->编号};
    }
    return 结果;
}

// 正式匹配器的区间以字节定位。关系实例树统一保存 Unicode 标量范围。
std::vector<std::int64_t> 取字节对应标量(std::string_view 正文) {
    std::vector<std::int64_t> 对应;
    对应.reserve(正文.size() + 1);
    std::int64_t 标量 = 0;
    for (unsigned char 字节 : 正文) {
        对应.push_back(标量);
        if ((字节 & 0xc0u) != 0x80u) ++标量;
    }
    对应.push_back(标量);
    return 对应;
}
}

表达模式匹配结果 匹配正式含义模式(std::string_view 正文, const 正式含义模式视图& 正式,
    bool 忽略横向间隔, std::stop_token 停止) {
    using S = 表达模式匹配状态;
    using W = 新句号闭合句组文面;
    auto 结果 = 匹配正式表达模式(正文, 正式.模式, 忽略横向间隔, 停止);
    if (正式.句组文面 == W::非本类 || 结果.状态 != S::已完成 || 结果.候选组.empty()) return 结果;
    try {
        const auto 句号 = 读取外层句号范围(std::string(正文), 0);
        if (!句号) return {S::含义未支持};
        const auto 字节对应标量 = 取字节对应标量(正文);
        const auto 是分隔 = [&](std::size_t 起点, std::size_t 终点) {
            const auto 原间隔 = 正文.substr(起点, 终点 - 起点);
            const auto 间隔 = 忽略横向间隔 ? 去横向间隔(原间隔) : 原间隔;
            if (间隔 != "。") return false;
            const auto 标量 = 字节对应标量.at(static_cast<std::size_t>(间隔.data() - 正文.data()));
            return std::ranges::binary_search(*句号, 标量, {}, &新含义原文范围::起始);
        };
        std::erase_if(结果.候选组, [&](const auto& 候选) {
            if (候选.出现组.size() != 2) throw std::logic_error("formal sentence group did not take two slots");
            const auto& 左 = 候选.出现组[0];
            const auto& 右 = 候选.出现组[1];
            const auto 左尾 = 左.字节起点 + 左.字节长度;
            const auto 右尾 = 右.字节起点 + 右.字节长度;
            if (!左.字节长度 || !右.字节长度 || 左尾 >= 右.字节起点
                || !是分隔(左尾, 右.字节起点)) return true;
            return 正式.句组文面 == W::全文 && !是分隔(右尾, 正文.size());
        });
        if (停止.stop_requested()) return {S::停止};
        return 结果;
    } catch (const std::bad_alloc&) {
        return {S::额度不足};
    } catch (const std::length_error&) {
        return {S::额度不足};
    }
}

正式含义文本解释结果 解释正式特征取值填项(std::string_view 正文, const 正式含义模式视图& 正式,
    const 正式文本角色读取& 读取角色,const 新_特征类& 特征,const 关系处理服务& 关系,
    std::optional<稳定编码> 场景,std::stop_token 停止,std::int64_t 原文起点,bool 忽略横向间隔) {
    using S = 表达模式匹配状态;
    using T = 特征概念规则状态;
    using C = 新语言知识角色类别;
    try {
        if (原文起点 < 0 || 正文.size() > static_cast<std::size_t>((std::numeric_limits<std::int64_t>::max)()-原文起点))
            return {S::输入不合法};
        const auto 查询 = 读特征取值查询槽(正式);
        if (!查询 || !有效(查询->词条)) return {S::含义未支持};
        const auto 匹配 = 匹配正式表达模式(正文, 正式.模式, 忽略横向间隔, 停止);
        if (匹配.状态 != S::已完成) return {匹配.状态};
        const auto 标量 = 取字节对应标量(正文);
        正式含义文本解释结果 结果;
        for (const auto& 文面 : 匹配.候选组) {
            if (停止.stop_requested()) return {S::停止};
            const auto 字面 = 绑定正式模式局部角色(正式.模式.定义, 文面.材料);
            if (!字面) continue;
            std::map<std::string_view,std::vector<新含义原文范围>,std::less<>> 范围;
            for (const auto& 出现 : 文面.出现组) {
                const auto& 项 = 正式.模式.定义.组成项组.at(出现.模式项);
                const auto& 映射组 = 正式.模式.定义.映射组;
                const auto 映射 = std::ranges::find(映射组, 项.槽位字母, &新语言槽位含义映射::槽位字母);
                if (映射 == 映射组.end()) throw std::logic_error("formal query slot mapping missing");
                const auto 起点 = 标量.at(出现.字节起点);
                范围[映射->含义角色局部编号].push_back({原文起点 + 起点,
                    标量.at(出现.字节起点 + 出现.字节长度) - 起点});
            }
            const auto 词面 = 字面->find(查询->查询角色);
            const auto 词面范围 = 范围.find(查询->查询角色);
            if (词面 == 字面->end() || 词面->second != 查询->词面
                || 词面范围 == 范围.end() || 词面范围->second.size() != 1) continue;

            正式模板角色取材组 绑定;
            bool 完整 = true;
            for (const auto& 角色 : 正式.角色组) {
                if (角色.局部编号 == 查询->查询角色) continue;
                const auto 字 = 字面->find(角色.局部编号);
                const auto R = 范围.find(角色.局部编号);
                const auto 原文 = R == 范围.end() ? std::span<const 新含义原文范围>{}
                    : std::span<const 新含义原文范围>{R->second};
                auto 材料 = 读取角色(角色, 字 == 字面->end() ? std::nullopt : std::optional{字->second}, 原文);
                if (!材料 && 角色.可选 && 原文.empty()) continue;
                if (!材料) {完整 = false; break;}
                材料->原文出现组.assign(原文.begin(), 原文.end());
                if (!正式模板角色材料符合(角色, *材料)) {完整 = false; break;}
                绑定.emplace(角色.局部编号, std::move(*材料));
            }
            if (!完整) continue;
            const auto FT = 绑定.find(查询->类型角色);
            const auto* 指称 = FT == 绑定.end() ? nullptr : std::get_if<新绑定指称>(&FT->second.材料);
            if (!指称 || 指称->类别 != 新指称类别::特征类型) continue;
            const auto 类型 = 特征.读取正式特征类型保护(指称->节点);
            if (类型.状态 == T::资源失败) return {S::额度不足};
            if (类型.状态 == T::前提已变化) return {S::前提变化};
            if (类型.状态 == T::规则不支持 || 类型.状态 == T::值不存在 || 类型.状态 == T::材料类型不相容) continue;
            if (类型.状态 != T::已完成 || !类型.信息 || 类型.保护.empty())
                throw std::logic_error("formal query feature type evidence unavailable");
            const auto& 域 = 类型.信息->完整域;
            if (域.材料类型 != 特征概念材料物理类型::I64标量 || !域.单位 || !有效(*域.单位)) continue;
            绑定.emplace(查询->查询角色,正式强类型角色取材{C::查询特征值,
                新疑问代词实例{0,指称->节点,查询->待求作用域,{}}, 词面范围->second, *域.单位});
            auto 读据 = 类型.保护;
            auto 关系状态 = 统一关系状态::已读取;
            auto 含义 = 实例化表达关系实例树(正式.模板,{},{},
                {正式.角色组,std::move(绑定),场景,&关系,&读据,&关系状态});
            if (关系状态 == 统一关系状态::前提已变化) return {S::前提变化};
            if (!含义) continue;
            const auto 项 = std::ranges::find(含义->内容项组, 查询->取值项, &新关系出现::编号);
            if (项 == 含义->内容项组.end()) throw std::logic_error("instantiated query relation missing");
            项->所用知识组.push_back(查询->词条);
            结果.候选组.push_back({正式.模式.节点,std::move(*含义),std::move(读据)});
        }
        return 结果;
    } catch (const std::bad_alloc&) {
        return {S::额度不足};
    } catch (const std::length_error&) {
        return {S::额度不足};
    }
}
static bool 是普通因果父模板(const 新关系实例树& 模板) {
    const auto 根 = std::ranges::find(模板.内容项组,模板.根.value().内容引用,&新关系出现::编号);
    return 根 != 模板.内容项组.end() && 是普通双子句篇章(模板,*根)
        && std::get<新篇章组合>(根->内容).种类 == 新篇章组合种类::因果;
}

正式含义文本解释结果 解释正式关系实例树文本(std::string_view 正文, std::span<const 正式含义模式视图> 模式组,
    const 正式文本角色读取& 读取角色, std::optional<稳定编码> 场景,
    const 关系处理服务* 关系服务, std::stop_token 停止, std::int64_t 原文起点, bool 忽略横向间隔,
    const 正式嵌入叶候选解释& 解释嵌入叶) {
    using S = 表达模式匹配状态;
    using W = 新句号闭合句组文面;
    try {
        if (原文起点 < 0 || 正文.empty() || !新_语言类::严格UTF8字节串有效(std::string(正文))
            || 正文.size() > static_cast<std::size_t>((std::numeric_limits<std::int64_t>::max)()-原文起点))
            return {S::输入不合法};

        // 区间按长度在前排序。每个可达子项只解释一次，严格缩短区间避免同跨度递归。
        using 区间 = std::pair<std::size_t,std::size_t>;
        struct 模式候选 final {
            const 正式含义模式视图* 正式;
            表达槽取材 局部字面;
            std::map<std::string,std::vector<区间>,std::less<>> 出现组;
            std::set<std::string,std::less<>> 子含义角色;
        };
        struct 区间结果 final {
            std::vector<模式候选> 文面候选;
            std::vector<正式含义文本候选> 含义候选;
            std::optional<正式含义文本解释结果> 因果叶候选;
            S 未决 = S::已完成;
        };
        const 区间 全文{正文.size(),0};
        std::map<区间,区间结果> 结果;
        结果.try_emplace(全文);
        std::vector<区间> 待解释{全文};
        const auto 字节对应标量 = 取字节对应标量(正文);
        const auto 范围 = [&](区间 出现) {
            const auto [长度,起点] = 出现;
            const auto 起始 = 字节对应标量.at(起点);
            return 新含义原文范围{原文起点+起始,字节对应标量.at(起点+长度)-起始};
        };
        for (std::size_t i=0; i<待解释.size(); ++i) {
            const auto 当前 = 待解释[i];
            const auto [长度,起点] = 当前;
            auto& 记录 = 结果.at(当前);
            for (const auto& 正式 : 模式组) {
                if (停止.stop_requested()) return {S::停止};
                if (正式.仅因果父槽) continue;
                if (当前 == 全文 ? 正式.仅子句 : 正式.仅全文) continue;
                const auto 匹配 = 匹配正式含义模式(正文.substr(起点,长度),正式,忽略横向间隔,停止);
                if (匹配.状态 == S::语法未支持 || 匹配.状态 == S::含义未支持) {
                    记录.未决 = 匹配.状态;
                    continue;
                }
                if (匹配.状态 != S::已完成) return {匹配.状态};
                for (const auto& 候选 : 匹配.候选组) {
                    auto 角色材料 = 绑定正式模式局部角色(正式.模式.定义,候选.材料);
                    if (!角色材料) continue;
                    模式候选 项{&正式,std::move(*角色材料)};
                    for (const auto& 出现 : 候选.出现组) {
                        if (出现.字节长度 == 0) continue;
                        const auto& 槽 = 正式.模式.定义.组成项组.at(出现.模式项).槽位字母;
                        const auto& 映射组 = 正式.模式.定义.映射组;
                        const auto 映射 = std::ranges::find(映射组,槽,&新语言槽位含义映射::槽位字母);
                        if (映射 == 映射组.end()) throw std::logic_error("formal slot lacks a role mapping");
                        项.出现组[映射->含义角色局部编号].emplace_back(出现.字节长度,起点+出现.字节起点);
                    }
                    for (const auto& 内容 : 正式.模板.内容项组) {
                        const auto* 子槽 = std::get_if<新模板子含义槽>(&内容.内容);
                        if (!子槽 || !项.子含义角色.insert(子槽->局部角色).second) continue;
                        const auto 出现 = 项.出现组.find(子槽->局部角色);
                        if (出现 == 项.出现组.end()) continue;
                        for (const auto& 子区间 : 出现->second)
                            if (子区间.first < 长度 && 结果.try_emplace(子区间).second)
                                待解释.push_back(子区间);
                    }
                    记录.文面候选.push_back(std::move(项));
                }
            }
        }
        const auto 是组内单项 = [](const 新关系实例树& 网) {
            if (网.根.has_value()==false || 网.根.value().表达用途 != 新表达用途::陈述) return false;
            const auto 根 = std::ranges::find(网.内容项组,网.根.value().内容引用,&新关系出现::编号);
            if (根 == 网.内容项组.end()) return false;
            if (是普通子句篇章(网,*根) || 是双分支条件算子(*根)
                || 读取内联转折否定归类(网,*根) || 读取内联并列归类(网,*根)) return true;
            if (网.内容项组.size() == 2) {
                const auto* 否定 = std::get_if<新内容算子>(&根->内容);
                if (!否定 || 否定->种类 != 新内容算子种类::否定 || 否定->内容引用组.size() != 1) return false;
                const auto 叶 = std::ranges::find(网.内容项组,否定->内容引用组.front(),&新关系出现::编号);
                if (叶 == 网.内容项组.end()) return false;
                if (const auto* 归类 = std::get_if<新静态含义单元>(&叶->内容))
                    return !归类->时间 && !归类->范围 && std::holds_alternative<新概念归属谓项>(归类->谓项);
                const auto* 动作 = std::get_if<新事件含义单元>(&叶->内容);
                return 动作 && 动作->动作发生 && 动作->动作发生->方式 == 新动作表达方式::完成
                    && !动作->状态变化 && !动作->关联主张;
            }
            if (网.内容项组.size() != 1) return false;
            const auto& 内容 = 网.内容项组.front().内容;
            if (const auto* 归类 = std::get_if<新静态含义单元>(&内容))
                return std::holds_alternative<新概念归属谓项>(归类->谓项);
            const auto* 动作 = std::get_if<新事件含义单元>(&内容);
            return 动作 && 动作->动作发生 && !动作->状态变化 && !动作->关联主张;
        };
        const auto 是句号子句 = [&](稳定编码 模式) {
            return std::ranges::any_of(模式组, [&](const auto& 视图) {
                return 视图.模式.节点 == 模式 && 视图.句组文面 == W::子项;
            });
        };
        for (auto& [当前,记录] : 结果) {
            for (const auto& 候选 : 记录.文面候选) {
                if (停止.stop_requested()) return {S::停止};
                std::vector<正式模板角色取材组> 绑定组(1);
                std::deque<正式含义文本候选> 本次子项;
                std::map<const 新关系实例树*,const 正式含义文本候选*> 子候选;
                for (const auto& 角色 : 候选.正式->角色组) {
                    std::vector<正式强类型角色取材> 材料组;
                    std::vector<新含义原文范围> 范围组;
                    const auto 出现 = 候选.出现组.find(角色.局部编号);
                    if (出现 != 候选.出现组.end())
                        for (const auto& 项 : 出现->second) 范围组.push_back(范围(项));
                    if (候选.子含义角色.contains(角色.局部编号)) {
                        if (出现 != 候选.出现组.end() && std::ranges::all_of(出现->second,[&](const auto& x) {
                            return x.first < 当前.first;
                        })) {
                            const auto& 区间组 = 出现->second;
                            bool 单项文面 = true;
                            if (候选.正式->句组文面 != W::非本类) {
                                const auto [子长度,子起点] = 区间组.front();
                                const auto 句号 = 读取外层句号范围(std::string(正文.substr(子起点,子长度)),0);
                                单项文面 = 句号 && 句号->empty();
                            }
                            for (const auto& 区间 : 区间组) {
                                const auto& 子项 = 结果.at(区间);
                                if (子项.未决 != S::已完成) 记录.未决 = 子项.未决;
                            }
                            if (解释嵌入叶 && !角色.可选 && 区间组.size() == 1
                                && (候选.正式->有序比较例证 || 是普通因果父模板(候选.正式->模板))) {
                                const auto& 区间 = 区间组.front();
                                auto& 缓存 = 结果.at(区间).因果叶候选;
                                if (!缓存) {
                                    const auto [子长度,子起点] = 区间;
                                    缓存 = 解释嵌入叶(正文.substr(子起点,子长度),范围(区间).起始);
                                    for (auto& 子 : 缓存->候选组) {
                                        auto& 网 = 子.关系实例树;
                                        if (网.所属语言场景 != 场景 || 网.根.has_value()==false || 网.内容项组.size() != 1
                                            || 网.根.value().表达用途 != 新表达用途::陈述
                                            || 网.根.value().内容引用 != 网.内容项组.front().编号
                                            || !std::holds_alternative<新定义关系实例>(网.内容项组.front().内容)
                                            || !网.内容项组.front().所用知识组.empty() || !有效(子.模式))
                                            throw std::logic_error("formal causal leaf candidate invalid");
                                        网.内容项组.front().所用知识组.push_back(子.模式);
                                    }
                                }
                                if (缓存->状态 == S::语法未支持 || 缓存->状态 == S::含义未支持)
                                    记录.未决 = 缓存->状态;
                                else if (缓存->状态 != S::已完成) return {缓存->状态};
                                for (const auto& 子 : 缓存->候选组) {
                                    子候选.emplace(&子.关系实例树,&子);
                                    材料组.push_back({新语言知识角色类别::子含义,std::cref(子.关系实例树),范围组});
                                }
                            }
                            if (!候选.正式->有序比较例证)
                            for (const auto& 首项 : 结果.at(区间组.front()).含义候选) {
                                if (停止.stop_requested()) return {S::停止};
                                if (候选.正式->有界句组理解
                                    && (区间组.size() != 1 || !是句号子句(首项.模式))) continue;
                                if (候选.正式->句组文面 != W::非本类
                                    && (!单项文面 || !是组内单项(首项.关系实例树))) {
                                    if (!是句号子句(首项.模式)) continue;
                                    const auto& 网=候选.正式->模板;
                                    const auto 找=[&](auto id){return std::ranges::find(网.内容项组,id,&新关系出现::编号);};
                                    const auto 根=找(网.根.value().内容引用);
                                    const auto* 组=根==网.内容项组.end()?nullptr:std::get_if<新篇章组合>(&根->内容);
                                    if (!组 || 组->有序子项组.empty()) continue;
                                    const auto 末=找(组->有序子项组.back());
                                    const auto* 槽=末==网.内容项组.end()?nullptr:std::get_if<新模板子含义槽>(&末->内容);
                                    if (!槽 || 角色.局部编号!=槽->局部角色) continue;
                                }
                                if (区间组.size() == 1) {
                                    子候选.emplace(&首项.关系实例树,&首项);
                                    材料组.push_back({新语言知识角色类别::子含义,std::cref(首项.关系实例树),范围组});
                                    continue;
                                }
                                auto 合并 = 首项;
                                bool 闭合 = true;
                                for (std::size_t j=1; j<区间组.size(); ++j) {
                                    const 正式含义文本候选* 等义 = nullptr;
                                    for (const auto& 本项 : 结果.at(区间组[j]).含义候选) {
                                        if (!正式含义语义等价(首项.关系实例树,本项.关系实例树)) continue;
                                        if (等义) {
                                            记录.未决 = S::含义未支持;
                                            闭合 = false;
                                            break;
                                        }
                                        等义 = &本项;
                                    }
                                    if (!闭合 || !等义) { 闭合 = false; break; }
                                    合并等义出现(合并.关系实例树,等义->关系实例树,等义->模式);
                                    合并.关系读据.insert(合并.关系读据.end(),等义->关系读据.begin(),等义->关系读据.end());
                                }
                                if (!闭合) continue;
                                auto& 子 = 本次子项.emplace_back(std::move(合并));
                                子候选.emplace(&子.关系实例树,&子);
                                材料组.push_back({新语言知识角色类别::子含义,std::cref(子.关系实例树),范围组});
                            }
                        } else if (出现 != 候选.出现组.end() || !角色.可选) {
                            记录.未决 = S::含义未支持;
                        }
                    } else {
                        const auto 字面 = 候选.局部字面.find(角色.局部编号);
                        const auto 文面 = 字面 == 候选.局部字面.end()
                            ? std::nullopt : std::optional{字面->second};
                        if (auto 材料 = 读取角色(角色,文面,范围组)) {
                            材料->原文出现组 = 范围组;
                            材料组.push_back(std::move(*材料));
                        }
                    }
                    if (材料组.empty() && 角色.可选 && 出现 == 候选.出现组.end()) continue;
                    std::vector<正式模板角色取材组> 展开组;
                    for (const auto& 已有 : 绑定组) {
                        for (const auto& 材料 : 材料组) {
                            if (!正式模板角色材料符合(角色,材料)) continue;
                            auto 展开 = 已有;
                            展开.emplace(角色.局部编号,材料);
                            展开组.push_back(std::move(展开));
                        }
                    }
                    绑定组 = std::move(展开组);
                    if (绑定组.empty()) break;
                }
                for (auto& 绑定 : 绑定组) {
                    const auto& 正式模式 = 候选.正式->模式;
                    if (有子项语法条件(正式模式)) {
                        std::vector<新语法子项绑定> 子项绑定;
                        子项绑定.reserve(候选.子含义角色.size());
                        for (const auto& [角色,材料] : 绑定) {
                            if (!候选.子含义角色.contains(角色)) continue;
                            const auto* 子网引用 = std::get_if<std::reference_wrapper<const 新关系实例树>>(&材料.材料);
                            if (!子网引用 || 子网引用->get().根.has_value()==false)
                                throw std::logic_error("formal grammar subtree binding is invalid");
                            const auto& 子网 = 子网引用->get();
                            const auto 子根编号 = 子网.根.value().内容引用;
                            std::optional<稳定编码> 实际模式;
                            if (std::ranges::any_of(正式模式.可执行语法,[&](const auto& 规则) {
                                const auto* 模式 = std::get_if<新语法子项模式约束>(&规则);
                                return 模式 && 模式->子项角色 == 角色;
                            })) {
                                const auto 子 = 子候选.find(&子网);
                                if (子 == 子候选.end()) throw std::logic_error("formal child mode has no parsed candidate");
                                const auto 子根 = std::ranges::find(子网.内容项组,子根编号,&新关系出现::编号);
                                if (子根 != 子网.内容项组.end() && 材料.原文出现组.size() == 1
                                    && 材料.原文出现组.front().长度 > 0
                                    && 子根->所用知识组 == std::vector{子->second->模式})
                                    实际模式 = 子->second->模式;
                            }
                            子项绑定.push_back({角色,子网,子根编号,实际模式});
                        }
                        using 判定 = 新语法子项条件判定;
                        const auto 条件 = 判定正式语法子项条件(正式模式.可执行语法,子项绑定);
                        if (条件 == 判定::技术失败)
                            throw std::logic_error("formal grammar subtree condition is invalid");
                        if (条件 == 判定::未知) 记录.未决 = S::含义未支持;
                        if (条件 != 判定::成立) continue;
                    }
                    std::vector<基础联合节点快照> 读据;
                    for (const auto& [局部角色,材料] : 绑定) {
                        const auto* 子网 = std::get_if<std::reference_wrapper<const 新关系实例树>>(&材料.材料);
                        if (!子网 || !候选.子含义角色.contains(局部角色)) continue;
                        const auto 读回 = 子候选.find(&子网->get());
                        if (读回 == 子候选.end()) throw std::logic_error("subtree evidence is not in the parsed range");
                        const auto& 子读据 = 读回->second->关系读据;
                        读据.insert(读据.end(),子读据.begin(),子读据.end());
                    }
                    auto 关系结果 = 统一关系状态::已读取;
                    const 正式模板绑定 正式{候选.正式->角色组,std::move(绑定),场景,关系服务,&读据,&关系结果};
                    auto 网 = 实例化表达关系实例树(候选.正式->模板,{},{},正式);
                    if (关系结果 == 统一关系状态::前提已变化) return {S::前提变化};
                    if (!网) continue;
                    const auto 根 = std::ranges::find(网->内容项组,
                        网->根.value().内容引用,&新关系出现::编号);
                    if (const auto 内联 = 读取内联转折否定归类(*网,*根)) {
                        const auto& [前项,后项,叶] = *内联;
                        if (前项->原文范围组.empty() || 叶->原文范围组.size() != 2
                            || !后项->原文范围组.empty()) continue;
                        const auto& 前段 = 前项->原文范围组.back();
                        const auto& 主体 = 叶->原文范围组[0];
                        const auto& 类属 = 叶->原文范围组[1];
                        if (前段.长度 <= 0 || 主体.长度 <= 0 || 类属.长度 <= 0
                            || 前段.长度 > 主体.起始-前段.起始 || 主体.长度 > 类属.起始-主体.起始) continue;
                        const auto 后项位置 = std::ranges::find(网->内容项组,后项->编号,&新关系出现::编号);
                        后项位置->原文范围组.push_back({主体.起始,类属.起始-主体.起始+类属.长度});
                    }
                    if (当前 != 全文) {
                        const auto 模式 = 候选.正式->模式.节点;
                        if (std::ranges::find(根->所用知识组,模式) == 根->所用知识组.end())
                            根->所用知识组.push_back(模式);
                    }
                    using A = 基础节点组追加状态;
                    if (!读据.empty()) {
                        // 有序组合可由同一正式节点参与两个叶。只合并完整同视图证据，仍交 owner 核验。
                        std::map<稳定编码, std::size_t> 首次;
                        std::vector<基础联合节点快照> 唯一读据;
                        唯一读据.reserve(读据.size());
                        for (auto& 项 : 读据) {
                            const auto [位置,插入] = 首次.try_emplace(项.结构.节点.编码,唯一读据.size());
                            if (插入) {
                                唯一读据.push_back(std::move(项));
                                continue;
                            }
                            const auto& 旧 = 唯一读据[位置->second];
                            if (旧.结构.节点 != 项.结构.节点 || 旧.结构.字段组 != 项.结构.字段组
                                || 旧.入向字段组 != 项.入向字段组 || 旧.入向外部关系组 != 项.入向外部关系组
                                || 旧.出向外部关系组 != 项.出向外部关系组) return {S::前提变化};
                        }
                        读据 = std::move(唯一读据);
                        const auto 核验 = 全局基础数据集.核验联合节点预期(读据);
                        if (核验 == A::资源失败) return {S::额度不足};
                        if (核验 == A::预期不符 || 核验 == A::节点不存在) return {S::前提变化};
                        if (核验 != A::已完成) throw std::logic_error("formal text relation evidence invalid");
                    }
                    记录.含义候选.push_back({候选.正式->模式.节点,std::move(*网),std::move(读据)});
                }
            }
        }
        auto& 成品 = 结果.at(全文);
        return {成品.未决,std::move(成品.含义候选)};
    } catch (const std::bad_alloc&) {
        return {S::额度不足};
    } catch (const std::length_error&) {
        return {S::额度不足};
    }
}

namespace {
// 结构边和指称都由同一遍历器取得，成文及语义比较不各自猜测作用域。
void 访问含义项(新关系出现& 项, const auto& 指称, const auto& 引用) {
    const auto 可选 = [&](auto& x) { if (x) 指称(*x); };
    const auto 特征值 = [&](auto& x) { if (x) if (auto* p = std::get_if<新表达指称>(&*x)) 指称(*p); };
    const auto 具名组 = [&](auto& x) {
        std::ranges::sort(x,{},&新含义具名角色::名称);
        for (auto& r : x) 指称(r.指称);
    };
    具名组(项.角色映射);
    std::visit([&](auto& x) {
        using T = std::decay_t<decltype(x)>;
        if constexpr (std::is_same_v<T,新静态含义单元>) {
            指称(x.主体);
            可选(x.时间);
            可选(x.范围);
            std::visit([&](auto& p) {
                using P = std::decay_t<decltype(p)>;
                if constexpr (std::is_same_v<P,新特征值谓项>) {
                    指称(p.特征类型);
                    if (auto* v = std::get_if<新表达指称>(&p.值)) 指称(*v);
                } else if constexpr (std::is_same_v<P,新概念归属谓项>) 指称(p.概念);
                else 指称(p.另一指称);
            },x.谓项);
        } else if constexpr (std::is_same_v<T,新定义关系实例>) {
            for (auto& p : x.参数组) 指称(p.取值);
        } else if constexpr (std::is_same_v<T,新内容算子>) {
            具名组(x.角色组);
            for (auto& c : x.内容引用组) 引用(c);
            for (auto& m : x.共享角色映射) {
                引用(m.源角色.内容编号);
                引用(m.目标角色.内容编号);
            }
        } else if constexpr (std::is_same_v<T,新篇章组合>) {
            for (auto& c : x.有序子项组) 引用(c);
        } else if constexpr (std::is_same_v<T,新事件含义单元>) {
            if (x.动作发生) {
                可选(x.动作发生->主体);
                具名组(x.动作发生->对象角色组);
            }
            if (x.状态变化) {
                auto& s = *x.状态变化;
                指称(s.对象);
                可选(s.时间);
                特征值(s.前值);
                特征值(s.后值或方向);
            }
            if (x.关联主张) {
                引用(x.关联主张->动作发生引用);
                引用(x.关联主张->状态变化引用);
            }
        }
        // 跨场景的目标编号属于外部场景，保留原身份。
    },项.内容);
}

using 含义项索引 = std::map<std::int64_t,const 新关系出现*>;
含义项索引 索引含义项(const 新关系实例树& 网) {
    含义项索引 索引;
    for (const auto& 项 : 网.内容项组) 索引.emplace(项.编号,&项);
    return 索引;
}

std::vector<新关系出现> 规范语义项组(const 新关系实例树& 网,
    std::vector<std::int64_t>* 原编号序 = nullptr, std::optional<std::int64_t> 子根 = {}) {
    const auto 索引 = 索引含义项(网);
    std::map<std::int64_t,std::int64_t> 编号, 匿名, 指代;
    using 变量键 = std::pair<std::int64_t,std::int64_t>;
    std::map<变量键,std::int64_t> 待求, 量化;
    std::vector<std::int64_t> 遍历;
    const auto 重编号 = [&](std::int64_t& 引用) {
        const auto [位置,新增] = 编号.try_emplace(引用,static_cast<std::int64_t>(编号.size()));
        if (新增) 遍历.push_back(引用);
        引用 = 位置->second;
    };
    const auto 局部编号 = [](auto& 表, const auto& 键) {
        return 表.try_emplace(键,static_cast<std::int64_t>(表.size())).first->second;
    };
    auto 根 = 子根.value_or(网.根.value().内容引用);
    重编号(根);
    std::vector<新关系出现> 结果;
    for (std::size_t i=0; i<遍历.size(); ++i) {
        auto 项 = *索引.at(遍历[i]);
        项.编号 = 编号.at(项.编号);
        项.原文范围组.clear();
        项.所用知识组.clear();
        访问含义项(项,[&](新表达指称& c) {
            if (auto* q = std::get_if<新疑问代词实例>(&c)) {
                重编号(q->询问内容);
                q->局部指称编号 = 局部编号(待求,变量键{q->询问内容,q->局部指称编号});
            } else if (auto* v = std::get_if<新限域变量>(&c)) {
                重编号(v->绑定算子);
                v->局部编号 = 局部编号(量化,变量键{v->绑定算子,v->局部编号});
            } else if (auto* n = std::get_if<新名称描述指称>(&c); n && n->描述内容) {
                重编号(*n->描述内容);
            } else if (auto* a = std::get_if<新匿名表达对象>(&c)) {
                a->局部指称编号 = 局部编号(匿名,a->局部指称编号);
            } else if (auto* d = std::get_if<新指代实例引用>(&c); d && d->局部指称编号) {
                d->局部指称编号 = 局部编号(指代,*d->局部指称编号);
            }
        },重编号);
        结果.push_back(std::move(项));
    }
    if (原编号序) *原编号序 = std::move(遍历);
    return 结果;
}

// 调用方已确认两次出现完全等义。按根及有序引用对齐后保存所有原文区间。
void 合并等义出现(新关系实例树& 目标, const 新关系实例树& 来源, 稳定编码 模式) {
    std::vector<std::int64_t> 目标序,来源序;
    if (规范语义项组(目标,&目标序) != 规范语义项组(来源,&来源序))
        throw std::logic_error("cannot combine occurrences of different semantic subtrees");
    const auto 来源索引 = 索引含义项(来源);
    std::map<std::int64_t,新关系出现*> 目标索引;
    for (auto& 项 : 目标.内容项组) 目标索引.emplace(项.编号,&项);
    const auto 合并 = [](auto& 到, const auto& 从) {
        for (const auto& 值 : 从)
            if (std::ranges::find(到,值) == 到.end()) 到.push_back(值);
    };
    for (std::size_t i=0; i<目标序.size(); ++i) {
        auto& 到 = *目标索引.at(目标序[i]);
        const auto& 从 = *来源索引.at(来源序[i]);
        合并(到.原文范围组,从.原文范围组);
        合并(到.所用知识组,从.所用知识组);
    }
    合并(目标索引.at(目标序.front())->所用知识组,std::array{模式});
}

struct 成文投影 final {
    std::map<std::string,正式成文角色材料,std::less<>> 材料;
    std::map<std::string,std::int64_t,std::less<>> 子项;
};
std::optional<成文投影> 投影正式模板(const 正式含义模式视图& 正式, const 含义项索引& 含义,
    std::int64_t 含义根, const std::optional<特征取值查询槽>& 查询槽 = {}) {
    const auto& 模板 = 正式.模板;
    // 有明确来源用途的说明不能仅凭目的结构反向选成另一种教学行为。
    const auto 原项=含义.at(含义根);
    if (std::ranges::any_of(正式.角色组,[](const auto& r){
            return r.说明外参 && r.参数角色!=新语言知识参数角色::目标内容;
        }) && 原项->所用知识组!=std::vector{正式.模式.节点}) return {};
    const auto 样板索引 = 索引含义项(模板);
    using 节点对 = std::pair<std::int64_t,std::int64_t>;
    std::vector<节点对> 待核{{模板.根.value().内容引用,含义根}};
    std::map<std::int64_t,std::int64_t> 对应, 逆向;
    成文投影 结果;
    const auto 保存材料 = [&](const auto& 名, 正式成文角色材料 材料) {
        const auto [位置,新增] = 结果.材料.try_emplace(名,std::move(材料));
        return 新增 || 位置->second == 材料;
    };
    for (std::size_t i=0; i<待核.size(); ++i) {
        const auto [模板号,目标号] = 待核[i];
        const auto [位置,新增] = 对应.try_emplace(模板号,目标号);
        if (!新增) {
            if (位置->second != 目标号) return {};
            continue;
        }
        if (!逆向.try_emplace(目标号,模板号).second) return {};
        auto a = *样板索引.at(模板号);
        auto b = *含义.at(目标号);
        if (const auto* s = std::get_if<新模板子含义槽>(&a.内容)) {
            const auto [子,首项] = 结果.子项.try_emplace(s->局部角色,目标号);
            if (目标号 == 含义根 || (!首项 && 子->second != 目标号) || !a.角色映射.empty()) return {};
            continue;
        }
        if (const auto* s = std::get_if<新模板原文槽>(&a.内容)) {
            const auto* 原文 = std::get_if<新原始语言材料引用>(&b.内容);
            if (!原文 || !a.角色映射.empty() || !b.角色映射.empty() || !保存材料(s->局部角色,*原文)) return {};
            continue;
        }
        if (a.内容.index() != b.内容.index()) return {};
        if (查询槽 && 模板号 == 查询槽->取值项) {
            auto& 样板值 = std::get<新定义关系实例>(a.内容).参数组[2];
            const auto 外参 = 读取特征取值外参(std::get<新定义关系实例>(b.内容));
            if (!外参 || !有效(外参->值->待求单位)) return {};
            const auto* 待求 = std::get_if<新疑问代词实例>(&外参->值->取值);
            const auto 作用域 = 对应.find(查询槽->待求作用域);
            if (!待求 || 作用域 == 对应.end() || 待求->类型取材步骤 || 待求->待求类型概念 != 外参->类型->节点
                || 待求->询问内容 != 作用域->second
                || (有效(样板值.待求单位) && 样板值.待求单位 != 外参->值->待求单位)) return {};
            样板值.待求单位 = 外参->值->待求单位;
        }
        const auto 动作槽 = 查找动作概念模板槽(a.角色映射);
        if (动作槽 != a.角色映射.end()) {
            auto* 样板 = std::get_if<新事件含义单元>(&a.内容);
            const auto* 实例 = std::get_if<新事件含义单元>(&b.内容);
            const auto* 局部 = std::get_if<新模板局部指称>(&动作槽->指称);
            if (!样板 || !样板->动作发生 || 有效(样板->动作发生->动作概念)
                || !实例 || !实例->动作发生 || !有效(实例->动作发生->动作概念) || !局部) return {};
            const auto 动作 = 实例->动作发生->动作概念;
            if (!保存材料(局部->局部角色,新表达指称{新绑定指称{新指称类别::概念,动作,{}}})) return {};
            样板->动作发生->动作概念 = 动作;
            a.角色映射.erase(动作槽);
        }
        const auto 类型槽 = 查找状态变化特征类型模板槽(a.角色映射);
        if (类型槽 != a.角色映射.end()) {
            auto* 样板 = std::get_if<新事件含义单元>(&a.内容);
            const auto* 实例 = std::get_if<新事件含义单元>(&b.内容);
            const auto* 局部 = std::get_if<新模板局部指称>(&类型槽->指称);
            if (!样板 || !样板->状态变化 || 有效(样板->状态变化->特征类型)
                || !实例 || !实例->状态变化 || !有效(实例->状态变化->特征类型) || !局部) return {};
            const auto 类型 = 实例->状态变化->特征类型;
            if (!保存材料(局部->局部角色,新表达指称{新绑定指称{新指称类别::特征类型,类型}})) return {};
            样板->状态变化->特征类型 = 类型;
            a.角色映射.erase(类型槽);
        }
        std::vector<新表达指称*> a角色,b角色;
        std::vector<std::int64_t*> a引用,b引用;
        访问含义项(a,[&](auto& x){a角色.push_back(&x);},[&](auto& x){a引用.push_back(&x);});
        访问含义项(b,[&](auto& x){b角色.push_back(&x);},[&](auto& x){b引用.push_back(&x);});
        if (a角色.size() != b角色.size() || a引用.size() != b引用.size()) return {};
        for (std::size_t j=0; j<a引用.size(); ++j) {
            待核.emplace_back(*a引用[j],*b引用[j]);
            *a引用[j] = *b引用[j];
        }
        for (std::size_t j=0; j<a角色.size(); ++j) {
            auto& 样板 = *a角色[j];
            const auto& 实参 = *b角色[j];
            if (const auto* s = std::get_if<新模板局部指称>(&样板)) {
                if (!保存材料(s->局部角色,实参)) return {};
                样板 = 实参;
            } else if (auto* q = std::get_if<新疑问代词实例>(&样板)) {
                const auto* v = std::get_if<新疑问代词实例>(&实参);
                if (!v) return {};
                待核.emplace_back(q->询问内容,v->询问内容);
                q->询问内容 = v->询问内容;
                q->局部指称编号 = v->局部指称编号;
            } else if (auto* q = std::get_if<新限域变量>(&样板)) {
                const auto* v = std::get_if<新限域变量>(&实参);
                if (!v) return {};
                待核.emplace_back(q->绑定算子,v->绑定算子);
                if (!有效(q->限域概念)) q->限域概念=v->限域概念;
                q->绑定算子 = v->绑定算子;
                q->局部编号 = v->局部编号;
            } else if (auto* n = std::get_if<新名称描述指称>(&样板); n && n->描述内容) {
                const auto* v = std::get_if<新名称描述指称>(&实参);
                if (!v || !v->描述内容) return {};
                待核.emplace_back(*n->描述内容,*v->描述内容);
                n->描述内容 = v->描述内容;
            }
        }
        if (a.内容 != b.内容 || a.角色映射 != b.角色映射) return {};
    }
    return 结果;
}
} // namespace

bool 正式含义语义等价(const 新关系实例树& a, const 新关系实例树& b) {
    核验关系实例树结构(a);
    核验关系实例树结构(b);
    return a.所属语言场景 == b.所属语言场景
        && a.根.value().表达用途 == b.根.value().表达用途
        && 规范语义项组(a) == 规范语义项组(b);
}

正式共同角色绑定 读取正式选项共同角色(const 新关系实例树& 原问, std::span<const std::int64_t> 选项,
    std::span<const 正式含义模式视图> 模式组, std::stop_token 停止) {
    核验关系实例树结构(原问);
    const auto 索引 = 索引含义项(原问);
    std::optional<正式共同角色绑定> 共同;
    for (const auto 选项根 : 选项) {
        if (停止.stop_requested()) return {};
        正式共同角色绑定 本项;
        std::set<新语言知识参数角色> 多义;
        for (const auto& 模式 : 模式组) {
            if (停止.stop_requested()) return {};
            if (模式.仅子句) continue;
            const auto 投影 = 投影正式模板(模式,索引,选项根);
            if (!投影) continue;
            for (const auto& 声明 : 模式.角色组) {
                const auto 材料 = 投影->材料.find(声明.局部编号);
                if (材料 == 投影->材料.end()) continue;
                const auto* 指称 = std::get_if<新表达指称>(&材料->second);
                const auto* 绑定 = 指称 ? std::get_if<新绑定指称>(指称) : nullptr;
                if (!绑定) continue;
                const auto [已见,新增] = 本项.try_emplace(声明.参数角色,*绑定);
                if (!新增 && 已见->second != *绑定) 多义.insert(声明.参数角色);
            }
        }
        for (const auto 角色 : 多义) 本项.erase(角色);
        if (!共同) 共同 = std::move(本项);
        else std::erase_if(*共同,[&](const auto& 项) {
            const auto 绑定 = 本项.find(项.first);
            return 绑定 == 本项.end() || 绑定->second != 项.second;
        });
        if (共同->empty()) break;
    }
    return 共同.value_or(正式共同角色绑定{});
}

bool 正式选项语义等价(const 新关系实例树& 原问, std::int64_t 选项, const 新关系实例树& 答语) {
    核验关系实例树结构(原问);
    核验关系实例树结构(答语);
    return 答语.根.value().表达用途 == 新表达用途::陈述
        && 原问.所属语言场景 == 答语.所属语言场景
        && 规范语义项组(原问,nullptr,选项) == 规范语义项组(答语);
}

std::optional<新关系实例树> 形成正式关系补项回答陈述(const 新关系实例树& 原网,
    const 正式句式句型对应项& 句型, const 统一关系处理结果& 结果, const 关系处理服务& 服务,
    std::vector<基础联合节点快照>& 陈述读据,std::string_view* 未完成环节) {
    const auto 步骤 = [&](std::string_view 名称) { if (未完成环节) *未完成环节=名称; };
    步骤("待求回执或根形状");
    using S = 统一关系状态;
    using T = 统一关系信息类型;
    if (结果.状态 != S::已完整枚举 || 结果.候选.size() != 1 || 结果.见证.size() != 1 ||
        !结果.已核使用 || 结果.已核使用->定义 != 句型.关系 || 结果.正式读据.empty() ||
        !有效(句型.模式) || !有效(句型.句型) || !原网.所属语言场景 ||
        原网.根.has_value()==false || 原网.内容项组.size() != 2 ||
        原网.根.value().表达用途 != 句型.用途 ||
        (句型.用途 != 新表达用途::疑问 && 句型.用途 != 新表达用途::祈使)) return {};
    核验关系实例树结构(原网);
    步骤("待求算子或内容路径");
    const auto* 根 = 读取认知内容项(原网,原网.根.value().内容引用);
    const auto* 问 = 根 ? std::get_if<新内容算子>(&根->内容) : nullptr;
    if (!问 || 问->种类 != 新内容算子种类::态度 || 问->态度种类 != 新态度种类::询问 ||
        问->确认范围 != 新确认范围::填项内容 || 问->内容引用组 != std::vector{句型.内容编号} ||
        !问->共享角色映射.empty() || !根->角色映射.empty()) return {};
    const auto* 叶 = 读取认知内容项(原网,句型.内容编号);
    const auto* 关系 = 叶 ? std::get_if<新定义关系实例>(&叶->内容) : nullptr;
    if (!关系 || 关系->定义 != 句型.关系 || !叶->角色映射.empty()) return {};
    if (句型.用途 == 新表达用途::祈使) {
        const auto 只读 = 读取直接只读祈使取值形状(原网);
        if (!只读 || 只读->取值 != 叶) return {};
    }

    步骤("待求句型登记");
    const auto 登记 = 关系概念类{}.读取先天句型组(句型.关系);
    if (登记.状态 == S::资源失败) throw std::bad_alloc{};
    if (登记.状态 != S::已读取 || 登记.读据.empty()) return {};
    const auto 原句型 = std::ranges::find(登记.句型组,句型.句型,&先天关系句型项::身份);
    if (原句型 == 登记.句型组.end() || 原句型->关系 != 句型.关系 || 原句型->用途 != 句型.用途 ||
        原句型->待求角色位.size() != 1 || 原句型->对外角色组.size() != 关系->参数组.size() ||
        句型.局部槽位.size() != 关系->参数组.size()) return {};
    const auto 待求位 = 原句型->待求角色位.front();
    步骤("原问句绑定或见证");
    auto 已知 = 绑定正式关系含义(*关系,服务);
    if (已知.状态 == S::资源失败) throw std::bad_alloc{};
    if (已知.状态 != S::已读取 || !已知.使用 || 已知.使用->定义 != 句型.关系 || 已知.正式读据.empty()) return {};
    auto 原绑定 = std::move(已知.使用->外参);
    auto 已核绑定 = 结果.已核使用->外参;
    std::ranges::sort(原绑定,{},&统一关系绑定::逻辑位置);
    std::ranges::sort(已核绑定,{},&统一关系绑定::逻辑位置);
    if (原绑定 != 已核绑定 || 原绑定.size() != 原句型->输入角色位.size()) return {};
    const auto& 见证 = 结果.见证.front();
    const auto 取见证 = [&](const 统一关系绑定& b) {
        return std::ranges::count(见证,b) == 1 &&
            std::ranges::count(见证,b.逻辑位置,&统一关系绑定::逻辑位置) == 1;
    };
    if (!std::ranges::all_of(原绑定,取见证) || !取见证({待求位,结果.候选.front()})) return {};

    步骤("待求角色、类型或值域");
    auto 完整 = *关系;
    std::vector<基础联合节点快照> 节点范围读据;
    for (auto& 参数 : 完整.参数组) {
        const auto 规格 = std::ranges::find(原句型->对外角色组,参数.逻辑位置,&统一关系角色规格::逻辑位置);
        if (规格 == 原句型->对外角色组.end() || std::ranges::count_if(句型.局部槽位,[&](const auto& m) {
            return m.first == 参数.逻辑位置 && !m.second.empty();
        }) != 1) return {};
        if (参数.逻辑位置 != 待求位) {
            if (!std::holds_alternative<新绑定指称>(参数.取值) &&
                !std::holds_alternative<新类型化表达值>(参数.取值)) return {};
            continue;
        }
        const auto* 待求 = std::get_if<新疑问代词实例>(&参数.取值);
        if (!待求 || 待求->询问内容 != 根->编号 || 待求->类型取材步骤 || !有效(待求->待求类型概念)) return {};
        const auto& 值 = 结果.候选.front();
        if (规格->类型 == T::带单位I64) {
            const auto* I = std::get_if<统一关系带单位I64>(&值);
            if (!I || !有效(I->单位) || I->单位 != 参数.待求单位) return {};
            const auto C = 待求->待求类型概念;
            const auto 同类型数 = std::ranges::count_if(原绑定,[&](const auto& b) {
                const auto* FT = std::get_if<统一关系正式特征类型>(&b.值);
                return FT && FT->身份 == C;
            });
            if (同类型数 != 1) return {};
            参数.取值 = 新类型化表达值{C,I->单位,I->数值};
            参数.待求单位 = {};
        } else {
            if (有效(参数.待求单位)) return {};
            稳定编码 节点{};
            新指称类别 类别{};
            switch (规格->类型) {
            case T::存在:
                if (const auto* p = std::get_if<稳定编码>(&值)) 节点 = *p;
                类别 = 新指称类别::存在;
                break;
            case T::特征实例:
                if (const auto* p = std::get_if<统一关系特征实例>(&值)) 节点 = p->身份;
                类别 = 新指称类别::特征;
                break;
            case T::正式特征类型:
                if (const auto* p = std::get_if<统一关系正式特征类型>(&值)) 节点 = p->身份;
                类别 = 新指称类别::特征类型;
                break;
            case T::存在概念:
                if (const auto* p = std::get_if<统一关系存在概念>(&值)) 节点 = p->身份;
                类别 = 新指称类别::概念;
                break;
            default: return {};
            }
            if (!有效(节点)) return {};
            // 节点类别正确不等于满足原待求范围。无同次范围证据时不对外成文。
            const auto 约束 = 待求->待求类型概念;
            if (规格->类型 == T::存在 || 规格->类型 == T::特征实例) {
                auto 定义读取 = 关系概念类{}.读取关系定义(句型.关系);
                if (定义读取.状态 == S::资源失败) throw std::bad_alloc{};
                if (定义读取.状态 != S::已读取 || 定义读取.读据.empty()) return {};
                const auto 定义 = std::ranges::find(定义读取.闭包,句型.关系,&统一关系定义项::身份);
                if (定义 == 定义读取.闭包.end()) return {};
                if (规格->类型 == T::存在) {
                    if (!关系处理服务::是存在实例归类定义(*定义) ||
                        !std::ranges::any_of(原绑定,[&](const auto& b) {
                            const auto* C = std::get_if<统一关系存在概念>(&b.值);
                            return C && C->身份 == 约束;
                        })) return {};
                } else {
                    const auto* 基础 = std::get_if<统一关系基础体>(&定义->定义.体);
                    if (!基础 || 基础->选择器 != 统一关系选择器::实例正式类型 ||
                        基础->源位 != 待求位 || !std::ranges::any_of(原绑定,[&](const auto& b) {
                            const auto* FT = std::get_if<统一关系正式特征类型>(&b.值);
                            return b.逻辑位置 == 基础->目标位 && FT && FT->身份 == 约束;
                        })) return {};
                }
                节点范围读据 = std::move(定义读取.读据);
            } else if (节点 != 约束) return {};
            参数.取值 = 新绑定指称{类别,节点,{}};
        }
    }

    步骤("无唯一的同结构陈述句型");
    const auto 符合陈述 = [&](const auto& p) {
        return p.关系 == 句型.关系 && p.用途 == 新表达用途::陈述 &&
            p.待求角色位.empty() && p.对外角色组 == 原句型->对外角色组 &&
            p.输入角色位.size() == 完整.参数组.size();
    };
    if (std::ranges::count_if(登记.句型组,符合陈述) != 1) return {};
    const auto 出站句型 = std::ranges::find_if(登记.句型组,符合陈述);
    步骤("补全后角色绑定或见证");
    auto 绑定 = 绑定正式关系含义(完整,服务);
    if (绑定.状态 == S::资源失败) throw std::bad_alloc{};
    if (绑定.状态 != S::已读取 || !绑定.使用 || 绑定.使用->定义 != 句型.关系 ||
        绑定.正式读据.empty() || 绑定.使用->外参.size() != 完整.参数组.size() ||
        !std::ranges::all_of(绑定.使用->外参,取见证)) return {};
    步骤("陈述句型外参资格");
    auto 资格 = 服务.核验已登记陈述外参(句型.关系,出站句型->身份,std::move(绑定.使用->外参));
    if (资格.状态 == S::资源失败) throw std::bad_alloc{};
    if (资格.状态 != S::已读取 || !资格.使用 || 资格.正式读据.empty()) return {};

    std::map<稳定编码,基础联合节点快照> 联合;
    const auto 并入 = [&](const auto& 证据) {
        for (const auto& p : 证据) {
            const auto [位置,新] = 联合.try_emplace(p.结构.节点.编码,p);
            const auto& 旧 = 位置->second;
            if (!新 && (旧.结构.节点 != p.结构.节点 || 旧.结构.字段组 != p.结构.字段组 ||
                旧.入向字段组 != p.入向字段组 || 旧.入向外部关系组 != p.入向外部关系组 ||
                旧.出向外部关系组 != p.出向外部关系组)) return false;
        }
        return true;
    };
    步骤("合并回答保护材料时视图变化");
    if (!并入(结果.正式读据) || !并入(登记.读据) || !并入(已知.正式读据) ||
        !并入(绑定.正式读据) || !并入(资格.正式读据) || !并入(节点范围读据)) return {};
    std::vector<基础联合节点快照> 正式读据;
    正式读据.reserve(联合.size());
    for (auto& [身份,快照] : 联合) 正式读据.push_back(std::move(快照));
    using P = 基础节点组追加状态;
    步骤("回答保护材料已变化");
    const auto 核验 = 全局基础数据集.核验联合节点预期(正式读据);
    if (核验 == P::资源失败) throw std::bad_alloc{};
    if (核验 != P::已完成) return {};
    新关系实例树 陈述{{},原网.所属语言场景,{{{},新表达用途::陈述,0}},{{0,std::move(完整),{},{},{}}}};
    核验关系实例树结构(陈述);
    陈述读据 = std::move(正式读据);
    return 陈述;
}
正式模板成文结果 按正式含义模板成文并回读(const 新关系实例树& 网,
    std::span<const 正式含义模式视图> 模式组, const 正式文本角色成文& 角色成文,
    const std::function<正式含义文本解释结果(std::string_view)>& 独立解释, std::stop_token 停止) {
    return 按正式含义模板成文并回读(网,模式组,角色成文,独立解释,停止,{});
}

正式模板成文结果 按正式含义模板成文并回读(const 新关系实例树& 网,
    std::span<const 正式含义模式视图> 模式组, const 正式文本角色成文& 角色成文,
    const std::function<正式含义文本解释结果(std::string_view)>& 独立解释,
    std::stop_token 停止, std::span<const 正式成文原模式> 原模式组) {
    using S = 表达模式匹配状态;
    try {
        核验关系实例树结构(网);
        const auto 索引 = 索引含义项(网);
        const auto& 根 = 网.根.value();
        using 成文位置 = std::pair<std::int64_t,新表达用途>;
        struct 成文子句证据 final {
            稳定编码 父模式, 子模式;
            std::string 子项角色;
            std::size_t 父起点{}, 父长度{}, 子起点{}, 子长度{};
            bool operator==(const 成文子句证据&) const = default;
        };
        struct 成文候选 final {
            std::string 正文;
            稳定编码 模式{};
            std::vector<成文子句证据> 子句证据;
            bool operator==(const 成文候选&) const = default;
        };
        const auto 是子模式约束 = [](const auto& 规则) {
            return std::holds_alternative<新语法子项模式约束>(规则);
        };
        const auto 按身份找模式 = [&](稳定编码 身份) {
            return std::ranges::find_if(模式组,[&](const auto& 视图) { return 视图.模式.节点 == 身份; });
        };
        const auto 同子模式约束 = [&](const auto& 左, const auto& 右) {
            return std::ranges::count_if(左,是子模式约束) == std::ranges::count_if(右,是子模式约束)
                && std::ranges::all_of(左,[&](const auto& 规则) {
                    return !是子模式约束(规则) || std::ranges::find(右,规则) != 右.end();
                });
        };
        const auto 是同文面嵌入模式 = [](const 新语言表达模式信息& 全文,const 新语言表达模式信息& 子句) {
            const auto& 原 = 全文.定义;
            const auto& 嵌入 = 子句.定义;
            if (全文.语言节点 != 子句.语言节点 || 原.组成项组.size() != 嵌入.组成项组.size() + 1
                || 全文.固定词条节点组.size() != 子句.固定词条节点组.size() + 1) return false;
            const auto& 句止 = 原.组成项组.back();
            // 全文/子句资格由正式模式视图声明。这里只比较固定尾项和其余等同结构，不认某语种的字面。
            return 句止.种类 == 表达组成::固定词面 && !句止.词面.empty()
                && 有效(全文.固定词条节点组.back())
                && std::ranges::equal(std::span{原.组成项组}.first(嵌入.组成项组.size()),嵌入.组成项组)
                && std::ranges::equal(std::span{全文.固定词条节点组}.first(子句.固定词条节点组.size()),子句.固定词条节点组)
                && 原.槽位表 == 嵌入.槽位表 && 原.映射组 == 嵌入.映射组
                && 原.适用语法编号组 == 嵌入.适用语法编号组 && 原.修饰槽标识组 == 嵌入.修饰槽标识组
                && 原.实现知识节点 == 嵌入.实现知识节点 && 原.知识角色映射组 == 嵌入.知识角色映射组
                && 全文.可执行语法 == 子句.可执行语法;
        };
        // 只缓存同一模式、内容位置和角色的取材。逐槽交付一个组合，不保存子树的文面笛卡尔积。
        std::map<std::tuple<成文位置,稳定编码,std::string>,std::optional<std::string>> 已取文面;
        using 接收候选 = std::function<bool(const 成文候选&)>;
        const auto 展开 = [&](const auto& 自身, 成文位置 位置, std::set<成文位置> 路径,
            std::optional<稳定编码> 指定模式, bool 可用因果父槽, const 接收候选& 交付) -> bool {
            if (停止.stop_requested() || !路径.insert(位置).second) return false;
            std::vector<const 正式含义模式视图*> 顺序;
            顺序.reserve(模式组.size());
            for (const auto& 正式 : 模式组) 顺序.push_back(&正式);
            const auto 保存 = std::ranges::find(原模式组,位置.first,&正式成文原模式::内容项编号);
            if (保存 != 原模式组.end()) {
                const auto 原 = 按身份找模式(保存->模式);
                if (原 != 模式组.end()) {
                    const bool 有子模式约束 = std::ranges::any_of(原->模式.可执行语法,是子模式约束);
                    const auto 可嵌入原项 = [&](const auto* 候选) {
                        return 位置.first != 根.内容引用 && 原->仅全文 && 候选->仅子句
                            && 候选->模式.语言节点 == 原->模式.语言节点
                            && 候选->模式.结构概念节点 == 原->模式.结构概念节点;
                    };
                    const auto 原文面末尾 = std::stable_partition(顺序.begin(),顺序.end(),[&](const auto* 候选) {
                        return 候选->模式.节点 == 原->模式.节点
                            || (可嵌入原项(候选) && 是同文面嵌入模式(原->模式,候选->模式));
                    });
                    if (有子模式约束) {
                        std::stable_partition(原文面末尾,顺序.end(),[&](const auto* 候选) {
                            return 可嵌入原项(候选)
                                && 同子模式约束(原->模式.可执行语法,候选->模式.可执行语法);
                        });
                    }
                }
            }
            for (const auto* 视图 : 顺序) {
                const auto& 正式 = *视图;
                if (停止.stop_requested()) break;
                if ((指定模式 && 正式.模式.节点 != *指定模式) || (!可用因果父槽 && 正式.仅因果父槽)) continue;
                if (位置.first == 根.内容引用 ? 正式.仅子句 : 正式.仅全文) continue;
                if (正式.模板.根.value().表达用途 != 位置.second) continue;
                const auto 查询槽 = 读特征取值查询槽(正式);
                const auto 投影 = 投影正式模板(正式,索引,位置.first,查询槽);
                if (!投影) continue;
                const auto& 语法组 = 正式.模式.可执行语法;
                const bool 核子模式 = std::ranges::any_of(语法组,是子模式约束);
                const auto 核子项条件 = [&](std::span<const 新语法子项绑定> 子项绑定) {
                    using 判定 = 新语法子项条件判定;
                    const auto 条件 = 判定正式语法子项条件(语法组,子项绑定);
                    if (条件 == 判定::技术失败)
                        throw std::logic_error("formal grammar subtree condition is invalid");
                    return 条件 == 判定::成立;
                };
                if (!核子模式 && 有子项语法条件(正式.模式)) {
                    std::vector<新语法子项绑定> 子项绑定;
                    子项绑定.reserve(投影->子项.size());
                    for (const auto& [角色,编号] : 投影->子项)
                        子项绑定.push_back({角色,网,编号});
                    if (!核子项条件(子项绑定)) continue;
                }
                std::map<std::string,成文候选,std::less<>> 材料组;
                std::map<std::string,std::string,std::less<>> 首个子句槽;
                const auto 合成 = [&]() -> bool {
                    表达槽取材 槽;
                    for (const auto& [名称,文本] : 材料组) 槽.emplace(名称,文本.正文);
                    if (核子模式) {
                        std::vector<新语法子项绑定> 子项绑定;
                        子项绑定.reserve(投影->子项.size());
                        for (const auto& [角色,编号] : 投影->子项) {
                            const auto 槽位 = 首个子句槽.find(角色);
                            if (槽位 == 首个子句槽.end()) continue;
                            const auto 材料 = 材料组.find(槽位->second);
                            if (材料 == 材料组.end()) continue;
                            子项绑定.push_back({角色,网,编号,材料->second.模式});
                        }
                        if (!核子项条件(子项绑定)) return false;
                    }
                    std::vector<表达槽出现> 出现组;
                    auto 正文 = 成文正式模式文面(正式.模式,槽,&出现组);
                    if (!正文) return false;
                    成文候选 值{std::move(*正文),正式.模式.节点,{}};
                    for (const auto& 出现 : 出现组) {
                        const auto& 字母 = 正式.模式.定义.组成项组.at(出现.模式项).槽位字母;
                        const auto& 文本 = 材料组.at(字母);
                        for (auto 证据 : 文本.子句证据) {
                            证据.父起点 += 出现.字节起点;
                            证据.子起点 += 出现.字节起点;
                            值.子句证据.push_back(std::move(证据));
                        }
                        if (!核子模式) continue;
                        const auto 映射 = std::ranges::find(正式.模式.定义.映射组,字母,
                            &新语言槽位含义映射::槽位字母);
                        if (映射 == 正式.模式.定义.映射组.end()) continue;
                        for (const auto& 规则 : 语法组) {
                            const auto* 模式 = std::get_if<新语法子项模式约束>(&规则);
                            if (模式 && 模式->子项角色 == 映射->含义角色局部编号)
                                值.子句证据.push_back({值.模式,文本.模式,模式->子项角色,
                                    0,值.正文.size(),出现.字节起点,出现.字节长度});
                        }
                    }
                    return 交付(值);
                };
                const auto& 定义 = 正式.模式.定义;
                const auto 填槽 = [&](const auto& 继续, std::size_t 序) -> bool {
                    if (停止.stop_requested()) return false;
                    if (序 == 定义.映射组.size()) return 合成();
                    const auto& 映射 = 定义.映射组[序];
                    const auto& 角色 = 映射.含义角色局部编号;
                    const auto& 字母 = 映射.槽位字母;
                    const auto 槽 = std::ranges::find(定义.槽位表,字母,&新语言表达模式槽位::字母);
                    if (槽 == 定义.槽位表.end()) throw std::logic_error("formal generation slot missing");
                    const auto 绑定 = [&](const 成文候选& 文本) {
                        const auto [项,新增] = 材料组.emplace(字母,文本);
                        if (!新增 && 项->second != 文本) return false;
                        const bool 完毕 = 继续(继续,序+1);
                        if (新增) 材料组.erase(项);
                        return 完毕;
                    };
                    if (const auto 子 = 投影->子项.find(角色); 子 != 投影->子项.end()) {
                        // 重复出现的子项沿用同一选择；不同位置的同指角色仍各自保存原文范围。
                        const auto [首,首次] = 首个子句槽.try_emplace(角色,字母);
                        if (!首次) return 绑定(材料组.at(首->second));
                        std::optional<稳定编码> 子模式;
                        for (const auto& 规则 : 语法组) {
                            const auto* 限定 = std::get_if<新语法子项模式约束>(&规则);
                            if (!限定 || 限定->子项角色 != 角色) continue;
                            if (子模式 && *子模式 != 限定->子句模式) {
                                首个子句槽.erase(首);
                                return false;
                            }
                            子模式 = 限定->子句模式;
                        }
                        const auto* 算子 = std::get_if<新内容算子>(&索引.at(子->second)->内容);
                        const auto 用途 = 算子 && 算子->态度种类 == 新态度种类::询问
                            ? 新表达用途::疑问 : 新表达用途::陈述;
                        const bool 完毕 = 自身(自身,{子->second,用途},路径,子模式,是普通因果父模板(正式.模板),绑定);
                        首个子句槽.erase(首);
                        return 完毕;
                    }
                    const auto 材料 = 投影->材料.find(角色);
                    if (材料 == 投影->材料.end()) return 槽->可选 && 继续(继续,序+1);
                    const auto 声明 = std::ranges::find(正式.角色组,映射.含义角色局部编号,
                        &新语言结构含义角色::局部编号);
                    if (声明 == 正式.角色组.end()) throw std::logic_error("formal generation slot role missing");
                    const auto& 组成项组 = 正式.模式.定义.组成项组;
                    const auto 约束词 = std::ranges::find_if(组成项组,[&](const auto& 项) {
                        return 项.种类 == 表达组成::词条约束槽位 && 项.槽位字母 == 映射.槽位字母;
                    });
                    if (约束词 != 组成项组.end()) {
                        const auto* 指称 = std::get_if<新表达指称>(&材料->second);
                        if (声明->种类 == 新语言知识角色种类::查询变量
                            && 指称 && std::holds_alternative<新疑问代词实例>(*指称))
                            return 绑定(成文候选{约束词->词面});
                        return false;
                    }
                    const auto [取文,首次] = 已取文面.try_emplace(std::tuple{位置,正式.模式.节点,角色});
                    if (首次) 取文->second = 角色成文(*声明,材料->second);
                    return 取文->second && 绑定(成文候选{*取文->second});
                };
                if (填槽(填槽,0)) return true;
            }
            return false;
        };
        const auto 核成文子句证据 = [&](const 成文候选& 候选,const 正式含义文本候选& 独读) {
            if (候选.子句证据.empty()) return true;
            const auto 标量 = 取字节对应标量(候选.正文);
            const auto 区间 = [&](std::size_t 起点,std::size_t 长度) {
                const auto 起 = 标量.at(起点);
                return 新含义原文范围{起,标量.at(起点+长度)-起};
            };
            const auto 实际索引 = 索引含义项(独读.关系实例树);
            const auto 实际根 = 独读.关系实例树.根.value().内容引用;
            for (const auto& 证据 : 候选.子句证据) {
                const auto 父范围 = 区间(证据.父起点,证据.父长度);
                const auto 子范围 = 区间(证据.子起点,证据.子长度);
                const 新关系出现* 父 = nullptr;
                if (证据.父起点 == 0 && 证据.父长度 == 候选.正文.size()) {
                    if (独读.模式 != 证据.父模式) return false;
                    父 = 实际索引.at(实际根);
                } else {
                    for (const auto& 项 : 独读.关系实例树.内容项组) {
                        if (项.所用知识组 != std::vector{证据.父模式}
                            || std::ranges::find(项.原文范围组,父范围) == 项.原文范围组.end()) continue;
                        if (父) return false;
                        父 = &项;
                    }
                }
                const auto 父视图 = 按身份找模式(证据.父模式);
                if (!父 || 父视图 == 模式组.end()) return false;
                const auto 父投影 = 投影正式模板(*父视图,实际索引,父->编号);
                if (!父投影) return false;
                const auto 子定位 = 父投影->子项.find(证据.子项角色);
                if (子定位 == 父投影->子项.end()) return false;
                const auto* 子 = 实际索引.at(子定位->second);
                // 同一子项可以按正式槽映射有多次独立出现；逐次核验精确标量范围，而不是只认末次。
                if (子->所用知识组 != std::vector{证据.子模式}
                    || std::ranges::find(子->原文范围组,子范围) == 子->原文范围组.end()) return false;
            }
            return true;
        };
        正式模板成文结果 结果{S::含义未支持};
        展开(展开,{根.内容引用,根.表达用途},{},{},true,[&](const 成文候选& 候选) {
            if (停止.stop_requested()) return true;
            // 只将实际正文交给独立解释。唯一性仍由该次完整解释及正式证据核验决定。
            auto 回读 = 独立解释(候选.正文);
            if (回读.状态 == S::停止 || 回读.状态 == S::额度不足 || 回读.状态 == S::前提变化) {
                结果.状态 = 回读.状态;
                return true;
            }
            if (回读.状态 != S::已完成 || 回读.候选组.size() != 1) return false;
            auto& 唯一 = 回读.候选组.front();
            if (!正式含义语义等价(网,唯一.关系实例树) || !核成文子句证据(候选,唯一)) return false;
            结果 = {S::已完成,候选.正文,std::move(唯一)};
            return true;
        });
        if (停止.stop_requested()) return {S::停止};
        return 结果;
    } catch (const std::bad_alloc&) {
        return {S::额度不足};
    } catch (const std::length_error&) {
        return {S::额度不足};
    }
}

namespace {
// 招呼（CONV-EXPR-TEXT §3.5）：无条件、无取材；模板顶层招呼单元的种类与请求种类相同即成立。
// 同一种类多条成立返回多规则待选：选用哪种说法属于自我意识，本函数不选。
新表达结构组织结果 组织招呼(const 正式表达需求& 请求,const 正式表达招呼& g,const 新_语言类& 语言) {
    using S=新表达结构组织状态;
    const auto 失败=[](S s){新表达结构组织结果 r;r.状态=s;return r;};
    if(请求.表达用途!=新表达用途::招呼)return 失败(S::范围未支持);
    const auto 候选=语言.查询适用表达组织知识({新表达用途::招呼,1});
    std::vector<const 新表达组织知识信息*> 成立;
    for(const auto& k:候选.候选组){
        const auto& 网=k.定义.句型展开;
        if(网.根.has_value()==false)throw std::logic_error("招呼组织知识模板顶层不唯一");
        const auto 根=std::find_if(网.内容项组.begin(),网.内容项组.end(),[&](const auto& i){return i.编号==网.根.value().内容引用;});
        if(根==网.内容项组.end())throw std::logic_error("招呼组织知识模板根项缺失");
        const auto* u=std::get_if<新招呼含义单元>(&根->内容);
        if(!u)throw std::logic_error("招呼组织知识模板根项不是招呼单元");
        if(u->种类==g.种类)成立.push_back(&k);
    }
    if(成立.size()>1)return 失败(S::多规则待选);
    if(成立.empty())return 失败(S::缺组织知识);
    新表达结构组织结果 out;
    out.关系实例树=成立.front()->定义.句型展开;
    核验关系实例树结构(out.关系实例树);
    out.完整保护=候选.完整保护;
    std::vector<稳定编码> ids;for(const auto& v:out.完整保护)ids.push_back(v.结构.节点.编码);
    if(!ids.empty()){
        const auto fresh=全局基础数据集.查询节点组完整结构(ids);
        if(fresh.状态!=基础结构操作状态::已完成)throw std::logic_error("招呼组织材料完整复读工程失败");
        for(std::size_t i=0;i<fresh.节点组.size();++i){
            const auto& v=fresh.节点组[i];
            const auto o=std::find_if(out.完整保护.begin(),out.完整保护.end(),[&](const auto& x){return x.结构.节点.编码==v.查询节点;});
            if(!v.快照||o==out.完整保护.end()||!(v.快照->结构.节点==o->结构.节点&&v.快照->结构.字段组==o->结构.字段组
                &&v.快照->入向字段组==o->入向字段组&&v.快照->入向外部关系组==o->入向外部关系组&&v.快照->出向外部关系组==o->出向外部关系组))
                return 失败(S::前提已变化);
        }
    }
    out.状态=S::已组织;out.所用组织知识节点=成立.front()->节点;return out;
}
新语言分界调用结果<新认知表达组织信息> 组织未理解表达(
    稳定编码 自我, const 新接收认知来源键& 来源, const 新原始语言材料引用& 材料,
    const 新_语言类& 语言, const 新_自然语言世界树类& 世界,
    const 新语言分界消息读取接口& 消息读取, const 新_特征值类& 值服务) {
    using S = 新语言分界工程状态;
    using R = 新接收指代调用状态;
    using P = 基础节点组追加状态;
    using J = 语言场景基础输入状态;
    const auto 解释 = 语言.读取接收语言解释(来源, 世界, 消息读取);
    if (解释.状态 == S::未找到) return {S::材料未就绪};
    if (解释.状态 != S::已完成) return {解释.状态};
    if (!解释.信息) throw std::logic_error("cognition source lacks published interpretation");
    const auto& 解释证据 = *解释.信息;
    if (解释证据.篇章采用 || 解释证据.内容.含义候选 || 解释证据.内容.句段组.size() != 1)
        return {S::材料未就绪};
    const auto 句 = 语言.读取接收语言解释句段来源(解释证据.解释定义节点,
        来源.原文起点, 来源.原文终点, 世界, 消息读取);
    if (句.状态 != S::已完成) return {句.状态};
    if (!句.信息 || 句.信息->前置来源.来源 != 来源
        || 句.信息->记录节点 != 解释证据.记录节点
        || 句.信息->句段 != 解释证据.内容.句段组.front()) return {S::前提已变化};
    const auto& 证据 = *句.信息;
    switch (证据.句段.状态) {
    case J::未知词: case J::缺名称: case J::缺规则: break;
    case J::概念多义待解: case J::多规则待解: case J::构式多义待解:
        return {S::材料未就绪};
    case J::额度不足: return {S::资源失败};
    case J::读取漂移: return {S::前提已变化};
    case J::场景建立未完成: case J::实例建立未完成: case J::写后读回未完成:
    case J::引用不可读: case J::内部不一致: case J::工程未完成:
        throw std::logic_error("cognition cannot use failed interpretation as a result");
    default: return {S::材料未就绪};
    }
    if (证据.句段.关系观察 && 证据.句段.关系观察->读取未完成)
        return {S::材料未就绪};
    const auto 原文 = 语言.读取认知原始语言材料(材料, 证据.来源场景, 世界, 消息读取, 值服务);
    if (原文.状态 != S::已完成) return {原文.状态};
    if (!原文.信息 || 原文.信息->范围.定位.前置来源节点 != 证据.前置来源.节点
        || 原文.信息->范围.定位.起始标量 != 来源.原文起点
        || 原文.信息->范围.定位.结束标量 != 来源.原文终点
        || 原文.信息->范围UTF8原文 != 证据.固定UTF8句段) return {S::前提已变化};
    const auto 角色 = 语言.读取正式消息角色(来源.接收消息节点, 新外设消息方向::接收);
    if (角色.状态 == R::资源失败) return {S::资源失败};
    if (角色.状态 == R::前提已变化 || 角色.状态 == R::引用失效) return {S::前提已变化};
    if (角色.状态 == R::结构不一致) throw std::logic_error("cognition original roles invalid");
    if (角色.状态 != R::已完成 || !角色.信息 || !角色.信息->事实)
        return {S::材料未就绪};
    if (角色.信息->受话者 != 自我 || !角色.信息->说话者
        || 角色.信息->消息.正文材料节点 != 证据.前置来源.固定文本材料)
        return {S::输入拒绝};
    const auto 核验 = 全局基础数据集.核验只读预期(角色.信息->证据预期);
    if (核验 == P::资源失败) return {S::资源失败};
    if (核验 == P::预期不符 || 核验 == P::节点不存在) return {S::前提已变化};
    if (核验 != P::已完成) throw std::logic_error("cognition role evidence invalid");

    auto 网=按正式态度取材(语言,证据.来源场景,自我,新态度种类::理解,true,
        {新语言知识角色类别::子含义,材料});
    if (!网.信息) return {网.状态};
    return {S::已完成, 新认知表达组织信息{std::move(*网.信息), 来源.接收消息节点,
        证据.解释定义节点, 原文.信息->范围.定位.语言节点, 证据.固定UTF8句段}};
}
} // namespace

新语言分界调用结果<新认知表达组织信息> 组织实际认知表达(稳定编码 自我,
    const 新接收认知来源键& 来源, const std::optional<新原始语言材料引用>& 原材料, const 新_语言类& 语言,
    const 新_自然语言世界树类& 世界, const 新语言分界消息读取接口& 消息读取, const 新_特征值类& 值服务) {
    using S = 新语言分界工程状态;
    using U = 新语言含义采用状态;
    using R = 新接收指代调用状态;
    using A = 基础节点组追加状态;
    if (!有效(自我) || (原材料 && !有效(原材料->范围节点))) return {};
    try {
        auto 已理解 = 语言.读取正式接收统一含义(来源);
        switch (已理解.状态) {
        case U::已采用: break;
        case U::未找到:
            if (原材料) return 组织未理解表达(自我, 来源, *原材料, 语言, 世界, 消息读取, 值服务);
            return {S::材料未就绪};
        case U::输入拒绝: return {S::输入拒绝};
        case U::资源失败: return {S::资源失败};
        case U::前提已变化: return {S::前提已变化};
        default: throw std::logic_error("cognition adopted meaning read did not complete");
        }
        if (!已理解.信息 || 已理解.信息->来源 != 来源 || !已理解.信息->网.所属语言场景
            || 已理解.信息->网.身份 != 已理解.信息->节点)
            throw std::logic_error("cognition adopted meaning does not belong to the incoming source");
        auto& 内容 = *已理解.信息;
        if (内容.受话者 != 自我) return {S::输入拒绝};

        // 已理解的整条来话可从采用所指的正式接收正文读取。分界范围存在时同时核对其精确绑定。
        auto 原文 = 语言.读取前置来源(来源, 消息读取);
        if (原文.状态 != S::已完成) return {原文.状态};
        if (!原文.信息 || 原文.信息->来源 != 来源 || 原文.信息->固定文本材料 != 内容.原文材料)
            return {S::前提已变化};
        if (原材料) {
            const auto 范围读 = 语言.读取认知原始语言材料(
                *原材料, *内容.网.所属语言场景, 世界, 消息读取, 值服务);
            if (范围读.状态 != S::已完成) return {范围读.状态};
            if (!范围读.信息) throw std::logic_error("cognition raw read succeeded without material");
            const auto& 范围 = 范围读.信息->范围.定位;
            if (范围.前置来源节点 != 原文.信息->节点 || 范围.语言节点 != 内容.语言
                || 范围.起始标量 != 来源.原文起点 || 范围.结束标量 != 来源.原文终点
                || 范围读.信息->固定正文材料 != 内容.原文材料
                || 范围读.信息->范围UTF8原文 != 原文.信息->固定UTF8原文)
                return {S::输入拒绝};
        }

        const auto 角色 = 语言.读取正式消息角色(来源.接收消息节点, 新外设消息方向::接收);
        switch (角色.状态) {
        case R::已完成: break;
        case R::输入拒绝: return {S::输入拒绝};
        case R::前提已变化: case R::引用失效: return {S::前提已变化};
        case R::资源失败: return {S::资源失败};
        case R::未找到: case R::材料未就绪: case R::目标保护未装配: return {S::材料未就绪};
        default: throw std::logic_error("cognition message role read failed");
        }
        if (!角色.信息) throw std::logic_error("cognition message role has no evidence");
        const auto& 正式 = *角色.信息;
        if (!正式.事实 || !正式.受话者 || !正式.说话者) return {S::材料未就绪};
        if (正式.受话者 != 自我 || 正式.说话者 != 内容.说话者
            || 正式.消息.正文材料节点 != 内容.原文材料
            || 正式.消息.UTF8正文 != 原文.信息->固定UTF8原文)
            return {S::前提已变化};

        // 正式网及原消息角色均为源记录。复核成功才把已形成的内容包入自我态度。
        const auto 核解释 = 全局基础数据集.核验联合节点预期(已理解.完整保护);
        const auto 核角色 = 全局基础数据集.核验只读预期(正式.证据预期);
        const auto 转状态 = [](A 核验) -> S {
            switch (核验) {
            case A::已完成: return S::已完成;
            case A::预期不符: case A::节点不存在: return S::前提已变化;
            case A::资源失败: return S::资源失败;
            default: throw std::logic_error("cognition source evidence invalid");
            }
        };
        const auto 解释状态 = 转状态(核解释);
        const auto 角色状态 = 转状态(核角色);
        if (解释状态 == S::资源失败 || 角色状态 == S::资源失败) return {S::资源失败};
        if (解释状态 != S::已完成 || 角色状态 != S::已完成) return {S::前提已变化};

        auto 网=按正式态度取材(语言,*内容.网.所属语言场景,自我,新态度种类::理解,false,
            {新语言知识角色类别::子含义,std::cref(内容.网)});
        if (!网.信息) return {网.状态};
        return {S::已完成, 新认知表达组织信息{std::move(*网.信息), 来源.接收消息节点, 内容.节点, 内容.语言,
            std::move(原文.信息->固定UTF8原文)}};
    } catch (const std::bad_alloc&) {
        return {S::资源失败};
    } catch (const std::length_error&) {
        return {S::资源失败};
    }
}

namespace {
// 原需求字段的通用合法范围和两个正式分支分别读取。结构成员证明只供组织与采用核验。
新表达结构组织状态 核对需求目标形式范围(稳定编码 字段,稳定编码 根域,
    const 概念_存在类& 存在概念,const 概念_特征类& 特征概念,
    std::map<稳定编码,基础联合节点快照>& 保护) {
    using S = 新表达结构组织状态;
    using F = 特征概念规则状态;
    using C = 正式结构操作状态;
    using R = 正式结构有效内容读取状态;
    const auto 并保护 = [&](const auto& 组) {
        for (const auto& 新 : 组) {
            const auto [位置,新增]=保护.try_emplace(新.结构.节点.编码,新);
            const auto& 旧=位置->second;
            if (!新增 && (旧.结构.节点!=新.结构.节点 || 旧.结构.字段组!=新.结构.字段组 || 旧.入向外部关系组!=新.入向外部关系组
                || 旧.出向外部关系组!=新.出向外部关系组 || 旧.入向字段组!=新.入向字段组)) return false;
        }
        return true;
    };
    const auto 形式 = 特征概念.读取先天特征类型槽(先天特征类型槽::需求目标形式);
    if (形式.状态==F::资源失败) throw std::bad_alloc{};
    if (形式.状态==F::前提已变化) return S::前提已变化;
    if (形式.状态!=F::已完成 || !形式.类型根) return S::缺材;
    if (*形式.类型根!=字段) return S::已组织;
    if (形式.完整保护组.empty() || !并保护(形式.完整保护组)) return S::前提已变化;

    const auto 先天 = 存在概念.读取先天需求任务方法概念();
    if (先天.状态==C::前提已变化) return S::前提已变化;
    if (先天.状态==C::依赖未就绪 || 先天.状态==C::未找到) return S::缺材;
    if (先天.状态!=C::已读取 || !先天.信息)
        throw std::logic_error("demand form branch registration could not be read");

    const auto 读范围 = [&](稳定编码 域,std::vector<std::int64_t>& 成员) {
        const auto 定义=存在概念.读取正式结构概念保护(域);
        if (定义.状态==C::前提已变化) return S::前提已变化;
        if (定义.状态==C::未找到 || 定义.状态==C::依赖未就绪) return S::缺材;
        if (定义.状态!=C::已读取 || !定义.信息)
            throw std::logic_error("demand form range could not be read");
        const auto* 枚举=std::get_if<基础范围概念定义>(&定义.信息->定义);
        if (!枚举 || 枚举->原语!=基础概念原语::I64有限枚举) return S::范围未支持;
        if (定义.完整保护组.empty() || !并保护(定义.完整保护组)) return S::前提已变化;
        成员=枚举->整数参数;
        std::ranges::sort(成员);
        return S::已组织;
    };
    std::vector<std::int64_t> 全部;
    const auto 根状态=读范围(根域,全部);
    if (根状态!=S::已组织) return 根状态;

    // 20261023_DEMAND-TARGET-CONCEPT-PROVIDER：正式登记槽 204、205 分别定位两支。
    constexpr std::array 分支组{
        std::pair{204u,新需求目标形式::值},
        std::pair{205u,新需求目标形式::变化方向}};
    const auto& 已登记=先天.信息->子类与支持定义;
    std::vector<std::int64_t> 已核选项;
    for (const auto& [登记槽,预期形式] : 分支组) {
        const auto 分支=std::ranges::find(已登记,登记槽,&std::pair<std::uint32_t,稳定编码>::first);
        if (分支==已登记.end()) return S::缺材;
        if (std::ranges::count(已登记,登记槽,&std::pair<std::uint32_t,稳定编码>::first)!=1)
            throw std::logic_error("duplicate demand form branch");
        const auto 结构=存在概念.读取正式结构有效内容保护(分支->second);
        if (结构.状态==R::资源失败) throw std::bad_alloc{};
        if (结构.状态==R::前提已变化) return S::前提已变化;
        if (结构.状态==R::未找到 || 结构.状态==R::依赖未就绪) return S::缺材;
        if (结构.状态!=R::已读取 || !结构.信息) return S::范围未支持;
        if (结构.完整保护组.empty() || !并保护(结构.完整保护组)) return S::前提已变化;
        const auto& 内容=结构.信息->内容项组;
        const auto 形态=std::ranges::find(内容,字段,&正式结构有效内容项::特征类型);
        if (形态==内容.end() || !形态->读取路径.empty()
            || std::ranges::count(内容,字段,&正式结构有效内容项::特征类型)!=1) return S::范围未支持;
        std::vector<std::int64_t> 成员;
        const auto 状态=读范围(形态->内容概念,成员);
        if (状态!=S::已组织) return 状态;
        if (成员.size()!=1 || 成员.front()!=static_cast<std::int64_t>(预期形式)) return S::范围未支持;
        已核选项.push_back(成员.front());
    }
    std::ranges::sort(已核选项);
    return 全部==已核选项 ? S::已组织 : S::范围未支持;
}
} // namespace

新表达结构组织结果 组织交往结构(const 正式表达需求& 请求,const 新_语言类& 语言) {
    return 组织招呼(请求,std::get<正式表达招呼>(请求.表达对象),语言);
}

新表达结构组织结果 组织具体表达结构(const 正式表达需求& 请求,const 新_语言类& 语言,
    const 正式信息参数读取接口& 读取,const 概念_存在类& 存在概念,const 概念_特征类& 特征概念) {
    using S=新表达结构组织状态;新表达结构组织结果 out;
    const auto 失败=[&](S s){新表达结构组织结果 r;r.状态=s;return r;};
    if(const auto* g=std::get_if<正式表达招呼>(&请求.表达对象))return 组织招呼(请求,*g,语言);
    if (const auto* r=std::get_if<正式表达外部服务结果>(&请求.表达对象)) {
        if (请求.表达用途!=新表达用途::陈述 || !有效(r->原需求) || !有效(r->需求范围概念)
            || 请求.说话者.类别!=新指称类别::存在 || !有效(请求.说话者.节点)) return 失败(S::缺材);
        auto 知识=语言.查询适用表达组织知识({请求.表达用途,7});
        if (知识.候选组.empty()) return 失败(S::缺组织知识);
        if (知识.候选组.size()!=1) return 失败(S::多规则待选);
        const auto& k=知识.候选组.front();
        out.关系实例树=k.定义.句型展开;
        for (auto& 角色:out.关系实例树.内容项组.front().角色映射) {
            const auto 绑定=std::get<新规则角色变量>(角色.指称).角色;
            if (绑定==新组织绑定角色::说话者) 角色.指称=请求.说话者;
            else if (绑定==新组织绑定角色::需求D)
                角色.指称=新绑定指称{新指称类别::正式信息,r->原需求,r->需求范围概念};
            else throw std::logic_error("unsupported notice role");
        }
        核验关系实例树结构(out.关系实例树);
        out.所用组织知识节点=k.节点;
        out.完整保护=std::move(知识.完整保护);
        out.状态=S::已组织;
        return out;
    }
    const auto* d=std::get_if<正式表达信息字段>(&请求.表达对象);
    if(!d || d->定位.正式内容路径.size()!=1)return 失败(S::范围未支持);
    const auto 字段=d->定位.正式内容路径.front();
    const bool 通用=d->角色==正式表达字段角色::普通字段;
    const bool 目标栏=d->角色==正式表达字段角色::目标栏;
    std::optional<稳定编码> 问题主体;
    if(!有效(d->定位.信息节点)||!有效(字段)||!有效(d->范围概念))return 失败(S::缺材);
    const auto 候选=语言.查询适用表达组织知识({请求.表达用途,通用 ? 3 : 目标栏 ? 2 : 0});
    std::map<稳定编码,基础联合节点快照> 保护;
    const auto 并保护=[&](const auto& 组) {
        for(const auto& 项:组)保护.insert_or_assign(项.结构.节点.编码,项);
    };
    并保护(候选.完整保护);
    std::optional<正式信息参数读取结果> 材料;
    const auto 取正式信息=[&]()->S {
        if(!材料)材料=读取.读取正式信息参数保护(d->定位.信息节点,d->范围概念);
        if(材料->状态==正式信息参数读取状态::前提已变化)return S::前提已变化;
        if(材料->状态==正式信息参数读取状态::范围未支持)return S::范围未支持;
        if(材料->状态==正式信息参数读取状态::依赖未就绪||材料->状态==正式信息参数读取状态::信息不存在)
            return S::缺材;
        if(材料->状态==正式信息参数读取状态::资源失败)throw std::bad_alloc{};
        if(材料->状态!=正式信息参数读取状态::已读取||!材料->信息)
            throw std::logic_error("表达组织正式信息读取未完成");
        if(材料->信息->信息节点!=d->定位.信息节点||材料->信息->类别概念!=d->范围概念)
            throw std::logic_error("表达组织正式信息身份不一致");
        并保护(材料->完整保护组);
        return S::已组织;
    };
    if (目标栏) {
        const auto 状态=取正式信息();
        if(状态!=S::已组织)return 失败(状态);
        const auto 角色=特征概念.读取先天特征类型槽(先天特征类型槽::需求主体);
        if(!角色.类型根)return 失败(S::缺材);
        const auto& 组=材料->信息->直接内容组;
        const auto 项=std::ranges::find(组,*角色.类型根,&正式直接内容项::特征类型);
        if(项==组.end() || 项->内容.状态!=正式内容值状态::已知 || !项->内容.值)
            return 失败(S::缺材);
        if(const auto* E=std::get_if<稳定编码>(&*项->内容.值)) 问题主体=*E;
        if(!问题主体)return 失败(S::缺材);
    }
    std::vector<const 新表达组织知识信息*> 成立;
    bool 未知=false,不成立=false;
    for(const auto& k:候选.候选组){
        if(k.定义.关系字段)continue;
        bool 条件成立=true;
        // 完整求值每项，不用AND短路掩盖工程故障或未覆盖范围。
        for(auto 条件:k.定义.适用条件组){
            if(条件!=(通用 ? 新组织取材算子::正式字段内容状态 : 新组织取材算子::需求字段内容状态))
                throw std::logic_error("未登记组织条件算子");
            const auto s=取正式信息();
            if(s==S::前提已变化||s==S::缺材)return 失败(s);
            if(s==S::范围未支持){未知=true;条件成立=false;continue;}
            const auto& 组=材料->信息->直接内容组;
            const 正式内容值* 当前字段=nullptr;
            for(const auto& 项:组)if(项.特征类型==字段){
                if(当前字段)throw std::logic_error("表达组织正式字段重复");
                当前字段=&项.内容;
            }
            if(!当前字段){未知=true;条件成立=false;continue;}
            switch(当前字段->状态){
            case 正式内容值状态::当前未知:break;
            case 正式内容值状态::已知:
            case 正式内容值状态::不适用:条件成立=false;不成立=true;break;
            default:throw std::logic_error("组织条件字段状态未定义");
            }
        }
        if(条件成立)成立.push_back(&k);
    }
    if(未知)return 失败(S::范围未支持);
    if(成立.size()>1)return 失败(S::多规则待选);
    if(成立.empty())return 失败(不成立 ? S::条件不成立 : S::缺组织知识);
    const auto& k=*成立.front();
    std::map<新组织绑定角色,新绑定指称> 角色{
        {新组织绑定角色::说话者,请求.说话者},{新组织绑定角色::受话者,请求.受话者}};
    std::map<std::int64_t,新绑定指称> 步骤值;
    for(const auto& t:k.定义.取材步骤组){
        新绑定指称 v;
        if(t.算子==新组织取材算子::绑定角色){
            switch(t.输出角色){
            case 新组织绑定角色::需求D:v={新指称类别::需求,d->定位.信息节点,d->范围概念};break;
            case 新组织绑定角色::正式信息:v={新指称类别::正式信息,d->定位.信息节点,d->范围概念};break;
            case 新组织绑定角色::字段特征类型:v={新指称类别::特征类型,字段,字段};break;
            case 新组织绑定角色::说话者:v=请求.说话者;break;
            case 新组织绑定角色::受话者:v=请求.受话者;break;
            case 新组织绑定角色::问题主体:
                if(!问题主体)return 失败(S::范围未支持);
                v={新指称类别::存在,*问题主体,{}};break;
            default:throw std::logic_error("绑定角色算子签名不合法");
            }
        } else if(t.算子==新组织取材算子::存在根概念){
            const auto r=存在概念.读取存在根概念保护();
            if(r.状态==正式概念读取状态::前提已变化)return 失败(S::前提已变化);
            if(r.状态==正式概念读取状态::依赖未就绪)return 失败(S::缺材);
            if(r.状态!=正式概念读取状态::已读取||!r.信息)return 失败(S::范围未支持);
            并保护(r.完整保护组);
            v={新指称类别::概念,r.信息->节点,r.信息->节点};
        } else if(t.算子==新组织取材算子::需求字段值域概念||t.算子==新组织取材算子::正式字段值域概念){
            const auto s=取正式信息();if(s!=S::已组织)return 失败(s);
            const auto r=读取正式字段询问范围(*材料,字段,存在概念,特征概念);
            if(r.状态==结构项概念保护状态::前提已变化)return 失败(S::前提已变化);
            if(r.状态==结构项概念保护状态::依赖未就绪)return 失败(S::缺材);
            if(r.状态==结构项概念保护状态::未取得正式概念证明||r.状态==结构项概念保护状态::输入拒绝)return 失败(S::范围未支持);
            if(r.状态!=结构项概念保护状态::已读取||!r.内容概念)throw std::logic_error("组织取材值域概念读取未完成");
            并保护(r.完整保护组);
            if (请求.表达用途==新表达用途::疑问 && d->角色==正式表达字段角色::载荷栏) {
                const auto 状态=核对需求目标形式范围(字段,*r.内容概念,存在概念,特征概念,保护);
                if (状态!=S::已组织) return 失败(状态);
            }
            v={新指称类别::概念,*r.内容概念,*r.内容概念};
        } else throw std::logic_error("组织取材算子未登记");
        if(!有效(v.节点))return 失败(S::缺材);
        角色[t.输出角色]=v;步骤值.emplace(t.编号,v);out.取材材料组.push_back({t.编号,t.输出角色,v});
    }
    auto 网 = 实例化表达关系实例树(k.定义.句型展开, 角色, 步骤值);
    if (!网) return 失败(S::缺材);
    out.关系实例树 = std::move(*网);
    for(const auto& [id,v]:保护)out.完整保护.push_back(v);
    out.状态=S::已组织;out.所用组织知识节点=k.节点;return out;
}
void 登记关系补问组织知识(新_语言类& 语言,稳定编码 字段,稳定编码 关系) {
    using R=新组织绑定角色;
    const auto 变量=[](R 角色){return 新表达指称{新规则角色变量{角色}};};
    新内容算子 问{};
    问.种类=新内容算子种类::态度;
    问.态度种类=新态度种类::询问;
    问.确认范围=新确认范围::填项内容;
    问.角色组={{"询问者",变量(R::说话者)},{"受询者",变量(R::受话者)}};
    问.内容引用组={1};
    新内容算子 期望{};
    期望.种类=新内容算子种类::态度;
    期望.态度种类=新态度种类::期望;
    期望.角色组={{"持有者",变量(R::问题主体)}};
    期望.内容引用组={2};
    新定义关系实例 内容{关系,
        {{0,变量(R::正式信息)},{1,变量(R::字段值域概念)},{2,新疑问代词实例{3,{},0,3}}}};
    新表达组织知识定义 规则;
    规则.适用类型={新表达用途::疑问,0};
    规则.适用条件组={新组织取材算子::需求字段内容状态};
    规则.取材步骤组={{1,新组织取材算子::绑定角色,R::问题主体},
        {2,新组织取材算子::绑定角色,R::正式信息},{3,新组织取材算子::绑定角色,R::字段值域概念}};
    规则.关系字段=新表达组织知识定义::关系字段条件{字段,关系};
    规则.句型展开.根={{std::nullopt,新表达用途::疑问,0}};
    规则.句型展开.内容项组={{0,std::move(问)},{1,std::move(期望)},{2,std::move(内容)}};
    const auto 已登记=语言.建立或取得表达组织知识(规则);
    if(语言.读取表达组织知识(已登记.节点).定义!=规则)
        throw std::logic_error("question organization rule readback mismatch");
}

新表达结构组织结果 组织具体表达结构(const 正式表达需求& 请求,const 新_语言类& 语言,
    const 正式信息参数读取结果& 材料,const 正式信息参数读取结果& 定位材料,
    const 概念_特征类& 概念,const 新_存在类& 存在,const 新_特征类& 特征) {
    using S=新表达结构组织状态;
    using R=新组织绑定角色;
    const auto 失败=[](S s){新表达结构组织结果 r;r.状态=s;return r;};
    const auto* 字段=std::get_if<正式表达信息字段>(&请求.表达对象);
    if(!字段 || 字段->角色!=正式表达字段角色::载荷栏 || 字段->定位.正式内容路径.size()!=1
        || 请求.表达用途!=新表达用途::疑问)return 失败(S::范围未支持);
    if(!定位材料.信息 || 定位材料.完整保护组.empty())return 失败(S::缺材);
    using F=正式信息参数读取状态;
    if(材料.状态==F::资源失败)throw std::bad_alloc{};
    if(材料.状态==F::前提已变化)return 失败(S::前提已变化);
    if(材料.状态==F::范围未支持)return 失败(S::范围未支持);
    if(材料.状态!=F::已读取 || !材料.信息 || 材料.完整保护组.empty())return 失败(S::缺材);
    if(材料.信息->信息节点!=字段->定位.信息节点 || 材料.信息->类别概念!=字段->范围概念)
        return 失败(S::前提已变化);
    const auto& 组=材料.信息->直接内容组;
    const auto 字段码=字段->定位.正式内容路径.front();
    const auto 栏=std::ranges::find(组,字段码,&正式直接内容项::特征类型);
    if(栏==组.end())return 失败(S::范围未支持);
    if(std::ranges::count(组,字段码,&正式直接内容项::特征类型)!=1)
        throw std::logic_error("duplicate formal question field");
    if(栏->内容.状态!=正式内容值状态::当前未知)return 失败(S::条件不成立);
    if(栏->内容.种类!=正式内容值种类::概念引用 || 栏->内容.值)
        return 失败(S::范围未支持);
    auto 保护=材料.完整保护组;
    保护.insert(保护.end(),定位材料.完整保护组.begin(),定位材料.完整保护组.end());
    const auto 取角色=[&](std::uint32_t 槽,正式内容值种类 类别)->std::optional<稳定编码>{
        const auto 定义=概念.读取先天特征类型槽(槽);
        if(定义.状态==特征概念规则状态::资源失败)throw std::bad_alloc{};
        if(!定义.类型根 || 定义.状态!=特征概念规则状态::已完成)return {};
        const auto i=std::ranges::find(组,*定义.类型根,&正式直接内容项::特征类型);
        if(i==组.end() || i->内容.种类!=类别 || i->内容.状态!=正式内容值状态::已知 || !i->内容.值)return {};
        if(std::ranges::count(组,*定义.类型根,&正式直接内容项::特征类型)!=1)
            throw std::logic_error("duplicate formal role");
        const auto* id=std::get_if<稳定编码>(&*i->内容.值);
        if(!id || !有效(*id))return {};
        保护.insert(保护.end(),定义.完整保护组.begin(),定义.完整保护组.end());
        return *id;
    };
    using K=正式内容值种类;
    const auto 主体=取角色(先天特征类型槽::需求主体,K::存在引用);
    const auto E=取角色(先天特征类型槽::需求目标存在,K::存在引用);
    const auto C=取角色(先天特征类型槽::需求目标FT,K::概念引用);
    if(!主体 || !E || !C)return 失败(S::缺材);
    const auto 数值类型=特征.读取正式特征类型保护(*C);
    if(数值类型.状态==特征概念规则状态::资源失败)throw std::bad_alloc{};
    if(数值类型.状态==特征概念规则状态::前提已变化)return 失败(S::前提已变化);
    if(!数值类型.信息 || 数值类型.保护.empty() || !数值类型.信息->完整域.单位
        || 数值类型.信息->完整域.材料类型!=特征概念材料物理类型::I64标量)return 失败(S::缺材);
    关系概念类 登记;
    const auto 取值关系=登记.读取首批特征取值身份();
    if(取值关系.状态==统一关系状态::资源失败)throw std::bad_alloc{};
    if(!取值关系.身份)return 失败(S::缺组织知识);
    const auto 候选=语言.查询适用表达组织知识({请求.表达用途,0});
    const 新表达组织知识信息* 规则=nullptr;
    for(const auto& 项:候选.候选组) {
        if(!项.定义.关系字段 || 项.定义.关系字段->字段!=字段码
            || 项.定义.关系字段->定义!=*取值关系.身份)continue;
        const auto& 内容组=项.定义.句型展开.内容项组;
        if (!std::ranges::any_of(内容组,[&](const auto& 项) {
            const auto* 关系=std::get_if<新定义关系实例>(&项.内容);
            return 关系 && 关系->定义==*取值关系.身份;
        })) continue;
        if(规则)return 失败(S::多规则待选);
        规则=&项;
    }
    if(!规则)return 失败(S::缺组织知识);
    const 关系处理服务 关系(登记,存在,特征);
    const auto 绑定=[](新指称类别 类别,稳定编码 id){return 新绑定指称{类别,id,{}};};
    const std::map<R,新绑定指称> 角色{{R::说话者,请求.说话者},{R::受话者,请求.受话者},
        {R::问题主体,绑定(新指称类别::存在,*主体)},{R::正式信息,绑定(新指称类别::存在,*E)},
        {R::字段值域概念,绑定(新指称类别::特征类型,*C)}};
    组织步骤绑定 步骤值;
    for (const auto& 步骤 : 规则->定义.取材步骤组) {
        const auto 材料 = 角色.find(步骤.输出角色);
        if (材料 == 角色.end()) return 失败(S::缺材);
        步骤值.emplace(步骤.编号, 材料->second);
    }
    auto 模板 = 规则->定义.句型展开;
    const auto 项 = std::ranges::find_if(模板.内容项组,[](const auto& x) {
        return std::holds_alternative<新定义关系实例>(x.内容);
    });
    auto& 取值 = std::get<新定义关系实例>(项->内容);
    if (取值.参数组.size() != 3 || 取值.参数组.back().逻辑位置 != 2
        || !std::holds_alternative<新疑问代词实例>(取值.参数组.back().取值))
        throw std::logic_error("question organization relation has no requested value");
    取值.参数组.back().待求单位 = *数值类型.信息->完整域.单位;

    std::vector<基础联合节点快照> 关系读据;
    auto 关系结果 = 统一关系状态::已读取;
    auto 网 = 实例化表达关系实例树(模板,角色,步骤值,{{},{},{},&关系,&关系读据,&关系结果});
    if (关系结果 == 统一关系状态::前提已变化) return 失败(S::前提已变化);
    if (!网) return 失败(S::缺材);
    for (auto& 项 : 网->内容项组) 项.所用知识组.push_back(规则->节点);
    保护.insert(保护.end(),候选.完整保护.begin(),候选.完整保护.end());
    保护.insert(保护.end(),数值类型.保护.begin(),数值类型.保护.end());
    保护.insert(保护.end(),关系读据.begin(),关系读据.end());
    std::set<稳定编码> 节点组;
    for(const auto& 快照:保护)节点组.insert(快照.结构.节点.编码);
    auto 复核=全局基础数据集.查询节点组完整结构({节点组.begin(),节点组.end()});
    if(复核.状态==基础结构操作状态::资源失败)throw std::bad_alloc{};
    if(复核.状态!=基础结构操作状态::已完成 || 复核.节点组.size()!=节点组.size())
        return 失败(S::前提已变化);
    std::map<稳定编码,const 基础联合节点快照*> 当前;
    for(const auto& 项:复核.节点组) {
        if(!项.快照)return 失败(S::前提已变化);
        当前.emplace(项.查询节点,&*项.快照);
    }
    for(const auto& 旧:保护) {
        const auto* 新=当前.at(旧.结构.节点.编码);
        if(新->结构.节点!=旧.结构.节点 || 新->结构.字段组!=旧.结构.字段组
            || 新->入向字段组!=旧.入向字段组 || 新->入向外部关系组!=旧.入向外部关系组
            || 新->出向外部关系组!=旧.出向外部关系组)return 失败(S::前提已变化);
    }
    新表达结构组织结果 out;
    out.状态=S::已组织;
    out.关系实例树=std::move(*网);
    out.所用组织知识节点=规则->节点;
    out.完整保护=std::move(保护);
    out.采用范围未决=true;
    for(const auto& 步骤:规则->定义.取材步骤组)
        out.取材材料组.push_back({步骤.编号,步骤.输出角色,角色.at(步骤.输出角色)});
    return out;
}

} // namespace 海中鱼巣
