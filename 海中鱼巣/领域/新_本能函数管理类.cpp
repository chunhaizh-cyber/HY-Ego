#include "新_本能函数管理类.h"

#include <condition_variable>
#include "../核心/容错检查.h"

#include "新_任务类.h"
#include "语言分界.数据.h"
#include "数据服务.词典材料类.h"
#include "任务.学习查找.h"
#include "概念_存在类.h"
#include "概念_特征类.h"
#include <stdexcept>
#include <algorithm>
#include <map>
#include <mutex>
#include <new>
#include <set>
#include <string>

namespace 海中鱼巣 {
namespace {

std::mutex 本能函数管理互斥;
struct 已登记本能 { 新本能函数 函数; 新本能筹办声明 声明; };
std::map<std::string, 已登记本能, std::less<>> 本能函数登记表;

std::optional<std::uint32_t> 分词结果分支(新语言范围特征种类 输出) {
    if (输出==新语言范围特征种类::分词候选材料) return 0;
    if (输出==新语言范围特征种类::有效分界结果) return 1;
    return {};
}

std::optional<std::uint32_t> 准入结果分支(新语言范围特征种类 输出) {
    if (输出==新语言范围特征种类::词条准入结果) return 0;
    return {};
}

bool 归类参数相符(const 新方法信息& m,稳定编码 FT,const 新词典归类信息概念组& 类) {
    using P=新方法参数信息类型;
    if (m.本能函数登记名!=新本能函数登记名_按归类材料挂接词条 || m.实现方式!=新方法实现方式::本能
        || m.行为!=新方法行为::改变 || m.执行分支组.size()!=1 || m.参数规格组.size()!=4
        || m.方法头.作用存在概念组.size()!=1 || !m.初始必要条件
        || std::ranges::find(m.登记结果组,新方法登记结果项{1,{},FT})==m.登记结果组.end()) return false;
    for (const auto& p:m.参数规格组) if (!p.有序规格) return false;
    const auto& 自身=*m.参数规格组[3].有序规格;
    return *m.参数规格组[0].有序规格==新方法有序参数规格{1,P::词条,m.方法头.作用存在概念组.front(),{FT},0}
        && *m.参数规格组[1].有序规格==新方法有序参数规格{2,P::特征,FT,{},1}
        && *m.参数规格组[2].有序规格==新方法有序参数规格{3,P::存在,类.材料范围,{},0}
        && 自身.序号==4 && 自身.信息类型==P::存在 && 有效(自身.范围概念节点)
        && !自身.所属存在位置 && 自身.必需特征类型组.empty();
}

bool 查阅参数相符(const 新方法信息& m,稳定编码 类型) {
    return m.执行分支组.size()==1 && m.参数规格组.size()==6 && m.初始必要条件
        && m.行为==新方法行为::读取 && m.实现方式==新方法实现方式::本能
        && std::ranges::find(m.登记结果组,新方法登记结果项{1,{},类型})!=m.登记结果组.end();
}

bool 核查阅来源条件(const 新方法条件结果信息& pair,const 概念_存在类& 服务) {
    bool 同键=false,批次=false,定位=false;
    for (const auto& c:pair.条件.条件项组) {
        if (c.参数序号==1 && c.存在概念节点) {
            const auto k=服务.读取词条同键范围(*c.存在概念节点);
            if (k.状态==新词条同键操作状态::资源失败) throw std::bad_alloc{};
            同键|=k.状态==新词条同键操作状态::已读取 && k.信息.has_value();
        }
        if (c.参数序号==5 && c.特征类型概念节点 && c.特征值域概念节点) 批次=true;
        if (c.参数序号==6 && c.特征类型概念节点 && c.精确数值域
            && c.精确数值域->下界==c.精确数值域->上界) 定位=true;
    }
    return 同键 && 批次 && 定位 && pair.条件.关系规则==新方法项关系规则::全部成立;
}

// 只读取方法声明中指定的来源；执行中的绑定由任务按 X 原样复用。
bool 查阅限定材料(const 新方法信息& m,const 新需求信息& D,const 新本能取材环境& 环境,
    bool 冻结,新本能限定材料& out) {
    const auto* 工厂=环境.查阅;
    if (!工厂 || !工厂->支持任务方法(m.节点) || !out.执行者) return false;
    out.限定全部存在=true;
    if (冻结) return true;
    out.位置={{1,D.目标存在节点},{4,*out.执行者}};
    const auto r=工厂->读取定向学习来源(m.节点);
    if (r.状态==新词典运行状态::资源失败) throw std::bad_alloc{};
    if (r.状态==新词典运行状态::未装配) return false;
    if (r.状态==新词典运行状态::已就绪 && !r.来源) throw std::logic_error("missing directed source");
    if (r.来源) {
        out.位置.emplace(3,r.来源->来源存在);
        out.位置.emplace(5,r.来源->批次特征);
        out.位置.emplace(6,r.来源->定位特征);
    }
    return true;
}

新任务方法选择状态 核询问前提(const 新需求信息& Q,const 新_需求类& 需求服务_,
    const 概念_存在类& 存在概念服务_,const 概念_特征类& 特征概念服务_) {
    using S=新任务方法选择状态;
    if (!Q.目标.引用内容定位 || Q.目标.引用内容定位->正式内容路径.size()!=1
        || !Q.目标.目标值域概念节点 || !Q.复合来源) return S::无适用结果;
    const auto& 定位=*Q.目标.引用内容定位;
    const auto 槽=[&](std::uint32_t n){return 特征概念服务_.读取先天特征类型槽(n).类型根;};
    const auto 主体槽=槽(先天特征类型槽::需求主体),存在槽=槽(先天特征类型槽::需求目标存在),
        FT槽=槽(先天特征类型槽::需求目标FT);
    const auto 先天=存在概念服务_.读取先天需求任务方法概念();
    if (先天.状态==正式结构操作状态::前提已变化) return S::任务状态已变化;
    if(!主体槽||!存在槽||!FT槽||先天.状态!=正式结构操作状态::已读取||!先天.信息)return S::结构依赖未就绪;
    const auto d=需求服务_.读取正式信息参数保护(定位.引用需求节点,先天.信息->需求);
    if (d.状态==正式信息参数读取状态::前提已变化) return S::任务状态已变化;
    if (d.状态==正式信息参数读取状态::资源失败) return S::资源失败;
    if (d.状态!=正式信息参数读取状态::已读取 || !d.信息) return S::结构依赖未就绪;
    const auto 已知=[&](稳定编码 FT){
        for(const auto& x:d.信息->直接内容组)if(x.特征类型==FT)
            return x.内容.状态==正式内容值状态::已知&&x.内容.值.has_value();
        return false;
    };
    const auto 栏=定位.正式内容路径.front();
    return (栏==*存在槽||栏==*FT槽 ? 已知(*主体槽) : 已知(*存在槽)&&已知(*FT槽))
        ? S::已选定 : S::等待条件;
}

using P=新本能任务正常处置;
新任务本能正常处置 查阅处置(const 新本能词典运行处置& runtime) {
    新任务本能正常处置 p;
    p.缺口组 = runtime.缺口组; p.收束原因 = runtime.收束原因;
    switch (runtime.状态) {
    case 新词典运行状态::条件未具备: p.处置 = P::未动作等待条件; break;
    case 新词典运行状态::已停止:
        p.处置 = P::当前职责已结束; p.收束原因 = 新词典推进收束原因::主动停止; break;
    case 新词典运行状态::已收束: p.处置 = P::已有动作可以评估; break;
    case 新词典运行状态::已推进: p.处置 = P::已有动作需要续接; break;
    default: p.处置 = P::未动作需要重新组织; break;
    }
    for (const auto n : runtime.变化依赖节点组)
        if (有效(n)) p.等待依赖键组.push_back({新任务依赖键种类::节点,n,{}});
    return p;
}
新任务本能正常处置 归类处置(新词条归类运行状态 状态,const std::vector<稳定编码>& 依赖) {
    新任务本能正常处置 p;
    switch (状态) {
    case 新词条归类运行状态::条件未具备: p.处置 = P::未动作等待条件; break;
    case 新词条归类运行状态::已停止: p.处置 = P::当前职责已结束; break;
    case 新词条归类运行状态::已完成: p.处置 = P::已有动作可以评估; break;
    default: p.处置 = P::未动作需要重新组织; break;
    }
    for (const auto n : 依赖)
        if (有效(n)) p.等待依赖键组.push_back({新任务依赖键种类::节点,n,{}});
    return p;
}

bool 准备查阅(const 新本能执行环境& env,const 新任务治理本能执行请求& 请求,稳定编码 执行,
    std::shared_ptr<const 方法参数场景>& 参数场景,新任务本能正常处置& 处置) {
    if (!env.查阅 || !env.查阅->支持任务方法(请求.方法节点)) throw std::logic_error("lookup owner unavailable");
    const auto made = env.查阅->建立任务参数场景({请求.方法节点,
        执行, 请求.参数绑定组, 请求.本能采用->执行分支节点},
        &env.任务, 请求.本能采用->任务成员绑定);
    if (made.状态 != 新词典运行状态::已就绪) {
        if (made.状态 != 新词典运行状态::条件未具备 && made.状态 != 新词典运行状态::需重新组织
            && made.状态 != 新词典运行状态::已停止)
            throw std::logic_error("dictionary task factory engineering failure");
        处置=查阅处置({made.状态, made.缺口组, made.变化依赖节点组, {}});
        return false;
    }
    if (!made.参数场景 || !made.参数场景->获取词典运行接口())
        throw std::logic_error("dictionary task factory did not supply runtime");
    参数场景 = made.参数场景;
    return true;
}

bool 准备归类(const 新本能执行环境& env,const 新任务治理本能执行请求& 请求,稳定编码 执行,
    std::shared_ptr<const 方法参数场景>& 参数场景,新任务本能正常处置& 处置) {
    if (!env.归类 || !env.归类->支持任务方法(请求.方法节点)) throw std::logic_error("classification owner unavailable");
    const auto X = env.任务.获取执行实例(执行);
    if (!X) { 处置=归类处置(新词条归类运行状态::需重新组织,{}); return false; }
    if (X->任务节点 != 请求.任务节点) throw std::logic_error("classification factory original X belongs to another task");
    const auto 参数 = [&](std::uint32_t pos) -> 稳定编码 {
        for (const auto& v : 请求.参数绑定组)
            if (v.有序引用 && v.有序引用->序号 == pos) return v.有序引用->信息节点;
        throw std::logic_error("classification factory ordered parameter missing");
    };
    const auto R = 参数(3), W = 参数(1);
    const auto origins = env.需求.读取词典归类需求来源组(X->执行服务需求);
    if (origins.状态 == 新需求操作状态::资源失败) throw std::bad_alloc{};
    if (origins.状态 == 新需求操作状态::需求不存在) {
        处置=归类处置(新词条归类运行状态::需重新组织,{X->执行服务需求}); return false;
    }
    if (origins.状态 != 新需求操作状态::已找到)
        throw std::logic_error("classification factory demand sources unavailable");
    std::vector<新词典归类需求来源> matches;
    for (const auto& v : origins.来源组) {
        const auto target = v.用途 == 新词典归类需求来源用途::词条挂接 ? v.词条W : v.词条N;
        if (v.行节点 == R && target == W
            && std::find(matches.begin(),matches.end(),v) == matches.end()) matches.push_back(v);
    }
    std::optional<新词典归类需求来源> origin;
    if (matches.size() == 1) origin = matches.front();
    const auto made = env.归类->建立任务参数场景({请求.方法节点,请求.任务节点,X->节点,
        请求.参数绑定组,请求.本能采用->执行分支节点,origin},&env.任务,请求.本能采用->任务成员绑定);
    if (made.状态 != 新词条归类运行状态::已就绪) {
        处置=归类处置(made.状态,made.变化依赖节点组); return false;
    }
    if (!made.参数场景 || !made.参数场景->获取词条归类运行接口())
        throw std::logic_error("classification factory did not supply its runtime");
    参数场景 = made.参数场景;
    return true;
}

新任务本能正常处置 查阅返回(const 新本能函数本次结果& r) {
    if (!r.词典运行处置) throw std::logic_error("dictionary invocation lacks disposition");
    return 查阅处置(*r.词典运行处置);
}
新任务本能正常处置 归类返回(const 新本能函数本次结果& r) {
    if (r.词条归类) return 归类处置(新词条归类运行状态::已完成,{});
    if (!r.词条归类处置) throw std::logic_error("classification invocation lacks disposition");
    return 归类处置(r.词条归类处置->状态,r.词条归类处置->变化依赖节点组);
}

bool 查阅已收束(const 新本能执行环境& env,const 新任务执行信息& x,bool 有动作,新任务本能正常处置& p) {
    if (!env.查阅) throw std::logic_error("missing lookup owner");
    const auto end=env.查阅->读取任务推进收束(x.节点);
    if (end.状态==新词典推进收束读取状态::资源失败) throw std::bad_alloc{};
    if (end.状态==新词典推进收束读取状态::上下文不存在 && 有动作)
        throw std::logic_error("lookup action lost original context");
    if (end.材料) p.收束原因=end.材料->原因;
    return p.收束原因.has_value() || p.处置==P::已有动作可以评估;
}
bool 归类已收束(const 新本能执行环境&,const 新任务执行信息& x,bool,新任务本能正常处置&) {
    return x.词条归类 && (x.词条归类->回执 || x.词条归类->未提交收束);
}

新任务本能推进结果 推进查阅(const 新本能执行环境& env,const 新任务本能续接定位& 定位,const 新任务执行信息& 原执行) {
    using S=新任务本能推进状态;
    using R=新词典运行状态;
    const auto* x=&原执行;
    新任务本能推进结果 out{定位,S::结构不一致,{}};
    新任务本能正常处置 p;
    p.续接定位 = 定位;
    p.来源 = 定位.来源;
    const auto 完成 = [&](P disposition) {
        p.处置 = disposition;
        out.状态 = S::已返回正常处置;
        out.正常处置 = std::move(p);
        return out;
    };
    auto* 工厂=env.查阅;
    if (!工厂) { out.状态 = S::依赖未装配; return out; }
    // 宿主在worker最终join以后才卸载；只取得原X上下文，不能创建替代X或重放本能。
    const auto prepared = 工厂->取得任务续接参数场景(定位.执行实例节点);
    if (prepared.状态 != R::已就绪 || !prepared.参数场景) return out;
    const auto& scene = *prepared.参数场景;
    if (!x->本能采用 || scene.方法节点() != x->方法节点
        || scene.全部角色绑定() != x->本能采用->参数绑定组
        || scene.执行分支节点() != x->本能采用->执行分支节点) return out;
    auto* runtime = scene.获取词典运行接口();
    if (!runtime) { out.状态 = S::依赖未装配; return out; }
    新词典查阅推进结果 progress;
    auto A = x->普通动作节点;
    if (A) {
        // 已绑定直接推进，保证已采用的变化责任先于worker停止处理。
        progress = runtime->推进本次查阅(scene);
    } else {
        const auto action = runtime->开始或取得查阅动作(scene);
        if (!action.动作 || !action.实际输入 || !action.实际条件) return out;
        A = action.动作;
        if (action.状态 == R::已就绪) progress = runtime->推进本次查阅(scene);
        else {
            progress.状态 = action.状态;
            progress.动作 = action.动作;
            progress.缺口组 = action.缺口组;
            progress.变化依赖节点组 = action.变化依赖节点组;
            const auto stopped = 工厂->读取任务推进收束(定位.执行实例节点);
            if (stopped.状态 == 新词典推进收束读取状态::资源失败) throw std::bad_alloc{};
            if (stopped.材料) progress.收束原因 = stopped.材料->原因;
        }
    }
    if (progress.动作 != A) return out;
    p.缺口组 = std::move(progress.缺口组);
    p.收束原因 = progress.收束原因;
    if (progress.状态 == R::已停止) p.收束原因 = 新词典推进收束原因::主动停止;
    if (p.收束原因 || progress.状态 == R::已收束) return 完成(P::已有动作可以评估);
    if (progress.状态 == R::已推进) return 完成(P::已有动作需要续接);
    if (progress.状态 != R::条件未具备) return out;
    p.等待依赖键组 = 新_任务类::读取执行结果依赖键(*x);
    p.等待依赖键组.push_back({新任务依赖键种类::需求, x->执行服务需求, {}});
    for (const auto node : progress.变化依赖节点组)
        if (有效(node)) p.等待依赖键组.push_back({新任务依赖键种类::节点, node, {}});
    std::sort(p.等待依赖键组.begin(), p.等待依赖键组.end());
    p.等待依赖键组.erase(std::unique(p.等待依赖键组.begin(), p.等待依赖键组.end()), p.等待依赖键组.end());
    return 完成(P::已有动作等待条件);
}

新本能交付事实 读查阅交付(const 新_任务类& 服务,稳定编码 T,稳定编码 X) {
    新本能交付事实 f;
    const auto 读=服务.读取执行词典回执(T,X);
    if (读.状态==新词典材料操作状态::资源失败) throw std::bad_alloc{};
    if (读.状态!=新词典材料操作状态::已完成 && 读.状态!=新词典材料操作状态::未找到)
        throw std::logic_error("dictionary notification receipt unreadable");
    if (读.回执) {
        const auto& r=*读.回执;
        f.动作=r.动作;
        if (r.本次形成新状态) f.状态=r.后状态;
        f.动态=r.变化动态;
        if (r.采用阶段==新词典材料采用阶段::已采用) {
            if (!r.材料Q) throw std::logic_error("missing adopted material");
            f.采用=r.材料Q;
            f.变化节点={r.词条,r.材料特征};
        }
    }
    return f;
}

新任务本能推进结果 推进归类(const 新本能执行环境& env,const 新任务本能续接定位& 定位,const 新任务执行信息& 原执行) {
    using S=新任务本能推进状态;
    using R=新词典运行状态;
    const auto* x=&原执行;
    新任务本能推进结果 out{定位,S::结构不一致,{}};
    新任务本能正常处置 p;
    p.续接定位 = 定位;
    p.来源 = 定位.来源;
    const auto 完成 = [&](P disposition) {
        p.处置 = disposition;
        out.状态 = S::已返回正常处置;
        out.正常处置 = std::move(p);
        return out;
    };
    auto* 工厂=env.归类;
    if (x->词条归类 && (x->词条归类->回执 || x->词条归类->未提交收束))
        return 完成(P::已有动作可以评估);
    if (!工厂) { out.状态 = S::依赖未装配; return out; }
    p.等待依赖键组 = 新_任务类::读取执行结果依赖键(*x);
    p.等待依赖键组.push_back({新任务依赖键种类::需求,x->执行服务需求,{}});
    p.等待依赖键组.push_back({新任务依赖键种类::节点,x->节点,{}});
    const auto 追加依赖 = [&](const auto& nodes) {
        for (const auto n : nodes) if (有效(n))
            p.等待依赖键组.push_back({新任务依赖键种类::节点,n,{}});
        std::sort(p.等待依赖键组.begin(),p.等待依赖键组.end());
        p.等待依赖键组.erase(std::unique(p.等待依赖键组.begin(),p.等待依赖键组.end()),p.等待依赖键组.end());
    };
    const auto prepared = 工厂->取得任务续接参数场景(定位.执行实例节点);
    if (prepared.状态 == 新词条归类运行状态::已停止) return 完成(P::已有动作等待条件);
    if (prepared.状态 != 新词条归类运行状态::已就绪 || !prepared.参数场景) return out;
    const auto& scene = *prepared.参数场景;
    if (!x->本能采用 || scene.方法节点() != x->方法节点
        || scene.全部角色绑定() != x->本能采用->参数绑定组
        || scene.执行分支节点() != x->本能采用->执行分支节点) return out;
    auto* runtime = scene.获取词条归类运行接口();
    if (!runtime) { out.状态 = S::依赖未装配; return out; }
    const auto action = runtime->开始或取得归类动作(scene);
    追加依赖(action.变化依赖节点组);
    if (!action.动作 || !action.实际输入 || !action.实际条件
        || (x->普通动作节点 && x->普通动作节点 != action.动作)) return out;
    auto state = action.状态;
    if (state == 新词条归类运行状态::已就绪) {
        const auto progress = runtime->提交或取得归类结果(scene);
        state = progress.状态;
        追加依赖(progress.变化依赖节点组);
    }
    const auto fresh = env.任务.读取执行词条归类(定位.任务节点,定位.执行实例节点);
    if (fresh.状态 == 新词条归类执行读取状态::资源失败) throw std::bad_alloc{};
    if (fresh.状态 != 新词条归类执行读取状态::已读取
        && fresh.状态 != 新词条归类执行读取状态::无记录) return out;
    if (fresh.材料 && (fresh.材料->回执 || fresh.材料->未提交收束))
        return 完成(P::已有动作可以评估);
    return 完成(state == 新词条归类运行状态::条件未具备 || state == 新词条归类运行状态::已停止
        ? P::已有动作等待条件 : P::已有动作需要续接);
}

新本能交付事实 读归类交付(const 新_任务类& 服务,稳定编码 T,稳定编码 X) {
    新本能交付事实 f;
    const auto 读=服务.读取执行词条归类(T,X);
    if (读.状态==新词条归类执行读取状态::资源失败) throw std::bad_alloc{};
    if (读.状态!=新词条归类执行读取状态::已读取 && 读.状态!=新词条归类执行读取状态::无记录
        && 读.状态!=新词条归类执行读取状态::执行不存在)
        throw std::logic_error("classification notification material unreadable");
    if (读.材料) {
        f.动作=读.材料->动作;
        if (读.材料->回执) {
            const auto& r=*读.材料->回执;
            f.状态=r.新状态;
            f.动态=r.变化动态;
            f.采用=X;
            f.变化节点={r.实际输入.词条,r.实际输入.挂接特征};
        }
    }
    return f;
}

// 声明和实际函数在同一互斥下安装。普通本能无附加材料要求。
新本能函数登记状态 登记实现(std::string_view,新本能函数,新本能筹办声明 = {}) noexcept;
std::shared_ptr<新服务对象新需求本能端口> 服务对象新需求端口;
std::weak_ptr<新服务对象新需求本能端口> 退役服务对象新需求端口;
std::shared_ptr<新服务对象获取本能端口> 服务对象获取端口;
std::weak_ptr<新服务对象获取本能端口> 退役服务对象获取端口;
std::shared_ptr<新进入场景本能端口> 进入场景端口;
std::weak_ptr<新进入场景本能端口> 退役进入场景端口;
std::shared_ptr<新字段询问登记端口> 字段询问端口;
std::weak_ptr<新字段询问登记端口> 退役字段询问端口;
std::shared_ptr<新词典登记端口> 词典登记端口;
std::weak_ptr<新词典登记端口> 退役词典登记端口;
std::shared_ptr<新词条归类登记端口> 词条归类登记端口;
std::weak_ptr<新词条归类登记端口> 退役词条归类登记端口;
std::shared_ptr<新本能语言分界运行接口> 语言分界端口;
std::weak_ptr<新本能计数环境> 计数端口;
std::weak_ptr<新本能语言分界运行接口> 退役语言分界端口;
thread_local std::stop_token 本次停止信号;
thread_local const 方法参数场景* 本次调用场景 = nullptr;
// 仅借用本次同步调用栈内的原请求，不能成为下一次动作的许可。
thread_local const 新任务治理本能执行请求* 本次方向请求 = nullptr;
thread_local 稳定编码 本次调用执行实例{};
thread_local const 方法参数场景* 本次直接调用场景 = nullptr;
thread_local 稳定编码 本次直接调用身份{};
thread_local bool 本次动作入口已消费 = false;
std::mutex 本能执行租约互斥;
std::set<稳定编码> 活动本能执行组;

} // namespace

新本能函数登记状态 新_本能函数管理类::初始化() noexcept {
    const auto 归类登记 = 登记实现(新本能函数登记名_按归类材料挂接词条, &新_本能函数集::按归类材料挂接词条,
        {.核归类参数=&归类参数相符,
         .定向发现=[](const 新_任务类& 服务,稳定编码 T,稳定编码 M,const 新学习查找回执*,const 新方法信息*){return 服务.查询词条归类定向学习发现(T,M);},
         .续接={准备归类,归类返回,归类已收束,推进归类,读归类交付}});
    if (归类登记 != 新本能函数登记状态::已登记 && 归类登记 != 新本能函数登记状态::精确重复) return 归类登记;
    const auto 词典登记 = 登记实现(新本能函数登记名_查词典, &新_本能函数集::查词典,
        {.核读取参数=&查阅参数相符,.核来源条件=&核查阅来源条件,.取限定材料=&查阅限定材料,
         .正式输出范围=新信息引用范围形状::词典材料身份,
         .定向发现=[](const 新_任务类& 服务,稳定编码 T,稳定编码 M,const 新学习查找回执* r,const 新方法信息* m){return 服务.查询词条材料定向学习发现(T,M,r,m);},
         .续接={准备查阅,查阅返回,查阅已收束,推进查阅,读查阅交付}});
    if (词典登记 != 新本能函数登记状态::已登记 && 词典登记 != 新本能函数登记状态::精确重复) return 词典登记;
    const auto 核询问交付声明=+[](const 新方法信息& m)->std::optional<bool> {
        const auto 端口=新_本能函数管理类::租用字段询问端口();
        const auto cfg=端口 ? 端口->读取登记材料() : std::nullopt;
        if (!cfg) return std::nullopt;
        return 新_本能函数集::核同通用询问声明(m,新_本能函数集::通用询问声明(*cfg));
    };
    const auto 询问登记=登记实现(新本能函数登记名_通用询问,&新_本能函数集::通用询问,
        {.监听来话=true,.原需求=1,.发起者=2,.受询者=3,.核信息声明=核询问交付声明,.核间接结果=&核询问前提});
    if (询问登记!=新本能函数登记状态::已登记 && 询问登记!=新本能函数登记状态::精确重复) return 询问登记;
    const auto 表达登记=登记实现(新本能函数登记名_向交互窗口表达,&新_本能函数集::向交互窗口表达,{});
    if (表达登记!=新本能函数登记状态::已登记 && 表达登记!=新本能函数登记状态::精确重复) return 表达登记;
    const auto 补全登记 = 登记实现(新本能函数登记名_补全指定需求, &新_本能函数集::补全指定需求,
        {.核完善声明=&新_本能函数集::核同补全指定需求声明});
    if (补全登记 != 新本能函数登记状态::已登记 && 补全登记 != 新本能函数登记状态::精确重复) return 补全登记;
    const auto 新需求登记 = 登记实现(新本能函数登记名_获取服务对象需求节点, &新_本能函数集::获取服务对象新需求,
        {.监听来话=true});
    if (新需求登记 != 新本能函数登记状态::已登记 && 新需求登记 != 新本能函数登记状态::精确重复) return 新需求登记;
    const auto 交互者登记 = 登记实现(新本能函数登记名_获取交互者, &新_本能函数集::获取交互者,
        {.监听发现=true});
    if (交互者登记 != 新本能函数登记状态::已登记 && 交互者登记 != 新本能函数登记状态::精确重复) return 交互者登记;
    const auto 对象登记 = 登记实现(新本能函数登记名_获取服务对象, &新_本能函数集::获取服务对象,
        {.监听发现=true,.场景=3,.参与特征=4,.对端=5,.交互特征=6});
    if (对象登记 != 新本能函数登记状态::已登记 && 对象登记 != 新本能函数登记状态::精确重复) return 对象登记;
    const auto 进入登记 = 登记(新本能函数登记名_进入场景, &新_本能函数集::进入场景);
    if (进入登记 != 新本能函数登记状态::已登记
        && 进入登记 != 新本能函数登记状态::精确重复) return 进入登记;
    const auto 分词登记 = 登记实现(新本能函数登记名_语言片段分词, &新_本能函数集::语言片段分词,
        {.分界分支=&分词结果分支});
    if (分词登记 != 新本能函数登记状态::已登记
        && 分词登记 != 新本能函数登记状态::精确重复) return 分词登记;
    const auto 准入登记 = 登记实现(新本能函数登记名_未登记片段建立或取得词条,
        &新_本能函数集::未登记片段建立或取得词条,{.分界分支=&准入结果分支});
    if (准入登记 != 新本能函数登记状态::已登记
        && 准入登记 != 新本能函数登记状态::精确重复) return 准入登记;

    const auto 计数登记=登记(新本能函数登记名_计数,&新_本能函数集::计数,
            {.范围作用=新范围作用角色{1,2,3,4,[](std::size_t groups)->std::span<const 参数限定定义>{
                using P=参数投影;
                using L=参数限定方式;
                static constexpr 参数限定定义 common[]={{P::成员,L::完整},{P::成员,L::唯一}};
                static constexpr 参数限定定义 multiple[]={{P::成员,L::完整},{P::成员,L::唯一},
                    {P::类别,L::一致},{P::计量单位,L::一致},{P::成员,L::不相交}};
                if(groups>1) return multiple;
                return common;
            }}});
    if (计数登记!=新本能函数登记状态::已登记 && 计数登记!=新本能函数登记状态::精确重复) return 计数登记;
    const auto 文件登记=登记(新本能函数登记名_读取文件,&新_本能函数集::读取文件);
    if(文件登记!=新本能函数登记状态::已登记 && 文件登记!=新本能函数登记状态::精确重复) return 文件登记;
    return 计数登记==新本能函数登记状态::精确重复 && 文件登记==新本能函数登记状态::精确重复
            && 对象登记 == 新本能函数登记状态::精确重复
            && 分词登记 == 新本能函数登记状态::精确重复
            && 准入登记 == 新本能函数登记状态::精确重复
            && 进入登记 == 新本能函数登记状态::精确重复
            && 交互者登记 == 新本能函数登记状态::精确重复
            && 询问登记 == 新本能函数登记状态::精确重复
            && 表达登记 == 新本能函数登记状态::精确重复
            && 补全登记 == 新本能函数登记状态::精确重复
            && 新需求登记 == 新本能函数登记状态::精确重复
            && 词典登记 == 新本能函数登记状态::精确重复
            && 归类登记 == 新本能函数登记状态::精确重复
        ? 新本能函数登记状态::精确重复
        : 新本能函数登记状态::已登记;
}

新本能函数登记状态 新_本能函数管理类::登记(
    std::string_view 登记名,
    新本能函数 函数, 新本能筹办声明 声明) noexcept {
    return 登记实现(登记名,函数,声明);
}

bool 新_本能函数管理类::核同目标提示(const 新任务执行信息& x,const 新学习激活读据& 据,bool 父目标) {
    if (!x.词典读取 || x.词典读取->动作!=x.普通动作节点 || !据.需求.子项 || !据.父需求
        || 据.需求.词条!=x.词典读取->词条 || 据.材料特征!=x.词典读取->材料特征) return false;
    if (父目标) return !据.命中关系与概念.empty();
    return 据.判断==新学习激活判断::目标已满足 && x.词典读取->采用阶段==新词典材料采用阶段::已采用
        && 据.词典材料 && 据.词典材料->节点==x.词典读取->材料Q;
}

std::optional<bool> 新_本能函数管理类::本次来源无材料(const 新任务执行信息& x) noexcept {
    if (!x.词典读取) return std::nullopt;
    const auto& r=*x.词典读取;
    return r.动作==x.普通动作节点 && r.查阅结局==新词典查阅结局::正式未命中
        && !r.材料Q && r.采用阶段==新词典材料采用阶段::未取得;
}

新本能筹办声明 新_本能函数管理类::筹办声明(const 新方法信息& 方法) {
    if (方法.实现方式!=新方法实现方式::本能 || !方法.本能函数登记名) return {};
    return 按登记名读取筹办声明(*方法.本能函数登记名).value_or(新本能筹办声明{});
}

std::optional<新本能筹办声明> 新_本能函数管理类::按登记名读取筹办声明(std::string_view 登记名) {
    std::lock_guard 锁(本能函数管理互斥);
    const auto i=本能函数登记表.find(登记名);
    if (i==本能函数登记表.end()) return std::nullopt;
    return i->second.声明;
}

namespace {
新本能函数登记状态 登记实现(std::string_view 登记名,新本能函数 函数,新本能筹办声明 声明) noexcept {
    if (登记名.empty() || !函数) return 新本能函数登记状态::入口拒绝;
    if (声明.范围作用) {
        const auto& x=*声明.范围作用;
        if (!x.必要约束) return 新本能函数登记状态::入口拒绝;
        const std::uint32_t roles[]={x.工作对象,x.交付特征,x.来源范围,x.执行者};
        for (const auto n:roles)
            if(!n || std::count(std::begin(roles),std::end(roles),n)!=1)
                return 新本能函数登记状态::入口拒绝;
    }
    const auto& a=声明.续接;
    if (a!=新本能续接合同{} && (!a.准备 || !a.返回 || !a.已收束 || !a.推进 || !a.读回))
        return 新本能函数登记状态::入口拒绝;
    if ((声明.核间接结果 && (!声明.原需求 || !声明.核信息声明)) || (声明.核读取参数 && !声明.定向发现)) return 新本能函数登记状态::入口拒绝;
    try {
        std::lock_guard 锁(本能函数管理互斥);
        const auto 已有 = 本能函数登记表.find(登记名);
        if (已有 != 本能函数登记表.end()) {
            return 已有->second.函数 == 函数 && 已有->second.声明==声明
                ? 新本能函数登记状态::精确重复
                : 新本能函数登记状态::登记名冲突;
        }
        本能函数登记表.emplace(std::string(登记名), 已登记本能{函数,声明});
        return 新本能函数登记状态::已登记;
    } catch (const std::bad_alloc&) {
        return 新本能函数登记状态::资源失败;
    } catch (...) {
        return 新本能函数登记状态::内部错误;
    }
}

} // namespace

新本能函数解析结果 新_本能函数管理类::解析(
    std::string_view 登记名) noexcept {
    if (登记名.empty()) return {};
    try {
        std::lock_guard 锁(本能函数管理互斥);
        const auto 已有 = 本能函数登记表.find(登记名);
        if (已有 == 本能函数登记表.end()) {
            return {新本能函数解析状态::未登记, nullptr};
        }
        return {新本能函数解析状态::已解析, 已有->second.函数};
    } catch (...) {
        return {新本能函数解析状态::内部错误, nullptr};
    }
}

新本能函数可用状态 新_本能函数管理类::检查可用(
    std::string_view 登记名) noexcept {
    if (登记名.empty()) return 新本能函数可用状态::入口拒绝;
    try {
        std::lock_guard 锁(本能函数管理互斥);
        const auto 已有 = 本能函数登记表.find(登记名);
        if (已有 == 本能函数登记表.end()) {
            return 新本能函数可用状态::未登记;
        }
        if ((登记名 == 新本能函数登记名_获取服务对象 || 登记名 == 新本能函数登记名_获取交互者) && !服务对象获取端口)
            return 新本能函数可用状态::依赖未装配;
        if ((登记名 == 新本能函数登记名_获取服务对象需求节点 || 登记名 == 新本能函数登记名_补全指定需求)
            && !服务对象新需求端口)
            return 新本能函数可用状态::依赖未装配;
        if (登记名==新本能函数登记名_计数 && 计数端口.expired()) return 新本能函数可用状态::依赖未装配;
        if (登记名 == 新本能函数登记名_进入场景 && !进入场景端口)
            return 新本能函数可用状态::依赖未装配;
        if (登记名 == 新本能函数登记名_查词典 && !词典登记端口)
            return 新本能函数可用状态::依赖未装配;
        if (登记名 == 新本能函数登记名_按归类材料挂接词条 && !词条归类登记端口)
            return 新本能函数可用状态::依赖未装配;
        if ((登记名 == 新本能函数登记名_语言片段分词
                || 登记名 == 新本能函数登记名_未登记片段建立或取得词条) && !语言分界端口)
            return 新本能函数可用状态::依赖未装配;
        if ((登记名 == 新本能函数登记名_通用询问
                || 登记名 == 新本能函数登记名_向交互窗口表达) && !字段询问端口)
            return 新本能函数可用状态::依赖未装配;
        return 新本能函数可用状态::可调用;
    } catch (...) {
        return 新本能函数可用状态::内部错误;
    }
}

新本能函数本次条件结果对 新_本能函数管理类::执行(
    std::string_view 登记名,
    const 方法参数场景& 参数场景) noexcept {
    if (参数场景.用途() != 新方法参数场景用途::登记) {
        新本能函数本次条件结果对 结果;
        结果.结果.状态 = 新本能函数执行状态::参数不匹配;
        return 结果;
    }
    const auto 解析结果 = 解析(登记名);
    if (!解析结果.函数) {
        新本能函数本次条件结果对 结果;
        结果.结果.状态 = 解析结果.状态 == 新本能函数解析状态::内部错误
            ? 新本能函数执行状态::内部错误
            : 新本能函数执行状态::函数未登记;
        return 结果;
    }
    return 解析结果.函数(参数场景);
}

新本能函数端口装配状态 新_本能函数管理类::装配词典登记端口(
    std::shared_ptr<新词典登记端口> port) noexcept {
    if (!port) return 新本能函数端口装配状态::入口拒绝;
    try {
        std::lock_guard lock(本能函数管理互斥);
        if (词典登记端口) return 词典登记端口 == port
            ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役词典登记端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        词典登记端口 = std::move(port);
        return 新本能函数端口装配状态::已装配;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配词典登记端口", L"登记端口装配工程异常。");
    }
}
新本能函数端口装配状态 新_本能函数管理类::关闭词典登记端口(新词典登记端口& port) noexcept {
    std::shared_ptr<新词典登记端口> release;
    try {
        {
            std::lock_guard lock(本能函数管理互斥);
            if (!词典登记端口 && 退役词典登记端口.lock().get() == &port)
                return 新本能函数端口装配状态::已关闭;
            if (词典登记端口.get() != &port) return 新本能函数端口装配状态::所有者冲突;
            退役词典登记端口 = 词典登记端口;
            release = std::move(词典登记端口);
        }
        return 新本能函数端口装配状态::已关闭;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭词典登记端口", L"登记端口关闭工程异常。");
    }
}
std::shared_ptr<新词典登记端口> 新_本能函数管理类::租用词典登记端口() noexcept {
    try { std::lock_guard lock(本能函数管理互斥); return 词典登记端口; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"租用词典登记端口", L"登记端口租用工程异常。");
    }
}

