#include "结构.任务.h"

namespace 海中鱼巣 {
using namespace 定键内部;
using 基础数据::稳定码;
答 重构_任务类::核归属布局(const 重构_任务归属布局& 入) noexcept {
    return 受理<答>([&](答& 回) {
        回.步骤 = 步::核验;
        const std::array 身份{入.任务, 入.建立需求, 入.虚拟存在, 入.状态特征};
        if (入.反指任务 == 稳定码{} || 入.状态持有者 == 稳定码{}) { 回.状态 = 判::材料缺失; return; }
        for (const auto& 码 : 身份) if (码 == 稳定码{}) { 回.状态 = 判::材料缺失; return; }
        for (std::size_t i = 1; i < 身份.size(); ++i)
            for (std::size_t j = 0; j < i; ++j)
                if (身份[i] == 身份[j]) { 回.状态 = 判::重复; return; }
        if (入.任务 != 入.反指任务 || 入.虚拟存在 != 入.状态持有者) { 回.状态 = 判::引用冲突; return; }
        回.状态 = 判::就绪;
        回.步骤 = 步::交付;
    });
}
} // namespace 海中鱼巣

#include <algorithm>
namespace 海中鱼巣 {
using namespace 定键内部;
using 基础数据::稳定码;

答 重构_任务类::初始化登记(新_基础数据集& 库, 重构_引导方式 方式) noexcept {
    允许承接_=false;
    return 受理<答>([&](答& 回){
        constexpr std::array 名{类型标记,"HY-Ego/5260/任务集合根类型/v1","HY-Ego/5260/任务集合根/v1",
            "HY-Ego/5260/任务成员字段/v1","HY-Ego/4202/治理任务/v1","HY-Ego/4202/治理虚拟存在字段/v1",
            "HY-Ego/4202/任务状态特征/v1","HY-Ego/7160/任务快照类型/v1","HY-Ego/7160/任务快照成员/v1",
            "HY-Ego/7160/任务快照基数/v1","HY-Ego/7160/任务快照类型根/v1","HY-Ego/5260/贡献权威/接管字段/v1",
            "HY-Ego/5260/贡献权威/目标特征/v1","HY-Ego/5260/贡献权威/接管来源/v1","HY-Ego/5260/贡献权威/新值/v1",
            "HY-Ego/5260/贡献权威/接管类型/v1","HY-Ego/5260/贡献权威/目标任务/v1","HY-Ego/5260/贡献权威/虚拟存在/v1"};
        constexpr std::array<std::size_t,18> 型{0,0,1};
        if(!初始化键(库,方式,名,键_,回,型))return;
        回=登记_.初始化(库,方式,重构_登记种::任务,重构_登记栏::建立需求,核登记,键_[2],键_[3]);
        允许承接_=回.状态==判::就绪 && 方式==重构_引导方式::受控首建;
    });
}

重构_登记结果 重构_任务类::发布(const 重构_登记节点& 项, const 重构_登记所有者* 主) const noexcept {
    return 登记_.办({},&项,主);
}

重构_登记定位结果 重构_任务类::按登记码定位(稳定码 点) const noexcept {
    return 登记_.定位(点,{});
}
重构_登记定位结果 重构_任务类::按建立需求查询(稳定码 据) const noexcept {
    return 登记_.定位({},据);
}
重构_登记结果 重构_任务类::按码读取(稳定码 点, const 重构_登记所有者* 主) const noexcept {
    return 登记_.办(点,nullptr,主);
}

判 重构_任务类::核登记(const 重构_登记节点& 头) {
    using 栏=重构_登记栏;
    using 种=重构_登记种;
    if (!头.核栏({栏::建立需求,栏::出处}) || 头.子项.size()!=1) return 判::材料缺失;
    auto& 虚=头.子项.front();
    if (头.数值 || 虚.类别!=种::任务虚拟存在 || 虚.数值 || !虚.子项.empty() || !虚.引用.empty())
        return 判::输入非法;
    return 判::就绪;
}
} // namespace 海中鱼巣

