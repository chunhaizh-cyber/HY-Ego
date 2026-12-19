#include "任务.学习词典.h"
#include "本能词典.运行接口.h"
#include "新_词类.h"
#include "新_语言类.h"
#include <set>

namespace 海中鱼巣 {
namespace {
using S=新学习激活读取状态;
using M=新词典材料操作状态;
using 快照=基础联合节点快照;

void 核状态(M s) {
    if (s==M::资源失败) throw S::资源失败;
    if (s==M::未装配 || s==M::未支持) throw S::依赖未就绪;
    if (s==M::未找到) throw S::节点不存在;
    if (s!=M::已完成) throw S::结构不一致;
}
bool 同材料(const 新词典材料信息& a,const 新词典材料信息& b) {
    if (a.节点!=b.节点 || a.内部组织!=b.内部组织 || a.内部词典来源!=b.内部词典来源
        || a.释义语言!=b.释义语言 || a.查询键!=b.查询键 || a.外设来源!=b.外设来源
        || a.可信批次标识!=b.可信批次标识 || a.原包标识!=b.原包标识 || a.义项组.size()!=b.义项组.size())
        return false;
    for (size_t i=0;i<a.义项组.size();++i) {
        const auto& x=a.义项组[i];
        const auto& y=b.义项组[i];
        if (x.节点!=y.节点 || x.所属材料!=y.所属材料 || x.正文材料!=y.正文材料
            || x.序号!=y.序号 || x.外设消息标识!=y.外设消息标识 || x.内容!=y.内容) return false;
    }
    return true;
}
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
    void 核实来源(新学习词典取材& d,const 新词条信息& w,const 新_词类& 词,const 新学习词典依赖& dep) {
        const auto Q=*d.当前引用;
        const auto& m=dep.材料;
        const auto 首=m.读取材料(Q);
        核状态(首.状态);
        if (!首.信息 || 首.信息->节点!=Q || !dep.可信词头.值) throw S::关联不符;
        const auto& a=*首.信息;
        const auto& k=a.查询键;
        if (a.内部组织!=dep.组织 || a.内部词典来源!=dep.来源存在 || a.释义语言!=dep.释义语言
            || a.可信批次标识!=dep.批次 || a.原包标识!=dep.原包 || a.义项组.empty()
            || !a.外设来源.场景 || !a.外设来源.查询记录 || k!=dep.本次查询 || k.原规范化词面!=w.规范化词面
            || k.词条语言!=w.语言节点 || k.规范化合同!=w.规范化合同节点) throw S::关联不符;
        std::set<稳定编码> ids{w.节点,dep.可信词头,*d.材料特征,Q,a.内部组织,a.内部词典来源,
            a.释义语言,k.词条语言,k.规范化合同,dep.正式范围};
        for (const auto& s:a.义项组) {ids.insert(s.节点);ids.insert(s.正文材料);}
        if (停.stop_requested()) throw S::已停止;
        const auto 读=全局基础数据集.查询节点组完整结构({ids.begin(),ids.end()});
        if (读.状态==基础结构操作状态::资源失败) throw S::资源失败;
        if (读.状态!=基础结构操作状态::已完成 || 读.节点组.size()!=ids.size()) throw S::结构不一致;
        for (const auto& n:读.节点组) {
            if (!n.快照) throw S::需重读;
            if (!ids.erase(n.查询节点) || n.快照->结构.节点.编码!=n.查询节点) throw S::结构不一致;
            合入({*n.快照});
        }
        const auto 词据=词.按规范化词面查询保护(k.词条语言,k.规范化合同,k.原规范化词面);
        if (词据.状态==新词条保护状态::前提已变化) throw S::需重读;
        if (词据.状态==新词条保护状态::资源失败) throw S::资源失败;
        if (词据.状态!=新词条保护状态::已读取 || 词据.信息!=w) throw S::关联不符;
        合入(词据.完整保护);
        const auto 头=词.取得语言服务().读取可信词头来源(dep.可信词头);
        using L=新语言分界工程状态;
        if (头.状态==L::资源失败) throw S::资源失败;
        if (头.状态==L::未初始化) throw S::依赖未就绪;
        if (头.状态!=L::已完成 || !头.信息 || 头.信息->节点!=dep.可信词头) throw S::关联不符;
        const auto& h=头.信息->定义;
        if (h.批次!=a.可信批次标识 || h.原包!=a.原包标识 || h.语言节点!=k.词条语言
            || h.规范化合同!=k.规范化合同 || h.语种!=k.源语种 || h.词面!=k.查询词面) throw S::关联不符;
        const auto 身份=m.读取引用身份(Q);
        核状态(身份.状态);
        if (!身份.信息 || 身份.信息->节点!=Q || 身份.信息->内部组织!=dep.组织
            || 身份.信息->正式材料范围!=dep.正式范围) throw S::关联不符;
        const auto 回=m.读取材料(Q);
        核状态(回.状态);
        auto 源=m.按外设来源读取材料(dep.组织,a.外设来源);
        核状态(源.状态);
        if (!回.信息 || !源.信息 || !同材料(a,*回.信息) || !同材料(a,*源.信息)) throw S::需重读;
        std::set<std::string> 键;
        for (const auto& s:源.信息->义项组) {
            if (s.所属材料!=Q || !s.外设消息标识 || s.内容.词头语种!=h.语种
                || s.内容.记录键.empty()) throw S::关联不符;
            键.insert(s.内容.记录键);
        }
        if (键.size()!=h.记录键组.size() || 键!=std::set<std::string>(h.记录键组.begin(),h.记录键组.end()))
            throw S::关联不符;
        d.词典材料=std::make_shared<const 新词典材料信息>(std::move(*源.信息));
        // 调用端合并任务、方法等保护后统一末次核同。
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
    d.当前引用=*q;
    std::shared_ptr<const 新学习词典依赖> 本次;
    if (!dep) {
        if (!工厂) throw S::依赖未就绪;
        if (停.stop_requested()) throw S::已停止;
        using R=新词典运行状态;
        switch (工厂->读取学习词典依据(w.信息->词条,*q,本次)) {
        case R::已就绪: break;
        case R::已停止: throw S::已停止;
        case R::资源失败: throw S::资源失败;
        case R::需重新组织: throw S::需重读;
        case R::条件未具备:
        case R::未装配: throw S::依赖未就绪;
        case R::输入拒绝: throw S::关联不符;
        default: throw S::结构不一致;
        }
        if (!本次) throw S::结构不一致;
        dep=本次.get();
    }
    场.核实来源(d,w.信息->词条,词,*dep);
    return d;
}
} // namespace 海中鱼巣
