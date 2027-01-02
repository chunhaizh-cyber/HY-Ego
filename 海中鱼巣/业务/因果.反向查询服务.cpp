#include "因果.反向查询服务.h"
#include "../核心/治理分段计时.h"
#include "../核心/容错检查.h"
#include "../领域/新_动态类.h"
#include "../领域/新_语言类.h"
#include "../领域/新_任务类.h"
#include "../领域/新_场景类.h"
#include "../领域/新_存在类.h"
#include "../领域/新_特征类.h"
#include "../领域/概念_动态类.h"
#include "../领域/概念_存在类.h"
#include <algorithm>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <tuple>

namespace 海中鱼巣
{
新语言分界调用结果<std::vector<新语言分界材料信息>> 因果反向查询服务::读取语言范围前提(
    const 新_语言类& l,const 新_特征值类& v,const 新_词类& w,稳定编码 R,
    稳定编码 output,稳定编码 input,std::vector<基础联合节点快照>& proof) {
    using S=新语言分界工程状态;
    using K=新语言范围特征种类;
    proof.clear();
    const auto range=l.读取材料范围特征(R);
    if (range.状态!=S::已完成) return {range.状态};
    if (!range.信息) throw std::logic_error("missing language range");
    const auto& fields=range.信息->范围.特征节点组;
    // 有效分界依赖已确认的依据及候选。词条准入再依赖有效分界。核原 F，不能只比类型。
    const auto expected=output==fields.at(static_cast<std::size_t>(K::有效分界结果)) ? 2u
        : output==fields.at(static_cast<std::size_t>(K::词条准入结果)) ? 3u : 0u;
    if (!expected) return {S::输入拒绝};
    auto r=l.读取当前分界来路(R,input,v,w,proof);
    if (r.状态!=S::已完成) return r;
    if (!r.信息 || r.信息->size()!=expected || r.信息->front().节点!=input || proof.empty()) {
        proof.clear();
        return {S::输入拒绝};
    }
    return r;
}

// 由实际采用反读同范围的相邻调用。只给出本次共享身份，不能据此直接计数或提升为方法。
新语言分界调用结果<std::vector<std::uint32_t>> 因果反向查询服务::读取步骤对应(
    const 新_语言类& lang,const 新_特征值类& values,const 新_词类& words,const 新_状态类& states,
    稳定编码 first,稳定编码 second,新方法步骤实证* 实证) const {
    if (实证) *实证={};
    新方法步骤实证 obs;
    using S=新语言分界工程状态;
    using Result=新语言分界调用结果<std::vector<std::uint32_t>>;
    if (first==second) return {S::输入拒绝};
    try {
        std::optional<稳定编码> range,actor,previous;
        std::optional<新状态信息> previousState;
        std::vector<新状态信息> history;
        std::optional<新动作目标种类> kind;
        std::optional<std::int64_t> finish;
        std::vector<新方法有序参数引用> before;
        std::vector<std::uint32_t> map;
        std::vector<基础联合节点快照> protectedChain;
        for (const auto X:{first,second}) {
            const auto read=动态服务_.按来源查询动作(X);
            if (read.状态==新动态操作状态::资源失败) return {S::资源失败};
            if (read.状态==新动态操作状态::依赖未配置) return {S::未初始化};
            if (read.状态!=新动态操作状态::已完成 || !read.动作) return {S::材料未就绪};
            const auto& a=*read.动作;
            const bool language=a.动作目标种类==新动作目标种类::语言材料范围;
            if ((!language && a.动作目标种类!=新动作目标种类::普通存在)
                || (kind && kind!=a.动作目标种类) || !a.动作目标存在节点 || !a.动作目标特征节点
                || a.动作来源节点!=X || (language && !a.动作语言输入材料节点)
                || !a.动作时间 || !a.动态概念节点) return {S::输入拒绝};
            kind=a.动作目标种类;
            const auto x=新_任务类::读取已绑定动作执行(X,a.节点,states,特征服务_,特征概念服务_);
            if (!x || !x->本能采用 || !x->结束时间 || !x->影响评估节点) return {S::材料未就绪};
            if (x->方法节点!=a.动作定义节点 || x->开始时间.语义!=新状态时间语义::实例绝对UTC
                || a.动作时间->语义!=x->开始时间.语义 || x->结束时间->语义!=x->开始时间.语义
                || x->开始时间.纳秒>a.动作时间->纳秒 || (finish && *finish>x->开始时间.纳秒)
                || (actor && *actor!=a.主题存在节点) || (range && range!=a.动作目标存在节点)
                || (previous && previous!=a.动作语言输入材料节点)) return {S::输入拒绝};
            range=a.动作目标存在节点;
            actor=a.主题存在节点;
            const auto f=特征服务_.获取特征(*a.动作目标特征节点);
            if (!f) return {S::材料未就绪};
            if(language) {
                const auto current=lang.读取执行分界采用(*range,f->特征概念节点,X);
                if (current.状态!=S::已完成) return {current.状态};
                if (!current.信息) throw std::logic_error("missing range execution receipt");
                const auto& r=*current.信息;
                if (r.执行!=X || r.范围!=range || r.特征!=a.动作目标特征节点 || !r.新状态 || !r.新状态UTC纳秒
                    || *r.新状态UTC纳秒<a.动作时间->纳秒 || *r.新状态UTC纳秒>x->结束时间->纳秒
                    || std::count(x->实际状态节点组.begin(),x->实际状态节点组.end(),*r.新状态)!=1) return {S::输入拒绝};
                const auto chain=lang.读取当前分界来路(*range,r.实际材料,values,words,protectedChain);
                if (chain.状态!=S::已完成) return {chain.状态};
                if (!chain.信息 || chain.信息->size()<2 || chain.信息->at(1).节点!=a.动作语言输入材料节点)
                    return {S::前提已变化};
                previous=r.实际材料;
            } else {
                // 实际状态必须归属该次动作。仅共用对象、特征或调用先后都不能证明后步使用了前步结果。
                if(X==first) {
                    const auto readStates=states.读取对象状态范围保护(*range,history,protectedChain);
                    if(readStates==特征概念规则状态::资源失败) return {S::资源失败};
                    if(readStates!=特征概念规则状态::已完成) return {S::前提已变化};
                }
                std::optional<新状态信息> observed;
                for(const auto& st:history) {
                    if(!st.固定准确值 || st.来源实例特征节点!=*a.动作目标特征节点
                        || st.特征类型概念节点!=f->特征概念节点 || st.强时间.语义!=x->开始时间.语义
                        || st.强时间.纳秒<a.动作时间->纳秒 || st.强时间.纳秒>x->结束时间->纳秒
                        || std::ranges::count(x->实际状态节点组,st.节点)!=1
                        || std::ranges::count(x->动作输出状态节点组,st.节点)!=1) continue;
                    if(observed) return {S::输入拒绝};
                    observed=st;
                }
                if(!observed) return {S::输入拒绝};
                if(previousState) {
                    const auto& prior=*previousState;
                    if(std::ranges::any_of(history,[&](const auto& st) {
                        return st.节点!=prior.节点 && st.来源实例特征节点==prior.来源实例特征节点
                            && st.强时间.语义==prior.强时间.语义 && st.强时间.纳秒>=prior.强时间.纳秒
                            && st.强时间.纳秒<=a.动作时间->纳秒;
                    })) return {S::输入拒绝};
                    const auto& adopted=*x->本能采用;
                    if(adopted.需要条件.条件项组.size()!=1) return {S::输入拒绝};
                    const auto& need=adopted.需要条件.条件项组.front();
                    if(!need.参数序号 || need.特征类型概念节点!=prior.特征类型概念节点
                        || need.特征值域概念节点!=need.特征类型概念节点
                        || std::ranges::count_if(adopted.参数绑定组,[&](const auto& item){
                            return item.有序引用 && item.有序引用->序号==need.参数序号
                                && item.有序引用->信息类型==新方法参数信息类型::特征
                                && item.有序引用->信息节点==prior.来源实例特征节点;
                        })!=1) return {S::输入拒绝};
                }
                previousState=observed;
            }
            const auto& bindings=x->本能采用->参数绑定组;
            std::vector<新方法有序参数引用> args(bindings.size());
            for (const auto& item:bindings) {
                const auto& arg=item.有序引用;
                if (!arg || !arg->序号 || arg->序号>args.size() || args[arg->序号-1].序号) return {S::输入拒绝};
                args[arg->序号-1]=*arg;
            }
            const auto unique=[&](新方法参数信息类型 kind,稳定编码 code) {
                return std::count_if(args.begin(),args.end(),[&](const auto& a1) {
                    return a1.信息类型==kind && a1.信息节点==code;
                })==1;
            };
            using P=新方法参数信息类型;
            if ((language && !unique(P::存在,*actor)) || !unique(P::存在,*range) || !unique(P::特征,*a.动作目标特征节点)) return {S::输入拒绝};
            if (实证) {
                if(x->本能采用->来源方法节点!=x->方法节点) return {S::输入拒绝};
                obs.序列.push_back({X,x->方法节点,x->本能采用->执行分支节点.value_or(稳定编码{}),f->特征概念节点});
            }
            if (X==first) before=std::move(args);
            else for (const auto& arg:args) {
                if (!unique(arg.信息类型,arg.信息节点)) return {S::输入拒绝};
                std::uint32_t pos=0;
                for (const auto& old:before)
                    if (old.信息类型==arg.信息类型 && old.信息节点==arg.信息节点) {
                        if (pos) return {S::输入拒绝};
                        pos=old.序号;
                    }
                map.push_back(pos);
            }
            finish=x->结束时间->纳秒;
        }
        const auto status=全局基础数据集.核验联合节点预期(protectedChain);
        if (status==基础节点组追加状态::资源失败) return {S::资源失败};
        if (status!=基础节点组追加状态::已完成) return {S::前提已变化};
        if (实证) {
        obs.逐段对应.push_back(map);
            obs.保护=std::move(protectedChain);
            *实证=std::move(obs);
        }
        return Result{S::已完成,std::move(map)};
    } catch (const std::bad_alloc&) { return {S::资源失败}; }
}

namespace {
// 计算数学整数区间[L-V,U-V]与I64的交集。边界截取不是实际入账的饱和运算。
std::vector<特征概念I64闭区间> 逆算加数区间(
    const std::vector<特征概念I64闭区间>& 目标, std::int64_t 前值) {
    constexpr auto 最小 = (std::numeric_limits<std::int64_t>::min)();
    constexpr auto 最大 = (std::numeric_limits<std::int64_t>::max)();
    const auto 位置 = [&](std::int64_t 值) {
        if (前值 > 0 && 值 < 最小 + 前值) return -1;
        if (前值 < 0 && 值 > 最大 + 前值) return 1;
        return 0;
    };
    std::vector<特征概念I64闭区间> 结果;
    for (const auto& 域 : 目标) {
        if (域.下界 > 域.上界) throw std::runtime_error("inverse target interval invalid");
        const auto 左 = 位置(域.下界), 右 = 位置(域.上界);
        if (左 > 0 || 右 < 0) continue;
        const auto 下界 = 左 < 0 ? 最小 : 域.下界 - 前值;
        const auto 上界 = 右 > 0 ? 最大 : 域.上界 - 前值;
        if (下界 <= 上界) 结果.push_back({下界, 上界});
    }
    return 结果;
}
}
} // namespace 海中鱼巣

