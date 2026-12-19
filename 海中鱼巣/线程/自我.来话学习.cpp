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
    if (q.工序!=新来话模式工序::词出现复核 || r.状态!=R::已读取 || !r.名称读据
        || !q.前段 || q.前段!=r.材料 || r.后续 || !有效(q.待决) || !有效(q.词序)
        || !有效(请求.父需求节点) || !有效(请求.父任务节点))
        throw std::logic_error("invalid acknowledged occurrence work");
    const auto& 证=*r.名称读据;
    if (证.首次.empty()) return R::已读取;
    if (!域 || !域->队列.实例号 || p.自我存在节点!=域->队列.自我
        || 证.受话者!=域->队列.自我 || 证.名称类型!=域->目标.目标特征类型概念节点)
        return R::来源停用;
    const auto& 队列=域->队列;
    for (const auto& 项 : 证.首次) {
        if (停止.stop_requested()) return R::停止取消;
        const auto& x=项.缺口;
        if (x.所用知识!=证.模式 || x.起始标量<p.来源.原文起点 || x.结束标量>p.来源.原文终点)
            throw std::logic_error("occurrence outside original message");
        const 新学习提交 提交{队列.自我,队列.队列,
            {新学习缺口::首次名称,x.词条,证.名称类型,p.语言节点},
            {p.固定文本材料,p.来源.接收消息节点,p.窗口,证.说话者,证.受话者,q.词序,
                x.起始标量,x.结束标量,{p.前置来源节点,q.待决,证.角色事实,证.模式,x.词条,项.特征,
                    请求.父需求节点,请求.父任务节点}}, {},true,队列.实例号};
        // 工作号仅用于核收。按同词、同语种、同一名称特征类型聚合，按原出现保留各条来源。
        switch (域->学习.登记或补充(提交).状态) {
        case S::已建立: case S::已补充: case S::已复用: break;
        case S::资源失败: return R::资源失败;
        case S::已停止: case S::未就绪: return R::来源停用;
        case S::前提已变化: return R::前提已变化;
        default: throw std::logic_error("word learning registration rejected");
        }
    }
    return R::已读取;
}
} // namespace 海中鱼巣
