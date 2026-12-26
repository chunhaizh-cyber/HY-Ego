#include "自我.学习材料承接.h"
#include <chrono>
#include <stdexcept>

namespace 海中鱼巣 {
namespace {
using S=新自我消息处理状态;
using G=新学习治理状态;
using P=新学习取材阶段;
using R=新任务操作状态;
using H=新任务承接接收状态;
using A=新自我工作接收状态;
using N=新学习提示接收;

bool 关联已核(const 新学习来源交接& h,const 新学习取材结果& y) {
    const auto& q=h.请求;
    return h.管理成功 && y.状态==G::已读取 && y.反查一致
        && y.关联.状态==R::已找到 && y.关联.任务节点==q.T && y.关联.任务虚拟存在节点==q.Vt
        && y.正式.信息 && y.正式.信息->子项 && y.正式.信息->需求==q.D;
}

bool 收取(新学习来源交接& h,新_自我工作线程类& 工,
    std::shared_ptr<const 新学习取材结果>& y) {
    if (!h.子项取材.valid() || h.子项取材.wait_for(std::chrono::milliseconds(0))!=std::future_status::ready)
        return false;
    y=h.子项取材.get();
    const bool 同号=!y || y->原请求==h.请求;
    if (工.确认学习取材(h.请求)!=新自我工作操作状态::已完成) return false;
    h.子项取材={};
    h.请求.工作编号=0;
    if (!同号) throw std::logic_error("learning child read receipt identity mismatch");
    return true;
}
}

// 子项与父项共享未决记录。只反查子项关联，绝不覆盖原来源已承接的父 D/T。
void 读取材料任务关联(新学习取材结果& y) {
    const auto& q=y.原请求;
    const auto& c=*q.上下文;
    y.状态=G::输入不合法;
    if (!c.材料任务 || !c.材料目标 || !q.材料核收 || !q.查找 || !y.原记录.记录
        || !q.材料核收->原工作 || !新学习材料核收::可提议(*q.材料核收->原工作)
        || *q.查找!=q.材料核收->原工作->定位) return;
    const auto& p=q.查找->来源;
    const auto& r=*y.原记录.记录;
    if (!q.来源序号 || q.来源序号>r.来源组.size() || q.来源序号!=p.来源序号
        || q.修订!=p.修订 || q.步骤!=p.步骤 || q.交接号!=p.交接号
        || p.记录!=q.记录 || p.实例号!=c.队列.实例号 || r.修订<q.修订) return;
    const auto& src=r.来源组[q.来源序号-1];
    // 诊断责任：向上送出。原记录维护直属端，逐层核同工作的直接父端后再反查子项。
    auto D=p.D, T=p.T;
    auto 上=p.子项;
    while (上) {
        D=上->父需求;
        T=上->父任务;
        const auto 父=c.学习.读取正式学习需求(c.服务,D);
        if (父.状态!=G::已读取) { y.状态=父.状态; return; }
        if (!父.信息 || 父.信息->需求!=D || 父.信息->记录!=q.记录 || 父.信息->词条!=r.所求.对象
            || 父.信息->自我!=c.队列.自我 || !父.信息->活动) return;
        上=父.信息->子项;
    }
    if (src.进度!=新学习进度::已承接 || src.任务!=T || src.需求!=D
        || src.步骤!=q.步骤 || src.交接步骤!=q.步骤 || src.交接号!=q.交接号) {
        y.状态=G::未找到;
        return;
    }
    y.正式=c.学习.按记录读取学习子项(c.服务,q.记录,p.D,p.T);
    y.状态=y.正式.状态;
    if (y.状态!=G::已读取) return;
    const auto& d=y.正式.信息;
    if (!d || d->需求!=q.D || !d->子项 || d->子项->父任务!=p.T || d->子项->父需求!=p.D
        || !d->子项->工作号 || d->自我!=c.队列.自我 || d->词条!=r.所求.对象
        || d->记录!=q.记录 || d->目标!=*c.材料目标 || y.正式.保护.empty()) {
        y.状态=G::结构不一致;
        return;
    }
    y.关联=c.任务.读取学习任务(q.D);
    if (y.关联.状态!=R::已找到 || !y.关联.任务节点 || !y.关联.任务虚拟存在节点) return;
    const auto t=c.任务.获取任务(*y.关联.任务节点);
    const auto v=c.任务.获取任务虚拟存在(*y.关联.任务节点);
    std::vector<基础联合节点快照> 保护;
    const auto 属=c.任务.读取任务所属需求保护(*y.关联.任务节点,保护);
    if (属.状态==特征任务成员读取状态::资源失败) { y.状态=G::资源失败;return; }
    if (t && v && t->当前状态!=v->当前状态) {y.状态=G::前提已变化;return;}
    y.反查一致=t && v && t->节点==*y.关联.任务节点 && t->需求节点==q.D && !t->表达需求节点
        && t->任务虚拟存在节点==v->节点 && v->节点==*y.关联.任务虚拟存在节点 && v->任务节点==t->节点
        && 属.状态==特征任务成员读取状态::已读取 && 属.需求节点==q.D && !保护.empty();
}

std::optional<新自我消息处理状态> 推进材料承接(新学习来源交接& h,新_自我工作线程类& 工,
    新_任务管理线程类& 管,std::stop_token 停) {
    auto& q=h.请求;
    const auto& c=*q.上下文;
    if (停.stop_requested()) return {};
    if (!h.管理请求.消息编号) {
        const auto n=c.取号();
        if (!n) return S::工程停止;
        h.管理请求={n,q.D,新任务承接依据::自我独立学习需求};
    }
    if (!h.回执.valid()) {
        auto 许可=c.学习.取得交接许可(c.队列.实例号);
        if (!许可.owns_lock()) return S::任务管理未就绪;
        const auto a=管.提交独立学习需求(h.管理请求);
        许可.unlock();
        if (a.状态==H::邮箱已满 || a.状态==H::资源失败 || a.状态==H::尚未启动) return {};
        if (a.状态==H::已停止接收 || a.状态==H::入口拒绝) return S::任务管理未就绪;
        if ((a.状态!=H::已接收 && a.状态!=H::精确重复) || !a.处理结果.valid()) return S::工程停止;
        h.回执=a.处理结果;
        q.阶段=P::等管理;
    }
    if (q.阶段==P::等管理) {
        核收学习承接回执(h);
        if (q.阶段==P::等管理) return {};
        q.阶段=P::核材料任务;
    }
    if (!h.待投) {
        if (!h.子项取材.valid()) {
            if (!q.工作编号) q.工作编号=c.取号();
            if (!q.工作编号) return S::工程停止;
            const auto a=工.提交学习取材(std::make_shared<const 新学习取材请求>(q));
            if (a.状态==A::已接收 || a.状态==A::精确重复) h.子项取材=a.处理结果;
            else if (a.状态!=A::已有扫描 && a.状态!=A::资源失败 && !停.stop_requested()) return S::工程停止;
            return {};
        }
        std::shared_ptr<const 新学习取材结果> y;
        if (!收取(h,工,y) || !y || 停.stop_requested()) return {};
        if (y->状态==G::资源失败 || y->状态==G::前提已变化
            || y->关联.状态==R::资源失败 || y->关联.状态==R::预期已变化) return {};
        if (h.明确未办 && y->关联.状态==R::任务不存在) return S::任务管理未就绪;
        if (!关联已核(h,*y)) return S::工程停止;
        h.待投=新学习激活定位{c.队列.实例号,q.记录,y->原记录.记录->修订,
            q.来源序号,q.步骤,q.交接号,q.D,q.T,q.Vt,y->正式.信息->子项};
    }
    const auto r=管.提示学习已承接(*h.待投);
    if (r==N::暂忙) return {};
    if (r==N::已停止 || r==N::未启用) return S::任务管理未就绪;
    if (r!=N::已接收 && r!=N::已合并) return S::工程停止;
    q.阶段=P::已结束;
    return S::任务已承接;
}

bool 收回材料承接(新学习来源交接& h,新_自我工作线程类& 工) {
    if (!h.回执.valid() || h.请求.阶段==P::已结束) return true;
    if (h.请求.阶段==P::等管理) {
        核收学习承接回执(h);
        if (h.请求.阶段==P::等管理) return false;
        h.请求.阶段=P::核材料任务;
    }
    std::shared_ptr<const 新学习取材结果> y;
    if (h.子项取材.valid() && !收取(h,工,y)) return false;
    if (!y) y=读取独立学习交接(h.请求);
    return y && (关联已核(h,*y) || (h.明确未办 && y->状态==G::已读取 && y->关联.状态==R::任务不存在));
}
} // namespace 海中鱼巣
