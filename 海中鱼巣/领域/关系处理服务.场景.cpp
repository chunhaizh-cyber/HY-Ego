#include "关系处理服务.场景.h"
#include "新_存在类.h"
#include "新_特征类.h"
#include "新_需求类.h"
#include "新_任务类.h"
#include "新_方法类.h"
#include "新_动态类.h"
#include "新_场景类.h"
#include "世界挂接.全局根.h"
#include "概念_名称关系类.h"
#include "新_词类.h"
#include "新_语言类.h"
#include "新_自然语言世界树类.h"

#include <algorithm>
#include <array>
#include <map>
#include <new>
#include <stdexcept>
#include <tuple>

namespace 海中鱼巣::关系处理内部 {

RS 判断来源子场景(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 父 = std::get_if<统一关系普通场景>(&左);
    const auto* 来源 = std::get_if<统一关系子场景来源节点>(&右);
    if (!第三) throw RS::未绑定;
    const auto* 子 = std::get_if<统一关系普通场景>(第三);
    if (!父 || !来源 || !子) throw RS::类型不适用;
    if (!有效(父->身份) || !有效(来源->身份) || !有效(子->身份)) throw RS::输入不合法;
    if (!上下文.场景_) throw RS::依赖未就绪;
    auto 读 = 上下文.场景_->读取来源子场景(父->身份,来源->身份);
    using S = 新来源子场景状态;
    switch (读.状态) {
    case S::已存在: case S::未建立: break;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    default: throw RS::类型不适用;
    }
    if (读.完整保护.empty()
        || (读.状态 == S::已存在 && (!读.信息 || 读.信息->父场景节点 != 父->身份
            || 读.信息->来源节点 != 来源->身份))
        || (读.状态 == S::未建立 && 读.信息)) throw RS::结构不一致;
    const bool 成员 = 读.信息 && 读.信息->场景节点 == 子->身份;
    if (!成员) {
        auto 资格 = 上下文.场景_->读取指定场景范围保护(子->身份);
        using R = 新场景范围成员读取状态;
        if (资格.范围.状态 == R::资源失败) throw RS::资源失败;
        if (资格.范围.状态 == R::读取已变化) throw RS::前提已变化;
        if (资格.范围.状态 == R::不属本树 || 资格.范围.状态 == R::起点不可读) throw RS::类型不适用;
        if (资格.范围.状态 != R::已完成 || 资格.范围.起始场景节点 != 子->身份
            || 资格.完整保护.empty()) throw RS::结构不一致;
        上下文.并入(std::move(资格.完整保护));
    }
    上下文.并入(std::move(读.完整保护));
    return 成员 ? RS::成立 : RS::不成立;
}

RS 判断世界根挂接(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* 总根 = std::get_if<统一关系物理世界总根>(&左);
    const auto* 节点 = std::get_if<统一关系普通场景>(&右);
    if (!总根 || !节点) throw RS::类型不适用;
    if (!有效(总根->身份) || !有效(节点->身份)) throw RS::输入不合法;
    std::vector<基础联合节点快照> proof;
    const auto 根 = 新_全局根类::完整读回(&proof);
    using R = 全局根操作状态;
    if (根.状态 == R::资源失败) throw RS::资源失败;
    if (根.状态 == R::入口拒绝) throw RS::依赖未就绪;
    if (根.状态 != R::已完成 || !根.全局根节点 || proof.empty()) throw RS::结构不一致;
    if (总根->身份 != *根.全局根节点) throw RS::类型不适用;
    const bool 成员 = std::ranges::find(根.挂接组,节点->身份,&世界根挂接信息::世界根节点)
        != 根.挂接组.end();
    if (!成员) {
        // 只在已有正式场景资格时作否定，不能把任意有效编码当作场景。
        if (!上下文.场景_) throw RS::依赖未就绪;
        auto s = 上下文.场景_->读取指定场景范围保护(节点->身份);
        using G = 新场景范围成员读取状态;
        switch (s.范围.状态) {
        case G::已完成: break;
        case G::起点不可读: case G::不属本树: throw RS::类型不适用;
        case G::读取已变化: throw RS::前提已变化;
        case G::资源失败: throw RS::资源失败;
        default: throw RS::结构不一致;
        }
        if (s.范围.起始场景节点 != 节点->身份 || s.完整保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(s.完整保护));
    }
    上下文.并入(std::move(proof));
    return 成员 ? RS::成立 : RS::不成立;
}

RS 判断场景边界与记录(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.场景_) throw RS::依赖未就绪;
    const auto* 场景 = std::get_if<统一关系普通场景>(&左);
    if (!场景) throw RS::类型不适用;
    using K = 新场景引用组种类;
    K 种类;
    稳定编码 id;
    if (口 == 登记判断读口::场景边界) {
        const auto* v = std::get_if<稳定编码>(&右);
        if (!v) throw RS::类型不适用;
        id = *v; 种类 = K::边界;
    } else if (口 == 登记判断读口::场景状态记录) {
        const auto* v = std::get_if<统一关系状态节点>(&右);
        if (!v) throw RS::类型不适用;
        id = v->身份; 种类 = K::状态;
    } else {
        const auto* v = std::get_if<统一关系动态节点>(&右);
        if (!v) throw RS::类型不适用;
        id = v->身份; 种类 = K::动态;
    }
    if (!有效(id) || !有效(场景->身份)) throw RS::输入不合法;
    std::vector<基础联合节点快照> 保护;
    bool 匹配 = false;
    using S = 新场景范围成员读取状态;
    switch (上下文.场景_->判断场景正式引用组保护(场景->身份,种类,id,匹配,保护)) {
    case S::已完成: break;
    case S::根不可读: throw RS::依赖未就绪;
    case S::读取已变化: throw RS::前提已变化;
    case S::资源失败: throw RS::资源失败;
    case S::起点不可读: throw RS::身份不存在;
    case S::不属本树: throw RS::类型不适用;
    default: throw RS::结构不一致;
    }
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    return 匹配 ? RS::成立 : RS::不成立;
}

