#include "关系处理服务.方法.h"
#include "新_模拟世界类.h"
#include "新_存在类.h"
#include "新_特征类.h"
#include "新_需求类.h"
#include "新_任务类.h"
#include "新_方法类.h"
#include "新_动态类.h"
#include "服务要求.材料合同.h"
#include "新_因果类.h"
#include "新_场景类.h"
#include "世界挂接.全局根.h"
#include "新_语言类.h"

#include <algorithm>
#include <array>
#include <map>
#include <new>
#include <stdexcept>
#include <tuple>

namespace 海中鱼巣::关系处理内部 {

RS 判断方法模拟输入方案(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* M = std::get_if<统一关系方法>(&左);
    const auto* P = std::get_if<统一关系方法模拟输入方案>(&右);
    const auto* pos = 第三 ? std::get_if<统一关系方法参数位置>(第三) : nullptr;
    if (!M || !P || (第三 && !pos)) throw RS::类型不适用;
    if (!有效(M->身份) || !有效(P->身份) || (pos && !pos->编号)) throw RS::输入不合法;
    if (!上下文.方法_) throw RS::依赖未就绪;
    using S = 新_方法类::执行结构读取状态;
    const auto 核 = [](const auto& r) {
        switch (r.状态) {
        case S::已读取: if (!r.完整保护组.empty()) return; break;
        case S::尚未初始化: throw RS::依赖未就绪;
        case S::入口拒绝: throw RS::输入不合法;
        case S::方法不存在: throw RS::类型不适用;
        case S::前提已变化: throw RS::前提已变化;
        default: break;
        }
        throw RS::范围未完成;
    };
    auto r = 上下文.方法_->读取模拟输入方案保护(M->身份);
    核(r);
    const auto p = std::ranges::find_if(r.方案组,[&](const auto& v){return v.first==P->身份;});
    if (p == r.方案组.end()) {
        auto other = 上下文.方法_->读取模拟输入方案保护(P->身份,true);
        核(other);
        if (other.方法 == M->身份) throw RS::前提已变化;
        上下文.并入(std::move(other.完整保护组));
    }
    const bool yes = p != r.方案组.end() && (!pos || std::ranges::any_of(p->second.消息组,[&](const auto& d){
        return d.目标特征参数序号 == pos->编号;
    }));
    上下文.并入(std::move(r.完整保护组));
    return yes ? RS::成立 : RS::不成立;
}

RS 判断方法内容关系项(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!第三 || !第四) throw RS::未绑定;
    const auto* M = std::get_if<统一关系方法>(&左);
    const auto* L = std::get_if<统一关系方法有序规格材料>(&右);
    const auto* R = std::get_if<统一关系方法有序规格材料>(第三);
    const auto* 规则 = std::get_if<新方法参数关系种类>(第四);
    if (!M || !L || !R || !规则) throw RS::类型不适用;
    if (!有效(M->身份) || L->序位 == 0 || R->序位 == 0 || !有效(L->范围) || !有效(R->范围))
        throw RS::输入不合法;
    if (*规则 != 新方法参数关系种类::内容引用参数) throw RS::未支持;
    if (!上下文.方法_) throw RS::依赖未就绪;
    auto 结构 = 上下文.方法_->读取方法执行结构闭包({M->身份});
    using S = 新_方法类::执行结构读取状态;
    switch (结构.状态) {
    case S::已读取: break;
    case S::前提已变化: throw RS::前提已变化;
    case S::尚未初始化: throw RS::依赖未就绪;
    case S::方法不存在: throw RS::身份不存在;
    default: throw RS::类型不适用;
    }
    const auto m = std::ranges::find(结构.方法组,M->身份,&新方法信息::节点);
    if (m == 结构.方法组.end() || 结构.完整保护组.empty()) throw RS::范围未完成;
    const auto 匹配规格 = [&](const auto& q) {
        for (const auto& p : m->参数规格组) {
            if (!p.有序规格) throw RS::未支持;
            const auto& a = *p.有序规格;
            if (a.序号 == q.序位) return q == 统一关系方法有序规格材料{a.序号,
                static_cast<std::int64_t>(a.信息类型),a.范围概念节点,a.必需特征类型组,a.所属存在位置};
        }
        return false;
    };
    const auto 含关系 = [&](const auto& 组) {
        return std::ranges::any_of(组,[&](const auto& r) {
            if (r.种类 != *规则 || r.左参数序号 != L->序位 || r.右参数序号 != R->序位) return false;
            if (r.左正式内容路径.size() != 1 || !有效(r.左正式内容路径.front())) throw RS::结构不一致;
            return true;
        });
    };
    const bool 同项 = 匹配规格(*L) && 匹配规格(*R)
        && (含关系(m->初始模拟关系组)
            || (m->初始必要条件 && 含关系(m->初始必要条件->条件.参数关系组))
            || std::ranges::any_of(m->执行分支组,[&](const auto& b){return 含关系(b.定义.必要条件.参数关系组);})
            || std::ranges::any_of(m->条件结果组,[&](const auto& p){
                return 含关系(p.条件.参数关系组) || 含关系(p.结果.参数关系组);
            }));
    上下文.并入(std::move(结构.完整保护组));
    return 同项 ? RS::成立 : RS::不成立;
}

