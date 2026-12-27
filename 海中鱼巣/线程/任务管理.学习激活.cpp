#include "任务管理.学习激活.h"
#include <algorithm>
#include <stdexcept>

namespace 海中鱼巣 {

新学习提示接收 新学习激活管理::合并(const 新学习激活定位& p, std::uint64_t 容量) noexcept try {
    using S = 新学习提示接收;
    if (!p.实例号 || !p.记录.号 || !p.记录.队列.值 || !p.修订 || !p.来源序号
        || !p.步骤 || !p.交接号 || !p.D.值 || !p.T.值 || !p.Vt.值
        || p.D == p.T || p.T == p.Vt || p.D == p.Vt) return S::身份冲突;
    if (p.子项 && (!p.子项->工作号 || !p.子项->父任务.值 || !p.子项->父需求.值
        || p.子项->父需求==p.子项->父任务 || p.子项->父需求==p.D || p.子项->父任务==p.T))
        return S::身份冲突;
    for (auto& x : 待核) {
        if (x.实例号 != p.实例号 || x.记录.队列 != p.记录.队列) return S::身份冲突;
        if (x.T != p.T && x.D != p.D && x.Vt != p.Vt) {
            if (x.记录!=p.记录) continue;
            const auto& 子=x.子项 ? x:p;
            const auto& 父=x.子项 ? p:x;
            if (!子.子项 || 父.子项 || 子.子项->父需求!=父.D || 子.子项->父任务!=父.T
                || 子.D==父.T || 子.D==父.Vt || 子.T==父.D || 子.T==父.Vt
                || 子.Vt==父.D || 子.Vt==父.T) return S::身份冲突;
            continue;
        }
        if (x.子项!=p.子项) return S::身份冲突;
        if (x.T != p.T || x.D != p.D || x.Vt != p.Vt || x.记录 != p.记录
            || (x.修订 == p.修订 && x.来源序号 == p.来源序号 && x != p)) return S::身份冲突;
        if (p.修订 > x.修订) x = p;
        return S::已合并;
    }
    if (待核.size() >= 容量) return S::暂忙;
    待核.push_back(p);
    return S::已接收;
} catch (const std::bad_alloc&) { return 新学习提示接收::暂忙; }
catch (const std::length_error&) { return 新学习提示接收::暂忙; }

void 新学习激活管理::附入(新任务工作请求& r, const 新学习激活定位& p, std::uint64_t 代次) noexcept {
    r.学习复核 = p;
    在途 = 预约{r.工作编号, p, 代次};
}

bool 新学习激活管理::同号(const 新任务工作请求& r, std::uint64_t 代次) const noexcept {
    return 在途 && 在途->工作号 == r.工作编号 && 在途->代次 == 代次 && (r.学习复核 == 在途->定位 || (r.学习查找 && r.学习查找->来源==在途->定位));
}

bool 新学习激活管理::仍适用(const 新任务工作请求& r) const noexcept {
    return r.学习复核 && std::ranges::find(待核, *r.学习复核) != 待核.end();
}

void 新学习激活管理::释放(const 新任务工作请求& r) noexcept {
    if (在途 && 在途->工作号 == r.工作编号 && (r.学习复核 == 在途->定位 || (r.学习查找 && r.学习查找->来源==在途->定位))) 在途.reset();
}

bool 新学习激活管理::匹配(const 新任务工作处理结果& r) noexcept {
    if (!r.原请求.学习复核) return !r.学习复核 && !r.学习回执资源失败;
    if (!r.学习复核) return true; // 停止或普通扫描未完成，由管理在核收时区分。
    return !r.学习回执资源失败 && r.学习复核->工作号 == r.原请求.工作编号
        && r.学习复核->原定位 == *r.原请求.学习复核;
}

// 已按扫描工作号确认，管理锁外办理。未取得资格不能进入任务迁移。
新学习迁移状态 新学习激活管理::交还(新_任务类& 任务,
    const 新任务工作处理结果& r, std::stop_token 停止) noexcept {
    using S = 新学习迁移状态;
    using R = 新学习激活读取状态;
    if (停止.stop_requested()) return S::已停止;
    if (!r.学习复核) return r.学习回执资源失败 ? S::资源失败 : S::待核;
    const auto& 回 = *r.学习复核;
    switch (回.资格.状态) {
    case R::已读取:
        if (!回.资格.信息) return S::待核;
        // 旧提示没有调用资格。因重开重新承接时，只送尚未实际进入执行的任务复核。
        // 已有X的目标交原结果渠道，绝不由承接恢复重新查找、批准或调用。
        if (const auto& 据=*回.资格.信息; 据.需求.活动
            && (据.当前状态==新任务状态::待查找方法 || 据.当前状态==新任务状态::待检查条件
                || (据.当前状态==新任务状态::等待条件 && !据.需求.子项 && 据.当前材料
                    && (据.所求.种类==新学习缺口::首次名称 || 据.需求.缺失头.值)))) {
            const auto t=任务.获取任务(据.任务);
            if (!t || t->当前状态!=据.当前状态 || t->需求节点!=据.需求.需求
                || t->任务虚拟存在节点!=据.虚拟存在 || t->当前候选方法材料节点!=据.当前材料)
                return S::需重读;
            if (t->最近执行实例节点 || t->完成结算节点 || !t->影响评估节点组.empty()
                || (t->当前状态==新任务状态::等待条件 && (t->最近方法节点 || t->方法实例节点
                    || t->方法执行组织节点 || t->表达需求节点)))
                return S::拒绝;
        }
        if (回.资格.信息->判断 == 新学习激活判断::非首次状态
            || 回.资格.信息->判断 == 新学习激活判断::需求未活动) return S::无需迁移;
        return 任务.采用学习激活回执(r.原请求.工作编号, 回, 停止).状态;
    case R::需重读: case R::尚未承接: case R::材料未齐: return S::需重读;
    case R::资源失败: return S::资源失败;
    case R::已停止: return S::已停止;
    case R::结构不一致: case R::依赖未就绪: return S::待核;
    default: return S::拒绝;
    }
}

void 新学习激活管理::核收(const 新任务工作请求& r, const 新学习激活回执* 回, 新学习迁移状态 s) noexcept {
    if (!在途 || 在途->工作号 != r.工作编号 || r.学习复核 != 在途->定位) return;
    释放(r);
    const auto i = std::ranges::find(待核, *r.学习复核);
    if (i == 待核.end()) return; // 新提示已覆盖该项。
    if (s == 新学习迁移状态::需重读 || s == 新学习迁移状态::资源失败) {
        if (回 && 回->新定位) {
            auto p = *i;
            p.修订 = 回->新定位->修订;
            if (p == *回->新定位 && p.修订 > i->修订) *i = p;
        }
        std::rotate(i, i + 1, 待核.end());
    } else if (s != 新学习迁移状态::待核) 待核.erase(i);
}

} // namespace 海中鱼巣