#include "结构.存在.h"
#include "结构.词条.h"
#include <set>
namespace 海中鱼巣 {
重构_承接核读结果 重构_任务类::按建立需求核承接(稳定码 D,稳定码 场,
    const 重构_组成服务& 服,const 重构_特征值类& 值,const 重构_登记所有者& 主) const noexcept {
    return 受理<重构_承接核读结果>([&](重构_承接核读结果& 回){
        auto 拒=[&](判 原因=判::引用冲突){回.状态=原因;};
        auto* 库=登记_.库_;
        if(!库)return 拒(判::未初始化);
        if(D==稳定码{} || 场==稳定码{} || D==场 || 库!=&服.特征.库_ ||
           库!=&服.状态.库_ || &服.状态.场景_!=&服.场景)return 拒(判::输入非法);
        回.步骤=步::定位;
        基础数据::变化组 组;
        auto 定=登记_.定位({},D,nullptr,&组);
        if(!定.信息){static_cast<答&>(回)=std::move(定);return;}
        if(!定.信息->虚拟存在 || 定.信息->定位引用!=D)return 拒();
        const auto T=定.信息->实体,V=*定.信息->虚拟存在;
        auto 读=登记_.办(T,nullptr,&主,&组);
        if(!读.信息){static_cast<答&>(回)=std::move(static_cast<答&>(读));return;}
        回.步骤=步::核验;
        if(!读.启用或状态特征 || 读.信息->身份!=T || 读.信息->子项.size()!=1 ||
           读.信息->子项.front().身份!=V || 读.信息->引用.at(重构_登记栏::建立需求)!=D)return 拒();
        const auto F=*读.启用或状态特征;
        auto 型=服.类型.取类型(重构_治理类型来源::任务状态,false,&组);
        if(!型.信息){词条内部::交付概念失败(型,回);return;}
        std::vector<重构_值史投影> 史;
        if(!服.特征.核值史组(服.类型,值,std::array{重构_特征身份{F}},史,组,回))return;
        auto& 实=史.at(0);
        if(实.类型根!=型.信息->身份.编码 || 实.当前.持有者!=V || !实.当前.当前值)return 拒();
        重构_承接链 链{};
        链.归属={T,D,V,读.信息->身份,F,实.当前.持有者};
        auto 布=核归属布局(链.归属);
        if(布.状态!=判::就绪)return 拒(布.状态);
        链.出处=读.信息->引用.at(重构_登记栏::出处);
        auto& 状=链.状态.状态组;
        if(!服.状态.取直属状态(F,状,组,回))return;
        if(状.empty())return 拒(判::材料缺失);
        std::sort(状.begin(),状.end(),[](auto& a,auto& b){return a.实例绝对UTC纳秒<b.实例绝对UTC纳秒;});
        std::set<重构_准确值载体> 候;
        for(auto& 项:实.历史)候.insert(项.值);
        std::int64_t 上{};
        for(auto& S:状){
            if(S.特征.编码!=F || S.实例绝对UTC纳秒<=上 || !S.固定值 ||
               !候.contains(*S.固定值) || S.引用计数<=0)return 拒();
            上=S.实例绝对UTC纳秒;
        }
        if(状.back().发生场景!=场 || 状.back().固定值!=实.当前.当前值)return 拒();
        if(!同根复核(*库,组,回))return;
        链.状态.值史=std::move(实);
        回.信息=std::move(链);回.状态=判::已读;回.步骤=步::交付;
    });
}

重构_任务成员结果 重构_任务类::核登记成员(std::span<const 稳定码> 输入) const noexcept {
    return 受理<重构_任务成员结果>([&](重构_任务成员结果& 回){
        if(!登记_.库_){回.状态=判::未初始化;return;}
        std::set<稳定码> 见;
        std::vector<重构_登记定位> 列;
        基础数据::变化组 组;
        回.步骤=步::定位;
        for(auto T:输入){
            if(T==稳定码{}){回.状态=判::输入非法;return;}
            if(!见.insert(T).second){回.状态=判::重复;return;}
            auto 取=登记_.定位(T,{},nullptr,&组);
            if(!取.信息){static_cast<答&>(回)=std::move(取);return;}
            if(!取.信息->虚拟存在 || 取.信息->实体!=T || 取.信息->类别!=重构_登记种::任务){
                回.状态=判::引用冲突;return;
            }
            列.push_back(*取.信息);
        }
        if(!列.empty() && !同根复核(*登记_.库_,组,回))return;
        std::sort(列.begin(),列.end(),[](auto& a,auto& b){return a.实体<b.实体;});
        回.成员=std::move(列);回.状态=判::已读;回.步骤=步::交付;
    });
}
}