RS 判断方法有序规格(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* M = std::get_if<统一关系方法>(&左);
    const auto* 位置 = std::get_if<统一关系方法参数位置>(&右);
    const auto* 规格 = 第三 ? std::get_if<统一关系方法有序规格材料>(第三) : nullptr;
    if (!M || !位置 || !规格) throw RS::类型不适用;
    if (!有效(M->身份) || 位置->编号 == 0 || 规格->序位 == 0 || !有效(规格->范围))
        throw RS::输入不合法;
    if (!上下文.方法_) throw RS::依赖未就绪;
    auto m = 上下文.方法_->读取方法执行结构闭包({M->身份});
    using S = 新_方法类::执行结构读取状态;
    switch (m.状态) {
    case S::已读取: break;
    case S::前提已变化: throw RS::前提已变化;
    case S::尚未初始化: throw RS::依赖未就绪;
    case S::方法不存在: throw RS::身份不存在;
    case S::来源不是抽象方法: case S::入口拒绝: throw RS::类型不适用;
    }
    const auto method = std::ranges::find(m.方法组,M->身份,&新方法信息::节点);
    if (method == m.方法组.end() || m.完整保护组.empty()) throw RS::范围未完成;
    const 新方法有序参数规格* found = nullptr;
    for (const auto& p : method->参数规格组) {
        if (!p.有序规格) throw RS::未支持;
        if (p.有序规格->序号 == 位置->编号) {
            if (found) throw RS::结构不一致;
            found = &*p.有序规格;
        }
    }
    上下文.并入(std::move(m.完整保护组));
    if (!found) return RS::不成立;
    const auto actual = 统一关系方法有序规格材料{found->序号,static_cast<std::int64_t>(found->信息类型),
        found->范围概念节点,found->必需特征类型组,found->所属存在位置};
    return actual == *规格 ? RS::成立 : RS::不成立;
}

RS 判断方法头适用范围(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* M = std::get_if<统一关系方法>(&左);
    const auto* 作用 = std::get_if<统一关系存在概念>(&右);
    const auto* FT = 第三 ? std::get_if<统一关系正式特征类型>(第三) : nullptr;
    const auto* 结果 = 第四 ? std::get_if<统一关系特征概念>(第四) : nullptr;
    // 本片只验证给齐三种正式角色的查询，不用缺省材料替代某组。
    if (!第三 || !第四) throw RS::未支持;
    if (!M || !作用 || !FT || !结果) throw RS::类型不适用;
    if (!有效(M->身份) || !有效(作用->身份) || !有效(FT->身份) || !有效(结果->身份))
        throw RS::输入不合法;
    if (!上下文.方法_) throw RS::依赖未就绪;
    auto m = 上下文.方法_->读取方法执行结构闭包({M->身份});
    using S = 新_方法类::执行结构读取状态;
    switch (m.状态) {
    case S::已读取: break;
    case S::前提已变化: throw RS::前提已变化;
    case S::尚未初始化: throw RS::依赖未就绪;
    case S::方法不存在: throw RS::身份不存在;
    case S::来源不是抽象方法: case S::入口拒绝: throw RS::类型不适用;
    default: throw RS::结构不一致;
    }
    const auto 该方法 = std::ranges::find(m.方法组,M->身份,&新方法信息::节点);
    if (该方法 == m.方法组.end() || m.完整保护组.empty()) throw RS::范围未完成;
    上下文.核资格(类型::存在概念,参数{*作用});
    上下文.核资格(类型::正式特征类型,参数{*FT});
    auto 结果定义 = 上下文.特征_.读取关系特征概念定义保护(结果->身份);
    if (结果定义.前提已变化) throw RS::前提已变化;
    if (结果定义.状态 != BS::已完成) 读失败(结果定义.状态);
    if (!结果定义.信息 || 结果定义.预期节点组.empty()) throw RS::范围未完成;
    const auto& 头 = 该方法->方法头;
    const auto 含 = [](const auto& 组,稳定编码 n){return std::ranges::find(组,n) != 组.end();};
    const bool 符合 = 含(头.作用存在概念组,作用->身份) && 含(头.涉及特征类型概念组,FT->身份)
        && 含(头.可能结果概念组,结果->身份);
    上下文.并入(std::move(结果定义.预期节点组));
    上下文.并入(std::move(m.完整保护组));
    return 符合 ? RS::成立 : RS::不成立;
}

RS 判断方法正式头(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 方法 = std::get_if<统一关系方法>(&左);
    const auto* 头 = std::get_if<统一关系正式方法头>(&右);
    if (!方法 || !头) throw RS::类型不适用;
    if (!有效(方法->身份) || !有效(头->身份) || !有效(头->所属方法)) throw RS::输入不合法;
    if (!上下文.方法_) throw RS::依赖未就绪;
    std::vector<稳定编码> 根{方法->身份};
    if (头->所属方法 != 方法->身份) 根.push_back(头->所属方法);
    auto m = 上下文.方法_->读取方法执行结构闭包(根);
    using S = 新_方法类::执行结构读取状态;
    switch (m.状态) {
    case S::已读取: break;
    case S::前提已变化: throw RS::前提已变化;
    case S::尚未初始化: throw RS::依赖未就绪;
    case S::方法不存在: throw RS::身份不存在;
    case S::来源不是抽象方法: case S::入口拒绝: throw RS::类型不适用;
    default: throw RS::结构不一致;
    }
    const auto 方法读 = std::ranges::find(m.方法组,方法->身份,&新方法信息::节点);
    const auto 所属读 = std::ranges::find(m.方法组,头->所属方法,&新方法信息::节点);
    if (方法读 == m.方法组.end() || 所属读 == m.方法组.end() || m.完整保护组.empty())
        throw RS::范围未完成;
    if (!有效(方法读->方法头节点) || !有效(所属读->方法头节点)) throw RS::结构不一致;
    if (所属读->方法头节点 != 头->身份) throw RS::类型不适用;
    上下文.并入(std::move(m.完整保护组));
    return 方法读->方法头节点 == 头->身份 ? RS::成立 : RS::不成立;
}