新本能函数端口装配状态 新_本能函数管理类::装配计数端口(const std::shared_ptr<新本能计数环境>& env) {
    using S=新本能函数端口装配状态;
    if (!env || !env->自我.值) return S::入口拒绝;
    std::lock_guard lock(本能函数管理互斥);
    if (auto old=计数端口.lock()) return old==env ? S::精确重复 : S::所有者冲突;
    计数端口=env;
    return S::已装配;
}
std::shared_ptr<新本能计数环境> 新_本能函数管理类::租用计数端口() {
    std::lock_guard lock(本能函数管理互斥);
    return 计数端口.lock();
}

新本能函数端口装配状态 新_本能函数管理类::装配语言分界端口(
    std::shared_ptr<新本能语言分界运行接口> port) noexcept {
    if (!port) return 新本能函数端口装配状态::入口拒绝;
    try {
        std::lock_guard lock(本能函数管理互斥);
        if (语言分界端口) return 语言分界端口 == port
            ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役语言分界端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        语言分界端口 = std::move(port);
        return 新本能函数端口装配状态::已装配;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配语言分界端口", L"登记端口装配工程异常。");
    }
}
新本能函数端口装配状态 新_本能函数管理类::关闭语言分界端口(新本能语言分界运行接口& port) noexcept {
    std::shared_ptr<新本能语言分界运行接口> release;
    try {
        {
            std::lock_guard lock(本能函数管理互斥);
            if (!语言分界端口 && 退役语言分界端口.lock().get() == &port)
                return 新本能函数端口装配状态::已关闭;
            if (语言分界端口.get() != &port) return 新本能函数端口装配状态::所有者冲突;
            退役语言分界端口 = 语言分界端口;
            release = std::move(语言分界端口);
        }
        return 新本能函数端口装配状态::已关闭;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭语言分界端口", L"登记端口关闭工程异常。");
    }
}
std::shared_ptr<新本能语言分界运行接口> 新_本能函数管理类::租用语言分界端口() noexcept {
    try { std::lock_guard lock(本能函数管理互斥); return 语言分界端口; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"租用语言分界端口", L"登记端口租用工程异常。");
    }
}