RS 判断场景成员与范围(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.场景_) throw RS::依赖未就绪;
    const auto 读范围 = [&](const 参数& 输入) {
        const auto* s = std::get_if<统一关系普通场景>(&输入);
        if (!s) throw RS::类型不适用;
        if (!有效(s->身份)) throw RS::输入不合法;
        auto r = 上下文.场景_->读取指定场景范围保护(s->身份);
        using S = 新场景范围成员读取状态;
        switch (r.范围.状态) {
        case S::已完成: break;
        case S::根不可读: throw RS::依赖未就绪;
        case S::读取已变化: throw RS::前提已变化;
        case S::资源失败: throw RS::资源失败;
        case S::起点不可读: throw RS::身份不存在;
        case S::不属本树: throw RS::类型不适用;
        default: throw RS::结构不一致;
        }
        if (r.范围.起始场景节点 != s->身份 || !r.范围.根场景节点 || r.完整保护.empty())
            throw RS::范围未完成;
        上下文.并入(std::move(r.完整保护));
        return std::move(r.范围);
    };
    if (口 == 登记判断读口::场景直接成员) {
        const auto* 起点 = std::get_if<统一关系普通场景>(&左);
        if (!起点 || !std::holds_alternative<稳定编码>(右)) throw RS::类型不适用;
        auto 读 = 关系处理服务::读取场景成员视图(*上下文.场景_,
            {起点->身份, 关系视图深度::直接成员}, std::get<稳定编码>(右));
        if (读.状态 != RS::已完整枚举) throw 读.状态;
        上下文.核资格(类型::存在,右);
        上下文.并入(std::move(读.正式读据));
        return 读.成员.empty() ? RS::不成立 : RS::成立;
    }
    const auto 范围 = 读范围(左);
    if (口 == 登记判断读口::场景直接父子) {
        const auto 子 = 读范围(右);
        if (子.根场景节点 != 范围.根场景节点) throw RS::类型不适用;
        return 子.直接父场景节点 == 范围.起始场景节点 ? RS::成立 : RS::不成立;
    }
    const auto* 模式 = std::get_if<统一关系场景范围形态>(&右);
    if (!模式 || !第三) throw RS::类型不适用;
    using M = 统一关系场景范围形态;
    if (*模式 != M::含起点 && *模式 != M::严格后代) throw RS::输入不合法;
    const auto 成员 = 读范围(*第三);
    if (成员.根场景节点 != 范围.根场景节点) throw RS::类型不适用;
    const auto id = *成员.起始场景节点;
    if (id == 范围.起始场景节点 && *模式 == M::严格后代) return RS::不成立;
    return std::ranges::find(范围.场景成员组,id,&新场景范围成员项::场景节点) != 范围.场景成员组.end()
        ? RS::成立 : RS::不成立;
}