RS 判断本能登记名(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* M = std::get_if<统一关系方法>(&左);
    const auto* 名 = std::get_if<统一关系本能登记名>(&右);
    if (!M || !名) throw RS::类型不适用;
    if (!有效(M->身份) || 名->文本.empty()) throw RS::输入不合法;
    if (!上下文.方法_) throw RS::依赖未就绪;
    auto m = 上下文.方法_->读取方法执行结构闭包({M->身份});
    using S = 新_方法类::执行结构读取状态;
    switch (m.状态) {
    case S::已读取: break;
    case S::前提已变化: throw RS::前提已变化;
    case S::尚未初始化: throw RS::依赖未就绪;
    case S::方法不存在: throw RS::身份不存在;
    case S::来源不是抽象方法: case S::入口拒绝: throw RS::类型不适用;
    }
    const auto method = std::ranges::find(m.方法组,M->身份,&新方法信息::节点);
    if (method == m.方法组.end() || m.完整保护组.empty()) throw RS::范围未完成;
    上下文.并入(std::move(m.完整保护组));
    if (method->实现方式 != 新方法实现方式::本能) return RS::目标未知;
    if (!method->本能函数登记名 || method->本能函数登记名->empty()) throw RS::结构不一致;
    return *method->本能函数登记名 == 名->文本 ? RS::成立 : RS::不成立;
}

RS 判断缺失方法来源(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.方法_) throw RS::依赖未就绪;
    if (!第三) throw RS::未绑定;
    const auto* I = std::get_if<统一关系缺失方法事项>(&左);
    const auto* D = std::get_if<统一关系需求>(&右);
    const auto* T = std::get_if<统一关系任务>(第三);
    if (!I || !D || !T) throw RS::类型不适用;
    if (!有效(I->身份)) throw RS::输入不合法;
    上下文.核资格(类型::需求,右);
    (void)上下文.核正式服务任务(*第三);
    std::optional<新缺失方法信息> 信息;
    std::vector<基础联合节点快照> p;
    using S = 新_方法类::方法谱系判断状态;
    const auto st = 上下文.方法_->读取缺失方法来源保护(I->身份,信息,p);
    switch (st) {
    case S::成立: break;
    case S::资源失败: throw RS::资源失败;
    case S::入口拒绝: case S::错型: throw RS::类型不适用;
    case S::依赖未就绪: throw RS::依赖未就绪;
    case S::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (!信息 || 信息->方法头节点 != I->身份 || p.empty()) throw RS::范围未完成;
    const auto& 来源 = 信息->定义;
    if (来源.来源需求节点 != D->身份)
        上下文.核资格(类型::需求,参数{统一关系需求{来源.来源需求节点}});
    if (来源.来源任务节点 != T->身份)
        (void)上下文.核正式服务任务(参数{统一关系任务{来源.来源任务节点}});
    上下文.并入(std::move(p));
    return 来源.来源需求节点 == D->身份 && 来源.来源任务节点 == T->身份 ? RS::成立 : RS::不成立;
}