新本能函数端口装配状态 新_本能函数管理类::装配词条归类登记端口(
    std::shared_ptr<新词条归类登记端口> port) noexcept {
    if (!port) return 新本能函数端口装配状态::入口拒绝;
    try {
        std::lock_guard lock(本能函数管理互斥);
        if (词条归类登记端口) return 词条归类登记端口 == port
            ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役词条归类登记端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        词条归类登记端口 = std::move(port);
        return 新本能函数端口装配状态::已装配;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配词条归类登记端口", L"登记端口装配工程异常。");
    }
}
新本能函数端口装配状态 新_本能函数管理类::关闭词条归类登记端口(新词条归类登记端口& port) noexcept {
    std::shared_ptr<新词条归类登记端口> release;
    try {
        {
            std::lock_guard lock(本能函数管理互斥);
            if (!词条归类登记端口 && 退役词条归类登记端口.lock().get() == &port)
                return 新本能函数端口装配状态::已关闭;
            if (词条归类登记端口.get() != &port) return 新本能函数端口装配状态::所有者冲突;
            退役词条归类登记端口 = 词条归类登记端口;
            release = std::move(词条归类登记端口);
        }
        return 新本能函数端口装配状态::已关闭;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭词条归类登记端口", L"登记端口关闭工程异常。");
    }
}
std::shared_ptr<新词条归类登记端口> 新_本能函数管理类::租用词条归类登记端口() noexcept {
    try { std::lock_guard lock(本能函数管理互斥); return 词条归类登记端口; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"租用词条归类登记端口", L"登记端口租用工程异常。");
    }
}

