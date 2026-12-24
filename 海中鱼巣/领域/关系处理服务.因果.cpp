#include "关系处理服务.因果.h"
#include "新_存在类.h"
#include "新_特征类.h"
#include "新_需求类.h"
#include "新_任务类.h"
#include "新_方法类.h"
#include "新_动态类.h"
#include "新_因果类.h"
#include "新_场景类.h"
#include "世界挂接.全局根.h"

#include <algorithm>
#include <array>
#include <map>
#include <new>
#include <stdexcept>
#include <tuple>

namespace 海中鱼巣::关系处理内部 {

RS 判断具体因果计数发生(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* k = std::get_if<统一关系具体因果>(&左);
    const auto* seen = std::get_if<统一关系已知因果发生身份>(&右);
    if (!k || !seen) throw RS::类型不适用;
    if (!有效(k->身份) || !有效(seen->身份) || !有效(seen->证据因果)) throw RS::输入不合法;
    if (!上下文.因果_) throw RS::依赖未就绪;
    const auto 读组 = [&](稳定编码 source) {
        std::vector<基础联合节点快照> proof;
        std::vector<稳定编码> group;
        using S = 特征概念规则状态;
        switch (上下文.因果_->读取具体因果已计数发生保护(source,group,proof)) {
        case S::已完成: break;
        case S::材料类型不相容: throw RS::类型不适用;
        case S::读取接口未装配: throw RS::依赖未就绪;
        case S::资源失败: throw RS::资源失败;
        case S::前提已变化: throw RS::前提已变化;
        default: throw RS::结构不一致;
        }
        if (proof.empty()) throw RS::范围未完成;
        上下文.并入(std::move(proof));
        return group;
    };
    const auto actual = 读组(k->身份);
    const auto includes = [&](const auto& group) {
        return std::ranges::find(group,seen->身份) != group.end();
    };
    if (!(k->身份 == seen->证据因果 ? includes(actual) : includes(读组(seen->证据因果))))
        throw RS::类型不适用;
    return includes(actual) ? RS::成立 : RS::不成立;
}

RS 判断具体因果世界成员(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 世界 = std::get_if<统一关系普通场景>(&左);
    const auto* k = std::get_if<统一关系具体因果>(&右);
    if (!世界 || !k) throw RS::类型不适用;
    if (!有效(世界->身份) || !有效(k->身份)) throw RS::输入不合法;
    if (!上下文.因果_) throw RS::依赖未就绪;
    bool 成员 = false;
    std::vector<基础联合节点快照> proof;
    using S = 特征概念规则状态;
    const auto 状态 = 上下文.因果_->判断当前世界具体因果成员保护(世界->身份,k->身份,成员,proof);
    switch (状态) {
    case S::已完成: case S::值不存在: break;
    case S::材料类型不相容: throw RS::类型不适用;
    case S::规则不支持: throw RS::未支持;
    case S::读取接口未装配: throw RS::依赖未就绪;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (proof.empty()) throw RS::范围未完成;
    上下文.并入(std::move(proof));
    if (状态 == S::值不存在) return RS::目标未知;
    return 成员 ? RS::成立 : RS::不成立;
}

RS 判断因果动作依据(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* k = std::get_if<统一关系具体因果>(&左);
    const auto* trigger = std::get_if<统一关系因果触发>(&右);
    const auto* ref = std::get_if<统一关系因果动作定义引用>(&右);
    const bool 要定义 = 口 == 登记判断读口::因果完整动作;
    if (!k || (要定义 ? !ref : !trigger)) throw RS::类型不适用;
    if (!有效(k->身份) || (trigger && *trigger > 统一关系因果触发::被动触发)
        || (ref && (!有效(ref->归属) || !有效(ref->身份)))) throw RS::输入不合法;
    if (!上下文.因果_) throw RS::依赖未就绪;
    auto 读动作 = [&](稳定编码 id) {
        std::optional<新因果动作定义> action;
        std::optional<稳定编码> 身份;
        std::vector<基础联合节点快照> p;
        using S = 特征概念规则状态;
        switch (上下文.因果_->读取具体因果动作保护(id,action,p,&身份)) {
        case S::已完成: break;
        case S::材料类型不相容: throw RS::类型不适用;
        case S::读取接口未装配: throw RS::依赖未就绪;
        case S::资源失败: throw RS::资源失败;
        case S::前提已变化: throw RS::前提已变化;
        default: throw RS::结构不一致;
        }
        if (p.empty()) throw RS::范围未完成;
        上下文.并入(std::move(p));
        return std::pair{std::move(action),身份};
    };
    const auto [action,身份] = 读动作(k->身份);
    if (要定义) {
        const auto [其他动作,其他身份] = ref->归属 == k->身份
            ? std::pair{action,身份} : 读动作(ref->归属);
        if (!其他动作 || 其他身份 != ref->身份) throw RS::类型不适用;
        if (!action) return RS::目标未知;
        return *action == *其他动作 ? RS::成立 : RS::不成立;
    }
    if (!action) return RS::目标未知;
    return static_cast<统一关系因果触发>(action->触发方式) == *trigger
        ? RS::成立 : RS::不成立;
}

RS 判断因果状态与动态材料(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    using R = 新_因果类::具体因果模式角色;
    const auto role = 口 == 登记判断读口::因果动态条件 ? R::条件动态 :
        口 == 登记判断读口::因果状态结果 ? R::结果状态 : R::条件状态;
    const auto* k = std::get_if<统一关系具体因果>(&左);
    const auto* st = std::get_if<统一关系状态模式样本>(&右);
    const auto* dt = std::get_if<统一关系动态模式样本>(&右);
    if (!k || (role == R::条件动态 ? !dt : !st)) throw RS::类型不适用;
    const auto id = dt ? dt->身份 : st->身份;
    if (!有效(k->身份) || !有效(id)) throw RS::输入不合法;
    if (!上下文.因果_) throw RS::依赖未就绪;
    bool matched = false;
    std::vector<基础联合节点快照> p;
    using S = 特征概念规则状态;
    switch (上下文.因果_->判断具体因果模式保护(k->身份,id,role,matched,p)) {
    case S::已完成: break;
    case S::值不存在: return RS::当前值未知;
    case S::材料类型不相容: throw RS::类型不适用;
    case S::读取接口未装配: throw RS::依赖未就绪;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (p.empty()) throw RS::范围未完成;
    上下文.并入(std::move(p));
    return matched ? RS::成立 : RS::不成立;
}

RS 判断概念因果构成(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.因果_) throw RS::依赖未就绪;
    const auto* K = std::get_if<统一关系概念因果定义>(&左);
    if (!K) throw RS::类型不适用;
    if (!有效(K->身份)) throw RS::输入不合法;
    std::optional<新概念因果定义> d;
    std::vector<基础联合节点快照> p;
    const auto s = 上下文.因果_->读取固定概念因果定义保护(K->身份,d,p);
    if (s != FS::已完成) 特征读失败(s);
    if (!d || p.empty()) throw RS::范围未完成;
    上下文.并入(std::move(p));
    if (口 == 登记判断读口::概念因果场景) {
        const auto* C = std::get_if<统一关系存在概念>(&右);
        if (!C) throw RS::类型不适用;
        上下文.核资格(类型::存在概念,参数{*C});
        return d->场景概念节点 == C->身份 ? RS::成立 : RS::不成立;
    }
    if (!第三) throw RS::未绑定;
    if (口 == 登记判断读口::概念因果角色) {
        const auto* pos = std::get_if<统一关系概念因果角色位置>(&右);
        const auto* C = std::get_if<统一关系存在概念>(第三);
        if (!pos || !C) throw RS::类型不适用;
        if (pos->序位 < 1) throw RS::输入不合法;
        上下文.核资格(类型::存在概念,参数{*C});
        const auto it = std::ranges::find(d->角色组,pos->序位,&新因果概念角色::角色);
        if (it == d->角色组.end()) return RS::目标未知;
        return it->存在概念节点 == C->身份 ? RS::成立 : RS::不成立;
    }
    const auto* pos = std::get_if<统一关系概念因果分支位置>(&右);
    const auto* 原 = std::get_if<统一关系具体因果>(第三);
    if (!pos || !原) throw RS::类型不适用;
    std::vector<新因果形成来源> 来源;
    std::optional<稳定编码> 场景;
    std::vector<基础联合节点快照> 基础保护;
    const auto r = 上下文.因果_->读取具体因果形成来源保护(原->身份,来源,场景,基础保护);
    if (r != FS::已完成) 特征读失败(r);
    if (基础保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(基础保护));
    if (pos->序位 >= d->分支组.size()) return RS::目标未知;
    return d->分支组[pos->序位].来源具体因果节点 == 原->身份 ? RS::成立 : RS::不成立;
}

RS 判断具体因果形成来源(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.因果_) throw RS::依赖未就绪;
    const auto* K = std::get_if<统一关系具体因果>(&左);
    const auto* 来源 = std::get_if<统一关系因果形成来源材料>(&右);
    if (!K || !来源) throw RS::类型不适用;
    using L = 新因果形成来源;
    if (!有效(K->身份) || !有效(来源->身份) || (来源->发生场景 && !有效(*来源->发生场景))
        || 来源->来源种类 < static_cast<std::int64_t>(L::结果状态筛选)
        || 来源->来源种类 > static_cast<std::int64_t>(L::外部动作动态反向)) throw RS::输入不合法;
    const auto 读取 = [&](稳定编码 id) {
        std::vector<L> s;
        std::optional<稳定编码> scene;
        std::vector<基础联合节点快照> p;
        const auto status = 上下文.因果_->读取具体因果形成来源保护(id,s,scene,p);
        if (status != FS::已完成) 特征读失败(status);
        if (s.empty() || p.empty()) throw RS::范围未完成;
        上下文.并入(std::move(p));
        return std::pair{std::move(s),scene};
    };
    const auto 原始 = 读取(K->身份);
    const auto 候选 = K->身份 == 来源->身份 ? 原始 : 读取(来源->身份);
    const auto 类型 = static_cast<L>(来源->来源种类);
    const auto 匹配 = [&](const auto& p) {
        return p.second == 来源->发生场景 && std::ranges::find(p.first,类型) != p.first.end();
    };
    if (!匹配(候选)) throw RS::输入不合法;
    return 匹配(原始) ? RS::成立 : RS::不成立;
}

RS 判断先天因果角色及效果(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.因果_) throw RS::依赖未就绪;
    const auto* 规则 = std::get_if<统一关系先天因果定义>(&左);
    const auto* 条件 = std::get_if<统一关系先天条件引用>(&右);
    const auto* 效果 = std::get_if<统一关系先天效果材料>(&右);
    const bool 查条件 = 口 == 登记判断读口::先天因果条件角色;
    if (!规则 || (查条件 ? !条件 : !效果)) throw RS::类型不适用;
    const auto 参考 = 查条件 ? 条件->身份 : 效果->身份;
    if (!有效(规则->身份) || !有效(参考) || (条件 && 条件->序位 < 0)) throw RS::输入不合法;
    const auto 读取 = [&](稳定编码 K) {
        std::optional<新关系先天因果信息> r;
        std::vector<基础联合节点快照> proof;
        const auto s = 上下文.因果_->读取关系先天定义保护(K,r,proof);
        if (s != FS::已完成) 特征读失败(s);
        if (!r || r->节点 != K || proof.empty()) throw RS::范围未完成;
        上下文.并入(std::move(proof));
        return std::move(r->定义);
    };
    const auto 实际 = 读取(规则->身份);
    const auto 候选 = 参考 == 规则->身份 ? 实际 : 读取(参考);
    if (查条件) {
        const auto it = std::ranges::find(候选.全部条件,条件->序位,&新关系先天条件::序号);
        if (it == 候选.全部条件.end()) throw RS::输入不合法;
        return std::ranges::find(实际.全部条件,*it) != 实际.全部条件.end() ? RS::成立 : RS::不成立;
    }
    const auto& a = 实际.唯一结果;
    const auto& b = 候选.唯一结果;
    return a.种类 == b.种类 && a.结果特征类型 == b.结果特征类型
        && a.结果范围概念 == b.结果范围概念 && a.变化 == b.变化 ? RS::成立 : RS::不成立;
}

