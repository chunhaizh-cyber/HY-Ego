#include "自我.来话学习.h"
#include "自我.独立学习交接.h"
#include "../领域/新_任务类.h"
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
        switch (域->学习.登记或补充(提交).状态) {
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
} // namespace 海中鱼巣