新本能函数端口装配状态 新_本能函数管理类::装配服务对象新需求端口(
    std::shared_ptr<新服务对象新需求本能端口> 端口) noexcept {
    if (!端口) return 新本能函数端口装配状态::入口拒绝;
    try {
        std::lock_guard 锁(本能函数管理互斥);
        if (服务对象新需求端口) return 服务对象新需求端口 == 端口
            ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役服务对象新需求端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        服务对象新需求端口 = std::move(端口);
        return 新本能函数端口装配状态::已装配;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配服务对象新需求端口", L"端口装配工程异常。");
    }
}
新本能函数端口装配状态 新_本能函数管理类::关闭服务对象新需求端口(
    新服务对象新需求本能端口& 端口) noexcept {
    std::shared_ptr<新服务对象新需求本能端口> 待释放;
    try {
        {
            std::lock_guard 锁(本能函数管理互斥);
            if (服务对象新需求端口.get() != &端口) return 新本能函数端口装配状态::所有者冲突;
            退役服务对象新需求端口 = 服务对象新需求端口;
            待释放 = std::move(服务对象新需求端口);
        }
        return 新本能函数端口装配状态::已关闭;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭服务对象新需求端口", L"端口关闭工程异常。");
    }
}
std::shared_ptr<新服务对象新需求本能端口> 新_本能函数管理类::租用服务对象新需求端口() noexcept {
    try { std::lock_guard 锁(本能函数管理互斥); return 服务对象新需求端口; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"租用服务对象新需求端口", L"端口租用工程异常。");
    }
}

