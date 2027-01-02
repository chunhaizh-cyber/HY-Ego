#include "关系处理服务.任务.h"
#include "新_存在类.h"
#include "新_特征类.h"
#include "新_需求类.h"
#include "新_任务类.h"
#include "新_方法类.h"
#include "新_动态类.h"
#include "服务要求.材料合同.h"
#include "新_因果公共类型.h"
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

RS 判断任务采用方法实例(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* T = std::get_if<统一关系任务>(&左);
    const auto* M = std::get_if<统一关系方法实例根>(&右);
    if (!T || !M) throw RS::类型不适用;
    if (!有效(T->身份) || !有效(M->身份)) throw RS::输入不合法;
    if (!上下文.任务_ || !上下文.方法_) throw RS::依赖未就绪;
    std::optional<稳定编码> 实际;
    std::vector<基础联合节点快照> 任务证明;
    const auto 任务状态 = 上下文.任务_->读取任务采用方法实例保护(T->身份,实际,任务证明);
    if (任务状态 != FS::已完成) 特征读失败(任务状态);
    if (任务证明.empty()) throw RS::范围未完成;
    const auto 核实例 = [&](稳定编码 n,bool 已绑定引用) {
        using S = 新_方法类::方法谱系判断状态;
        const auto root = 上下文.方法_->获取混合方法实例(n);
        if (!root) throw 已绑定引用 ? RS::结构不一致 : RS::类型不适用;
        if (root->节点 != n || root->候选方法实例根组.empty()) throw RS::结构不一致;
        for (const auto c : root->候选方法实例根组) {
            std::vector<基础联合节点快照> p;
            switch (上下文.方法_->判断混合实例候选入口保护(n,c,p)) {
            case S::成立: if (p.empty()) throw RS::范围未完成; 上下文.并入(std::move(p)); break;
            case S::不成立: case S::前提已变化: throw RS::前提已变化;
            case S::依赖未就绪: throw RS::依赖未就绪;
            case S::资源失败: throw RS::资源失败;
            default: throw RS::结构不一致;
            }
        }
    };
    if (实际) 核实例(*实际,true);
    if (实际 != M->身份) 核实例(M->身份,false);
    上下文.并入(std::move(任务证明));
    if (!实际) return RS::目标未知;
    return *实际 == M->身份 ? RS::成立 : RS::不成立;
}

RS 判断任务候选查询材料(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* T = std::get_if<统一关系任务>(&左);
    const auto* I = std::get_if<统一关系任务候选材料>(&右);
    const auto* D = 第三 ? std::get_if<统一关系需求>(第三) : nullptr;
    if (!第三) throw RS::未绑定;
    if (!T || !I || !D) throw RS::类型不适用;
    if (!有效(T->身份) || !有效(I->身份) || !有效(D->身份)) throw RS::输入不合法;
    if (!上下文.任务_) throw RS::依赖未就绪;
    上下文.核资格(类型::需求,*第三);
    using S = 新任务治理候选读回状态;
    const auto 读 = [&](稳定编码 n,bool 按材料) {
        std::vector<基础联合节点快照> p;
        auto r = 上下文.任务_->读取关系候选来源保护(n,按材料,p);
        switch (r.状态) {
        case S::已读回有候选: case S::已读回完整无候选:
            if (!r.材料 || p.empty()) throw RS::范围未完成;
            上下文.并入(std::move(p));
            return r.材料;
        case S::材料不存在:
            if (按材料) throw RS::类型不适用;
            if (p.empty()) throw RS::范围未完成;
            上下文.并入(std::move(p));
            return std::optional<新任务候选方法材料>{};
        case S::任务不存在: throw RS::身份不存在;
        case S::尚未初始化: throw RS::依赖未就绪;
        case S::任务状态已变化: throw RS::前提已变化;
        case S::资源失败: throw RS::资源失败;
        default: throw RS::结构不一致;
        }
    };
    const auto 实际 = 读(T->身份,false);
    if (!实际 || 实际->节点 != I->身份) {
        const auto supplied = 读(I->身份,true);
        if (!supplied) throw RS::范围未完成;
        上下文.核资格(类型::需求,统一关系需求{supplied->需求节点});
        if (!实际) return RS::目标未知;
    }
    上下文.核资格(类型::需求,统一关系需求{实际->需求节点});
    return 实际->节点 == I->身份 && 实际->需求节点 == D->身份 ? RS::成立 : RS::不成立;
}

