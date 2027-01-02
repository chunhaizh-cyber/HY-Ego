#include "因果.任务筹办服务.h"
#include "../核心/治理分段计时.h"
#include "../领域/新_方法类.h"
#include "../领域/新_本能函数管理类.h"
#include "../领域/新_任务类.h"
#include "../领域/概念_动态类.h"
#include "../核心/容错检查.h"
#include <algorithm>
#include <sstream>
#include <limits>
#include <map>
#include <memory>
#include <set>
#include <stdexcept>
#ifdef HY_EGO_DEBUG_LOG_SIMULATION_PROGRESS
#include "../核心/日志系统.h"
#include <string>
#endif

namespace 海中鱼巣 {
void 因果任务筹办服务::登记先天促进知识(const std::string& 文本) {
    if (!促进前驱_.empty()) throw std::logic_error("duplicate facilitation installation");
    decltype(促进前驱_) 新表;
    const std::set<std::string> 手段{"表达.发起","表达.维持","表达.结束","表达.认知","询问.需求"};
    const std::set<std::string> 可读{"未登记","已登记","来话.发起","来话.维持","来话.结束","认知.理解","认知.未理解","认知.未知名称","同窗"};
    std::istringstream 行流(文本);
    for (std::string 行; std::getline(行流,行);) {
        std::istringstream 行内(行);
        std::string 标记,结果; 促进边 边;
        if (!(行内>>标记) || 标记!="促进") continue;
        if (!(行内>>边.前提>>结果) || 手段.contains(结果))
            throw std::logic_error("invalid facilitation endpoint");
        for (std::string 项;行内>>项;)
            if (!可读.contains(项) || !边.条件.insert(项).second)
                throw std::logic_error("invalid facilitation condition");
        auto& 组=新表[结果];
        for (const auto& 已有:组)
            if (已有.前提==边.前提 && 已有.条件==边.条件)
                throw std::logic_error("duplicate facilitation rule");
        组.push_back(std::move(边));
    }
    std::set<std::string> 已核,途中;
    const auto 查=[&](auto&& 递归,const std::string& 点)->void {
        if (手段.contains(点) || 已核.contains(点)) return;
        if (!新表.contains(点) || !途中.insert(点).second)
            throw std::logic_error("unresolved or cyclic facilitation");
        for (const auto& 边:新表.at(点)) 递归(递归,边.前提);
        途中.erase(点); 已核.insert(点);
    };
    for (const auto& 组:新表) 查(查,组.first);
    促进前驱_.swap(新表);
}

std::vector<新促进路径> 因果任务筹办服务::反查促进路径(const std::string& 目标) const {
    std::vector<新促进路径> 结果;
    if (!促进前驱_.contains(目标)) return 结果;
    const auto 查=[&](auto&& 递归,新促进路径 路)->void {
        const auto i=促进前驱_.find(路.逆向链.back());
        if (i==促进前驱_.end()) {结果.push_back(std::move(路));return;}
        for (const auto& 边:i->second) {
            auto 分支=路;
            分支.逆向链.push_back(边.前提);
            分支.必需读据.insert(边.条件.begin(),边.条件.end());
            递归(递归,std::move(分支));
        }
    };
    查(查,新促进路径{{目标},{}});
    return 结果;
}

void 因果任务筹办服务::组织组合候选(新因果筹办读回& r,const std::vector<新因果发生时序>& witnesses) {
    const auto 有效=[](稳定编码 x){return x.值!=0;};
    using K=新因果能力缺口种类;
    using Route=反向因果筹办去向;
    using Branch=反向因果图分支;
    const auto& g=r.通用反查图;
    r.组合候选组.clear();
    if (r.状态!=新因果筹办读取状态::已逆推 || g.材料已变化 || g.覆盖==反向因果覆盖::能力未支持) return;
    std::map<std::size_t,std::vector<const Branch*>> byEnd;
    std::map<std::size_t,const Branch*> ids;
    for (const auto& b:g.分支组) {
        if (!ids.emplace(b.编号,&b).second) throw std::logic_error("duplicate causal branch");
        byEnd[b.结果节点].push_back(&b);
    }
    const auto node=[&](std::size_t i)->const 反向因果图节点& {
        const auto& n=g.节点组.at(i-1);
        if(n.编号!=i) throw std::logic_error("invalid causal node");
        return n;
    };
    for (const auto& root:r.变化候选组) {
        const auto& first=*ids.at(root.图分支编号);
        if (first.结果节点!=g.目标节点 || first.因果节点!=root.概念因果 || first.来源分支!=root.分支)
            throw std::logic_error("wrong causal route root");
        新因果组合路径 path;
        path.目标分支=first.编号;
        bool complete=true;
        auto gap=[&](const Branch& b,K k) {
            complete=false;
            if (std::ranges::any_of(r.能力缺口组,[&](const auto& x){return x.种类==k && x.图分支编号==b.编号;})) return;
            新因果能力缺口 x;
            x.种类=k; x.图分支编号=b.编号; x.因果节点=b.因果节点; x.图节点编号=b.结果节点;
            r.能力缺口组.push_back(x);
        };
        // 以显式栈按依赖后序组织，复用共同前提。不同支路没有先后依据时不强排。
        std::map<std::size_t,int> marks;
        std::map<std::size_t,std::set<std::size_t>> predecessors;
        std::vector<std::pair<const Branch*,bool>> pending{{&first,false}};
        while (!pending.empty()) {
            const auto [b,leaving]=pending.back(); pending.pop_back();
            auto& state=marks[b->编号];
            if (leaving) { state=2; path.核验分支组.push_back(b->编号); continue; }
            if (state==2) continue;
            if (state==1) {gap(*b,K::组合依赖环);continue;}
            state=1;
            pending.emplace_back(b,true);
            if (b->筹办去向==Route::动作未知 || b->筹办去向==Route::动作触发方式尚未确定) {
                if (b->筹办去向 == Route::动作未知) gap(*b, K::未知动作);
                else gap(*b, K::触发方式未确定);
                gap(*b,K::变化作用次序待证);
                continue;
            }
            const bool active=b->筹办去向==Route::追溯方法及条件;
            if (b->动作触发方式!=(active?新因果动作触发方式::主动调用:新因果动作触发方式::被动触发)
                || b->因果类型!=新因果类型::已知动作) {gap(*b,K::组合来源待核);continue;}
            std::size_t actions=0;
            for (auto id:b->全部前提节点) {
                const auto& n=node(id);
                if (n.角色尚未实际绑定 || n.未解释原因==反向因果未解释原因::未绑定递归角色边界) {
                    gap(*b,K::未绑定参与者); continue;
                }
                if (n.类型==反向因果端类型::动作) {
                    if (n.动作概念节点 && n.参与者 && std::ranges::any_of(b->角色映射,
                        [&](const auto& role){return role.参与者==*n.参与者;})) ++actions;
                    continue;
                }
                if (n.起点已覆盖 || n.类型!=反向因果端类型::状态 || !byEnd.contains(id)) {
                    path.外部前提组.push_back(id); continue;
                }
                const auto& options=byEnd.at(id);
                if (options.size()!=1) {gap(*b,K::组合分支待选择);continue;}
                predecessors[b->编号].insert(options.front()->编号);
                pending.emplace_back(options.front(),false);
            }
            if (actions!=1) gap(*b,K::组合来源待核);
        }
        if (!complete) continue;
        std::optional<std::size_t> prev;
        // 各段按同一状态身份与强时间连接。保留所有可能的尾端，不能局部选最早一例后丢弃可延伸路径。
        struct 见证 { const 新因果发生时序* 当前; std::size_t 前序; };
        std::vector<见证> chains;
        std::map<稳定编码,std::size_t> tails;
        for (const auto id:path.核验分支组) {
            const auto& b=*ids.at(id);
            if (prev && !predecessors[id].contains(*prev)) {gap(b,K::变化作用次序待证);break;}
            const bool active=b.筹办去向==Route::追溯方法及条件;
            稳定编码 source{};
            if (active) {
                const auto it=std::ranges::find(r.主动方法参考组,id,&新因果主动方法参考::图分支编号);
                if (it==r.主动方法参考组.end() || it->实现组.empty()) {gap(b,K::主动动作无对应方法);break;}
                if (it->实现组.size()!=1) {gap(b,K::组合方法待选择);break;}
                const auto& impl=it->实现组.front();
                source=it->来源具体因果;
                if (it->因果节点!=b.因果节点 || it->角色绑定组!=b.角色映射 || !有效(source)
                    || !有效(impl.方法) || !有效(impl.配对) || !有效(impl.结果)
                    || std::ranges::find(it->正式方法节点组,impl.方法)==it->正式方法节点组.end()
                    || !std::ranges::any_of(b.全部前提节点,[&](auto x){return node(x).类型==反向因果端类型::动作
                        && node(x).动作概念节点==it->动作概念节点;})) {gap(b,K::组合来源待核);break;}
            }
            std::map<稳定编码,std::size_t> next;
            for (const auto& w:witnesses) {
                if (w.图分支编号!=id || !有效(w.来源具体因果) || (active && w.来源具体因果!=source)
                    || (id==first.编号 && w.来源具体因果!=root.来源具体因果)
                    || (!b.概念因果 && w.来源具体因果!=b.因果节点)
                    || !有效(w.结果动态) || !有效(w.前状态) || !有效(w.后状态) || w.前状态==w.后状态
                    || w.开始纳秒>=w.结束纳秒 || (active && !有效(w.动作动态))
                    || (有效(w.动作动态) && (w.开始纳秒>w.动作纳秒 || w.动作纳秒>w.结束纳秒))) continue;
                std::size_t parent=0;
                if (prev) {
                    auto pos=tails.find(w.前状态);
                    if (pos==tails.end()) continue;
                    parent=pos->second;
                    const auto& before=*chains.at(parent-1).当前;
                    if (before.结束纳秒!=w.开始纳秒 || before.结果动态==w.结果动态 ||
                        (有效(w.动作动态) && 有效(before.动作动态) &&
                        (before.动作动态==w.动作动态 || before.动作纳秒>=w.动作纳秒))) continue;
                }
                // 对同一尾状态保留末次动作较早者，给后继留下完整的可衔接范围。
                const auto old=next.find(w.后状态);
                if (old!=next.end() && chains[old->second-1].当前->动作纳秒<=w.动作纳秒) continue;
                chains.push_back({&w,parent});
                next[w.后状态]=chains.size();
            }
            if (next.empty()) {gap(b,K::变化作用次序待证);break;}
            tails=std::move(next);
            prev=id;
            if (active) {
                const auto& ref=*std::ranges::find(r.主动方法参考组,id,&新因果主动方法参考::图分支编号);
                path.主动步骤组.push_back({id,ref.实现组.front(),path.核验依据组.size()+1});
            }
            path.核验依据组.emplace_back();
        }
        if (!complete || path.主动步骤组.empty()) continue;
        auto tail=tails.begin()->second;
        for (auto i=path.核验依据组.size();i>0;--i) {
            const auto& step=chains.at(tail-1);
            path.核验依据组[i-1]=*step.当前;
            tail=step.前序;
        }
        auto& needs=path.外部前提组;
        std::sort(needs.begin(),needs.end());
        needs.erase(std::unique(needs.begin(),needs.end()),needs.end());
        r.组合候选组.push_back(std::move(path));
    }
}
} // namespace 海中鱼巣