RS 判断来源规则直接结果(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.因果_ || !上下文.需求_) throw RS::依赖未就绪;
    const auto* 来源 = std::get_if<统一关系需求行动请求来源>(&左);
    const auto* 规则 = std::get_if<统一关系来源前驱规则>(&右);
    if (!来源 || !规则) throw RS::类型不适用;
    if (!有效(规则->身份)) throw RS::输入不合法;
    auto 正式 = 上下文.因果_->读取来源前驱规则保护(规则->身份);
    using F = 新来源前驱规则读取状态;
    if (正式.状态 == F::资源失败) throw RS::资源失败;
    if (正式.状态 == F::前提已变化) throw RS::前提已变化;
    if (正式.状态 == F::依赖未就绪) throw RS::依赖未就绪;
    if (正式.状态 == F::未找到) throw RS::身份不存在;
    if (正式.状态 != F::已读取 || !正式.信息 || 正式.完整保护.empty()) throw RS::结构不一致;
    上下文.并入(std::move(正式.完整保护));
    const auto& 定义 = 正式.信息->定义;
    using K = 新来源前驱关系结果;
    using P = 新来源前驱治理步骤;
    const bool 是任务 = 定义.结果 == K::需求唯一任务;
    if (是任务 ? 定义.步骤 != P::管理关联任务
        : (定义.结果 != K::同源自我需求 || 定义.步骤 != P::自我采用请求)) throw RS::结构不一致;
    const auto* T = 第三 && 是任务 ? std::get_if<统一关系任务>(第三) : nullptr;
    const auto* D = 第三 && !是任务 ? std::get_if<统一关系需求>(第三) : nullptr;
    if (第三 && !T && !D) throw RS::类型不适用;
    if (T) 上下文.核正式服务任务(*第三);
    if (D) 上下文.核资格(类型::需求,*第三);
    auto 同源 = 上下文.需求_->查询行动请求自我需求(来源->材料);
    using N = 新需求操作状态;
    if (同源.状态 == N::资源失败) throw RS::资源失败;
    if (同源.状态 == N::前提已变化 || 同源.状态 == N::同来源目标冲突) throw RS::前提已变化;
    if (同源.状态 == N::尚未初始化 || 同源.状态 == N::目标内容依赖未就绪) throw RS::依赖未就绪;
    if (同源.状态 == N::认知来源不合法 || 同源.状态 == N::入口拒绝) throw RS::类型不适用;
    if (同源.状态 != N::已找到 && 同源.状态 != N::需求不存在) throw RS::范围未完成;
    if (同源.完整保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(同源.完整保护));
    if (同源.状态 == N::需求不存在) return RS::目标未知;
    if (!同源.信息 || !有效(同源.信息->节点)) throw RS::结构不一致;
    // 查当前直接结果。规则的新建／复用分支并非本次实际发生见证。
    if (!是任务) {
        if (!D) return RS::目标未知;
        return 同源.信息->节点 == D->身份 ? RS::成立 : RS::不成立;
    }
    if (!上下文.任务_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> 任务证据;
    const auto 任务 = 上下文.任务_->读取需求唯一服务任务保护(同源.信息->节点,任务证据);
    using U = 新需求服务任务状态;
    if (任务.状态 == U::资源失败) throw RS::资源失败;
    if (任务.状态 == U::前提已变化) throw RS::前提已变化;
    if (任务.状态 == U::结构损坏 || 任务证据.empty()) throw RS::结构不一致;
    上下文.并入(std::move(任务证据));
    if (任务.状态 == U::无任务 || !T) return RS::目标未知;
    return 任务.任务节点 == T->身份 ? RS::成立 : RS::不成立;
}

} // namespace 海中鱼巣::关系处理内部