RS 判断任务等待问题就绪(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.任务_ || !上下文.语言_) throw RS::依赖未就绪;
    const auto* T = std::get_if<统一关系任务>(&左);
    const auto* K = std::get_if<统一关系任务依赖键>(&右);
    if (!T || !K) throw RS::类型不适用;
    if (!有效(T->身份) || !有效(K->节点)) throw RS::输入不合法;
    if (K->种类 != 新任务依赖键种类::节点 || 有效(K->特征类型)) throw RS::未支持;
    std::vector<基础联合节点快照> 保护;
    稳定编码 X{};
    bool 可登记 = false;
    const auto r = 上下文.任务_->读取任务正式等待问题键保护(T->身份,K->节点,X,可登记,保护);
    if (r != FS::已完成) 特征读失败(r);
    if (!有效(X) || 保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    新正式发送原提问信息 原问{};
    std::optional<稳定编码> 回复;
    std::vector<基础联合节点快照> 答复保护;
    using Q = 新正式发送原提问状态;
    switch (上下文.语言_->读取问题实际答复保护(K->节点,原问,回复,答复保护)) {
    case Q::已完成: break;
    case Q::资源失败: throw RS::资源失败;
    case Q::前提已变化: throw RS::前提已变化;
    case Q::未找到: case Q::范围未支持: return RS::目标未知;
    default: throw RS::结构不一致;
    }
    if (答复保护.empty() || 原问.原提问.来源 != X) throw RS::前提已变化;
    上下文.并入(std::move(答复保护));
    if (!回复) return 可登记 ? RS::目标未知 : RS::不成立;
    const auto 确认 = 上下文.读正式问题答复(参数{统一关系正式问题{K->节点}},nullptr);
    if (!确认 || std::get<统一关系外设消息>(*确认).身份 != *回复) throw RS::前提已变化;
    return RS::成立;
}

RS 判断执行冻结需求(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.任务_) throw RS::依赖未就绪;
    const auto* X=std::get_if<统一关系执行实例>(&左);
    const auto* D=std::get_if<统一关系需求>(&右);
    if (!X || !D) throw RS::类型不适用;
    if (!有效(X->身份) || !有效(D->身份)) throw RS::输入不合法;
    上下文.核资格(类型::需求,参数{*D}); // 反例也须是真实正式需求。
    稳定编码 T{}, 服务D{};
    std::optional<稳定编码> 被动D;
    std::vector<基础联合节点快照> p;
    const auto r=上下文.任务_->读取关系执行冻结需求保护(X->身份,T,服务D,被动D,p,
        口==登记判断读口::执行被动需求冻结);
    if (r!=FS::已完成) 特征读失败(r);
    if (!有效(T) || !有效(服务D) || p.empty()) throw RS::范围未完成;
    上下文.并入(std::move(p));
    const std::optional<稳定编码> 冻结=口==登记判断读口::执行服务需求冻结
        ? std::optional{服务D} : 被动D;
    if (!冻结) return RS::目标未知;
    if (*冻结!=D->身份) 上下文.核资格(类型::需求,参数{统一关系需求{*冻结}},true);
    return *冻结==D->身份 ? RS::成立 : RS::不成立;
}

RS 判断任务最近执行与执行状态(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.任务_) throw RS::依赖未就绪;
    const bool 取最近 = 口 == 登记判断读口::任务最近执行;
    const auto* X = std::get_if<统一关系执行实例>(取最近 ? &右 : &左);
    const auto* T = 取最近 ? std::get_if<统一关系任务>(&左) : nullptr;
    const auto* 状态 = 取最近 ? nullptr : std::get_if<统一关系任务执行状态>(&右);
    if (!X || (取最近 ? !T : !状态)) throw RS::类型不适用;
    if (!有效(X->身份) || (T && !有效(T->身份))) throw RS::输入不合法;
    if (状态 && (状态->枚举值<static_cast<std::int64_t>(新任务执行状态::执行中)
        || 状态->枚举值>static_cast<std::int64_t>(新任务执行状态::显示已确认))) throw RS::输入不合法;
    const auto 读执行 = [&](稳定编码 n,稳定编码& 归属) {
        std::vector<基础联合节点快照> p;
        新任务执行状态 st{};
        稳定编码 方法{};
        const auto r=上下文.任务_->读取关系执行归属保护(n,归属,方法,p,&st);
        if (r!=FS::已完成) 特征读失败(r);
        if (p.empty()) throw RS::范围未完成;
        上下文.并入(std::move(p));
        return st;
    };
    稳定编码 候选归属{};
    const auto 候选状态=读执行(X->身份,候选归属);
    if (!取最近) return static_cast<std::int64_t>(候选状态)==状态->枚举值 ? RS::成立 : RS::不成立;
    std::optional<稳定编码> 登记最近;
    std::vector<基础联合节点快照> p;
    const auto r=上下文.任务_->读取关系任务最近执行保护(T->身份,登记最近,p);
    if (r!=FS::已完成) 特征读失败(r);
    if (p.empty()) throw RS::范围未完成;
    上下文.并入(std::move(p));
    if (!登记最近) return RS::目标未知;
    auto 归属=候选归属;
    if (*登记最近!=X->身份) (void)读执行(*登记最近,归属);
    if (归属!=T->身份) throw RS::结构不一致;
    return *登记最近==X->身份 ? RS::成立 : RS::不成立;
}