RS 判断混合实例候选入口(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* root = std::get_if<统一关系方法实例根>(&左);
    const auto* entry = std::get_if<统一关系方法>(&右);
    if (!root || !entry) throw RS::类型不适用;
    if (!有效(root->身份) || !有效(entry->身份)) throw RS::输入不合法;
    if (!上下文.方法_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> p;
    using S = 新_方法类::方法谱系判断状态;
    const auto st = 上下文.方法_->判断混合实例候选入口保护(root->身份,entry->身份,p);
    switch (st) {
    case S::成立: case S::不成立: break;
    case S::资源失败: throw RS::资源失败;
    case S::入口拒绝: case S::错型: throw RS::类型不适用;
    case S::依赖未就绪: throw RS::依赖未就绪;
    case S::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (p.empty()) throw RS::范围未完成;
    上下文.并入(std::move(p));
    return st == S::成立 ? RS::成立 : RS::不成立;
}

RS 判断方法直接调用记录(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.方法_) throw RS::依赖未就绪;
    const auto* N = std::get_if<统一关系方法直接调用>(&左);
    const auto* M = std::get_if<统一关系方法>(&右);
    if (!N || !M) throw RS::类型不适用;
    if (!有效(N->身份) || !有效(M->身份)) throw RS::输入不合法;
    // 直接调用 N 是正式来源记录本身。现行 N 不另挂来源 I；
    // 主动作是结果，不把它或某个实参猜作来源。
    if (第三) throw RS::未支持;
    std::vector<基础联合节点快照> 保护;
    const auto 调用 = 上下文.方法_->读取直接调用身份(N->身份,&保护);
    if (!调用 || 保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (调用->方法节点 != M->身份) {
        // 方法身份核验及读据由已接的正式方法头端口提供。
        auto 读 = 全局基础数据集.查询节点组完整结构({M->身份});
        using B = 基础结构操作状态;
        if (读.状态 == B::资源失败) throw RS::资源失败;
        if (读.状态 != B::已完成 || 读.节点组.size()!=1 || !读.节点组.front().快照)
            throw RS::范围未完成;
        if (!上下文.方法_->获取方法(M->身份)) throw RS::类型不适用;
        上下文.并入({std::move(*读.节点组.front().快照)});
    }
    return 调用->方法节点 == M->身份 ? RS::成立 : RS::不成立;
}

RS 判断方法声明结果证据(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.方法_) throw RS::依赖未就绪;
    if (!第三) throw RS::未绑定;
    const auto* m=std::get_if<统一关系方法>(&左);
    const auto* i=std::get_if<统一关系方法结果项>(&右);
    const auto* e=std::get_if<统一关系方法结果证据方案>(第三);
    if (!m || !i || !e) throw RS::类型不适用;
    if (!有效(m->身份) || !有效(i->身份) || !有效(e->结果确认宿主)
        || !有效(e->所属结果项) || e->最大等待纳秒<=0) throw RS::输入不合法;
    using S=新_方法类::执行结构读取状态;
    const auto 读=[&](稳定编码 id) {
        auto p=上下文.方法_->读取抽象方法配对项保护(id,false,true);
        switch (p.状态) {
        case S::已读取: break;
        case S::尚未初始化: throw RS::依赖未就绪;
        case S::入口拒绝: case S::方法不存在: case S::来源不是抽象方法: throw RS::类型不适用;
        case S::前提已变化: throw RS::前提已变化;
        default: throw RS::范围未完成;
        }
        if (!有效(p.所属方法) || !有效(p.结果确认宿主) || !p.结果确认 || p.完整保护组.empty()
            || std::ranges::find(p.项组,id)==p.项组.end()) throw RS::范围未完成;
        上下文.并入(std::move(p.完整保护组));
        return p;
    };
    const auto asked=读(i->身份);
    const auto typed=e->所属结果项==i->身份 ? asked : 读(e->所属结果项);
    if (typed.结果确认宿主!=e->结果确认宿主
        || typed.结果确认->最大等待纳秒!=e->最大等待纳秒) throw RS::类型不适用;
    // 首片只开放带显式等待上限的已声明方案，不用默认等待或执行材料假造已有证据方案。
    if (!asked.结果确认->最大等待纳秒) return RS::未支持;
    if (m->身份!=asked.所属方法) {
        auto q=上下文.方法_->读取方法执行结构闭包({m->身份});
        if (q.状态==S::前提已变化) throw RS::前提已变化;
        if (q.状态==S::尚未初始化) throw RS::依赖未就绪;
        if (q.状态==S::入口拒绝 || q.状态==S::方法不存在 || q.状态==S::来源不是抽象方法)
            throw RS::类型不适用;
        if (q.状态!=S::已读取 || q.完整保护组.empty() ||
            std::ranges::find(q.方法组,m->身份,&新方法信息::节点)==q.方法组.end()) throw RS::范围未完成;
        上下文.并入(std::move(q.完整保护组));
        return RS::不成立;
    }
    return asked.结果确认宿主==e->结果确认宿主 ? RS::成立 : RS::不成立;
}

RS 判断方法配对内容(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* p = std::get_if<统一关系方法配对>(&左);
    const auto* c = std::get_if<统一关系方法条件项>(&右);
    const auto* o = std::get_if<统一关系方法结果项>(&右);
    const bool 取条件 = 口 == 登记判断读口::方法配对条件项;
    if (!p || (取条件 ? !c : !o)) throw RS::类型不适用;
    const auto 项 = 取条件 ? c->身份 : o->身份;
    if (!有效(p->身份) || !有效(项)) throw RS::输入不合法;
    if (!上下文.方法_) throw RS::依赖未就绪;
    using M = 新_方法类::执行结构读取状态;
    const auto 检查 = [](const auto& r) {
        switch (r.状态) {
        case M::已读取: if (!r.完整保护组.empty()) return; break;
        case M::尚未初始化: throw RS::依赖未就绪;
        case M::入口拒绝: throw RS::输入不合法;
        case M::方法不存在: throw RS::类型不适用;
        case M::前提已变化: throw RS::前提已变化;
        default: break;
        }
        throw RS::范围未完成;
    };
    auto a = 上下文.方法_->读取抽象方法配对项保护(p->身份,取条件);
    检查(a);
    const bool 匹配 = std::ranges::find(a.项组,项) != a.项组.end();
    if (!匹配) {
        auto b = 上下文.方法_->读取抽象方法配对项保护(项,取条件,true);
        检查(b);
        if (b.配对 == p->身份) throw RS::前提已变化;
        上下文.并入(std::move(b.完整保护组));
    }
    上下文.并入(std::move(a.完整保护组));
    return 匹配 ? RS::成立 : RS::不成立;
}

RS 判断方法分支必要条件(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!第三) throw RS::未绑定;
    const auto* M = std::get_if<统一关系方法>(&左);
    const auto* B = std::get_if<统一关系方法执行分支>(&右);
    const auto* I = std::get_if<统一关系方法条件项>(第三);
    if (!M || !B || !I) throw RS::类型不适用;
    if (!有效(M->身份) || !有效(B->身份) || !有效(I->身份)) throw RS::输入不合法;
    if (!上下文.方法_) throw RS::依赖未就绪;
    using S = 新_方法类::执行结构读取状态;
    const auto 核读 = [&](const auto& r) {
        switch (r.状态) {
        case S::已读取: if (!r.完整保护组.empty()) return; break;
        case S::尚未初始化: throw RS::依赖未就绪;
        case S::前提已变化: throw RS::前提已变化;
        case S::入口拒绝: case S::方法不存在: case S::来源不是抽象方法: throw RS::类型不适用;
        }
        throw RS::范围未完成;
    };
    auto 分支 = 上下文.方法_->读取分支条件项保护(B->身份);
    核读(分支);
    if (分支.方法 != M->身份) {
        auto 方法 = 上下文.方法_->读取方法执行结构闭包({M->身份});
        核读(方法);
        上下文.并入(std::move(方法.完整保护组));
    }
    const bool 直属 = std::ranges::find(分支.项组,I->身份) != 分支.项组.end();
    if (!直属) {
        auto 项侧 = 上下文.方法_->读取分支条件项保护(I->身份,true);
        核读(项侧);
        上下文.并入(std::move(项侧.完整保护组));
    }
    上下文.并入(std::move(分支.完整保护组));
    return 分支.方法 == M->身份 && 直属 ? RS::成立 : RS::不成立;
}