#include "../线程/新_任务管理线程类.h"
#include "../领域/结构.因果.h"
namespace 海中鱼巣 {
重构_逆推结果 因果反向查询服务::逆推服务取得(const 重构_完成服务& 源,const 重构_管理承接结果& 范,
    const 重构_结算规则& 规,const 重构_结算数据& 定,const 重构_任务现态& 父) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    return 受理<重构_逆推结果>([&](重构_逆推结果& 回){
        回.步骤=步::核验;
        const auto& D=源.子;
        const auto& 据=规.据;
        const auto& 我=源.原.自我;
        if(!范.承接 || 父.任务!=定.任务 || 父.需求!=D.需求 || 父.表达需求!=码{} ||
           D.需求!=定.完成服务 || D.目标!=定.自我 || D.活动!=1 || !D.规则.精确相等 ||
           源.父!=定.服务根 || 源.服务特征!=定.服务特征 || D.规则.固定.输入.身份.编码!=据.服务值 ||
           我.身份.编码!=定.自我 || 我.所属!=定.场景 || 我.专属.编码!=据.自我 ||
           据.服务值!=定.服务类型 || 据.集合!=范.集合类型 || 据.治理!=定.治理定义 ||
           范.集合持有者!=定.自我 || 范.服务集合特征!=定.服务集合 || 范.当前快照==码{} ||
           范.固定状态==码{} || 规.定义==码{} || 规.版本==码{} || 据.任务==码{} || 据.动作==码{}){
            回.状态=判::前提变化;return;
        }
        // 原被动规则的任务角色仅在真实成员存在时绑定。条件位置按正式定义取得。
        码 条件{};
        for(std::size_t i=0;i<据.条件.size();++i){
            const auto& 项=据.条件[i];
            if(规.条件[i]==码{}){回.状态=判::材料缺失;return;}
            if(项.种类!=static_cast<std::int64_t>(新先天因果条件种类::集合包含角色))continue;
            if(条件!=码{} || 项.角色!=std::vector<std::int64_t>{0,1} ||
               项.参数!=std::vector<码>{据.集合,据.任务}){回.状态=判::引用冲突;return;}
            条件=规.条件[i];
        }
        if(条件==码{}){回.状态=判::材料缺失;return;}
        if(!D.规则.参照.值 || D.规则.参照.区间){回.状态=判::损坏;return;}
        const auto A=*D.规则.参照.值;
        if(A==源.当前){回.状态=判::未找到;return;}
        const auto 需要=逆算加数区间({{A,A}},源.当前);
        if(需要.empty()){回.状态=判::未找到;return;}
        std::map<码,const 重构_任务现态*> 已核;
        for(const auto& 项:范.调度范围)
            if(!已核.emplace(项.任务,&项).second){回.状态=判::重复;return;}
        if(!已核.contains(父.任务) || *已核.at(父.任务)!=父){回.状态=判::前提变化;return;}
        std::vector<重构_任务现态> 待;
        for(auto T:范.当前成员){
            if(!已核.contains(T) || 已核.at(T)->表达需求!=码{} || 已核.at(T)->需求==码{}){
                回.状态=判::引用冲突;return;
            }
            待.push_back(*已核.at(T));
        }
        // 非空候选还要核消费、循环和等待依赖。不能因缺这些材料而改发取得提议。
        if(!待.empty()){回.待核候选=std::move(待);回.状态=判::材料缺失;return;}
        重构_取得提议 提{};
        提.父=父;提.自我=定.自我;提.场景=定.场景;提.服务特征=源.服务特征;
        提.服务目标=D.规则.条件.编码;提.规则=规.定义;提.版本=规.版本;
        提.任务范围=据.任务;提.成员条件=条件;提.集合类型=据.集合;提.集合特征=范.服务集合特征;
        提.快照=范.当前快照;提.固定态=范.固定状态;提.数量根=定.数量变化量;提.正域=定.已新增;
        提.当前=源.当前;提.目标=A;提.需要下界=需要.front().下界;提.需要上界=需要.front().上界;
        回.提议=提;
        回.状态=判::就绪;回.步骤=步::交付;
    });
}
}