RS 判断执行归属与采用(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.任务_ || !上下文.方法_) throw RS::依赖未就绪;
    const auto* X = std::get_if<统一关系执行实例>(&左);
    const auto* T = std::get_if<统一关系任务>(&右);
    const auto* M = std::get_if<统一关系方法>(&右);
    const bool 取任务 = 口 == 登记判断读口::执行所属任务;
    if (!X || (取任务 ? !T : !M)) throw RS::类型不适用;
    if (!有效(X->身份) || (取任务 ? !有效(T->身份) : !有效(M->身份))) throw RS::输入不合法;
    稳定编码 实际T{},实际M{};
    std::vector<基础联合节点快照> 保护;
    const auto r = 上下文.任务_->读取关系执行归属保护(X->身份,实际T,实际M,保护);
    if (r!=FS::已完成) 特征读失败(r);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    std::vector<稳定编码> 方法组{实际M};
    if (!取任务 && M->身份 != 实际M) 方法组.push_back(M->身份);
    auto 正式 = 上下文.方法_->读取方法执行结构闭包(方法组);
    using S = 新_方法类::执行结构读取状态;
    switch (正式.状态) {
    case S::已读取: break;
    case S::前提已变化: throw RS::前提已变化;
    case S::尚未初始化: throw RS::依赖未就绪;
    case S::方法不存在: throw RS::身份不存在;
    case S::来源不是抽象方法: case S::入口拒绝: throw RS::类型不适用;
    default: throw RS::结构不一致;
    }
    if (正式.完整保护组.empty() || std::ranges::any_of(方法组,[&](auto n) {
        return std::ranges::find(正式.方法组,n,&新方法信息::节点)==正式.方法组.end();
    })) throw RS::范围未完成;
    上下文.并入(std::move(正式.完整保护组));
    if (取任务 && T->身份 != 实际T) {
        bool 不使用该状态 = false;
        std::vector<基础联合节点快照> p;
        const auto 资格 = 上下文.任务_->判断任务当前治理状态保护(T->身份,
            static_cast<std::int64_t>(新任务状态::已建立),不使用该状态,p);
        if (资格!=FS::已完成) 特征读失败(资格);
        if (p.empty()) throw RS::范围未完成;
        上下文.并入(std::move(p));
    }
    const bool 相符 = 取任务 ? T->身份==实际T : M->身份==实际M;
    return 相符 ? RS::成立 : RS::不成立;
}

