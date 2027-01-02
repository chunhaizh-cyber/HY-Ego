#include "学习.需求治理.h"
#include "结构键.绑定.h"
#include "../核心/容错检查.h"
#include "../核心/日志系统.h"
#include <algorithm>
#include <new>

#include "../业务/初始化.重构双根.h"
#include "../装配.应用配置.h"
#include "结构.不可变材料.h"
#include <set>
namespace 海中鱼巣 {
重构_结构回执 新_学习类::核交学习全集(新_基础数据集& 库,重构_需求类& 需求,const 重构_双根服务& 根,
    const 普通应用配置& 配,bool 建,重构_学习恢复据& 出,重构_双根& 双) noexcept {
    using namespace 定键内部;
    using namespace 基础数据;
    using 码=基础数据::稳定码;
    using 数组=std::vector<std::uint64_t>;
    constexpr std::int64_t 所属=学习治理内部::所属角色,直属=0x4C510002,子项=0x4C510003;
    return 受理<答>([&](答& 回){
        if(配.学习初始权重<0){回.状态=判::输入非法;return;}
        constexpr std::array 名{"HY-Ego/5170/学习节点类型键/v1","HY-Ego/5170/学习队列类型/v1",
            "HY-Ego/5170/记录/登记属队列/v1","HY-Ego/5170/记录/学习权重/v1","HY-Ego/5170/记录/号界/v1",
            "HY-Ego/5170/记录/记录属队列/v1","HY-Ego/5170/需求/需求类型/v1","HY-Ego/5170/需求/记录号/v1",
            "HY-Ego/5170/需求/目标信息/v1","HY-Ego/5170/需求/目标类型/v1","HY-Ego/5170/需求/活动/v1",
            "HY-Ego/5170/需求/权重/v1","HY-Ego/5170/需求/参照/v1","HY-Ego/5170/需求/比较/v1"};
        std::array<码,名.size()> K{};
        if(!初始化键(库,建 ? 重构_引导方式::受控首建 : 重构_引导方式::原库重开,名,K,回))return;
        码 新队{},新登记{};
        for(;;){
            变化组 组;
            auto 核=重构_双根初始化::联读(需求,根,配,组);
            if(!核.信息){回=std::move(核);return;}
            const auto E=核.信息->自我.身份.编码;
            auto 坏=[&](){回.状态=判::损坏;};
            if(E==码{} || 核.信息->根[0].目标!=E || 核.信息->根[1].目标!=E)return 坏();
            读取请求 求{{读取项{邻接项{E,方向::出向,边类::父子,所属}}}};
            for(auto 文:名)求.项.push_back(标记项(文));
            读取结果 读;
            if(!取保护(库,求,读,组,回))return;
            for(std::size_t i=0;i<K.size();++i)if(!正确标记(读.逐项.at(i+1),名[i],K[i],回))return;
            const auto& 行=读.逐项.at(0);
            if(行.empty()){
                if(!建 || 新队!=码{}){回.状态=判::材料缺失;return;}
                if(!准备发表(组,回))return;
                if(!组.项.empty()){回.状态=判::内部不一致;return;}
                const 本片位置 Q{0},R{2};
                组.项.emplace_back(变化项{新节点{端点{E},所属}});
                组.项.emplace_back(变化项{新字段{Q,K[0],端点{K[1]}}});
                组.项.emplace_back(变化项{新节点{}});
                组.项.emplace_back(变化项{新字段{R,K[2],端点{Q}}});
                组.项.emplace_back(变化项{新字段{R,K[3],直接值{配.学习初始权重}}});
                组.项.emplace_back(变化项{新字段{R,K[4],直接值{数组{0}}}});
                auto 数=组.项.size();
                if(!核发表(库.发布({std::move(组)}),数,回))return;
                新队=回.发表->映射.at(0).编码;新登记=回.发表->映射.at(2).编码;
                continue; // 仅核本组已发表身份。查无、未定或并发失败不重放。
            }
            auto* 边=条文内部::取边(行,回);
            if(!边)return;
            const auto Q=边->目标;
            if(边->源!=E || 边->角色!=所属 || Q==码{} || Q==E || (新队!=码{} && 新队!=Q))return 坏();
            读取结果 图;
            求.项={读取项{邻接项{Q,方向::入向,边类::父子}},读取项{宿主字段项{Q,K[0]}},
                读取项{目标引用项{Q,K[2]}},读取项{目标引用项{Q,K[5]}},读取项{邻接项{Q,方向::出向,边类::父子}}};
            if(!取保护(库,求,图,组,回))return;
            auto* 入=条文内部::取边(图.逐项.at(0),回);
            if(!入 || !核引用(图.逐项.at(1),Q,K[0],K[1],回))return;
            if(*入!=*边 || 图.逐项.at(2).size()!=1)return 坏();
            auto 反读=[&](const 命中& 项,码 键){
                auto* 字=项.全项 ? std::get_if<字段关系>(&*项.全项) : nullptr;
                return 字 && 字->键==键 && 字->内容==字段内容{Q} && 字->编码==项.编码 ? 字->宿主 : 码{};
            };
            const auto R=反读(图.逐项.at(2).front(),K[2]);
            if(R==码{} || R==Q || R==E || (新登记!=码{} && 新登记!=R))return 坏();
            读取结果 记;
            求.项={读取项{宿主字段项{R,K[3]}},读取项{宿主字段项{R,K[4]}}};
            if(!取保护(库,求,记,组,回))return;
            auto* 权=条文内部::取值(记.逐项.at(0),R,K[3],回);
            auto* 界=条文内部::取值(记.逐项.at(1),R,K[4],回);
            if(!权 || !界)return;
            auto* 号=std::get_if<数组>(界);
            if(!号 || 号->size()!=1 || *权!=直接值{配.学习初始权重})return 坏();
            重构_学习恢复据 实{E,Q,R,配.学习初始权重,号->front()};
            std::set<码> 见{E,Q,R};
            for(const auto& 项:图.逐项.at(3)){
                const auto 点=反读(项,K[5]);
                if(点==码{} || !见.insert(点).second)return 坏();
                实.记录.push_back(点);
            }
            if(实.记录.size()>实.号界)return 坏();
            auto 收=[&](码 父,std::int64_t 角色,const std::vector<命中>& 子){
                for(const auto& 项:子){
                    auto* 线=项.全项 ? std::get_if<外部关系>(&*项.全项) : nullptr;
                    if(!线 || 线->源!=父 || 线->角色!=角色 || 线->编码!=项.编码 ||
                       线->目标==码{} || !见.insert(线->目标).second)return false;
                    实.需求.push_back(线->目标);
                }
                return true;
            };
            if(!收(Q,直属,图.逐项.at(4)))return 坏();
            for(std::size_t i=0;i<实.需求.size();++i){
                const auto D=实.需求[i];
                读取结果 据;
                求.项={读取项{邻接项{D,方向::入向,边类::父子}},读取项{邻接项{D,方向::出向,边类::父子,子项}}};
                for(auto j:{0,7,8,9,10,11,12,13})求.项.push_back(读取项{宿主字段项{D,K[j]}});
                if(!取保护(库,求,据,组,回))return;
                auto* 上=条文内部::取边(据.逐项.at(0),回);
                if(!上 || !核引用(据.逐项.at(2),D,K[0],K[6],回))return;
                if(上->目标!=D || !收(D,子项,据.逐项.at(1)))return 坏();
                auto* 材=条文内部::取值(据.逐项.at(3),D,K[7],回);
                if(!材)return;
                auto* 号组=std::get_if<数组>(材);
                if(!号组 || 号组->size()!=1 || !号组->front() || 号组->front()>实.号界)return 坏();
                for(auto [位,键]:{std::pair{4,8},{5,9},{8,12},{9,13}}){
                    auto* 字=单字段(据.逐项.at(位),D,K[键],回);
                    if(!字)return;
                    auto* 指=std::get_if<码>(&字->内容);
                    if(!指 || *指==码{})return 坏();
                }
                for(auto 位:{6,7}){
                    auto* 值=条文内部::取值(据.逐项.at(位),D,K[位+4],回);
                    if(!值)return;
                    auto* 量=std::get_if<std::int64_t>(值);
                    if(!量 || *量<0)return 坏();
                }
            }
            if(!同根复核(库,组,回))return;
            出=std::move(实);双=std::move(*核.信息);
            回.状态=判::已读;回.步骤=步::交付;return;
        }
    });
}
}