RS 判断方法结果转移(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!第三) throw RS::未绑定;
    const auto* 从 = std::get_if<统一关系方法步骤>(&左);
    const auto* 项 = std::get_if<统一关系方法结果项>(&右);
    const auto* 到 = std::get_if<统一关系方法步骤>(第三);
    if (!从 || !项 || !到) throw RS::类型不适用;
    if (!有效(从->身份) || !有效(项->身份) || !有效(到->身份)) throw RS::输入不合法;
    if (!上下文.方法_) throw RS::依赖未就绪;
    using M = 新_方法类::执行结构读取状态;
    const auto 核读 = [&](const auto& r) {
        switch (r.状态) {
        case M::已读取: if (!r.完整保护组.empty()) return; break;
        case M::尚未初始化: throw RS::依赖未就绪;
        case M::前提已变化: throw RS::前提已变化;
        case M::入口拒绝: case M::方法不存在: case M::来源不是抽象方法: throw RS::类型不适用;
        }
        throw RS::范围未完成;
    };
    auto 组合 = 上下文.方法_->读取抽象方法步骤保护(从->身份);
    核读(组合);
    if (组合.根方法节点组.size() != 1) throw RS::结构不一致;
    const auto 宿主 = std::ranges::find(组合.方法组,组合.根方法节点组.front(),&新方法信息::节点);
    if (宿主 == 组合.方法组.end()) throw RS::结构不一致;
    const auto 步骤 = std::ranges::find(宿主->组合步骤组,从->身份,&新方法组合步骤信息::步骤节点);
    if (步骤 == 宿主->组合步骤组.end()) throw RS::结构不一致;
    if (std::ranges::find(宿主->组合步骤组,到->身份,&新方法组合步骤信息::步骤节点) == 宿主->组合步骤组.end()) {
        auto 到侧 = 上下文.方法_->读取抽象方法步骤保护(到->身份);
        核读(到侧);
        上下文.并入(std::move(到侧.完整保护组));
    }
    auto 结果项 = 上下文.方法_->读取抽象方法配对项保护(项->身份,false,true);
    核读(结果项);
    auto 配对组 = 上下文.方法_->读取抽象方法配对保护(结果项.配对);
    核读(配对组);
    if (配对组.根方法节点组.size() != 1) throw RS::结构不一致;
    const auto 被调 = std::ranges::find(配对组.方法组,配对组.根方法节点组.front(),&新方法信息::节点);
    if (被调 == 配对组.方法组.end()) throw RS::结构不一致;
    const auto 配对 = std::ranges::find(被调->条件结果组,结果项.配对,&新方法条件结果信息::配对节点);
    if (配对 == 被调->条件结果组.end()) throw RS::结构不一致;
    // 只判断已登记的转移边，不进行条件求值或宣称该边已执行。
    const bool 声明 = 步骤->调用方法节点 == 被调->节点
        && std::ranges::any_of(宿主->结果转移组,[&](const auto& 边) {
            return 边.当前步骤节点 == 从->身份 && 边.当前结果节点 == 配对->结果节点
                && 边.下一步骤节点 == 到->身份;
        });
    上下文.并入(std::move(组合.完整保护组));
    上下文.并入(std::move(结果项.完整保护组));
    上下文.并入(std::move(配对组.完整保护组));
    return 声明 ? RS::成立 : RS::不成立;
}

RS 判断方法步骤结构(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const bool 取调用 = 口 == 登记判断读口::方法步骤调用;
    const bool 取位置 = 口 == 登记判断读口::方法步骤位置;
    const auto* m = std::get_if<统一关系方法>(取调用 ? &右 : &左);
    const auto* s = std::get_if<统一关系方法步骤>(取调用 ? &左 : &右);
    const auto* pos = 第三 ? std::get_if<统一关系方法步骤序位>(第三) : nullptr;
    if (!m || !s || (取位置 && !pos)) throw RS::类型不适用;
    if (!有效(m->身份) || !有效(s->身份) || (pos && pos->序位 < 0)) throw RS::输入不合法;
    if (!上下文.方法_) throw RS::依赖未就绪;
    using M = 新_方法类::执行结构读取状态;
    const auto 检查 = [](const auto& r) {
        switch (r.状态) {
        case M::已读取: if (!r.完整保护组.empty()) return; break;
        case M::尚未初始化: throw RS::依赖未就绪;
        case M::入口拒绝: throw RS::输入不合法;
        case M::方法不存在: throw RS::类型不适用;
        case M::前提已变化: throw RS::前提已变化;
        default: break;
        }
        throw RS::范围未完成;
    };
    auto a = 上下文.方法_->读取抽象方法步骤保护(s->身份);
    检查(a);
    if (a.根方法节点组.size() != 1) throw RS::结构不一致;
    const auto owner = std::ranges::find(a.方法组,a.根方法节点组.front(),&新方法信息::节点);
    if (owner == a.方法组.end()) throw RS::范围未完成;
    const auto step = std::ranges::find(owner->组合步骤组,s->身份,&新方法组合步骤信息::步骤节点);
    if (step == owner->组合步骤组.end()) throw RS::范围未完成;
    if (std::ranges::find(a.方法组,m->身份,&新方法信息::节点) == a.方法组.end()) {
        auto b = 上下文.方法_->读取方法执行结构闭包({m->身份});
        检查(b);
        上下文.并入(std::move(b.完整保护组));
    }
    const bool 匹配 = 取调用 ? step->调用方法节点 == m->身份 :
        owner->节点 == m->身份 && (取位置 ? step->顺序 == pos->序位 : owner->组合入口步骤节点 == s->身份);
    上下文.并入(std::move(a.完整保护组));
    return 匹配 ? RS::成立 : RS::不成立;
}

RS 判断方法定义父代(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.方法_) throw RS::依赖未就绪;
    const auto* m = std::get_if<统一关系方法>(&左);
    const auto* p = std::get_if<统一关系方法>(&右);
    if (!m || !p) throw RS::类型不适用;
    if (!有效(m->身份) || !有效(p->身份)) throw RS::输入不合法;
    std::vector<基础联合节点快照> 保护;
    using S = 新_方法类::方法谱系判断状态;
    const auto 状态 = 上下文.方法_->判断方法定义父代保护(m->身份,p->身份,保护);
    switch (状态) {
    case S::成立: case S::不成立:
        if (保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(保护));
        return 状态 == S::成立 ? RS::成立 : RS::不成立;
    case S::依赖未就绪: throw RS::依赖未就绪;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    case S::错型: case S::入口拒绝: throw RS::类型不适用;
    default: throw RS::结构不一致;
    }
}