新本能函数端口装配状态 新_本能函数管理类::装配服务对象获取端口(
    std::shared_ptr<新服务对象获取本能端口> 端口) noexcept {
    if (!端口) return 新本能函数端口装配状态::入口拒绝;
    try {
        std::lock_guard 锁(本能函数管理互斥);
        if (服务对象获取端口) return 服务对象获取端口 == 端口
            ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役服务对象获取端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        服务对象获取端口 = std::move(端口);
        return 新本能函数端口装配状态::已装配;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配服务对象获取端口", L"端口装配异常。");
    }
}

新本能函数端口装配状态 新_本能函数管理类::关闭服务对象获取端口(
    新服务对象获取本能端口& 端口) noexcept {
    std::shared_ptr<新服务对象获取本能端口> 待释放;
    try {
        {
            std::lock_guard 锁(本能函数管理互斥);
            if (服务对象获取端口.get() != &端口) return 新本能函数端口装配状态::所有者冲突;
            退役服务对象获取端口 = 服务对象获取端口;
            待释放 = std::move(服务对象获取端口);
        }
        return 新本能函数端口装配状态::已关闭;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭服务对象获取端口", L"端口关闭异常。");
    }
}

std::shared_ptr<新服务对象获取本能端口> 新_本能函数管理类::租用服务对象获取端口() noexcept {
    try { std::lock_guard 锁(本能函数管理互斥); return 服务对象获取端口; }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"租用服务对象获取端口", L"端口租用异常。"); }
}

