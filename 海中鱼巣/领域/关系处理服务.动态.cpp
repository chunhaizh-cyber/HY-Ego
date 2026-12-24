#include "关系处理服务.动态.h"
#include "新_存在类.h"
#include "新_特征类.h"
#include "新_需求类.h"
#include "新_任务类.h"
#include "新_方法类.h"
#include "新_动态类.h"
#include "新_二次特征类.h"
#include "概念_二次特征类.h"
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

RS 判断跨类型变化已发表值(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    using K = 统一关系变化种类;
    using ER = 二次特征输入角色;
    using SRC = 二次特征输入来源种类;
    const auto* x=std::get_if<统一关系变化材料>(&左);
    const auto* y=std::get_if<统一关系变化材料>(&右);
    const auto* v=第三 ? std::get_if<统一关系二次准确I64>(第三) : nullptr;
    if (!第三) throw RS::未绑定;
    if (!x || !y || !v) throw RS::类型不适用;
    if (!有效(x->动态) || !有效(y->动态) || !有效(x->前) || !有效(x->后)
        || !有效(y->前) || !有效(y->后) || !有效(v->类型)
        || x->前==x->后 || y->前==y->后) throw RS::输入不合法;
    if (x->种类!=K::时间 || x->FT || y->种类!=K::特征 || !y->FT
        || x->动态!=y->动态 || x->前!=y->前 || x->后!=y->后) throw RS::未支持;
    if (!有效(*y->FT)) throw RS::输入不合法;
    if (!上下文.动态_ || !上下文.状态_ || !上下文.二次定义_) throw RS::依赖未就绪;
    auto d=上下文.动态_->读取原子动态关系保护(x->动态);
    if (d.前提已变化) throw RS::前提已变化;
    if (d.状态!=BS::已完成) 读失败(d.状态);
    if (!d.信息 || d.保护.empty() || !d.信息->动态概念节点) throw RS::范围未完成;
    上下文.并入(std::move(d.保护));
    if (d.信息->状态节点组!=std::vector<稳定编码>{x->前,x->后}) throw RS::输入不合法;
    const auto 取状态=[&](稳定编码 id) {
        auto r=上下文.状态_->读取状态关系字段保护(id);
        if (r.状态!=BS::已完成) 读失败(r.状态);
        if (!r.信息 || r.信息->节点!=id || r.保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(r.保护));
        return *r.信息;
    };
    const auto f=取状态(x->前),l=取状态(x->后);
    if (f.被描述存在节点!=d.信息->主题存在节点 ||
        l.被描述存在节点!=d.信息->主题存在节点 ||
        f.来源实例特征节点!=l.来源实例特征节点
        || f.强时间.语义!=新状态时间语义::实例绝对UTC
        || l.强时间.语义!=新状态时间语义::实例绝对UTC
        || f.强时间.纳秒>=l.强时间.纳秒) throw RS::结构不一致;
    const auto 取固定域=[&](稳定编码 id) {
        auto r=上下文.特征_.读取关系特征概念定义保护(id);
        if (r.前提已变化) throw RS::前提已变化;
        if (r.状态!=BS::已完成) 读失败(r.状态);
        if (!r.信息 || r.预期节点组.empty()) throw RS::范围未完成;
        上下文.并入(std::move(r.预期节点组));
        return *r.信息;
    };
    const auto fc1=取固定域(f.特征类型概念节点),fc2=取固定域(l.特征类型概念节点);
    if (fc1.类型根!=*y->FT || fc2.类型根!=*y->FT) throw RS::类型不适用;
    上下文.核资格(类型::正式特征类型,统一关系正式特征类型{*y->FT});
    const auto ft=取固定域(*y->FT);
    if (ft.定义.材料类型!=特征概念材料物理类型::I64标量 ||
        ft.定义.比较规则!=特征概念比较规则::I64数值) throw RS::类型不适用;
    if (fc1.定义.单位!=ft.定义.单位 || fc2.定义.单位!=ft.定义.单位) throw RS::单位不适用;
    if (!f.固定准确值 || !l.固定准确值) return RS::当前值未知;
    if (!std::holds_alternative<std::int64_t>(*f.固定准确值)
        || !std::holds_alternative<std::int64_t>(*l.固定准确值)) throw RS::结构不一致;
    bool 本实例=false;
    std::vector<动态概念特征项> items;
    std::vector<基础联合节点快照> p;
    const auto s=上下文.动态_->读取实例动态二次特征完整保护(*d.信息->动态概念节点,x->动态,本实例,items,p);
    if (s!=BS::已完成) 读失败(s);
    if (p.empty()) throw RS::范围未完成;
    上下文.并入(std::move(p));
    if (!本实例) throw RS::未支持;
    const auto 读二次=[&](稳定编码 id) {
        auto r=上下文.二次定义_->读取二次特征定义保护(id);
        if (r.前提已变化) throw RS::前提已变化;
        if (r.状态!=BS::已完成) 读失败(r.状态);
        if (!r.信息 || r.信息->节点!=id || r.预期节点组.empty()) throw RS::范围未完成;
        上下文.并入(std::move(r.预期节点组));
        return *r.信息;
    };
    const std::vector<二次特征概念输入定义> 角色{
        {0,ER::参照变化,SRC::时间变化,std::nullopt},
        {1,ER::目标变化,SRC::特征变化,y->FT}};
    const auto 在域=[](const 特征概念信息& def,std::int64_t n) {
        const auto* 域=std::get_if<std::vector<特征概念I64闭区间>>(&def.值域);
        return 域 && std::ranges::any_of(*域,[&](const auto& i){return i.下界<=n && n<=i.上界;});
    };
    std::optional<动态概念特征项> one;
    std::optional<二次特征概念信息> 定义;
    for (const auto& item:items) {
        if (item.状态间位置!=0) throw RS::结构不一致;
        const auto a=读二次(item.二次特征类型概念节点);
        if (a.二次特征类型根节点!=a.节点) throw RS::结构不一致;
        if (a.算法!=二次特征算法::跨特征类型单位变化 || a.输入定义组!=角色) continue;
        if (one || item.前来源状态节点!=x->前 || item.后来源状态节点!=x->后
            || a.输出特征概念.单位
            || a.输出特征概念.材料类型!=特征概念材料物理类型::I64标量) throw RS::结构不一致;
        one=item;
        定义=a;
    }
    if (!one || !one->准确结果) return RS::当前值未知;
    const auto rv=读二次(one->结果值域概念节点);
    if (rv.二次特征类型根节点!=定义->节点 || !在域(rv.输出特征概念,*one->准确结果)
        || !在域(定义->输出特征概念,*one->准确结果)) throw RS::结构不一致;
    if (v->类型!=定义->节点 || !在域(定义->输出特征概念,v->数值)) throw RS::类型不适用;
    return v->数值==*one->准确结果 ? RS::成立 : RS::不成立;
}