RS 判断任务治理状态(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* t = std::get_if<统一关系任务>(&左);
    const auto* v = std::get_if<统一关系任务治理状态>(&右);
    if (!t || !v) throw RS::类型不适用;
    if (!有效(t->身份)) throw RS::输入不合法;
    if (!上下文.任务_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> 保护;
    bool 匹配 = false;
    const auto s = 上下文.任务_->判断任务当前治理状态保护(t->身份,v->枚举值,匹配,保护);
    if (s == FS::入口拒绝) throw RS::输入不合法;
    if (s != FS::已完成) 特征读失败(s);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    return 匹配 ? RS::成立 : RS::不成立;
}

RS 判断任务迁移归属(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* t = std::get_if<统一关系任务>(&左);
    const auto* n = std::get_if<统一关系任务迁移记录>(&右);
    if (!t || !n) throw RS::类型不适用;
    if (!有效(t->身份) || !有效(n->身份)) throw RS::输入不合法;
    if (!上下文.任务_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> 保护;
    bool 匹配 = false;
    switch (上下文.任务_->判断任务迁移归属保护(t->身份,n->身份,匹配,保护)) {
    case 特征概念规则状态::已完成: break;
    case 特征概念规则状态::入口拒绝: throw RS::类型不适用;
    case 特征概念规则状态::值不存在: throw RS::输入不合法;
    case 特征概念规则状态::前提已变化: throw RS::前提已变化;
    case 特征概念规则状态::资源失败: throw RS::资源失败;
    default: throw RS::结构不一致;
    }
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    return 匹配 ? RS::成立 : RS::不成立;
}

RS 判断子任务交接(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!第三 || !第四) throw RS::未绑定;
    if (!上下文.任务_) throw RS::依赖未就绪;
    const bool 查接收 = 口 == 登记判断读口::子任务贡献接收;
    const auto* 子 = std::get_if<统一关系任务>(查接收 ? &右 : &左);
    const auto* 父 = 查接收 ? std::get_if<统一关系任务>(&左) : nullptr;
    const auto* K = std::get_if<统一关系任务完成结算>(查接收 ? 第三 : &右);
    const auto* R = 查接收 ? std::get_if<统一关系任务贡献接收>(第四) : nullptr;
    const auto* DP = 查接收 ? nullptr : std::get_if<统一关系需求>(第三);
    const auto* DC = 查接收 ? nullptr : std::get_if<统一关系需求>(第四);
    if (!子 || !K || (查接收 ? (!父 || !R) : (!DP || !DC))) throw RS::类型不适用;
    if (!有效(子->身份) || !有效(K->身份) || (父 && !有效(父->身份)) ||
        (R && !有效(R->身份)) || (DP && (!有效(DP->身份) || !有效(DC->身份))))
        throw RS::输入不合法;
    上下文.核正式服务任务(参数{*子});
    if (父) 上下文.核正式服务任务(参数{*父});
    std::optional<稳定编码> 当前;
    稳定编码 源需求{};
    std::vector<基础联合节点快照> 结算保护;
    const auto S = 上下文.任务_->读取任务完成结算关系保护(
        子->身份,K->身份,当前,源需求,结算保护);
    if (S != FS::已完成) 特征读失败(S);
    if (结算保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(结算保护));
    std::optional<新任务直接子结算接收信息> 接收;
    std::vector<基础联合节点快照> 接收保护;
    const auto 状态 = 上下文.任务_->读取来源结算接收保护(
        K->身份,R ? std::optional{R->身份} : std::nullopt,接收,接收保护);
    if (状态 != FS::已完成) 特征读失败(状态);
    if (接收保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(接收保护));
    if (!接收) return RS::目标未知;
    if (查接收) return 接收->父任务节点 == 父->身份 &&
        接收->子任务节点 == 子->身份 && 接收->节点 == R->身份
        ? RS::成立 : RS::不成立;
    if (!上下文.需求_) throw RS::依赖未就绪;
    上下文.核资格(类型::需求,*第三);
    上下文.核资格(类型::需求,*第四);
    if (接收->子任务节点 != 子->身份) return RS::不成立;
    const auto 治理 = 上下文.需求_->读取需求治理信息(源需求);
    if (!治理) throw RS::范围未完成;
    if (!治理->父需求节点) return RS::目标未知;
    const auto 父需 = *治理->父需求节点;
    std::vector<基础联合节点快照> 父子保护, 归属保护;
    const auto [父子状态,直属] = 上下文.需求_->判断需求直接父子保护(父需,源需求,父子保护);
    if (父子状态 != FS::已完成) 特征读失败(父子状态);
    if (!直属 || 父子保护.empty()) throw RS::前提已变化;
    const auto 归属 = 上下文.任务_->读取需求唯一服务任务保护(父需,归属保护);
    using T = 新需求服务任务状态;
    if (归属.状态 == T::资源失败) throw RS::资源失败;
    if (归属.状态 == T::前提已变化) throw RS::前提已变化;
    if (归属.状态 == T::结构损坏) throw RS::结构不一致;
    if (归属.状态 != T::唯一任务 || 归属.任务节点 != 接收->父任务节点 || 归属保护.empty())
        throw RS::范围未完成;
    上下文.并入(std::move(父子保护));
    上下文.并入(std::move(归属保护));
    return 父需 == DP->身份 && 源需求 == DC->身份 ? RS::成立 : RS::不成立;
}

RS 判断最终消费(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.任务_) throw RS::依赖未就绪;
    const bool 查动作 = 口 == 登记判断读口::最终消费动作;
    const auto* u = std::get_if<统一关系任务最终消费>(&左);
    const auto* k = 查动作 ? nullptr : std::get_if<统一关系任务完成结算>(&右);
    const auto* a = 查动作 ? std::get_if<统一关系动作动态>(&右) : nullptr;
    if (!u || (查动作 ? !a : !k)) throw RS::类型不适用;
    if (!有效(u->身份) || (a && !有效(a->身份)) || (k && !有效(k->身份)))
        throw RS::输入不合法;
    稳定编码 来源{};
    std::optional<稳定编码> 动作;
    std::vector<基础联合节点快照> 消费保护;
    const auto 状态 = 上下文.任务_->读取最终消费来源结算保护(
        u->身份,来源,消费保护,查动作 ? &动作 : nullptr);
    if (状态 != FS::已完成) 特征读失败(状态);
    if (!有效(来源) || 消费保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(消费保护));
    const auto 核正式结算 = [&](稳定编码 n) {
        std::optional<稳定编码> 当前;
        稳定编码 D{};
        std::vector<基础联合节点快照> 保护;
        const auto s = 上下文.任务_->读取任务完成结算关系保护(std::nullopt,n,当前,D,保护);
        if (s != FS::已完成) 特征读失败(s);
        if (保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(保护));
    };
    核正式结算(来源);
    if (查动作) {
        if (!上下文.动态_) throw RS::依赖未就绪;
        const auto 核动作 = [&](稳定编码 n) {
            新动态信息 动态;
            std::vector<基础联合节点快照> 保护;
            const auto s = 上下文.动态_->读取动作身份字段保护(n,动态,保护);
            if (s != FS::已完成) 特征读失败(s);
            if (保护.empty()) throw RS::范围未完成;
            上下文.并入(std::move(保护));
        };
        核动作(a->身份);
        if (动作 && *动作 != a->身份) 核动作(*动作);
        // 消费核心证明合法零额无动作；这并不宣称收尾。
        return 动作 == a->身份 ? RS::成立 : RS::不成立;
    }
    if (来源 != k->身份) 核正式结算(k->身份);
    return 来源 == k->身份 ? RS::成立 : RS::不成立;
}