新本能函数端口装配状态 新_本能函数管理类::装配字段询问端口(
    std::shared_ptr<新字段询问登记端口> p) noexcept {
    if (!p) return 新本能函数端口装配状态::入口拒绝;
    try {
        std::lock_guard lock(本能函数管理互斥);
        if (字段询问端口) return 字段询问端口==p ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役字段询问端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        字段询问端口=std::move(p);
        return 新本能函数端口装配状态::已装配;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"装配字段询问端口",L"登记端口装配工程异常。"); }
}
新本能函数端口装配状态 新_本能函数管理类::关闭字段询问端口(新字段询问登记端口& p) noexcept {
    std::shared_ptr<新字段询问登记端口> release;
    try {
        {
            std::lock_guard lock(本能函数管理互斥);
            if (!字段询问端口 && 退役字段询问端口.lock().get()==&p) return 新本能函数端口装配状态::已关闭;
            if (字段询问端口.get()!=&p) return 新本能函数端口装配状态::所有者冲突;
            退役字段询问端口=字段询问端口;
            release=std::move(字段询问端口);
        }
        return 新本能函数端口装配状态::已关闭;
    } catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"关闭字段询问端口",L"登记端口关闭工程异常。"); }
}
std::shared_ptr<新字段询问登记端口> 新_本能函数管理类::租用字段询问端口() noexcept {
    try { std::lock_guard lock(本能函数管理互斥); return 字段询问端口; }
    catch (...) { 工程异常终止(HY_EGO_WIDEN(__FILE__),__LINE__,L"租用字段询问端口",L"登记端口租用工程异常。"); }
}

