#include "../领域/因果.条件种类.h"
#include "因果.反向查询服务.h"
#include "../核心/治理分段计时.h"
#include "../核心/容错检查.h"
#include <algorithm>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <tuple>

#include "../线程/新_任务管理线程类.h"
#include "../领域/结构.因果.h"
namespace 海中鱼巣 {
namespace {
// 计算数学整数区间[L-V,U-V]与I64的交集。边界截取不是实际入账的饱和运算。
struct 逆算整数区间 final {
    std::int64_t 下界 = 0;
    std::int64_t 上界 = 0;
    friend bool operator==(const 逆算整数区间&,
        const 逆算整数区间&) = default;
};
std::vector<逆算整数区间> 逆算加数区间(
    const std::vector<逆算整数区间>& 目标, std::int64_t 前值) {
    constexpr auto 最小 = (std::numeric_limits<std::int64_t>::min)();
    constexpr auto 最大 = (std::numeric_limits<std::int64_t>::max)();
    const auto 位置 = [&](std::int64_t 值) {
        if (前值 > 0 && 值 < 最小 + 前值) return -1;
        if (前值 < 0 && 值 > 最大 + 前值) return 1;
        return 0;
    };
    std::vector<逆算整数区间> 结果;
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

#include "世界树.变化组合.h"
#include "初始化.本能声明.h"
#include "初始化.目标比较.h"
#include "../启动.新库装配.h"
namespace 海中鱼巣 {
重构_结构回执 因果反向查询服务::核服务路径(const 重构_前驱环境& 环,const 重构_方法登记环境& 法,const 重构_服务筹办目标& 目,
    const 重构_取得工作材料& 材,重构_服务路径& 出,基础数据::变化组* 联) noexcept {
    using namespace 定键内部;
    using 码=基础数据::稳定码;
    using 栏=重构_登记栏;
    return 受理<答>([&](答& 回){
        auto 拒=[&]{回.状态=判::引用冲突;};
        if(目.原!=材.原任务 || 目.原.状态值!=2 || 目.类型!=材.涉及类型 || !材.工作编号 ||
           目.比较==码{} || 目.域==码{} || 目.发生==码{} || 目.对象==码{})return 拒();
        重构_服务路径 路;
        using 态=新需求当前满足状态;
        const auto& 组=环.入.根.组成;
        const std::array 类{重构_概念身份{目.类型}};
        auto 观=组.特征.取受保护标量(组.类型,目.对象,类,联);
        if(观.信息){
            if(观.信息->size()!=1 || 观.信息->front().类型根.编码!=目.类型)return 拒();
            const auto& F=观.信息->front().当前;
            if(F.持有者!=目.对象 || F.特征.编码==码{})return 拒();
            路.实际特征=F.特征.编码;路.所属概念=F.所属特征概念;路.当前=F.当前值;
            if(!路.当前)路.实况=态::当前值不存在;
            else{
                std::int64_t 差{};
                if(!重构_目标比较初始化::核当前差(目,观.信息->front(),差,路.饱和))return 拒();
                路.差=差;
                路.实况=差>0 ? 态::需增加 : 差<0 ? 态::需减少 : 态::已满足;
            }
        }else if(观.状态==判::未找到 && 观.未持有 && 观.未持有->编码==目.类型){
            路.实况=态::目标特征尚未形成;
        }else{回=std::move(static_cast<答&>(观));return;}
        if(路.实况==态::已满足){
            出=std::move(路);回.状态=判::已读;回.步骤=步::交付;return;
        }
        // 以原条件的正式 FT 为查找键。只共用类型级查找结果，不共用角色、判定或成立性。
        using 路径=重构_服务路径;
        std::vector<码> 待查;
        auto 展开=[&](码 所求,const 重构_登记节点& 头,const 重构_登记节点& 条,
                    const 重构_登记节点& 项,std::vector<路径::来源边>& 列){
            const auto& 位=头.子项.front().子项;
            const auto& 果=条.子项.back();
            路径::来源边 边{所求,头.身份,条.身份,果.身份,项.身份};
            // 零前置只证明该 C 中没有条件项，仍需作用范围、共同约束及实参。
            if(条.子项.size()==1)列.push_back(边);
            for(size_t j=0;j+1<条.子项.size();++j){
                const auto& 必=条.子项[j];
                if(!必.数值 || *必.数值<=0 || std::uint64_t(*必.数值)>位.size())return false;
                auto 取=[&](栏 k){auto i=必.引用.find(k);return i==必.引用.end() ? 码{} : i->second;};
                边.必要项=必.身份;边.规格=位.at(size_t(*必.数值)-1).身份;
                边.定义=取(栏::条件定义);边.类型=取(栏::特征类型);边.值域=取(栏::值域);
                if(边.定义==码{} || 边.规格==码{})return false;
                列.push_back(边);
                // 回到根或已展开类型时保留原边，绝不因重复命中而推定满足或再次入队。
                if(边.类型!=码{} && 边.类型!=目.类型 && 路.条件来源.try_emplace(边.类型).second)
                    待查.push_back(边.类型);
            }
            return true;
        };
        for(const auto& 方:材.全部){
            const auto& 头=方.实树;
            const auto M=头.身份;
            if(M==码{} || 头.子项.size()!=方.分支.size()+1)return 拒();
            // R107/R110：先排除仅在参数或条件出现的 FT。可能结果也不能代替实际结果配对。
            bool 涉果=头.引用.at(栏::登记结果)==目.类型 ||
                std::find(方.可能结果.begin(),方.可能结果.end(),目.类型)!=方.可能结果.end() ||
                std::find(方.登记改变.begin(),方.登记改变.end(),目.类型)!=方.登记改变.end();
            for(size_t i=1;i<头.子项.size();++i){
                const auto& 条=头.子项[i];
                if(条.子项.empty())return 拒();
                for(const auto& 项:条.子项.back().子项)
                    if(项.引用.at(栏::特征类型)==目.类型)涉果=true;
            }
            if(!涉果){if(方.索引命中)路.仅涉及.push_back(M);continue;}
            if(!方.当前[0]){路.启用未知.push_back(M);continue;}
            if(方.当前[0]==重构_准确值载体{std::int64_t{0}}){路.停用.push_back(M);continue;}
            if(方.当前[0]!=重构_准确值载体{std::int64_t{1}})return 拒();
            if(方.分支.empty()){路.缺配对.push_back(M);continue;}
            const auto 原数=路.待联核.size();
            // 规格涉及、登记改变和动作结果分开。未绑定的作用对象、域交集与条件交由后继联核。
            for(size_t i=0;i<方.分支.size();++i){
                const auto& 支=方.分支[i];
                const auto& 条=头.子项.at(i+1);
                if(条.身份!=支.条件 || 条.子项.empty())return 拒();
                const auto& 果=条.子项.back();
                if(果.身份!=支.结果 || 果.子项.size()!=支.结果规格.size())return 拒();
                for(size_t j=0;j<果.子项.size();++j){
                    const auto& 项=果.子项[j];
                    if(项.引用.at(栏::特征类型)!=目.类型)continue;
                    if(!展开(目.类型,头,条,项,路.直接条件))return 拒();
                    const auto& 位=支.结果规格[j];
                    auto 域=项.引用.find(栏::值域);
                    路.待联核.push_back({M,条.身份,果.身份,项.身份,位.value_or(码{}),
                        项.引用.at(栏::判定定义),域==项.引用.end() ? 码{} : 域->second});
                }
            }
            if(原数==路.待联核.size())路.缺配对.push_back(M);
        }
        // 加法先天规则仅针对正式自我服务值。角色关系型前驱不由数值目标反推。
        路.待核加法=目.类型==环.定位.服务类型 && 目.对象==环.定位.自我;
        std::vector<重构_单角色因果> 候;
        回=重构_世界树变化组合::反查经验结果(环.因,环.入.根.组成.场景,环.加工,目.类型,候);
        if(回.状态!=判::已读)return;
        for(const auto& 经验:候)
            路.未定经验.push_back({经验.身份.编码,经验.角色.编码,经验.条件.编码,经验.结果.编码});
        // 5260 §5.2。先取完整结果再沿每个必要条件查前驱。这里没有取得实际对象绑定，
        // 不向不明主体借用目标 F，也不把任何一条经验当作已接纳的触发。
        for(size_t k=0;k<待查.size();++k){
            const auto FT=待查[k];
            auto& 域=路.条件来源.at(FT);
            auto 取=重构_本能声明初始化::独读涉及方法(法,环.入.需求,环.入.根,环.入.配置,FT,true);
            if(!取.全部){回=std::move(static_cast<答&>(取));return;}
            for(const auto& 方:*取.全部){
                const auto& 头=方.实树;
                if(头.子项.empty())return 拒();
                bool 可能=头.引用.at(栏::登记结果)==FT ||
                    std::find(方.可能结果.begin(),方.可能结果.end(),FT)!=方.可能结果.end() ||
                    std::find(方.登记改变.begin(),方.登记改变.end(),FT)!=方.登记改变.end();
                const auto& 值=方.当前[0];
                if(值 && *值!=重构_准确值载体{std::int64_t{0}} && *值!=重构_准确值载体{std::int64_t{1}})return 拒();
                auto 起=域.分支.size();
                for(size_t i=1;i<头.子项.size();++i){
                    const auto& 条=头.子项[i];
                    if(条.子项.empty())return 拒();
                    for(const auto& 项:条.子项.back().子项){
                        if(项.引用.at(栏::特征类型)!=FT)continue;
                        可能=true;
                        if(值 && std::get<std::int64_t>(*值)==1 && !展开(FT,头,条,项,域.分支))return 拒();
                    }
                }
                if(!可能)continue;
                if(!值)域.启用未知.push_back(头.身份);
                else if(std::get<std::int64_t>(*值)==0)域.停用.push_back(头.身份);
                else if(域.分支.size()==起)域.缺配对.push_back(头.身份);
            }
            候.clear();
            回=重构_世界树变化组合::反查经验结果(环.因,组.场景,环.加工,FT,候);
            if(回.状态!=判::已读)return;
            for(const auto& 经验:候)
                域.未定经验.push_back({经验.身份.编码,经验.角色.编码,经验.条件.编码,经验.结果.编码});
        }
        出=std::move(路);
    });
}
}
