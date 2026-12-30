#include "结构.消息快照.h"
#include "结构.概念.h"
#include "结构.特征概念.h"
#include "结构.不可变材料.h"
#include "结构.词条.h"
#include <algorithm>
#include <set>

namespace 海中鱼巣 {
using namespace 基础数据;
using namespace 定键内部;
namespace {
using 源类 = 重构_非标量来源;
constexpr std::array 消息标记{
    "HY-Ego/7160/消息快照/v1", "HY-Ego/7160/空消息快照所属类型/v1",
    "HY-Ego/7160/非空消息快照所属类型/v1", "HY-Ego/7160/消息快照基数/v1",
    "HY-Ego/7160/消息历史成员/v1", "HY-Ego/7160/消息队列槽成员/v1"
};
const 字段关系* 引用行(const 命中& 行,稳定码 键) {
    auto* 字=行.全项 ? std::get_if<字段关系>(&*行.全项) : nullptr;
    if(!字 || 字->编码!=行.编码 || 字->键!=键 || 字->宿主==稳定码{})return nullptr;
    auto* 引=std::get_if<稳定码>(&字->内容);
    return 引 && *引!=稳定码{} ? 字 : nullptr;
}
}
答 重构_特征概念类::初始化消息快照(重构_引导方式 方式) noexcept {
    消息就绪_=false;
    return 受理<答>([&](答& 回){
        if(!就绪_ || !所属_.就绪_){回.状态=判::未初始化;return;}
        if(方式!=(允许建立_ ? 重构_引导方式::受控首建 : 重构_引导方式::原库重开)){
            回.状态=判::输入非法;return;
        }
        消息就绪_=初始化键(所属_.库_,方式,消息标记,消息键_,回);
    });
}

重构_消息快照结果 重构_特征概念类::办消息快照(源类 类,稳定码 点,bool 定空,bool 建,变化组* 联) const noexcept {
    return 受理<重构_消息快照结果>([&](重构_消息快照结果& 回){
        auto 拒=[&](判 原因=判::损坏){回.状态=原因;};
        if(!消息就绪_ || !就绪_){拒(判::未初始化);return;}
        const bool 队=类==源类::输出队列;
        if(!队 && 类!=源类::接收消息 && 类!=源类::发送消息){拒(判::非本类);return;}
        if(定空!=(点==稳定码{}) || (建 && (!定空 || 联))){拒(判::输入非法);return;}
        if(建 && !允许建立_){拒(判::范围未开放);return;}
        变化组 局;
        auto& 组=联 ? *联 : 局;
        auto& 库=所属_.库_;
        auto& 键=消息键_;
        回.步骤=步::定位;
        auto 型=取非标量(类,false,&组);
        if(!型.信息){词条内部::交付概念失败(型,回);return;}
        const auto FT=型.信息->身份.编码;
        auto 类键=所属_.键_[0];
        读取请求 求;
        for(auto 标:消息标记)求.项.emplace_back(标记项(标));
        读取结果 读;
        if(!取保护(库,求,读,组,回))return;
        for(std::size_t i=0;i<键.size();++i)
            if(!正确标记(读.逐项.at(i),消息标记[i],键[i],回))return;
        if(定空){
            求.项={读取项{目标引用项{FT,键[1]}}};
            if(!取保护(库,求,读,组,回))return;
            const auto& 行=读.逐项.at(0);
            if(行.empty()){
                if(!建){拒(判::未找到);return;}
                std::get<集合要求>(组.前提.back()).最终唯一=true;
                const 本片位置 槽{0};
                组.项.emplace_back(变化项{新节点{}});
                组.项.emplace_back(变化项{新字段{槽,类键,端点{键[0]}}});
                组.项.emplace_back(变化项{新字段{槽,键[1],端点{FT}}});
                组.项.emplace_back(变化项{新字段{槽,键[3],直接值{std::int64_t{0}}}});
                回.步骤=步::发布;
                if(!核发表(库.发布({std::move(组)}),4,回))return;
                auto 后=定位空消息快照(类);
                回.底座=std::move(后.底座);
                if(!后.信息){失败(回,后.状态);return;}
                if(后.信息->身份!=回.发表->映射.at(0).编码 || 后.信息->类型!=FT){失败(回,判::损坏);return;}
                回.信息=std::move(后.信息);回.状态=判::新建;回.步骤=步::交付;return;
            }
            if(行.size()!=1){拒(判::重复);return;}
            auto* 字=引用行(行.front(),键[1]);
            if(!字 || 字->内容!=字段内容{FT}){拒();return;}
            点=字->宿主;
        }
        回.步骤=步::核验;
        求.项={读取项{宿主字段项{点,类键}}};
        for(std::size_t i=1;i<键.size();++i)求.项.emplace_back(读取项{宿主字段项{点,键[i]}});
        求.项.emplace_back(读取项{邻接项{点,方向::出向,边类::父子}});
        求.项.emplace_back(读取项{邻接项{点,方向::入向,边类::父子}});
        if(!取保护(库,求,读,组,回))return;
        auto& 行=读.逐项;
        if(行.at(0).empty()){
            读取结果 节;
            求.项={读取项{按码项{种类::节点,点}}};
            if(!取(库,求,节,回))return;
            拒(节.逐项.at(0).empty() ? 判::未找到 : 判::非本类);return;
        }
        if(!核引用(行[0],点,类键,键[0],回))return;
        const bool 空=!行.at(1).empty();
        if(空==!行[2].empty() || (定空 && !空) || !行[5].empty() || !行.at(7).empty()){拒();return;}
        auto 位=空 ? 1u : 2u;
        auto* 属=行[位].size()==1 ? 引用行(行[位].front(),键[位]) : nullptr;
        if(!属 || 属->宿主!=点){拒();return;}
        if(属->内容!=字段内容{FT}){拒(判::引用冲突);return;}
        auto* 数值=条文内部::取值(行[3],点,键[3],回);
        if(!数值)return;
        auto* 数=std::get_if<std::int64_t>(数值);
        auto N=队 ? 行[6].size() : 行[4].size();
        if(!数 || *数<0 || std::uint64_t(*数)!=N || 空!=(N==0) || !(队 ? 行[4] : 行[6]).empty()){拒();return;}
        重构_消息快照 实{点,FT,{}};
        std::set<稳定码> 唯一;
        if(队 && N){
            读取请求 槽求;
            std::vector<稳定码> 槽(N);
            for(auto& 命:行[6]){
                auto* 边=命.全项 ? std::get_if<外部关系>(&*命.全项) : nullptr;
                if(!边 || 边->编码!=命.编码 || 边->源!=点 || 边->类型!=边类::父子 ||
                    边->目标==稳定码{} || 边->角色<=0 || 边->角色>*数 || 槽[边->角色-1]!=稳定码{}){拒();return;}
                槽[边->角色-1]=边->目标;
            }
            for(auto 子:槽){
                槽求.项.emplace_back(读取项{邻接项{子,方向::入向,边类::父子}});
                槽求.项.emplace_back(读取项{宿主字段项{子,键[5]}});
            }
            读取结果 槽读;
            if(!取保护(库,槽求,槽读,组,回))return;
            for(std::size_t i=0;i<N;++i){
                auto* 边=条文内部::取边(槽读.逐项.at(2*i),回);
                if(!边)return;
                auto& 字组=槽读.逐项.at(2*i+1);
                auto* 字=字组.size()==1 ? 引用行(字组.front(),键[5]) : nullptr;
                if(边->源!=点 || 边->目标!=槽[i] || 边->角色!=std::int64_t(i+1) || !字 || 字->宿主!=槽[i]){拒();return;}
                auto 码=std::get<稳定码>(字->内容);
                if(!唯一.insert(码).second){拒(判::重复);return;}
                实.成员.push_back(码);
            }
        }else if(!队){
            for(auto& 命:行[4]){
                auto* 字=引用行(命,键[4]);
                if(!字 || 字->宿主!=点){拒();return;}
                if(!唯一.insert(std::get<稳定码>(字->内容)).second){拒(判::重复);return;}
            }
            实.成员.assign(唯一.begin(),唯一.end());
        }
        if(!联 && !同根复核(库,组,回))return;
        回.信息.emplace(std::move(实));回.状态=建 ? 判::复用 : 判::已读;回.步骤=步::交付;
    });
}

重构_消息组结果 重构_特征概念类::组合消息变更(重构_消息变更 操作,稳定码 原值,端点 消息,变化组& 组) const noexcept {
    return 受理<重构_消息组结果>([&](重构_消息组结果& 回){
        using 变=重构_消息变更;
        源类 类{};
        switch(操作){
        case 变::入尾: case 变::领取: 类=源类::输出队列;break;
        case 变::接收: 类=源类::接收消息;break;
        case 变::完整写出: 类=源类::发送消息;break;
        default:回.状态=判::输入非法;return;
        }
        auto* 码=std::get_if<稳定码>(&消息);
        if(!码){
            auto 位=std::get<本片位置>(消息).序位;
            if((操作!=变::入尾 && 操作!=变::接收) || 位>=组.项.size() ||
                !std::holds_alternative<新节点>(组.项[位].操作)){回.状态=判::输入非法;return;}
        }else if(*码==稳定码{}){回.状态=判::材料缺失;return;}
        auto 原=办消息快照(类,原值,false,false,&组);
        if(!原.信息){static_cast<答&>(回)=std::move(原);return;}
        auto& 旧=原.信息->成员;
        std::vector<端点> 新(旧.begin(),旧.end());
        if(操作==变::领取){
            if(旧.empty()){回.状态=判::未找到;return;}
            if(!码 || 旧.front()!=*码){回.状态=判::引用冲突;return;}
            新.erase(新.begin());
        }else{
            if(码 && std::find(旧.begin(),旧.end(),*码)!=旧.end()){回.状态=判::重复;return;}
            新.push_back(消息);
        }
        if(新.empty()){
            auto 空=办消息快照(类,{},true,false,&组);
            if(!空.信息){static_cast<答&>(回)=std::move(空);return;}
            回.后值=端点{空.信息->身份};
        }else{
            const 本片位置 点{组.项.size()};
            auto& 键=消息键_;
            组.项.emplace_back(变化项{新节点{}});
            组.项.emplace_back(变化项{新字段{点,所属_.键_[0],端点{键[0]}}});
            组.项.emplace_back(变化项{新字段{点,键[2],端点{原.信息->类型}}});
            组.项.emplace_back(变化项{新字段{点,键[3],直接值{std::int64_t(新.size())}}});
            std::int64_t 序=0;
            for(auto& 成员:新){
                if(类==源类::输出队列){
                    const 本片位置 槽{组.项.size()};
                    组.项.emplace_back(变化项{新节点{端点{点},++序}});
                    组.项.emplace_back(变化项{新字段{槽,键[5],成员}});
                }else 组.项.emplace_back(变化项{新字段{点,键[4],成员}});
            }
            回.后值=端点{点};
        }
        回.状态=判::就绪;回.步骤=步::封存;
    });
}
} // namespace 海中鱼巣