RS 判断复合动态时差(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* host = std::get_if<统一关系动态节点>(&左);
    const auto* before = std::get_if<统一关系状态节点>(&右);
    const auto* after = 第三 ? std::get_if<统一关系状态节点>(第三) : nullptr;
    const auto* diff = 第四 ? std::get_if<统一关系时间差纳秒>(第四) : nullptr;
    if (!host || !before || !after || !diff) throw RS::类型不适用;
    if (!有效(host->身份) || !有效(before->身份) || !有效(after->身份) || diff->值 < 0) throw RS::输入不合法;
    if (!上下文.动态_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> proof;
    bool matches = false;
    using S = 特征概念规则状态;
    switch (上下文.动态_->判断复合动态时差保护(host->身份,before->身份,after->身份,diff->值,matches,proof)) {
    case S::已完成: break;
    case S::值不存在: throw RS::输入不合法;
    case S::材料类型不相容: throw RS::类型不适用;
    case S::读取接口未装配: throw RS::依赖未就绪;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (proof.empty()) throw RS::范围未完成;
    上下文.并入(std::move(proof));
    return matches ? RS::成立 : RS::不成立;
}

RS 判断原子动态端点与归属(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.状态_ || !上下文.动态_) throw RS::依赖未就绪;
    const auto* Δ = std::get_if<统一关系动态节点>(&左);
    if (!Δ) throw RS::类型不适用;
    if (!有效(Δ->身份)) throw RS::输入不合法;
    auto r = 上下文.动态_->读取原子动态关系保护(Δ->身份);
    if (r.前提已变化) throw RS::前提已变化;
    if (r.状态 != BS::已完成) 读失败(r.状态);
    if (!r.信息 || r.信息->节点 != Δ->身份 || r.信息->状态节点组.size() != 2
        || r.保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(r.保护));
    const auto 读状态 = [&](稳定编码 id) {
        auto s = 上下文.状态_->读取状态关系字段保护(id);
        if (s.状态 != BS::已完成) 读失败(s.状态);
        if (!s.信息 || s.信息->节点 != id || s.保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(s.保护));
        return *s.信息;
    };
    const auto 前 = 读状态(r.信息->状态节点组[0]);
    const auto 后 = 读状态(r.信息->状态节点组[1]);
    const auto E = r.信息->主题存在节点;
    if (前.被描述存在节点 != E || 后.被描述存在节点 != E
        || 前.来源实例特征节点 != 后.来源实例特征节点
        || 前.强时间.语义 != 后.强时间.语义 || 前.强时间.纳秒 >= 后.强时间.纳秒)
        throw RS::结构不一致;
    if (口 == 登记判断读口::原子动态概念) {
        const auto* C = std::get_if<统一关系动态概念>(&右);
        if (!C) throw RS::类型不适用;
        if (!有效(C->身份)) throw RS::输入不合法;
        std::vector<基础联合节点快照> 保护;
        const auto 读 = 上下文.动态_->核动态概念关系身份保护(C->身份,保护);
        if (读 != BS::已完成) 读失败(读);
        if (保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(保护));
        if (!r.信息->动态概念节点) throw RS::范围未完成;
        return *r.信息->动态概念节点 == C->身份 ? RS::成立 : RS::不成立;
    }
    if (口 == 登记判断读口::原子动态主题) {
        上下文.核存在资格(E);
        上下文.核资格(类型::存在,右);
        return 右 == 参数{E} ? RS::成立 : RS::不成立;
    }
    const auto* St = std::get_if<统一关系状态节点>(&右);
    if (!St) throw RS::类型不适用;
    if (!有效(St->身份)) throw RS::输入不合法;
    if (St->身份 != 前.节点 && St->身份 != 后.节点) (void)读状态(St->身份);
    return St->身份 == (口 == 登记判断读口::原子动态前 ? 前.节点 : 后.节点)
        ? RS::成立 : RS::不成立;
}

RS 判断动作治理定义(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* a = std::get_if<统一关系动作动态>(&左);
    const auto* dc = std::get_if<统一关系动态概念>(&右);
    if (!a || !dc) throw RS::类型不适用;
    if (!有效(a->身份) || !有效(dc->身份)) throw RS::输入不合法;
    if (!上下文.动态_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> proof;
    bool matched = false;
    using S = 特征概念规则状态;
    switch (上下文.动态_->判断治理动作定义保护(a->身份,dc->身份,matched,proof)) {
    case S::已完成: break;
    case S::值不存在: return RS::目标未知;
    case S::材料类型不相容: case S::规则不支持: throw RS::类型不适用;
    case S::读取接口未装配: throw RS::依赖未就绪;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (proof.empty()) throw RS::范围未完成;
    上下文.并入(std::move(proof));
    return matched ? RS::成立 : RS::不成立;
}

RS 判断动作适用角色与规格(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.动态_) throw RS::依赖未就绪;
    if (!第三) throw RS::未绑定;
    const auto 取定义 = [&](稳定编码 id) {
        if (!有效(id)) throw RS::输入不合法;
        auto r = 上下文.动态_->读取动作概念关系定义保护(id);
        using S = 动作概念定义保护状态;
        if (r.状态 == S::前提已变化) throw RS::前提已变化;
        if (r.状态 == S::概念不存在) throw RS::类型不适用;
        if (!r.信息 || r.信息->节点 != id || !r.信息->动作定义 || r.完整保护组.empty())
            throw RS::范围未完成;
        上下文.并入(std::move(r.完整保护组));
        return std::move(*r.信息->动作定义);
    };
    if (口 == 登记判断读口::动作概念适用角色) {
        const auto* 动作 = std::get_if<统一关系动态概念>(&左);
        const auto* 位置 = std::get_if<统一关系动作概念位置>(&右);
        const auto* 范围 = std::get_if<统一关系存在概念>(第三);
        if (!动作 || !位置 || !范围) throw RS::类型不适用;
        if (*位置 != 统一关系动作概念位置::执行主体 && *位置 != 统一关系动作概念位置::作用目标)
            throw RS::输入不合法;
        上下文.核资格(类型::存在概念,参数{*范围});
        const auto d = 取定义(动作->身份);
        const auto& role = *位置 == 统一关系动作概念位置::执行主体 ? d.执行主体 : d.作用目标;
        if (!role.存在概念节点) return RS::目标未知;
        return role.存在概念节点 == 范围->身份 ? RS::成立 : RS::不成立;
    }
    const auto* 动作 = std::get_if<统一关系治理动作定义材料>(&左);
    const auto* 位置 = std::get_if<统一关系动作参数角色>(&右);
    const auto* 规格 = std::get_if<统一关系动作参数规格引用>(第三);
    if (!动作 || !位置 || !规格) throw RS::类型不适用;
    if (!有效(动作->身份) || !有效(位置->身份) || !有效(规格->角色)) throw RS::输入不合法;
    const auto 实际 = 取定义(动作->动作概念);
    if (实际.能力定义节点 != 动作->身份 || 实际.能力类别 != 动作能力定义类别::内部治理能力)
        throw RS::类型不适用;
    const auto 参照 = 规格->身份 == 动作->动作概念 ? 实际 : 取定义(规格->身份);
    if (参照.能力类别 != 动作能力定义类别::内部治理能力) throw RS::类型不适用;
    const auto a = std::ranges::find(实际.参数规格组,位置->身份,&动作参数规格::参数角色节点);
    const auto b = std::ranges::find(参照.参数规格组,规格->角色,&动作参数规格::参数角色节点);
    if (b == 参照.参数规格组.end()) throw RS::输入不合法;
    if (a == 实际.参数规格组.end()) return RS::目标未知;
    return *a == *b ? RS::成立 : RS::不成立;
}

RS 判断动作冻结能力(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    if (!上下文.动态_) throw RS::依赖未就绪;
    const auto* A = std::get_if<统一关系动作动态>(&左);
    const auto* 能力 = std::get_if<统一关系动作能力材料>(&右);
    if (!A || !能力) throw RS::类型不适用;
    if (!有效(A->身份) || !有效(能力->身份)) throw RS::输入不合法;
    std::optional<bool> matched;
    std::vector<基础联合节点快照> p;
    switch (上下文.动态_->判断动作冻结能力保护(A->身份,能力->身份,matched,p)) {
    case FS::已完成: break;
    case FS::值不存在: throw RS::身份不存在;
    case FS::材料类型不相容: throw RS::类型不适用;
    case FS::规则不支持: throw RS::未支持;
    case FS::读取接口未装配: throw RS::依赖未就绪;
    case FS::资源失败: throw RS::资源失败;
    case FS::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (p.empty()) throw RS::范围未完成;
    上下文.并入(std::move(p));
    if (!matched) return RS::目标未知;
    return *matched ? RS::成立 : RS::不成立;
}

RS 判断动作治理来源(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* a = std::get_if<统一关系动作动态>(&左);
    const auto* t = std::get_if<统一关系任务迁移记录>(&右);
    const auto* m = std::get_if<统一关系方法学习记录>(&右);
    if (!a || (!t && !m)) throw RS::类型不适用;
    const auto expected = t ? t->身份 : m->身份;
    if (!有效(a->身份) || !有效(expected)) throw RS::输入不合法;
    if (!上下文.动态_) throw RS::依赖未就绪;
    using K = 新动作目标种类;
    using S = 特征概念规则状态;
    const auto fail = [](S s) {
        switch (s) {
        case S::材料类型不相容: case S::规则不支持: case S::入口拒绝: throw RS::类型不适用;
        case S::值不存在: throw RS::输入不合法;
        case S::读取接口未装配: throw RS::依赖未就绪;
        case S::资源失败: throw RS::资源失败;
        case S::前提已变化: throw RS::前提已变化;
        default: throw RS::结构不一致;
        }
    };
    auto k = K::普通存在;
    稳定编码 actual;
    std::vector<基础联合节点快照> proof;
    const auto s = 上下文.动态_->读取治理动作来源保护(a->身份,actual,k,proof);
    if (s != S::已完成) fail(s);
    if (proof.empty()) throw RS::范围未完成;
    上下文.并入(std::move(proof));
    const auto 验来源 = [&](稳定编码 id,K kind,bool 是实际) {
        std::vector<基础联合节点快照> p;
        if (kind == K::任务虚拟存在) {
            if (!上下文.任务_) throw RS::依赖未就绪;
            const auto record = 上下文.任务_->读取任务状态迁移记录(id);
            if (!record) throw (是实际 ? RS::结构不一致 : RS::类型不适用);
            bool yes = false;
            const auto status = 上下文.任务_->判断任务迁移归属保护(record->任务引用.任务节点,id,yes,p);
            if (status != S::已完成) fail(status);
            if (!yes) throw RS::前提已变化;
        } else if (kind == K::方法虚拟存在) {
            if (!上下文.方法_) throw RS::依赖未就绪;
            const auto record = 上下文.方法_->读取方法学习记录(id);
            if (!record) throw (是实际 ? RS::结构不一致 : RS::类型不适用);
            using M = 新_方法类::方法谱系判断状态;
            switch (上下文.方法_->判断学习记录方法归属保护(id,record->方法引用.方法节点,p)) {
            case M::成立: break;
            case M::不成立: case M::前提已变化: throw RS::前提已变化;
            case M::依赖未就绪: throw RS::依赖未就绪;
            case M::资源失败: throw RS::资源失败;
            default: throw RS::结构不一致;
            }
        } else throw RS::类型不适用;
        if (p.empty()) throw RS::范围未完成;
        上下文.并入(std::move(p));
    };
    const auto expectedKind = t ? K::任务虚拟存在 : K::方法虚拟存在;
    验来源(actual,k,true);
    if (actual != expected || k != expectedKind) 验来源(expected,expectedKind,false);
    return actual == expected && k == expectedKind ? RS::成立 : RS::不成立;
}

RS 判断动作治理目标(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* a = std::get_if<统一关系动作动态>(&左);
    const auto* target = std::get_if<统一关系任务虚拟存在>(&右);
    if (!a || !target) throw RS::类型不适用;
    if (!有效(a->身份) || !有效(target->身份)) throw RS::输入不合法;
    if (!上下文.动态_ || !上下文.任务_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> proof;
    新动态信息 action{};
    using S = 特征概念规则状态;
    switch (上下文.动态_->读取动作身份字段保护(a->身份,action,proof)) {
    case S::已完成: break;
    case S::材料类型不相容: throw RS::类型不适用;
    case S::值不存在: throw RS::输入不合法;
    case S::读取接口未装配: throw RS::依赖未就绪;
    case S::资源失败: throw RS::资源失败;
    case S::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (proof.empty()) throw RS::范围未完成;
    上下文.并入(std::move(proof));
    if (action.动作目标种类 != 新动作目标种类::任务虚拟存在) throw RS::类型不适用;
    if (!action.动作目标任务虚拟存在) throw RS::结构不一致;
    const auto& actual = *action.动作目标任务虚拟存在;
    const auto check = [&](稳定编码 id) {
        std::vector<基础联合节点快照> p;
        bool matched = false;
        const auto s = 上下文.任务_->判断任务虚拟存在关系保护(actual.任务节点,id,matched,p);
        if (s != BS::已完成) 读失败(s);
        if (p.empty()) throw RS::范围未完成;
        上下文.并入(std::move(p));
        return matched;
    };
    if (!check(actual.虚拟存在节点)) throw RS::结构不一致;
    if (actual.虚拟存在节点 == target->身份) return RS::成立;
    if (check(target->身份)) throw RS::结构不一致;
    return RS::不成立;
}

RS 判断动作时间与作用特征(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* a = std::get_if<统一关系动作动态>(&左);
    const auto* t = std::get_if<统一关系强时间材料>(&右);
    const auto* f = std::get_if<统一关系特征实例>(&右);
    const bool 是时间 = 口 == 登记判断读口::动作发生时间;
    if (!a || (是时间 ? !t : !f)) throw RS::类型不适用;
    if (!有效(a->身份)) throw RS::输入不合法;
    if (是时间 && ((t->语义 != 1 && t->语义 != 2) || t->纳秒 < 0)) throw RS::输入不合法;
    if (!是时间 && !有效(f->身份)) throw RS::输入不合法;
    if (!上下文.动态_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> 保护;
    新动态信息 action{};
    switch (上下文.动态_->读取动作身份字段保护(a->身份,action,保护)) {
    case 特征概念规则状态::已完成: break;
    case 特征概念规则状态::材料类型不相容: throw RS::类型不适用;
    case 特征概念规则状态::值不存在: throw RS::输入不合法;
    case 特征概念规则状态::读取接口未装配: throw RS::依赖未就绪;
    case 特征概念规则状态::资源失败: throw RS::资源失败;
    case 特征概念规则状态::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    if (是时间) {
        if (!action.动作时间) throw RS::结构不一致;
        const auto& actual = *action.动作时间;
        return *t == 统一关系强时间材料{static_cast<std::int64_t>(actual.语义),actual.纳秒}
            ? RS::成立 : RS::不成立;
    }
    if (action.动作目标种类 != 新动作目标种类::任务虚拟存在
        && action.动作目标种类 != 新动作目标种类::方法虚拟存在)
        throw RS::类型不适用; // 本片只开放可用已有正式证据核验的治理动作。
    if (!上下文.特征_.是特征节点(f->身份)) throw RS::类型不适用;
    if (!action.动作目标特征节点 || !上下文.特征_.是特征节点(*action.动作目标特征节点))
        return RS::目标未知;
    const auto capture = [&](稳定编码 id) {
        auto head = 上下文.特征_.读取特征头保护(id);
        using H = 新特征头保护状态;
        switch (head.状态) {
        case H::已读取: break;
        case H::前提已变化: case H::特征不存在: throw RS::前提已变化;
        case H::依赖未就绪: throw RS::依赖未就绪;
        case H::资源失败: throw RS::资源失败;
        default: throw RS::结构不一致;
        }
        if (!head.信息 || head.信息->特征节点 != id || head.完整保护.empty()) throw RS::范围未完成;
        上下文.并入(std::move(head.完整保护));
    };
    capture(*action.动作目标特征节点);
    if (f->身份 != *action.动作目标特征节点) capture(f->身份);
    return f->身份 == *action.动作目标特征节点 ? RS::成立 : RS::不成立;
}

RS 判断复合动态成员(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* a = std::get_if<统一关系动态节点>(&左);
    const auto* b = std::get_if<统一关系动态节点>(&右);
    if (!a || !b) throw RS::类型不适用;
    if (!有效(a->身份) || !有效(b->身份)) throw RS::输入不合法;
    if (!上下文.动态_) throw RS::依赖未就绪;
    bool matched = false;
    std::vector<基础联合节点快照> p;
    using S = 特征概念规则状态;
    switch (上下文.动态_->判断复合动态成员保护(a->身份,b->身份,matched,p)) {
    case S::已完成: break;
    case S::值不存在: throw RS::输入不合法;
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

RS 判断动作结果来源(关系求值& 上下文, const 判断实参& 绑定) {
    const auto& [口, 左, 右, 第三, 第四] = 绑定;
    const auto* a = std::get_if<统一关系动作动态>(&左);
    const auto* d = std::get_if<统一关系动态节点>(&右);
    if (!a || !d) throw RS::类型不适用;
    if (!有效(a->身份) || !有效(d->身份)) throw RS::输入不合法;
    if (!上下文.动态_) throw RS::依赖未就绪;
    std::vector<基础联合节点快照> 保护;
    bool 匹配 = false;
    const auto kind = 口 == 登记判断读口::动作致变
        ? 新动作结果关系类型::导致变化 : 新动作结果关系类型::观察取得;
    switch (上下文.动态_->判断动作结果关系保护(a->身份,d->身份,kind,匹配,保护)) {
    case 特征概念规则状态::已完成: break;
    case 特征概念规则状态::材料类型不相容: throw RS::类型不适用;
    case 特征概念规则状态::读取接口未装配: throw RS::依赖未就绪;
    case 特征概念规则状态::资源失败: throw RS::资源失败;
    case 特征概念规则状态::前提已变化: throw RS::前提已变化;
    default: throw RS::结构不一致;
    }
    if (保护.empty()) throw RS::范围未完成;
    上下文.并入(std::move(保护));
    return 匹配 ? RS::成立 : RS::不成立;
}

} // namespace 海中鱼巣::关系处理内部
