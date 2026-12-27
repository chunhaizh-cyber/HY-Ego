#include "自我.来话学习.h"
#include "自我.独立学习交接.h"
#include "../领域/新_任务类.h"
#include "../核心/日志系统.h"
#include <stdexcept>

namespace 海中鱼巣 {
新前置语言读取状态 交付来话首次名称(const 新任务来话模式结果& 回,新学习交接上下文* 域,std::stop_token 停止) {
    using R=新前置语言读取状态;
    using S=新学习治理状态;
    const auto& 请求=回.原请求;
    const auto& q=请求.输入;
    const auto& p=q.定位;
    const auto& r=回.读回;
    const bool 称名=q.工序==新来话模式工序::称名复核;
    const bool 词序=q.工序==新来话模式工序::词出现复核;
    if ((!称名 && !词序) || r.状态!=R::已读取 || !r.名称读据
        || !q.前段 || q.前段!=r.材料 || r.后续
        || (称名 && 有效(q.待决)) || 有效(q.词序)!=词序
        || 有效(q.称名含义)!=称名 || 有效(q.称名词条)!=称名
        || !有效(请求.父需求节点) || !有效(请求.父任务节点))
        throw std::logic_error("invalid acknowledged occurrence work");
    const auto& 证=*r.名称读据;
    if (称名 && (!证.首次.empty() || 证.待定方向.size()!=1
        || 证.待定方向.front().词条!=q.称名词条))
        throw std::logic_error("direction naming receipt mismatch");
    if (证.首次.empty() && 证.待定方向.empty() && !证.多义) return R::已读取;
    if (!域 || !域->队列.实例号 || p.自我存在节点!=域->队列.自我
        || 证.受话者!=域->队列.自我 || 证.名称类型!=域->目标.目标特征类型概念节点)
        return R::来源停用;
    const auto& 队列=域->队列;
    const auto 来源阶段 = 称名 ? q.称名含义 : q.词序;
    const auto 含义依据 = 称名 ? q.称名含义 : 有效(q.待决) ? q.待决 : p.固定文本材料;
    const auto 登记=[&](新学习所求 所求,稳定编码 W,稳定编码 依据,
        std::uint64_t 起,std::uint64_t 止) -> R {
        if (停止.stop_requested()) return R::停止取消;
        if (起>=止 || 起<p.来源.原文起点 || 止>p.来源.原文终点)
            throw std::logic_error("occurrence outside original message");
        新学习来源 来源{p.固定文本材料,p.来源.接收消息节点,p.窗口,证.说话者,证.受话者,来源阶段,
            起,止,{p.前置来源节点,含义依据,证.角色事实,证.模式,W,依据,请求.父需求节点,请求.父任务节点}};
        if (所求.种类==新学习缺口::名称方向) {
            来源.方向=新学习方向定位{所求.适用范围,W,p.语言节点};
        }
        // 工作号只用于核收，同一原词出现重交时保留相同来源。
        const 新学习提交 提交{队列.自我,队列.队列,所求,std::move(来源),{},true,队列.实例号};
        const auto 回=域->学习.登记或补充(提交);
        try {
            (void)记录运行日志(L"独立学习",L"来话词出现交接",L"M="+std::to_wstring(p.来源.接收消息节点.值)
                +L" occurrence="+std::to_wstring(来源阶段.值)+L" W="+std::to_wstring(W.值)
                +L" kind="+std::to_wstring(int(所求.种类))+L" record="+std::to_wstring(回.记录.号)
                +L" source="+std::to_wstring(回.来源序号)+L" status="+std::to_wstring(int(回.状态)));
        } catch (const std::bad_alloc&) { /* 日志不影响正式交接。 */ }
        switch (回.状态) {
        case S::已建立: case S::已补充: case S::已复用: return R::已读取;
        case S::资源失败: return R::资源失败;
        case S::已停止: case S::未就绪: return R::来源停用;
        case S::前提已变化: return R::前提已变化;
        default: throw std::logic_error("word learning registration rejected");
        }
    };
    if (证.多义) {
        const auto& x=*证.多义;
        if (!词序 || !证.首次.empty() || !证.待定方向.empty() || x.所用知识!=证.模式)
            throw std::logic_error("mixed learning scope");
        if (!域->词义目标) return R::来源停用;
        return 登记({新学习缺口::本次词义,q.词序,域->词义目标->目标特征类型概念节点,x.词条},
            x.词条,q.词序,x.起始标量,x.结束标量);
    }
    for (const auto& 项 : 证.首次) {
        const auto& x=项.缺口;
        if (x.所用知识!=证.模式) throw std::logic_error("word occurrence pattern mismatch");
        const auto s=登记({新学习缺口::首次名称,x.词条,证.名称类型,p.语言节点},
            x.词条,项.特征,x.起始标量,x.结束标量);
        if (s!=R::已读取) return s;
    }
    for (const auto& 项 : 证.待定方向) {
        const auto s=登记({新学习缺口::名称方向,项.词条,项.方向类型,项.概念},
            项.词条,项.概念,项.起始标量,项.结束标量);
        if (s!=R::已读取) return s;
    }
    return R::已读取;
}

新前置语言读取状态 交付文件首次名称(const 新来话模式段& q,const 新来话名称读据& 证,
    新学习交接上下文* 域,std::stop_token 停止) {
    using R=新前置语言读取状态;
    using G=新学习治理状态;
    if (停止.stop_requested()) return R::停止取消;
    const auto& p=q.定位;
    if (!域 || !域->队列.实例号 || p.自我存在节点!=域->队列.自我
        || 证.受话者!=p.自我存在节点 || 证.名称类型!=域->目标.目标特征类型概念节点)
        return R::来源停用;
    if (p.外设来源.方向!=新外设消息方向::文件读取 || !有效(证.说话者) || !有效(证.角色事实)
        || 证.首次.size()!=1 || 证.多义 || !证.待定方向.empty() || !有效(q.词序)
        || q.工序!=新来话模式工序::词出现复核) return R::输入不适用;
    const auto& item=证.首次.front();
    const auto& x=item.缺口;
    if (x.所用知识!=证.模式 || x.起始标量>=x.结束标量
        || x.起始标量<p.来源.原文起点 || x.结束标量>p.来源.原文终点)
        throw std::logic_error("unbound file word role");
    const auto& Q=域->队列;
    新学习来源 src{p.固定文本材料,p.来源.接收消息节点,p.窗口,证.说话者,证.受话者,q.词序,
        x.起始标量,x.结束标量,{p.前置来源节点,p.固定文本材料,证.角色事实,证.模式,x.词条,item.特征,p.外设场景}};
    const 新学习所求 goal{新学习缺口::首次名称,x.词条,证.名称类型,p.语言节点};
    const auto r=域->学习.登记或补充({Q.自我,Q.队列,goal,std::move(src),{},true,Q.实例号});
    switch(r.状态) {
    case G::已建立: case G::已补充: case G::已复用:
        (void)记录运行日志(L"独立学习",L"文件词出现交接",L"M="+std::to_wstring(p.来源.接收消息节点.值)
            +L" occurrence="+std::to_wstring(q.词序.值)+L" W="+std::to_wstring(x.词条.值)
            +L" begin="+std::to_wstring(x.起始标量)+L" end="+std::to_wstring(x.结束标量)
            +L" record="+std::to_wstring(r.记录.号)+L" source="+std::to_wstring(r.来源序号));
        return R::已读取;
    case G::前提已变化: return R::前提已变化;
    case G::资源失败: return R::资源失败;
    case G::已停止: case G::未就绪: return R::来源停用;
    default: throw std::logic_error("file learning source rejected");
    }
}
} // namespace 海中鱼巣