RS 判断方法副本归属(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const bool 核根 = 口 == 登记判断读口::方法副本实例根;
    const auto* 左方法 = std::get_if<统一关系方法>(&左);
    const auto* 右方法 = std::get_if<统一关系方法>(&右);
    const auto* 右根 = std::get_if<统一关系方法实例根>(&右);
    if (!左方法 || (核根 ? !右根 : !右方法)) throw RS::类型不适用;
    if (!上下文.方法_) throw RS::依赖未就绪;
    using M = 新_方法类::方法谱系判断状态;
    std::vector<基础联合节点快照> p;
    const auto s = 上下文.方法_->判断方法副本关系保护(左方法->身份,核根 ? 右根->身份 : 右方法->身份,核根,p);
    switch (s) {
    case M::成立: case M::不成立:
        if (p.empty()) throw RS::范围未完成;
        上下文.并入(std::move(p));
        return s == M::成立 ? RS::成立 : RS::不成立;
    case M::入口拒绝: throw RS::输入不合法;
    case M::依赖未就绪: throw RS::依赖未就绪;
    case M::错型: throw RS::类型不适用;
    case M::前提已变化: throw RS::前提已变化;
    case M::资源失败: throw RS::资源失败;
    default: throw RS::结构不一致;
    }
}

RS 判断方法配对(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* m = std::get_if<统一关系方法>(&左);
    const auto* p = std::get_if<统一关系方法配对>(&右);
    if (!m || !p) throw RS::类型不适用;
    if (!有效(m->身份) || !有效(p->身份)) throw RS::输入不合法;
    if (!上下文.方法_) throw RS::依赖未就绪;
    using M = 新_方法类::执行结构读取状态;
    const auto 检查 = [](const auto& r) {
        switch (r.状态) {
        case M::已读取: if (!r.完整保护组.empty()) return; break;
        case M::尚未初始化: throw RS::依赖未就绪;
        case M::入口拒绝: throw RS::输入不合法;
        case M::方法不存在: throw RS::类型不适用;
        case M::前提已变化: throw RS::前提已变化;
        default: break;
        }
        throw RS::范围未完成;
    };
    auto owner = 上下文.方法_->读取抽象方法配对保护(p->身份);
    检查(owner);
    if (owner.根方法节点组.size() != 1) throw RS::结构不一致;
    const bool 匹配 = owner.根方法节点组.front() == m->身份;
    上下文.并入(std::move(owner.完整保护组));
    if (!匹配) {
        auto input = 上下文.方法_->读取方法执行结构闭包({m->身份});
        检查(input);
        const auto i = std::ranges::find(input.方法组,m->身份,&新方法信息::节点);
        if (i == input.方法组.end()) throw RS::范围未完成;
        if (std::ranges::find(i->条件结果组,p->身份,&新方法条件结果信息::配对节点) != i->条件结果组.end())
            throw RS::前提已变化;
        上下文.并入(std::move(input.完整保护组));
    }
    return 匹配 ? RS::成立 : RS::不成立;
}

RS 判断方法学习作用配对(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* n=std::get_if<统一关系方法学习记录>(&左);
    const auto* P=std::get_if<统一关系方法配对>(&右);
    if (!n || !P) throw RS::类型不适用;
    if (!上下文.方法_) throw RS::依赖未就绪;
    using S=新_方法类::模拟学习作用配对状态;
    std::vector<基础联合节点快照> p;
    const auto s=上下文.方法_->判断模拟学习记录作用配对保护(n->身份,P->身份,p);
    switch(s) {
    case S::成立: case S::不成立:
        if (p.empty()) throw RS::范围未完成;
        上下文.并入(std::move(p));
        return s==S::成立 ? RS::成立 : RS::不成立;
    case S::输入拒绝: throw RS::输入不合法;
    case S::未支持: throw RS::未支持;
    case S::依赖未就绪: throw RS::依赖未就绪;
    case S::错型: throw RS::类型不适用;
    case S::前提已变化: throw RS::前提已变化;
    case S::资源失败: throw RS::资源失败;
    default: throw RS::结构不一致;
    }
}

RS 判断方法学习记录归属(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* n = std::get_if<统一关系方法学习记录>(&左);
    const auto* m = std::get_if<统一关系方法>(&右);
    if (!n || !m) throw RS::类型不适用;
    if (!上下文.方法_) throw RS::依赖未就绪;
    using M = 新_方法类::方法谱系判断状态;
    std::vector<基础联合节点快照> p;
    const auto s = 上下文.方法_->判断学习记录方法归属保护(n->身份,m->身份,p);
    switch (s) {
    case M::成立: case M::不成立:
        if (p.empty()) throw RS::范围未完成;
        上下文.并入(std::move(p));
        return s == M::成立 ? RS::成立 : RS::不成立;
    case M::入口拒绝: throw RS::输入不合法;
    case M::依赖未就绪: throw RS::依赖未就绪;
    case M::错型: throw RS::类型不适用;
    case M::前提已变化: throw RS::前提已变化;
    case M::资源失败: throw RS::资源失败;
    default: throw RS::结构不一致;
    }
}