新本能函数端口装配状态 新_本能函数管理类::装配进入场景端口(
    std::shared_ptr<新进入场景本能端口> 端口) noexcept {
    try {
        std::lock_guard 锁(本能函数管理互斥);
        if (!端口) return 新本能函数端口装配状态::入口拒绝;
        if (进入场景端口) return 进入场景端口 == 端口
            ? 新本能函数端口装配状态::精确重复 : 新本能函数端口装配状态::所有者冲突;
        if (!退役进入场景端口.expired()) return 新本能函数端口装配状态::存在活动调用;
        进入场景端口 = std::move(端口);
        return 新本能函数端口装配状态::已装配;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"装配进入场景端口", L"端口装配异常。");
    }
}

新本能函数端口装配状态 新_本能函数管理类::关闭进入场景端口(
    新进入场景本能端口& 端口) noexcept {
    std::shared_ptr<新进入场景本能端口> 待释放;
    try {
        std::lock_guard 锁(本能函数管理互斥);
        if (进入场景端口.get() != &端口) return 新本能函数端口装配状态::所有者冲突;
        退役进入场景端口 = 进入场景端口;
        待释放 = std::move(进入场景端口);
        return 新本能函数端口装配状态::已关闭;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"关闭进入场景端口", L"端口关闭异常。");
    }
}