RS 判断结算前次(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.任务_) throw RS::依赖未就绪;
    const auto* k = std::get_if<统一关系任务完成结算>(&左);
    const auto* p = std::get_if<统一关系任务完成结算>(&右);
    if (!k || !p) throw RS::类型不适用;
    if (!有效(k->身份) || !有效(p->身份)) throw RS::输入不合法;
    const auto 读 = [&](稳定编码 n, std::optional<稳定编码>* 前次) {
        std::optional<稳定编码> 当前;
        稳定编码 D{};
        std::vector<基础联合节点快照> 保护;
        const auto 状态 = 上下文.任务_->读取任务完成结算关系保护(std::nullopt,n,当前,D,保护,前次);
        if (状态 != FS::已完成) 特征读失败(状态);
        if (保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(保护));
    };
    std::optional<稳定编码> 前次;
    读(k->身份,&前次);
    if (k->身份 != p->身份) 读(p->身份,nullptr);
    if (!前次) return RS::目标未知;
    if (*前次 != p->身份) 读(*前次,nullptr);
    return *前次 == p->身份 ? RS::成立 : RS::不成立;
}

RS 判断任务结算与采用(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.任务_) throw RS::依赖未就绪;
    const bool 查任务 = 口 == 登记判断读口::任务当前完成结算;
    const auto* t = 查任务 ? std::get_if<统一关系任务>(&左) : nullptr;
    const auto* d = 查任务 ? nullptr : std::get_if<统一关系需求>(&右);
    const auto* k = std::get_if<统一关系任务完成结算>(查任务 ? &右 : &左);
    if (!k || (查任务 ? !t : !d)) throw RS::类型不适用;
    if (!有效(k->身份) || (t && !有效(t->身份)) || (d && !有效(d->身份)))
        throw RS::输入不合法;
    if (d) 上下文.核资格(类型::需求,右);
    std::optional<稳定编码> 当前;
    稳定编码 冻结需求{};
    std::vector<基础联合节点快照> 保护;
    const auto 状态 = 上下文.任务_->读取任务完成结算关系保护(
        t ? std::optional{t->身份} : std::nullopt,k->身份,当前,冻结需求,保护);
    if (状态 != FS::已完成) 特征读失败(状态);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (查任务 && !当前) return RS::目标未知;
    return (查任务 ? 当前 == k->身份 : 冻结需求 == d->身份) ? RS::成立 : RS::不成立;
}

RS 判断任务最近重启来源(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!第三) throw RS::未绑定;
    if (!上下文.任务_) throw RS::依赖未就绪;
    const auto* t = std::get_if<统一关系任务>(&左);
    const auto* i = std::get_if<统一关系任务重启记录>(&右);
    const auto* d = std::get_if<统一关系需求>(第三);
    if (!t || !i || !d) throw RS::类型不适用;
    if (!有效(t->身份) || !有效(i->身份) || !有效(d->身份)) throw RS::输入不合法;
    std::optional<bool> 匹配;
    std::vector<基础联合节点快照> 保护;
    const auto 状态 = 上下文.任务_->判断任务最近重启来源保护(t->身份,i->身份,d->身份,匹配,保护);
    if (状态 != FS::已完成) 特征读失败(状态);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (!匹配) return RS::目标未知;
    return *匹配 ? RS::成立 : RS::不成立;
}

