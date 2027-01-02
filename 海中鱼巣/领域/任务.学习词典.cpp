#include "任务.学习词典.h"
#include "本能词典.运行接口.h"
#include "新_词类.h"
#include "新_语言类.h"
#include <set>

namespace 海中鱼巣 {
namespace {
using S=新学习激活读取状态;
using 快照=基础联合节点快照;

struct 材料现场 final {
    std::map<稳定编码,快照>& 批;
    std::stop_token 停;
    void 合入(const std::vector<快照>& 组) {
        if (组.empty()) throw S::结构不一致;
        for (const auto& n:组) {
            if (停.stop_requested()) throw S::已停止;
            auto [i,新]=批.try_emplace(n.结构.节点.编码,n);
            const auto& a=i->second;
            if (!新 && (a.结构.节点!=n.结构.节点 || a.结构.字段组!=n.结构.字段组
                || a.入向字段组!=n.入向字段组 || a.入向外部关系组!=n.入向外部关系组
                || a.出向外部关系组!=n.出向外部关系组)) throw S::需重读;
        }
    }
};
}

新学习词典取材 读取学习词典参数(std::map<稳定编码,基础联合节点快照>& 批,
    std::stop_token 停,稳定编码 W,const 新_词类& 词,const 概念_特征类& 类型,
    const 新_特征类& 特征,const 新学习词典依赖* dep,
    const 新本能词典任务参数工厂* 工厂) {
    材料现场 场{批,停};
    新学习词典取材 d{W};
    using C=特征概念规则状态;
    using H态=新特征头保护状态;
    using F态=新特征完整读取状态;
    const auto 槽=类型.读取先天特征类型槽(先天特征类型槽::词典材料);
    if (槽.状态==C::资源失败) throw S::资源失败;
    if (槽.状态==C::前提已变化) throw S::需重读;
    if (槽.状态==C::值不存在 || 槽.状态==C::读取接口未装配) throw S::依赖未就绪;
    if (槽.状态!=C::已完成 || !槽.类型根) throw S::结构不一致;
    d.材料类型=*槽.类型根;
    场.合入(槽.完整保护组);
    if (!场.批.contains(d.词条) || !场.批.contains(d.材料类型)) throw S::结构不一致;
    const auto w=词.解码词条快照(场.批.at(d.词条));
    if (w.状态==新词条快照解码状态::未初始化) throw S::依赖未就绪;
    if (w.状态!=新词条快照解码状态::已解码 || !w.信息 || w.信息->词条.节点!=d.词条
        || !w.信息->挂接) throw S::结构不一致;
    for (auto id:w.信息->挂接->特征节点组) {
        const auto h=特征.读取特征头保护(id);
        if (h.状态==H态::资源失败) throw S::资源失败;
        if (h.状态==H态::前提已变化) throw S::需重读;
        if (h.状态==H态::依赖未就绪) throw S::依赖未就绪;
        if (h.状态!=H态::已读取 || !h.信息 || h.信息->特征节点!=id) throw S::结构不一致;
        场.合入(h.完整保护);
        if (h.信息->特征类型根!=d.材料类型) continue;
        if (h.信息->上级特征节点 || d.材料特征) throw S::结构不一致;
        d.材料特征=id;
    }
    if (!d.材料特征) return d;
    const auto f=特征.读取特征完整保护(*d.材料特征);
    if (f.状态==F态::资源失败) throw S::资源失败;
    if (f.状态==F态::前提已变化 || f.状态==F态::特征不存在) throw S::需重读;
    if (f.状态==F态::依赖未就绪) throw S::依赖未就绪;
    if (f.状态!=F态::已读取 || !f.信息 || f.信息->特征.节点!=d.材料特征
        || f.信息->特征类型根!=d.材料类型) throw S::结构不一致;
    场.合入(f.信息->完整保护组);
    const auto& v=f.信息->特征.当前值;
    if (!v) return d;
    const auto q=std::get_if<稳定编码>(&*v);
    if (!q || !q->值) throw S::结构不一致;
    // 已停用的单字任务不能凭旧 Q 签发新库学习来源。
    throw S::依赖未就绪;
}
} // namespace 海中鱼巣

#include "结构.任务承接.h"
#include "结构.词典材料.h"
namespace 海中鱼巣 {
bool 核对查阅学习来源(const 重构_查词绑定& 冻,const 重构_查阅回执& 持,
    const 重构_内部词典材料& 材) noexcept {
    using 码=基础数据::稳定码;
    using 持有=重构_查阅回执;
    if(持.身份==码{} || 持.材料==码{} || 持.记录==码{} || 持.结局!=新词典查阅结局::命中 ||
       持.采用!=持有::阶段::已采用 || (持.进度!=持有::变化::已形成 && 持.进度!=持有::变化::无需形成))return false;
    return 持.词条==冻.参数[0].实际 && 持.特征==冻.参数[1].实际 && 材.来源==冻.参数[2].实际 &&
        材.身份==持.材料 && 材.查询记录==持.记录 && 材.外设场景==持.场景 && 持.场景==冻.外设场景 &&
        材.词条语言==冻.语言 && 材.合同==冻.合同 && 材.原词面==冻.原词面 && 材.查询词面==冻.查询词面 &&
        材.语种==冻.语种 && 材.批次==冻.批次 && 材.原包==冻.原包 && !材.义项.empty();
}
} // namespace 海中鱼巣
