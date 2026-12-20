#include "模拟学习.方向询问.h"
#include "../领域/新_存在类.h"
#include "../领域/新_方法类.h"
#include "../领域/新_模拟世界类.h"
#include "../领域/本能字段询问.运行接口.h"
#include "../领域/任务.学习查找.h"
#include <algorithm>
#include <stdexcept>

namespace 海中鱼巣 {
extern thread_local int 模拟样例拒绝行;
namespace {
bool 可用方向依据(const 新学习查找回执& r) {
    const auto& 原=*r.条件->比较;
    const auto 例=r.复查方向比较();
    using R=新方向取材状态;
    if (例.状态==R::资源失败) throw std::bad_alloc{};
    if (例.状态==R::未装配) throw std::logic_error("direction source not configured");
    const auto& w=例.同窗;
    if (例.状态!=R::已读取 || 例.消息!=原.消息 || 例.含义!=原.含义
        || 例.左方!=原.左方 || 例.参照!=原.参照 || 例.类型!=原.类型 || 例.单位!=原.单位
        || 例.左值!=原.左值 || 例.参照值!=原.参照值 || 例.比较符号!=原.比较符号
        || w.外部窗口!=原.同窗.外部窗口 || w.临时场景!=原.同窗.临时场景
        || w.自我!=原.同窗.自我 || w.本窗对端!=原.同窗.本窗对端
        || w.外设场景!=原.同窗.外设场景 || w.窗口副本!=原.同窗.窗口副本
        || w.标识特征!=原.同窗.标识特征 || !w.关注版本 || w.关注版本!=原.同窗.关注版本
        || w.读到版本!=原.同窗.读到版本) return false;
    using A=基础节点组追加状态;
    const auto 核=[](A a) {
        if (a==A::资源失败) throw std::bad_alloc{};
        if (a==A::预期不符 || a==A::节点不存在 || a==A::引用不存在) return false;
        if (a!=A::已完成) throw std::logic_error("direction source protection invalid");
        return true;
    };
    for (const auto* p:{&w.原角色读据,&w.直接父场景读据,&w.关注自我读据})
        if (!核(全局基础数据集.核验只读预期(*p))) return false;
    return 核(全局基础数据集.核验联合节点预期(r.条件->保护))
        && w.关注版本->load(std::memory_order_acquire)==w.读到版本;
}

bool 核仅条件调用(const 新本能函数本次条件结果对& a,const 新隔离调用证据& e,
    const std::vector<新方法参数角色绑定>& 绑定,const 新学习条件读据& d,稳定编码 场景) {
    using S=新本能函数执行状态;
    if (a.结果.状态!=S::已按合同返回 || a.结果.动作阶段!=新本能函数动作阶段::未进入动作
        || a.结果.结果取得状态!=新本能函数结果取得状态::未取得 || a.结果.动作动态节点
        || !有效(e.身份.调用节点) || e.身份.方法节点!=d.方法 || e.身份.场景节点!=场景
        || e.身份.主动作 || !e.阶段动作组.empty() || !e.变化组.empty()
        || a.条件.执行分支节点!=d.询问准备->分支 || 绑定.size()!=5
        || a.条件.参数角色组.size()!=绑定.size()) return false;
    for (std::size_t i=0;i<绑定.size();++i) {
        const auto& q=a.条件.参数角色组[i];
        if (!q.有序引用 || q.有序引用!=绑定[i].有序引用 || q.世界场景节点!=场景
            || q.有序引用->信息节点==d.询问准备->参数[i].信息节点) return false;
        if (i!=1 && i!=4) {
            if (!q.实际特征组.empty()) return false;
            continue;
        }
        if (q.实际特征组.size()!=1) return false;
        const auto& f=q.实际特征组.front();
        if (f.特征节点!=q.有序引用->信息节点) return false;
        if (i==1 && f.动作前准确值) return false;
        if (i==4 && f.动作前准确值!=新特征准确值{static_cast<std::int64_t>(d.比较->同窗.外设场景.值)})
            return false;
    }
    return true;
}
} // namespace

新定向学习结束材料 学习方向询问(新_方法类& 方法,const 新_存在类& 存在,const 概念_存在类& 存在概念,
    稳定编码 自我,const std::shared_ptr<新_模拟世界类>& 样例,const 新方法信息& m,const 新学习查找回执& r,
    const std::function<bool()>& 停止,const std::function<bool()>& 退出) {
    using S=新定向学习结局;
    using E=新学习运行异常原因;
    const auto M=m.节点;
    const 新定向学习结束材料 重取{S::需重新组织输入};
    if (!r.可学方向询问() || r.条件->方法!=M || !样例)
        throw 新学习运行异常(M,E::输入不合法);
    const auto& d=*r.条件;
    const auto& p=*d.询问准备;
    if (停止()) throw 新学习运行异常(M,E::停止取消);
    if (自我!=p.参数[2].信息节点 || !可用方向依据(r)) return 重取;
    using B=新_方法类::执行结构读取状态;
    const auto 基线=方法.读取方法执行结构闭包({M});
    if (基线.状态==B::前提已变化 || 基线.状态==B::方法不存在) return 重取;
    if (基线.状态!=B::已读取 || 基线.方法组.size()!=1)
        throw std::logic_error("direction method closure unavailable");
    const auto* 原方法=r.条件方法();
    if (!原方法 || 基线.方法组.front()!=*原方法 || m!=基线.方法组.front()) return 重取;
    const auto 身份=存在.读取存在身份保护(自我);
    if (身份.状态==基础结构操作状态::资源失败) throw std::bad_alloc{};
    if (身份.前提已变化 || !身份.信息) return 重取;
    const auto EC=身份.信息->专属存在概念节点;
    const auto 类=存在概念.读取普通存在概念定义保护(EC);
    if (类.状态==正式概念读取状态::前提已变化) return 重取;
    if (!类.信息 || 类.信息->对应存在节点!=自我 || 类.信息->种类!=存在概念种类::专属)
        throw std::logic_error("direction simulation actor invalid");
    新模拟执行主体输入 主体{自我,EC,身份.预期节点组,3};
    主体.来源身份保护.insert(主体.来源身份保护.end(),类.完整保护组.begin(),类.完整保护组.end());
    using A=新方法操作状态;
    using W=新模拟世界状态;
    std::vector<新方法参数角色绑定> 参数;
    for (const auto& 引用:p.参数) 参数.emplace_back().有序引用=引用;
    auto 实=方法.建立参数场景(M,std::move(参数),nullptr,nullptr,{},p.分支);
    if (实.状态==A::资源失败) throw std::bad_alloc{};
    if (实.状态==A::定义前提已变化 || 实.状态==A::参数引用失效 || 实.状态==A::方法不存在
        || 实.状态==A::参数材料未到) return 重取;
    if (!实.参数场景) throw std::logic_error("direction source parameters invalid");
    模拟样例拒绝行=0;
    const auto 建=样例->建立有序样例(M,{},{},{},{},p.分支,{},{},主体,{},{},{},实.参数场景.get());
    实.参数场景.reset();
    if (建.状态==W::定义前提已变化 || 建.状态==W::需重新组织输入) return 重取;
    if (建.状态==W::资源失败) throw std::bad_alloc{};
    if (建.状态!=W::已完成 || !建.场景节点) throw std::logic_error("direction sample unavailable, line="+std::to_string(模拟样例拒绝行));
    const auto 绑定=样例->读取参数绑定();
    if (!绑定) throw std::logic_error("direction sample binding unavailable");
    auto 场=方法.建立模拟参数场景(M,*绑定,样例,{},p.分支);
    if (场.状态==A::资源失败) throw std::bad_alloc{};
    if (场.状态==A::定义前提已变化 || 场.状态==A::方法不存在) return 重取;
    if (!场.参数场景) throw std::logic_error("direction sample parameters invalid");
    if (停止()) throw 新学习运行异常(M,E::停止取消);
    样例->开始记录复制上下文读取(停止);
    const auto 调用=方法.调用本能函数(M,*场.参数场景);
    (void)样例->结束记录复制上下文读取();
    场.参数场景.reset();
    const auto 据=样例->读取已关闭调用证据();
    if (停止() || (据 && 据->已请求取消)) throw 新学习运行异常(M,E::停止取消);
    using H=新方法本能调用状态;
    if (调用.状态==H::资源失败) throw std::bad_alloc{};
    if (调用.状态==H::定义前提已变化 || 调用.状态==H::方法不存在 || 调用.状态==H::方法停用) return 重取;
    if (调用.状态!=H::已调用 || !调用.本次条件结果对 || !据)
        throw std::logic_error("direction call incomplete");
    const auto& 实际=*调用.本次条件结果对;
    if (实际.结果.状态==新本能函数执行状态::资源失败) throw std::bad_alloc{};
    if (实际.结果.状态==新本能函数执行状态::入口拒绝
        || 实际.结果.状态==新本能函数执行状态::目标已满足) return 重取;
    if (!核仅条件调用(实际,*据,*绑定,d,*建.场景节点) || !样例->读取本次写回特征组().empty())
        throw std::logic_error("direction inquiry did not return only conditions");
    if (!退出()) return 重取;

    新方法条件结果定义 对;
    对.条件=m.执行分支组.front().定义.必要条件;
    对.结果.关系规则=新方法项关系规则::全部成立;
    对.来源执行分支节点组={p.分支};
    if (!m.初始必要条件) throw std::logic_error("direction condition missing");
    if (方法.合入未涵盖必要条件(*m.初始必要条件,m.参数规格组,对.条件)
        ==新_方法类::必要条件合入状态::前提已变化 || !可用方向依据(r)) return 重取;
    if (停止()) throw 新学习运行异常(M,E::停止取消);
    const auto 发布=方法.追加模拟条件结果(M,{对},&基线);
    using P=新方法学习发布状态;
    if (发布.状态==P::资源失败) throw std::bad_alloc{};
    if (发布.状态==P::前提已变化) return 重取;
    if (发布.状态!=P::已发布 && 发布.状态!=P::精确重复 && 发布.状态!=P::发布结果未知)
        throw std::logic_error("direction knowledge publication refused");
    const auto 新=方法.获取方法(M);
    if (!新 || std::ranges::count_if(新->条件结果组,[&](const auto& q){
        return q.知识来源==新方法知识来源种类::模拟 && q.条件==对.条件 && q.结果==对.结果
            && q.线性关系组.empty() && std::ranges::find(q.来源执行分支节点组,p.分支)!=q.来源执行分支节点组.end();
    })!=1) throw 新学习运行异常(M,E::发布结果未知);
    return {发布.状态==P::精确重复 ? S::已被现有知识覆盖 : S::已完成学习};
}
}