RS 判断执行分类正式结果(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!第三) throw RS::未绑定;
    if (!上下文.任务_) throw RS::依赖未就绪;
    const auto* x = std::get_if<统一关系执行实例>(&左);
    const auto* k = std::get_if<统一关系执行结果类别>(&右);
    const auto* r = std::get_if<统一关系执行结果记录>(第三);
    if (!x || !k || !r) throw RS::类型不适用;
    if (!有效(x->身份) || !有效(r->身份)) throw RS::输入不合法;
    std::optional<bool> 匹配;
    std::vector<基础联合节点快照> 保护;
    const auto 状态 = 上下文.任务_->判断执行正式结果保护(x->身份,k->值,r->身份,匹配,保护);
    if (状态 != FS::已完成) 特征读失败(状态);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (!匹配) return RS::目标未知;
    return *匹配 ? RS::成立 : RS::不成立;
}

RS 判断当次执行参数绑定(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!第三) throw RS::未绑定;
    if (!上下文.任务_) throw RS::依赖未就绪;
    const auto* x = std::get_if<统一关系执行实例>(&左);
    const auto* pos = std::get_if<统一关系执行参数角色>(&右);
    const auto* v = std::get_if<统一关系当次执行实参>(第三);
    if (!x || !pos || !v) throw RS::类型不适用;
    if (!有效(x->身份) || ((pos->序号 != 0) == 有效(pos->角色)) ||
        v->节点组.empty() || (v->场景 && !有效(*v->场景)) ||
        std::ranges::any_of(v->节点组,[](auto n){return !有效(n);}))
        throw RS::输入不合法;
    std::optional<新方法参数角色绑定> 材料;
    std::vector<基础联合节点快照> 保护;
    const auto 状态 = 上下文.任务_->读取执行参数绑定保护(x->身份,pos->序号,pos->角色,材料,保护);
    if (状态 != FS::已完成) 特征读失败(状态);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (!材料) return RS::目标未知;
    using A = 统一关系执行实参来源;
    统一关系当次执行实参 实际{A::普通世界,材料->世界场景节点,{}};
    if (材料->有序引用) {
        const auto& a = *材料->有序引用;
        switch (a.信息类型) {
        case 新方法参数信息类型::存在: 实际.来源 = A::有序存在; break;
        case 新方法参数信息类型::特征: 实际.来源 = A::有序特征; break;
        case 新方法参数信息类型::词条: 实际.来源 = A::有序词条; break;
        default: throw RS::结构不一致;
        }
        实际.节点组 = {a.信息节点};
    } else if (材料->实际存在节点) {
        实际.节点组 = {*材料->实际存在节点};
        for (const auto& f : 材料->实际特征组) 实际.节点组.push_back(f.特征节点);
    } else if (材料->任务虚拟存在引用) {
        const auto& a = *材料->任务虚拟存在引用;
        实际.来源 = A::任务虚拟存在;
        实际.节点组 = {a.任务节点,a.虚拟存在节点,a.状态特征节点};
        for (const auto& f : 材料->实际特征组) 实际.节点组.push_back(f.特征节点);
    } else if (材料->服务要求分项引用) {
        实际.来源 = A::服务要求分项;
        实际.节点组 = {材料->服务要求分项引用->理解节点};
        实际.分项类别 = static_cast<std::int64_t>(材料->服务要求分项引用->分项);
    } else if (材料->服务要求确认引用) {
        实际.来源 = A::服务要求确认;
        实际.节点组 = {材料->服务要求确认引用->确认节点};
    } else throw RS::结构不一致;
    if (实际.来源 != v->来源 || 实际.节点组.size() != v->节点组.size() ||
        (v->来源 == A::服务要求分项 ? v->分项类别 < 1 || v->分项类别 > 4 : v->分项类别 != 0))
        throw RS::类型不适用;
    std::set<稳定编码> ids(v->节点组.begin(),v->节点组.end());
    if (v->场景) ids.insert(*v->场景);
    auto 参考 = 全局基础数据集.查询节点组完整结构({ids.begin(),ids.end()});
    if (参考.状态 != BS::已完成) 读失败(参考.状态);
    if (参考.节点组.size() != ids.size()) throw RS::范围未完成;
    std::vector<基础联合节点快照> 反例保护;
    for (auto& p : 参考.节点组) {
        if (!p.快照) throw RS::身份不存在;
        反例保护.push_back(std::move(*p.快照));
    }
    上下文.并入(std::move(反例保护));
    return 实际 == *v ? RS::成立 : RS::不成立;
}

