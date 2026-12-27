#include "任务管理.学习查找.h"
#include <algorithm>
#include <stdexcept>

namespace 海中鱼巣 {
void 新学习查找管理::预留(const 新学习激活定位& p) {
    auto& x=项.try_emplace(p.T.值).first->second;
    if (x.当前==阶段::预留) x.定位.来源=p;
    else if (x.定位.来源.实例号!=p.实例号 || x.定位.来源.D!=p.D
        || x.定位.来源.Vt!=p.Vt || x.定位.来源.记录!=p.记录 || x.定位.来源.子项!=p.子项)
        throw std::logic_error("conflicting learning task reservation");
}
// 新承接有时早于首轮检查。初查与等待后的重查都只接受同窗、同双方的唯一新增来源。
bool 新学习查找管理::定位方向来源(新学习查找定位& 位,const 新学习激活读据& 据,新学习激活定位 本次) noexcept {
    const auto& 原=位.来源;
    const auto& 上次=位.本次来源();
    if (!据.需求.方向 || 原.子项 || 本次.修订!=据.记录修订) return false;
        const auto& 组=据.已承接来源;
        const auto 首=std::ranges::find(组,原.来源序号,&新学习承接定位::来源序号);
        if (首==组.end() || 首->步骤!=原.步骤 || 首->交接号!=原.交接号) return false;
        const 新学习承接定位* 新增=nullptr;
        for (const auto& 项:组) {
            if (项.来源序号<=上次.来源序号 || 项.来源.原窗!=首->来源.原窗
                || 项.来源.说话者!=首->来源.说话者 || 项.来源.受话者!=首->来源.受话者
                || 项.来源.方向!=据.需求.方向) continue;
            if (新增) return false;
            新增=&项;
        }
        if (新增) {
            本次.来源序号=新增->来源序号;
            本次.步骤=新增->步骤;
            本次.交接号=新增->交接号;
        } else if (本次.来源序号!=上次.来源序号 || 本次.交接号!=上次.交接号 || 本次.步骤!=上次.步骤) return false;
    if (本次!=原) 位.方向复核=本次;
    return true;
}
bool 新学习查找管理::激活交回(const 新学习激活定位& p,新学习迁移状态 s,const 新学习激活回执* r) noexcept {
    const auto i=项.find(p.T.值);
    if (i==项.end()) return false;
    auto& x=i->second;
    // 有新承接才重排。原候选及原查找工作号不变，旧条件回执绝不冒充查找。
    if (s==新学习迁移状态::无需迁移 && r && r->资格.信息 && r->原定位==p
        && r->资格.状态==新学习激活读取状态::已读取 && !p.子项
        && x.当前==阶段::保留原工作 && x.定位.用途==新学习查找用途::检查条件
        && x.材料 && x.材料->判断==新学习查找判断::已发表 && x.材料->依据
        && x.材料->依据->资格.信息 && x.材料->工作号==x.定位.原查找号
        && x.材料->定位.来源==x.定位.来源 && p.修订>x.定位.本次来源().修订) {
        const auto& 据=*r->资格.信息;
        const auto& 原=x.定位.来源;
        if (!据.需求.方向 || !据.需求.活动 || 据.当前状态!=新任务状态::待检查条件
            || 据.需求.方向!=x.材料->依据->资格.信息->需求.方向
            || !据.当前材料 || 据.当前材料!=x.定位.当前材料 || 据.记录修订!=p.修订
            || p.记录!=原.记录 || p.实例号!=原.实例号 || p.D!=原.D || p.T!=原.T || p.Vt!=原.Vt)
            return false;
        if (!定位方向来源(x.定位,据,p)) return false;
        x.当前=阶段::就绪;
        return true;
    }
    const bool 已在制=s==新学习迁移状态::无需迁移 && r && r->工作号 && r->原定位==p
        && r->资格.状态==新学习激活读取状态::已读取 && r->资格.信息
        && r->资格.信息->需求.活动 && r->资格.信息->需求.需求==p.D
        && r->资格.信息->任务==p.T && r->资格.信息->虚拟存在==p.Vt
        && r->资格.信息->实例号==p.实例号 && r->资格.信息->记录修订==p.修订
        && (r->资格.信息->当前状态==新任务状态::待查找方法
            || (x.当前==阶段::预留 && !p.子项 && r->资格.信息->当前材料
                && (r->资格.信息->当前状态==新任务状态::待检查条件
                    || (r->资格.信息->当前状态==新任务状态::等待条件
                        && (r->资格.信息->所求.种类==新学习缺口::首次名称 || r->资格.信息->需求.缺失头.值)))));
    if (s==新学习迁移状态::已激活 || 已在制) {
        if (x.当前!=阶段::预留 && x.当前!=阶段::待核 && x.当前!=阶段::就绪) return false;
        if (x.定位.来源.修订>p.修订) return false;
        x.定位={p,新学习查找用途::准派,已在制 ? r->资格.信息->当前材料:std::nullopt};
        x.当前=阶段::待核;
        x.材料.reset();
        return true;
    }
    if (x.当前==阶段::预留) 项.erase(i);
    return false;
}
void 新学习查找管理::加入轮转(std::vector<新任务调度定位>& v) const {
    const auto n=v.size();
    for (const auto& [key,x]:项) {
        if (x.当前!=阶段::就绪 || !x.材料) continue;
        const auto& p=x.定位;
        新任务调度定位 d;
        d.任务节点=p.来源.T; d.需求节点=p.来源.D;
        d.候选材料节点=p.当前材料; d.任务状态=p.用途==新学习查找用途::检查条件 ?
            新任务状态::待检查条件 : 新任务状态::待查找方法;
        v.push_back(d);
    }
    if (v.size()==n) return;
    std::ranges::sort(v,{},[](const auto& d){return d.任务节点.值;});
    for (std::size_t i=1;i<v.size();++i)
        if (v[i-1].任务节点==v[i].任务节点) throw std::logic_error("learning task also in ordinary scheduling");
}
bool 新学习查找管理::匹配(const 新任务工作处理结果& r) const noexcept {
    const auto& q=r.原请求;
    if (!q.学习查找) return !r.学习查找;
    const auto& p=*q.学习查找;
    const auto i=项.find(p.来源.T.值);
    if (i==项.end() || i->second.定位!=p) return false;
    const bool 检查=p.用途==新学习查找用途::检查条件;
    if (检查 || p.用途==新学习查找用途::实际查找) {
        const auto& x=i->second;
        if (x.当前!=阶段::查找中 || x.工作号!=q.工作编号 || q.任务节点!=p.来源.T
            || q.种类!=(检查 ? 新任务工作种类::检查条件 : 新任务工作种类::查找方法)) return false;
        if (检查 && (!x.材料 || x.材料->工作号!=p.原查找号 || p.原查找号==q.工作编号
            || x.材料->定位.来源!=p.来源 || x.材料->判断!=新学习查找判断::已发表
            || !x.材料->当前 || x.材料->当前->候选方法节点组.empty()
            || x.材料->召回.候选材料节点!=p.当前材料)) return false;
    }
    return !r.学习查找 || (r.学习查找->工作号==q.工作编号 && r.学习查找->定位==p);
}
void 新学习查找管理::更新修订(进度& x,const 新学习查找回执& r) {
    if (!r.依据 || !r.依据->新定位) return;
    const auto& 后=*r.依据->新定位;
    auto p=x.定位.来源;
    if (后.修订<=p.修订) return;
    p.修订=后.修订;
    if (后==p) x.定位.来源=后;
}
bool 新学习查找管理::需退回(新学习激活读取状态 s) noexcept {
    using R=新学习激活读取状态;
    return s==R::材料未齐 || s==R::尚未承接 || s==R::需重读 || s==R::资源失败 || s==R::已停止;
}
} // namespace 海中鱼巣