#include "../领域/结构.因果.h"
namespace 海中鱼巣 {
重构_结构回执 因果任务筹办服务::读取来源链据(const 重构_来源规则族& 族,重构_来源链据& 出) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    using 签=std::vector<std::int64_t>;
    using 类=新来源前驱条件种类;
    出={};
    return 受理<答>([&](答& 回){
        auto 取=[&](类 k,const 签& 角色,码& 关系,码& 参数){
            const auto i=static_cast<std::size_t>(k)-1;
            const auto& p=族.据.参数签名.at(i);
            if(族.据.角色签名.at(i)!=角色 || p.size()!=1 || p[0]<=0 ||
                static_cast<std::size_t>(p[0])>族.据.配置.size())return false;
            关系=族.关系.at(i);
            参数=族.据.配置.at(static_cast<std::size_t>(p[0]-1));
            return 关系!=码{} && 参数!=码{};
        };
        重构_来源链据 实{};
        if(族.元数据==码{} || !取(类::主体需求引用,{2,5},实.主体需求关系,实.对象需求类型) ||
           !取(类::投影源条目对应,{6,7},实.投影关系,实.服务集合类型) ||
           实.主体需求关系==实.投影关系 || 实.服务集合类型==实.对象需求类型){回.状态=判::引用冲突;return;}
        for(std::size_t i=0;i<4;++i){
            if(族.规则[i]==码{} || 族.条件[i][1].size()!=1 ||
               族.据.分支[i].引入.size()!=1-i%2){回.状态=判::损坏;return;}
            实.规则[i]=族.规则[i];
        }
        // 只取得链条件定义。M/U/K 未由原所有者核交时无行动请求、采用或投影来源。
        出=实;回.状态=判::已读;
    });
}
}