RS 判断执行取证与禁止规则(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!第三) throw RS::未绑定;
    if (!上下文.任务_) throw RS::依赖未就绪;
    const bool 查取证 = 口 == 登记判断读口::执行取证方案;
    const auto* x = std::get_if<统一关系执行实例>(&左);
    const auto* target = 查取证 ? std::get_if<统一关系执行取证目标>(&右) : nullptr;
    const auto* channel = 查取证 ? std::get_if<统一关系执行渠道限定>(第三) : nullptr;
    const auto* forbid = 查取证 ? nullptr : std::get_if<统一关系执行禁止目标>(&右);
    const auto* rule = 查取证 ? nullptr : std::get_if<统一关系执行禁止规则>(第三);
    if (!x || (查取证 ? (!target || !channel) : (!forbid || !rule))) throw RS::类型不适用;
    const auto 项 = 查取证 ? target->身份 : forbid->身份;
    if (!有效(x->身份) || !有效(项) || (channel && !有效(channel->身份)))
        throw RS::输入不合法;
    bool 匹配 = false;
    std::vector<基础联合节点快照> 保护;
    const auto 状态 = 上下文.任务_->判断执行取证或禁止结果保护(
        x->身份,项, channel ? std::optional{channel->身份} : std::nullopt,
        rule ? std::optional{rule->值} : std::nullopt,匹配,保护);
    if (状态 == FS::入口拒绝) throw RS::输入不合法;
    if (状态 != FS::已完成) 特征读失败(状态);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    return 匹配 ? RS::成立 : RS::不成立;
}

RS 判断执行阶段序位(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!第三) throw RS::未绑定;
    if (!上下文.任务_) throw RS::依赖未就绪;
    const bool 预计 = 口 == 登记判断读口::执行预计阶段序位;
    const auto* x = std::get_if<统一关系执行实例>(&左);
    const auto* st = 预计 ? nullptr : std::get_if<统一关系状态节点>(&右);
    const auto* 阶段 = 预计 ? std::get_if<统一关系任务预计阶段>(&右) : nullptr;
    const auto* pos = std::get_if<统一关系结构分量序位>(第三);
    if (!x || !pos || (预计 ? !阶段 : !st)) throw RS::类型不适用;
    const auto 目标 = 预计 ? 阶段->身份 : st->身份;
    if (!有效(x->身份) || !有效(目标)) throw RS::输入不合法;
    std::optional<bool> 匹配;
    std::vector<基础联合节点快照> 保护;
    const auto 状态 = 上下文.任务_->判断执行有序材料保护(x->身份,目标,pos->顺序,预计,匹配,保护);
    if (状态 != FS::已完成) 特征读失败(状态);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (!匹配) return RS::目标未知;
    return *匹配 ? RS::成立 : RS::不成立;
}

RS 判断执行评估定位(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.任务_) throw RS::依赖未就绪;
    const auto* x = std::get_if<统一关系执行实例>(&左);
    const auto* a = std::get_if<统一关系任务影响评估>(&右);
    if (!x || !a) throw RS::类型不适用;
    if (!有效(x->身份) || !有效(a->身份)) throw RS::输入不合法;
    bool 匹配 = false;
    稳定编码 D{};
    std::optional<稳定编码> 实际;
    std::vector<基础联合节点快照> 保护;
    const auto 状态 = 上下文.任务_->读取任务影响评估关系保护(
        std::nullopt,a->身份,匹配,D,保护,x->身份,&实际);
    if (状态 != BS::已完成) 读失败(状态);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (!实际) return RS::目标未知;
    return *实际 == a->身份 ? RS::成立 : RS::不成立;
}

RS 判断任务影响评估(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.任务_) throw RS::依赖未就绪;
    const bool 查任务 = 口 == 登记判断读口::任务影响评估成员;
    const auto* t = 查任务 ? std::get_if<统一关系任务>(&左) : nullptr;
    const auto* d = 查任务 ? nullptr : std::get_if<统一关系需求>(&右);
    const auto* a = std::get_if<统一关系任务影响评估>(查任务 ? &右 : &左);
    if (!a || (查任务 ? !t : !d)) throw RS::类型不适用;
    if (!有效(a->身份) || (t && !有效(t->身份)) || (d && !有效(d->身份)))
        throw RS::输入不合法;
    if (d) 上下文.核资格(类型::需求,右);
    bool 匹配 = false;
    稳定编码 评估需求{};
    std::vector<基础联合节点快照> 保护;
    const auto 状态 = 上下文.任务_->读取任务影响评估关系保护(
        t ? std::optional{t->身份} : std::nullopt,a->身份,匹配,评估需求,保护);
    if (状态 == BS::引用不存在) throw RS::范围未完成;
    if (状态 != BS::已完成) 读失败(状态);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (d) 匹配 = 评估需求 == d->身份;
    return 匹配 ? RS::成立 : RS::不成立;
}