std::shared_ptr<新进入场景本能端口> 新_本能函数管理类::租用进入场景端口() noexcept {
    try { std::lock_guard 锁(本能函数管理互斥); return 进入场景端口; }
    catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"租用进入场景端口", L"端口租用异常。");
    }
}


新_本能函数管理类::本能直接调用守卫::本能直接调用守卫(
    const 方法参数场景& 场景, 稳定编码 调用身份) noexcept : 场景_(&场景) {
    if (本次直接调用场景 || 本次调用场景
        || 场景.用途() != 新方法参数场景用途::执行 || !有效(调用身份))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能直接调用守卫", L"直接调用身份或场景不合法。");
    本次直接调用场景 = 场景_;
    本次直接调用身份 = 调用身份;
}

新_本能函数管理类::本能直接调用守卫::~本能直接调用守卫() {
    if (本次直接调用场景 != 场景_ || !有效(本次直接调用身份))
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能直接调用守卫析构", L"直接调用现场被错误替换。");
    本次直接调用场景 = nullptr;
    本次直接调用身份 = {};
}

std::optional<稳定编码> 新_本能函数管理类::读取本次直接调用(
    const 方法参数场景& 场景) noexcept {
    return 本次直接调用场景 == &场景
        ? std::optional<稳定编码>{本次直接调用身份} : std::nullopt;
}

新_本能函数管理类::本能停止守卫::本能停止守卫(std::stop_token 信号) noexcept
    : 原停止_(本次停止信号) { 本次停止信号 = 信号; }
新_本能函数管理类::本能停止守卫::~本能停止守卫() { 本次停止信号 = 原停止_; }
bool 新_本能函数管理类::本次停止可用() noexcept { return 本次停止信号.stop_possible(); }
bool 新_本能函数管理类::本次停止已请求() noexcept { return 本次停止信号.stop_requested(); }
void 新_本能函数管理类::等待本次停止(std::chrono::milliseconds 间隔) {
    std::mutex 互斥;
    std::condition_variable_any 等待;
    std::unique_lock 锁(互斥);
    (void)等待.wait_for(锁, 本次停止信号, 间隔, [] { return false; });
}

新_本能函数管理类::本能执行守卫::本能执行守卫(
    const 方法参数场景& 场景, 稳定编码 执行实例节点,
    const 新任务治理本能执行请求* 方向请求) noexcept : 场景_(&场景) {
    if (本次调用场景 || 场景.用途() != 新方法参数场景用途::执行 || 执行实例节点.值 == 0)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能执行守卫", L"本能执行身份非法或重复进入。");
    try {
        std::lock_guard 锁(本能执行租约互斥);
        if (!活动本能执行组.insert(执行实例节点).second)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能执行守卫", L"同一执行实例已被其它调用占用。");
        本次调用场景 = 场景_; 本次调用执行实例 = 执行实例节点;
        本次方向请求 = 方向请求;
        本次动作入口已消费 = false;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能执行守卫", L"执行租约建立失败。");
    }
}
新_本能函数管理类::本能执行守卫::~本能执行守卫() {
    if (本次调用场景 != 场景_)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能执行守卫析构", L"本能执行身份被错误替换。");
    try {
        std::lock_guard 锁(本能执行租约互斥);
        if (活动本能执行组.erase(本次调用执行实例) != 1)
            工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能执行守卫析构", L"执行租约缺失。");
        本次调用场景 = nullptr; 本次调用执行实例 = {}; 本次方向请求 = nullptr;
        本次动作入口已消费 = false;
    } catch (...) {
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能执行守卫析构", L"执行租约释放失败。");
    }
}
const 新任务治理本能执行请求* 新_本能函数管理类::读取方向询问请求(
    const 方法参数场景& 场景,稳定编码 X) noexcept {
    return 本次调用场景==&场景 && 本次调用执行实例==X && !本次动作入口已消费 ? 本次方向请求 : nullptr;
}
std::optional<稳定编码> 新_本能函数管理类::读取本次执行实例(const 方法参数场景& 场景) noexcept {
    return 本次调用场景 == &场景 ? std::optional<稳定编码>{本次调用执行实例} : std::nullopt;
}
void 新_本能函数管理类::标记本次动作入口(const 方法参数场景& 场景) noexcept {
    if (本次调用场景 != &场景 || 本次调用执行实例.值 == 0 || 本次动作入口已消费)
        工程异常终止(HY_EGO_WIDEN(__FILE__), __LINE__, L"本能动作入口", L"缺少同次执行守卫或重复进入动作。");
    本次动作入口已消费 = true;
}
} // namespace 海中鱼巣