RS 判断方法状态特征(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* m = std::get_if<统一关系方法>(&左);
    const auto* type = std::get_if<统一关系正式特征类型>(&右);
    const auto* f = 第三 ? std::get_if<统一关系特征实例>(第三) : nullptr;
    if (!m || !type || !f) throw RS::类型不适用;
    if (!有效(m->身份) || !有效(type->身份) || !有效(f->身份)) throw RS::输入不合法;
    if (!上下文.方法_) throw RS::依赖未就绪;
    using M = 新_方法类::执行结构读取状态;
    auto r = 上下文.方法_->读取方法执行结构闭包({m->身份});
    switch (r.状态) {
    case M::入口拒绝: throw RS::输入不合法;
    case M::方法不存在: throw RS::类型不适用;
    case M::尚未初始化: throw RS::依赖未就绪;
    case M::前提已变化: throw RS::前提已变化;
    case M::已读取: break;
    default: throw RS::范围未完成;
    }
    const auto i = std::ranges::find(r.方法组,m->身份,&新方法信息::节点);
    if (i == r.方法组.end() || r.完整保护组.empty()) throw RS::范围未完成;
    const auto vm = 上下文.方法_->读取方法虚拟存在引用({i->节点,i->方法虚拟存在节点,i->启用特征节点});
    if (!vm) throw RS::前提已变化;
    std::optional<稳定编码> 实际;
    if (vm->启用特征类型概念节点 == type->身份) 实际 = vm->引用.启用特征节点;
    for (const auto* item : {&vm->条件结果配对数,&vm->已知结果配对数}) {
        if (*item && (*item)->特征类型概念节点 == type->身份) {
            if (实际) throw RS::结构不一致;
            实际 = (*item)->特征节点;
        }
    }
    if (!实际) throw RS::范围未完成;
    const auto 核特征 = [&](稳定编码 id) {
        auto p = 上下文.特征_.读取特征完整保护(id);
        using F = 新特征完整读取状态;
        switch (p.状态) {
        case F::已读取: break;
        case F::特征不存在: throw RS::身份不存在;
        case F::依赖未就绪: throw RS::依赖未就绪;
        case F::类型未支持: throw RS::未支持;
        case F::前提已变化: throw RS::前提已变化;
        case F::资源失败: throw RS::资源失败;
        default: throw RS::结构不一致;
        }
        if (!p.信息 || p.信息->特征.节点 != id || p.信息->完整保护组.empty())
            throw RS::范围未完成;
        const auto 根 = p.信息->特征类型根;
        上下文.并入(std::move(p.信息->完整保护组));
        return 根;
    };
    上下文.并入(std::move(r.完整保护组));
    if (核特征(*实际) != type->身份) throw RS::结构不一致;
    if (f->身份 != *实际 && 核特征(f->身份) != type->身份) throw RS::类型不适用;
    return f->身份 == *实际 ? RS::成立 : RS::不成立;
}

RS 判断方法载体与启用(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* m = std::get_if<统一关系方法>(&左);
    const auto* v = std::get_if<统一关系方法虚拟存在>(&右);
    const auto* e = std::get_if<统一关系方法启用>(&右);
    const bool 取虚拟 = 口 == 登记判断读口::方法虚拟存在;
    if (!m || (取虚拟 ? !v : !e)) throw RS::类型不适用;
    if (!有效(m->身份) || (v && !有效(v->身份))
        || (e && *e != 统一关系方法启用::停用 && *e != 统一关系方法启用::启用))
        throw RS::输入不合法;
    if (!上下文.方法_) throw RS::依赖未就绪;
    using M = 新_方法类::执行结构读取状态;
    auto r = 上下文.方法_->读取方法执行结构闭包({m->身份});
    switch (r.状态) {
    case M::入口拒绝: throw RS::输入不合法;
    case M::方法不存在: throw RS::类型不适用;
    case M::来源不是抽象方法: throw RS::范围未完成;
    case M::尚未初始化: throw RS::依赖未就绪;
    case M::前提已变化: throw RS::前提已变化;
    case M::已读取: break;
    default: throw RS::范围未完成;
    }
    const auto i = std::ranges::find(r.方法组,m->身份,&新方法信息::节点);
    if (i == r.方法组.end() || r.完整保护组.empty()) throw RS::范围未完成;
    const bool 匹配 = 取虚拟 ? v->身份 == i->方法虚拟存在节点
        : (*e == 统一关系方法启用::启用) == (i->启用状态 == 新方法启用状态::启用);
    if (取虚拟 && !匹配) {
        // 对照端也必须是正式方法虚拟对象；类型资格与左端读取一起核验。
        auto 资格 = 上下文.方法_->读取方法目录();
        if (资格.状态 != 新方法目录读取状态::已读取) throw RS::范围未完成;
        const auto q = std::ranges::find(资格.项组,v->身份,&新方法目录项::方法虚拟存在节点);
        if (q == 资格.项组.end()) throw RS::类型不适用;
        auto proof = 上下文.方法_->读取方法执行结构闭包({q->节点});
        const auto bound = std::ranges::find(proof.方法组,q->节点,&新方法信息::节点);
        if (proof.状态 == M::前提已变化) throw RS::前提已变化;
        if (proof.状态 != M::已读取 || bound == proof.方法组.end()
            || bound->方法虚拟存在节点 != v->身份 || proof.完整保护组.empty())
            throw RS::范围未完成;
        上下文.并入(std::move(proof.完整保护组));
    }
    上下文.并入(std::move(r.完整保护组));
    return 匹配 ? RS::成立 : RS::不成立;
}