RS 判断任务虚拟存在(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* t = std::get_if<统一关系任务>(&左);
    const auto* v = std::get_if<统一关系任务虚拟存在>(&右);
    if (!t || !v) throw RS::类型不适用;
    if (!有效(t->身份) || !有效(v->身份)) throw RS::输入不合法;
    if (!上下文.任务_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> 保护;
    bool 匹配 = false;
    const auto s = 上下文.任务_->判断任务虚拟存在关系保护(t->身份,v->身份,匹配,保护);
    if (s != BS::已完成) 读失败(s);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    return 匹配 ? RS::成立 : RS::不成立;
}

RS 判断任务与方法归类(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const bool 是任务 = 口 == 登记判断读口::任务归类;
    const auto* t = 是任务 ? std::get_if<统一关系任务>(&左) : nullptr;
    const auto* m = 是任务 ? nullptr : std::get_if<统一关系方法>(&左);
    const auto* c = std::get_if<统一关系存在概念>(&右);
    if (!c || (是任务 ? !t : !m)) throw RS::类型不适用;
    if (!有效(c->身份) || (t && !有效(t->身份)) || (m && !有效(m->身份)))
        throw RS::输入不合法;
    using G = 特征成员概念归属;
    特征成员概念归属结果 结果;
    if (是任务) {
        上下文.核正式服务任务(左);
        std::vector<基础联合节点快照> 保护;
        结果 = 上下文.任务_->判定任务集合成员概念保护(t->身份,c->身份,&保护);
        if (结果.状态 != FS::已完成) 特征读失败(结果.状态);
        if (保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(保护));
    } else {
        if (!上下文.方法_) throw RS::依赖未就绪;
        auto 快照 = 全局基础数据集.查询节点组完整结构({m->身份});
        if (快照.状态 != BS::已完成) 读失败(快照.状态);
        if (快照.节点组.size()!=1) throw RS::范围未完成;
        if (!快照.节点组.front().快照) throw RS::身份不存在;
        const auto 方法 = 上下文.方法_->获取方法(m->身份);
        if (!方法 || 方法->节点 != m->身份) throw RS::类型不适用;
        auto 概念 = 上下文.存在_.读取关系正式结构有效内容保护(c->身份);
        using C = 正式结构有效内容读取状态;
        if (概念.状态 == C::前提已变化) throw RS::前提已变化;
        if (概念.状态 == C::资源失败) throw RS::资源失败;
        if (概念.状态 != C::已读取 || !概念.信息 || 概念.完整保护组.empty())
            throw RS::范围未完成;
        上下文.并入({std::move(*快照.节点组.front().快照)});
        上下文.并入(std::move(概念.完整保护组));
        结果 = 上下文.方法_->判定方法集合成员概念(m->身份,c->身份);
        if (结果.状态 != FS::已完成) 特征读失败(结果.状态);
    }
    if (结果.归属 == G::属于) return RS::成立;
    if (结果.归属 == G::不属于) return RS::不成立;
    return RS::目标未知;
}

RS 判断任务建立需求(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto id = 上下文.核正式服务任务(左);
    上下文.核资格(类型::需求,右);
    return 右 == 参数{统一关系需求{id}} ? RS::成立 : RS::不成立;
}

RS 判断任务当前满足需求(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    上下文.核正式服务任务(左);
    上下文.核资格(类型::需求, 右);
    std::optional<稳定编码> 当前;
    std::vector<基础联合节点快照> 保护;
    const auto 状态 = 上下文.任务_->读取当前满足需求保护(std::get<统一关系任务>(左).身份, 当前, 保护);
    if (状态 != FS::已完成) 特征读失败(状态, true);
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    return 当前 && 右 == 参数{统一关系需求{*当前}} ? RS::成立 : RS::不成立;
}

std::vector<参数> 取得任务服务需求集(关系求值& 上下文, const 参数& 输入) {
    if (!上下文.任务_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> 保护;
    const auto r = 上下文.任务_->读取任务服务需求集保护(std::get<统一关系任务>(输入).身份,保护);
    using S = 新任务服务需求集状态;
    if (r.状态 == S::资源失败) throw RS::资源失败;
    if (r.状态 != S::已读取) throw RS::结构不一致;
    if (保护.empty() || r.服务需求组.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    std::vector<参数> 候选;
    for (const auto d : r.服务需求组) {
        上下文.核资格(类型::需求,统一关系需求{d});
        候选.emplace_back(统一关系需求{d});
    }
    return 候选;
}

} // namespace 海中鱼巣::关系处理内部