RS 判断自我场景(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* self = std::get_if<稳定编码>(&左);
    const auto* place = std::get_if<统一关系普通场景>(&右);
    if (!self || !place) throw RS::类型不适用;
    if (!有效(*self) || !有效(place->身份)) throw RS::输入不合法;
    if (!上下文.自我场景_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> p;
    const auto result = 上下文.自我场景_->判断正式自我场景(*self,place->身份,
        口 == 登记判断读口::自我原场景,p);
    if (result != RS::成立 && result != RS::不成立 && result != RS::目标未知) throw result;
    if (result != RS::目标未知 && p.empty()) throw RS::范围未完成;
    上下文.并入(std::move(p));
    return result;
}

RS 判断治理虚拟参与(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* g = std::get_if<统一关系治理场景>(&左);
    const auto* role = std::get_if<统一关系治理参与角色>(&右);
    if (!g || !role || !第三) throw RS::类型不适用;
    const auto* t = std::get_if<统一关系任务虚拟存在>(第三);
    const auto* m = std::get_if<统一关系方法虚拟存在>(第三);
    using R = 统一关系治理参与角色;
    using K = 新治理参与者种类;
    if ((*role != R::任务虚拟存在 && *role != R::方法虚拟存在)
        || (*role == R::任务虚拟存在 ? !t : !m)) throw RS::类型不适用;
    const auto id = t ? t->身份 : m->身份;
    if (!有效(g->身份) || !有效(id)) throw RS::输入不合法;
    if (!上下文.治理场景_) throw RS::依赖未就绪;
    bool matched = false;
    std::vector<基础联合节点快照> p;
    using S = 特征概念规则状态;
    switch (上下文.治理场景_->判断治理虚拟参与保护(g->身份,t ? K::任务虚拟存在 : K::方法虚拟存在,id,matched,p)) {
    case S::已完成: break;
    case S::规则不支持: case S::材料类型不相容: throw RS::类型不适用;
    case S::读取接口未装配: throw RS::依赖未就绪;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (p.empty()) throw RS::范围未完成;
    上下文.并入(std::move(p));
    return matched ? RS::成立 : RS::不成立;
}

RS 判断治理场景(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* t = std::get_if<统一关系任务>(&左);
    const auto* m = std::get_if<统一关系方法>(&左);
    const auto* g = std::get_if<统一关系治理场景>(&右);
    const bool method = 口 == 登记判断读口::方法治理场景;
    if (!g || (method ? !m : !t)) throw RS::类型不适用;
    const auto owner = method ? m->身份 : t->身份;
    if (!有效(owner) || !有效(g->身份)) throw RS::输入不合法;
    if (!上下文.治理场景_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> 保护;
    bool 匹配 = false;
    using S = 特征概念规则状态;
    switch (上下文.治理场景_->判断治理场景归属保护(owner,g->身份,method,匹配,保护)) {
    case S::已完成: break;
    case S::值不存在: return RS::目标未知;
    case S::材料类型不相容: throw RS::类型不适用;
    case S::读取接口未装配: throw RS::依赖未就绪;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    return 匹配 ? RS::成立 : RS::不成立;
}

} // namespace 海中鱼巣::关系处理内部