统一关系处理结果 判断模拟调用来源(关系求值& 求值, const 统一关系使用& 使用,
    std::vector<基础联合节点快照>& 定义读据, bool 判断, std::optional<std::int64_t> 待补位,
    const 新_模拟世界类* 本次模拟, const 词典材料类*) {
    if (!本次模拟) return {RS::依赖未就绪};
    if (!判断 || 待补位) return {RS::未支持};
    std::array<const 参数*,3> b{};
    for (const auto& x : 使用.外参) {
        if (x.逻辑位置 < 0 || x.逻辑位置 >= 3 || b[x.逻辑位置]) return {RS::输入不合法};
        b[x.逻辑位置] = &x.值;
    }
    if (std::ranges::any_of(b,[](const auto* p){return !p;})) return {RS::未绑定};
    const auto* N = std::get_if<统一关系模拟调用>(b[0]);
    const auto* E = std::get_if<稳定编码>(b[1]);
    const auto* F = std::get_if<统一关系特征实例>(b[1]);
    const auto* V = std::get_if<统一关系带单位I64>(b[2]);
    if (!N || (!E && !F) || !V) return {RS::类型不适用};
    if (!有效(N->身份) || !有效(E ? *E : F->身份)) return {RS::输入不合法};
    std::vector<基础联合节点快照> 保护;
    std::optional<bool> 匹配;
    const auto s = 本次模拟->判断关闭调用实读来源I64(N->身份,E ? *E : F->身份,F != nullptr,
        V->数值,V->单位,匹配,保护);
    using S = 新模拟世界状态;
    if (s == S::资源失败) return {RS::资源失败};
    if (s == S::定义前提已变化) return {RS::前提已变化};
    if (s == S::能力未支持) return {RS::范围未完成};
    if (s != S::已完成 || 保护.empty()) return {RS::结构不一致};
    求值.并入(std::move(定义读据));
    求值.并入(std::move(保护));
    auto 核 = 求值.读据();
    核验正式读据(核);
    std::vector<行> 见证;
    if (匹配.value_or(false)) 见证.push_back(使用.外参);
    const auto 状态 = !匹配 ? RS::目标未知 : *匹配 ? RS::成立 : RS::不成立;
    return {状态,{},std::move(见证),std::move(核),使用};
}

统一关系处理结果 判断模拟调用变化(关系求值& 求值, const 统一关系使用& 使用,
    std::vector<基础联合节点快照>& 定义读据, bool 判断, std::optional<std::int64_t> 待补位,
    const 新_模拟世界类* 本次模拟, const 词典材料类*) {
    if (!本次模拟) return {RS::依赖未就绪};
    if (!判断 || 待补位) return {RS::未支持};
    const 统一关系模拟调用* N = nullptr;
    const 统一关系动态节点* D = nullptr;
    for (const auto& b : 使用.外参) {
        if (b.逻辑位置 == 0 && !N) {
            N = std::get_if<统一关系模拟调用>(&b.值);
            if (!N) return {RS::类型不适用};
        } else if (b.逻辑位置 == 1 && !D) {
            D = std::get_if<统一关系动态节点>(&b.值);
            if (!D) return {RS::类型不适用};
        } else return {RS::输入不合法};
    }
    if (!N || !D) return {RS::未绑定};
    if (!有效(N->身份) || !有效(D->身份)) return {RS::输入不合法};
    const auto 首读 = 本次模拟->读取已关闭调用证据();
    if (!首读 || 首读->身份.调用节点 != N->身份) return {RS::范围未完成};
    if (首读->已请求取消) return {RS::目标未知};
    if (!本次模拟->读取本地变化(D->身份)) return {RS::范围未完成};
    std::vector<稳定编码> 证据节点{N->身份,D->身份};
    using 变化读据 = std::tuple<稳定编码,稳定编码,稳定编码,
        std::optional<稳定编码>,std::optional<稳定编码>,bool>;
    const auto 材料 = [&](const 新隔离调用证据& e) {
        std::vector<变化读据> 组;
        for (const auto& x : e.变化组) {
            if (x.调用节点 != N->身份 || !有效(x.变化动态) ||
                !有效(x.特征节点) || !有效(x.后状态)) throw RS::结构不一致;
            组.emplace_back(x.变化动态,x.特征节点,x.后状态,x.前状态,x.动作节点,x.方法直接写入);
        }
        const auto 取变化身份 = [](const 变化读据& x){return std::get<0>(x).值;};
        std::ranges::sort(组,{},取变化身份);
        if (std::ranges::adjacent_find(组,{},取变化身份) != 组.end()) throw RS::结构不一致;
        return 组;
    };
    const auto 变更 = 材料(*首读);
    证据节点.push_back(首读->身份.场景节点);
    for (const auto& [变化,特征,后,前,动作,直接写入] : 变更) {
        证据节点.insert(证据节点.end(),{变化,特征,后});
        if (前) 证据节点.push_back(*前);
        if (动作) 证据节点.push_back(*动作);
    }
    std::ranges::sort(证据节点,{},&稳定编码::值);
    证据节点.erase(std::unique(证据节点.begin(),证据节点.end()),证据节点.end());
    auto 批 = 全局基础数据集.查询节点组完整结构(证据节点);
    using B = 基础结构操作状态;
    if (批.状态 == B::资源失败) return {RS::资源失败};
    if (批.状态 != B::已完成 || 批.节点组.size() != 证据节点.size()) return {RS::前提已变化};
    std::vector<基础联合节点快照> 证据;
    for (auto& x : 批.节点组) {
        if (!x.快照) return {RS::前提已变化};
        证据.push_back(std::move(*x.快照));
    }
    const auto 重读 = 本次模拟->读取已关闭调用证据();
    if (!重读 || 重读->身份.调用节点 != N->身份 || 重读->身份.场景节点 != 首读->身份.场景节点 ||
        重读->身份.方法节点 != 首读->身份.方法节点 || 重读->身份.主动作 != 首读->身份.主动作 ||
        重读->已请求取消 || 材料(*重读) != 变更) return {RS::前提已变化};
    求值.并入(std::move(定义读据));
    求值.并入(std::move(证据));
    auto 终 = 求值.读据();
    核验正式读据(终);
    const auto 同次 = std::ranges::binary_search(变更,D->身份.值,{},
        [](const 变化读据& x){return std::get<0>(x).值;});
    std::vector<行> 见证;
    if (同次) 见证.push_back(使用.外参);
    return {同次 ? RS::成立 : RS::不成立,{},std::move(见证),std::move(终),使用};
}

} // namespace 海中鱼巣::关系处理内部
